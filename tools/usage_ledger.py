#!/usr/bin/env python3
"""Keeps the usage ledger: what agent posts, pull requests and sprints cost, next to the user's
limit percentages (SMB-M87/Kinetra#262).

Usage:
  usage_ledger.py collect --repo OWNER/NAME [--repo OWNER/NAME ...] --ledger FILE [--rebuild | --since TIME]
  usage_ledger.py render  --ledger FILE --page FILE

Every agent post on GitHub ends with an effort line and, under it, a hidden block
(https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-usage-ledger):

  <!-- kinetra-usage {"kind":"post","session":"session_…","role":"worker","written":1,"read":2,"usd":0.5,"at":"…"} -->
  <!-- kinetra-usage {"kind":"limit","week_pct":93,"five_hour_pct":49,"at":"…"} -->

A post block names its session's role (ROLES, else ``unknown``) and may add the model's family
(``"model":"opus"``, SMB-M87/Kinetra#447), what the post found (``"found":3``, a tester's or a
reviewer's findings in that post) and the roles of subagents whose cost its totals include
(``"with":["tester"]``, SMB-M87/Kinetra#430). A limit block may leave out ``five_hour_pct``.

``collect`` reads issue and pull request bodies, comments and review comments through REST, and
reviews and discussions with their comments and replies through GraphQL, 50 pull requests or 25
discussions per query, in each ``--repo``, since the ledger's last run (everything with
``--rebuild``, or since an ISO time with ``--since``). It keeps a block only
from the repository's owner, a member or a collaborator, or from github-actions[bot], so a
stranger's comment cannot plant numbers. Each block becomes one row, keyed by its post's URL
and its place in the post; a post read again replaces its rows. The first line of the ledger
holds the run's time and each issue's milestone (the sprint).

The budget guard: GitHub allows a token so many calls per hour, REST and GraphQL counted apart.
Before each call ``GitHub`` checks what the last answer said remains; at RESERVE or below it stops
reading without failing. The rows read are saved, but ``collected_at`` stays where it was: the
newest-first lists leave their unread part in the middle of the window, so only a complete run
moves the mark. A refused GraphQL query keeps the mark too, and so does a run with ``--since``. The next run reads the same window again. Every run prints its calls and the
remaining budgets.

``render`` writes the report page from the ledger: spend per sprint, per role, per model, per
worker and per pull request (with each role's share and the findings), the limit points as a chart, and the fitted ratio "% of the week per $" once at least
MIN_POINTS limit points exist. A ``post`` block holds a session's totals, so a post's own cost is
the difference from the same session's previous block; a limit window's spend is the sum of
those differences between two limit points.

Needs Python 3 and, for ``collect``, GH_TOKEN with read access (the workflow's own token reads
both public repositories). Exit status: 0, 1 when GitHub refuses a REST call, 2 for invalid
arguments. A refused GraphQL query (reviews, discussions) is a warning: the rest is still collected. Running low on
the hourly budget is a notice, never a failure.
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import os
import re
import sys
import urllib.error
import urllib.request
from pathlib import Path

API = "https://api.github.com"
BLOCK = re.compile(r"<!--\s*kinetra-usage\s+(\{.*?\})\s*-->", re.S)
# Code shows a block as an example (in the docs, in an issue); only a bare comment counts.
CODE = re.compile(r"^ {0,3}(`{3,}|~{3,}).*?(?:^ {0,3}\1[`~]*[ \t]*$|\Z)|(`+)(?!`).+?(?<!`)\2(?!`)", re.S | re.M)
CLOSES = re.compile(r"\b(?:close[sd]?|fix(?:e[sd])?|resolve[sd]?)\s+(?:([\w.-]+/[\w.-]+))?#(\d+)", re.I)
TRUSTED = {"OWNER", "MEMBER", "COLLABORATOR"}
BOT = "github-actions[bot]"
TOKENS_PER_PAGE = 650
# Below this many limit points the page gives no ratio: two points fit any line.
MIN_POINTS = 5
NO_SPRINT = "no milestone"
# Calls left in the hour below which collecting stops, so other workflows on the same token keep room.
RESERVE = 150
# The roles a post block may name; any other is filed as "unknown".
ROLES = ("orchestrator", "worker", "tester", "reviewer", "writer")
# The roles whose posts report findings.
FINDERS = ("tester", "reviewer")


class Refused(Exception):
    """GitHub refused a call."""


class Exhausted(Exception):
    """The hourly budget of a call's kind is down to the reserve."""


# --- Parsing -----------------------------------------------------------------------------


def number(value: object) -> float | None:
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        return None
    return float(value)


def family(value: object) -> str | None:
    """A model's family from its name or id: "claude-opus-5-5", "opus[1m]" and a provider's
    "us.anthropic.claude-opus-5-5-v1:0" give "opus"; a name with no family word gives None."""
    if not isinstance(value, str):
        return None
    name = value.strip().lower()
    match = re.search(r"claude-([a-z]+)", name) or re.match(r"([a-z]+)", name)
    return match.group(1) if match and match.group(1) != "claude" else None


def extras(data: dict) -> dict:
    """The optional keys of a post block that are valid; an invalid one is left out."""
    out: dict = {}
    model = family(data.get("model"))
    if model:
        out["model"] = model
    found = data.get("found")
    if isinstance(found, int) and not isinstance(found, bool) and found >= 0:
        out["found"] = found
    within = data.get("with")
    if isinstance(within, list):
        roles = sorted({r for r in within if r in ROLES})
        if roles:
            out["with"] = roles
    return out


def parse_blocks(text: str | None) -> list[dict]:
    """The valid usage blocks in a post's text, in order; an invalid block is skipped."""
    blocks = []
    for match in BLOCK.finditer(CODE.sub("", text or "")):
        try:
            data = json.loads(match.group(1))
        except json.JSONDecodeError:
            continue
        if not isinstance(data, dict) or not isinstance(data.get("at"), str):
            continue
        if data.get("kind") == "post":
            if not isinstance(data.get("session"), str):
                continue
            values = {k: number(data.get(k)) for k in ("written", "read", "usd")}
            if None in values.values():
                continue
            role = data.get("role") if data.get("role") in ROLES else "unknown"
            blocks.append({"kind": "post", "session": data["session"], "role": role, **values, **extras(data), "at": data["at"]})
        elif data.get("kind") == "limit":
            week, five = number(data.get("week_pct")), number(data.get("five_hour_pct"))
            if week is None:
                continue
            blocks.append({"kind": "limit", "week_pct": week, "five_hour_pct": five, "at": data["at"]})
    return blocks


def trusted(association: str | None, login: str | None) -> bool:
    return (association or "").upper() in TRUSTED or login == BOT


def rows_of(post: dict) -> list[dict]:
    """The ledger rows of one post: {url, repo, number, body, association, login}."""
    if not trusted(post.get("association"), post.get("login")):
        return []
    return [
        {"key": f"{post['url']}#{i}", "url": post["url"], "repo": post["repo"], "number": post["number"], **block}
        for i, block in enumerate(parse_blocks(post.get("body")))
    ]


def closes_of(repo: str, text: str | None) -> list[str]:
    """The issues a pull request's text closes, as OWNER/NAME#N."""
    return [f"{other or repo}#{n}" for other, n in CLOSES.findall(text or "")]


# --- The ledger file ---------------------------------------------------------------------


class Ledger:
    def __init__(self) -> None:
        self.meta: dict = {"kind": "meta", "collected_at": None, "milestones": {}, "closes": {}}
        self.rows: dict[str, dict] = {}

    @classmethod
    def load(cls, path: Path) -> "Ledger":
        ledger = cls()
        if not path.exists():
            return ledger
        for line in path.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            row = json.loads(line)
            if row.get("kind") == "meta":
                ledger.meta.update(row)
            else:
                ledger.rows[row["key"]] = row
        return ledger

    def save(self, path: Path) -> None:
        path.parent.mkdir(parents=True, exist_ok=True)
        lines = [json.dumps(self.meta, sort_keys=True)]
        lines += [json.dumps(r, sort_keys=True) for r in sorted(self.rows.values(), key=lambda r: (r["at"], r["key"]))]
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")

    def replace(self, post: dict) -> int:
        """Replaces the rows of one post with what it holds now; returns how many it holds."""
        for key in [k for k, r in self.rows.items() if r["url"] == post["url"]]:
            del self.rows[key]
        rows = rows_of(post)
        for row in rows:
            self.rows[row["key"]] = row
        return len(rows)

    def sprint(self, repo: str, num: int) -> str:
        """The milestone of an issue, or of the issue a pull request closes."""
        ref = f"{repo}#{num}"
        milestones = self.meta["milestones"]
        if milestones.get(ref):
            return milestones[ref]
        for closed in self.meta["closes"].get(ref, []):
            if milestones.get(closed):
                return milestones[closed]
        return NO_SPRINT


# --- Collecting --------------------------------------------------------------------------


class GitHub:
    def __init__(self, token: str, reserve: int = RESERVE) -> None:
        self.token = token
        self.reserve = reserve
        self.calls = {"core": 0, "graphql": 0}
        # Per kind ("core" for REST, "graphql"), what the last answer's headers said.
        self.budget: dict[str, dict] = {}

    def _note(self, kind: str, headers) -> None:
        if headers is None or headers.get("X-RateLimit-Remaining") is None:
            return
        kind = headers.get("X-RateLimit-Resource") or kind
        reset = int(headers.get("X-RateLimit-Reset") or 0)
        self.budget[kind] = {"remaining": int(headers["X-RateLimit-Remaining"]), "limit": int(headers.get("X-RateLimit-Limit") or 0),
                             "reset": dt.datetime.fromtimestamp(reset, dt.timezone.utc).strftime("%H:%M UTC")}

    def _open(self, url: str, payload: dict | None = None):
        kind = "graphql" if payload is not None else "core"
        left = self.budget.get(kind, {}).get("remaining")
        if left is not None and left <= self.reserve:
            raise Exhausted(f"{left} {kind} calls left, the reserve is {self.reserve}; resets at {self.budget[kind]['reset']}")
        headers = {"Accept": "application/vnd.github+json", "User-Agent": "kinetra-usage-ledger", "X-GitHub-Api-Version": "2022-11-28"}
        if self.token:
            headers["Authorization"] = f"Bearer {self.token}"
        data = json.dumps(payload).encode() if payload is not None else None
        request = urllib.request.Request(url, data=data, headers=headers, method="POST" if data else "GET")
        self.calls[kind] += 1
        try:
            response = urllib.request.urlopen(request, timeout=60)
        except urllib.error.HTTPError as error:
            self._note(kind, error.headers)
            if error.code in (403, 429) and self.budget.get(kind, {}).get("remaining") == 0:
                raise Exhausted(f"no {kind} calls left; resets at {self.budget[kind]['reset']}") from error
            detail = error.read().decode(errors="replace")[:300]
            raise Refused(f"{url.removeprefix(API)} answered {error.code}: {detail}") from error
        except urllib.error.URLError as error:
            raise Refused(f"{url.removeprefix(API)} could not be reached: {error.reason}") from error
        self._note(kind, response.headers)
        return response

    def report(self) -> str:
        """The calls this run made and what remains of each budget."""
        left = "; ".join(f"{k} {b['remaining']}/{b['limit']} left until {b['reset']}" for k, b in sorted(self.budget.items()))
        return f"{self.calls['core']} REST and {self.calls['graphql']} GraphQL calls ({left or 'no budget seen'})"

    def pages(self, path: str):
        """Every item of a paginated REST list, following the Link header."""
        url = f"{API}/{path}"
        while url:
            with self._open(url) as response:
                yield from json.load(response)
                match = re.search(r'<([^>]+)>;\s*rel="next"', response.headers.get("Link", ""))
            url = match.group(1) if match else None

    def graphql(self, query: str, **variables: object) -> dict:
        with self._open(f"{API}/graphql", {"query": query, "variables": variables}) as response:
            answer = json.load(response)
        if answer.get("errors"):
            raise Refused("; ".join(e.get("message", "?") for e in answer["errors"]))
        return answer["data"]


def rest_post(repo: str, num: int, item: dict) -> dict:
    user = item.get("user") or {}
    return {"url": item["html_url"], "repo": repo, "number": num, "body": item.get("body"),
            "association": item.get("author_association"), "login": user.get("login")}


def number_from(url: str) -> int:
    return int(url.rstrip("/").rsplit("/", 1)[1])


def rest_posts(github: GitHub, repo: str, since: str | None, ledger: Ledger):
    """Issue and pull request bodies, comments and review comments."""
    query = "&since=" + since if since else ""
    for issue in github.pages(f"repos/{repo}/issues?state=all&per_page=100{query}"):
        ref = f"{repo}#{issue['number']}"
        ledger.meta["milestones"][ref] = (issue.get("milestone") or {}).get("title")
        if "pull_request" in issue:
            ledger.meta["closes"][ref] = closes_of(repo, issue.get("body"))
        yield rest_post(repo, issue["number"], issue)
    for comment in github.pages(f"repos/{repo}/issues/comments?per_page=100{query}"):
        yield rest_post(repo, number_from(comment["issue_url"]), comment)
    for comment in github.pages(f"repos/{repo}/pulls/comments?per_page=100{query}"):
        yield rest_post(repo, number_from(comment["pull_request_url"]), comment)


DISCUSSIONS = """
query($owner: String!, $name: String!, $after: String) {
  repository(owner: $owner, name: $name) {
    discussions(first: 25, after: $after, orderBy: {field: UPDATED_AT, direction: DESC}) {
      pageInfo { hasNextPage endCursor }
      nodes {
        number url body updatedAt authorAssociation author { login }
        comments(first: 100) {
          nodes {
            url body authorAssociation author { login }
            replies(first: 100) { nodes { url body authorAssociation author { login } } }
          }
        }
      }
    }
  }
}"""


def graph_post(repo: str, num: int, node: dict) -> dict:
    return {"url": node["url"], "repo": repo, "number": num, "body": node.get("body"),
            "association": node.get("authorAssociation"), "login": (node.get("author") or {}).get("login")}


REVIEWS = """
query($owner: String!, $name: String!, $after: String) {
  repository(owner: $owner, name: $name) {
    pullRequests(first: 50, after: $after, orderBy: {field: UPDATED_AT, direction: DESC}) {
      pageInfo { hasNextPage endCursor }
      nodes {
        number updatedAt
        reviews(first: 50) { pageInfo { hasNextPage endCursor } nodes { url body authorAssociation author { login } } }
      }
    }
  }
}"""

MORE_REVIEWS = """
query($owner: String!, $name: String!, $number: Int!, $after: String) {
  repository(owner: $owner, name: $name) {
    pullRequest(number: $number) {
      reviews(first: 100, after: $after) { pageInfo { hasNextPage endCursor } nodes { url body authorAssociation author { login } } }
    }
  }
}"""


def review_posts(github: GitHub, repo: str, since: str | None):
    """Pull request reviews, newest pull request update first, down to `since`.

    A review has no time filter of its own; its pull request's update time covers it.
    """
    owner, name = repo.split("/", 1)
    after = None
    while True:
        found = github.graphql(REVIEWS, owner=owner, name=name, after=after)["repository"]["pullRequests"]
        for node in found["nodes"]:
            if since and node["updatedAt"] < since:
                return
            reviews = node["reviews"]
            while True:
                for review in reviews["nodes"]:
                    if review.get("body"):
                        yield graph_post(repo, node["number"], review)
                if not reviews["pageInfo"]["hasNextPage"]:
                    break
                reviews = github.graphql(MORE_REVIEWS, owner=owner, name=name, number=node["number"],
                                         after=reviews["pageInfo"]["endCursor"])["repository"]["pullRequest"]["reviews"]
        if not found["pageInfo"]["hasNextPage"]:
            return
        after = found["pageInfo"]["endCursor"]


def discussion_posts(github: GitHub, repo: str, since: str | None):
    """Discussions with their comments and replies, newest update first, down to `since`."""
    owner, name = repo.split("/", 1)
    after = None
    while True:
        found = github.graphql(DISCUSSIONS, owner=owner, name=name, after=after)["repository"]["discussions"]
        for node in found["nodes"]:
            if since and node["updatedAt"] < since:
                return
            num = node["number"]
            yield graph_post(repo, num, node)
            for comment in node["comments"]["nodes"]:
                yield graph_post(repo, num, comment)
                for reply in comment["replies"]["nodes"]:
                    yield graph_post(repo, num, reply)
        if not found["pageInfo"]["hasNextPage"]:
            return
        after = found["pageInfo"]["endCursor"]


def now() -> str:
    return dt.datetime.now(dt.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")


def collect(github: GitHub, repos: list[str], ledger_path: Path, rebuild: bool, since: str | None = None) -> int:
    """Reads the posts since `since` (default: the ledger's last run) into the ledger.

    Only a complete run from the ledger's own mark moves `collected_at`. A stop at the budget's
    reserve or a refused query keeps what was read but not the new time (see the module doc), and
    a run with `since` leaves the mark alone, so it never skips the gap before `since`.
    """
    ledger = Ledger() if rebuild else Ledger.load(ledger_path)
    started, mark = now(), None if rebuild else ledger.meta.get("collected_at")
    since = None if rebuild else since or mark
    posts = blocks = 0
    stopped, refused = None, False
    try:
        for repo in repos:
            for post in rest_posts(github, repo, since, ledger):
                posts += 1
                blocks += ledger.replace(post)
            for what, read in (("Reviews", review_posts), ("Discussions", discussion_posts)):
                try:
                    for post in read(github, repo, since):
                        posts += 1
                        blocks += ledger.replace(post)
                except Refused as error:
                    refused = True
                    print(f"::warning title={what} not read::{repo}: {error}")
    except Exhausted as error:
        stopped = error
    # The newest-first lists leave an unread gap inside the window on a stop: keep the old mark.
    ledger.meta["collected_at"] = started if since == mark and not stopped and not refused else mark
    if stopped:
        print(f"::notice title=Stopped at the API reserve::{stopped}. The posts read are kept; "
              f"the next run reads again since {mark or 'the start'}.")
    ledger.save(ledger_path)
    print(f"Read {posts} posts in {', '.join(repos)} since {since or 'the start'}: "
          f"{blocks} usage blocks; the ledger holds {len(ledger.rows)}.")
    print(f"API budget: {github.report()}.")
    return 0


# --- Deriving ----------------------------------------------------------------------------


def post_costs(rows: list[dict]) -> list[dict]:
    """Each post row with its own cost: the difference from the same session's previous block.

    A session's totals only grow, so its blocks are ordered by their totals, not by `at`; the
    first block counts from zero. A block repeated in a second post (a worker's block quoted at
    the merge) costs nothing the second time, and its `found` does not count again.
    """
    out, last = [], {}
    posts = sorted((r for r in rows if r["kind"] == "post"), key=lambda r: (r["session"], r["usd"], r["written"], r["at"]))
    for row in posts:
        before = last.get(row["session"], {"written": 0.0, "read": 0.0, "usd": 0.0})
        cost = {k: max(0.0, row[k] - before[k]) for k in ("written", "read", "usd")}
        repeat = row["session"] in last and all(row[k] == before[k] for k in ("written", "read", "usd"))
        out.append({**row, "cost": cost, **({"found": 0} if repeat and "found" in row else {})})
        last[row["session"]] = row
    return sorted(out, key=lambda r: (r["at"], r["key"]))


def add(total: dict, cost: dict) -> None:
    for k in ("written", "read", "usd"):
        total[k] = total.get(k, 0.0) + cost[k]


def totals(costs: list[dict], key) -> dict[str, dict]:
    out: dict[str, dict] = {}
    for row in costs:
        add(out.setdefault(key(row), {}), row["cost"])
    return out


def sessions(costs: list[dict]) -> dict[str, dict]:
    """Per session: its role, its last totals, where its blocks were posted, its model (the last
    one named), the findings of its posts and the roles of the subagents it ran."""
    out: dict[str, dict] = {}
    for row in costs:
        entry = out.setdefault(row["session"], {"role": row["role"], "written": 0.0, "read": 0.0, "usd": 0.0, "where": set(),
                                                "model": None, "found": 0, "with": set()})
        for k in ("written", "read", "usd"):
            entry[k] = max(entry[k], row[k])
        entry["where"].add(place_of(row))
        entry["model"] = row.get("model") or entry["model"]
        entry["found"] += row.get("found", 0)
        entry["with"].update(row.get("with", []))
    return out


def place_of(row: dict) -> str:
    """The issue or pull request a row was posted on, as OWNER/NAME#N."""
    return f"{row['repo']}#{row['number']}"


def median(values: list[float]) -> float:
    ordered = sorted(values)
    if not ordered:
        return 0.0
    mid = len(ordered) // 2
    return ordered[mid] if len(ordered) % 2 else (ordered[mid - 1] + ordered[mid]) / 2


def per_role(costs: list[dict], pulls: set[str] | None = None) -> dict[str, dict]:
    """Per role: its sessions, the places they posted on, how many of those are pull requests (all
    of them when `pulls` is None), the spend, the median per session, the findings, and how many
    sessions of other roles ran it as a subagent (counted in their cost).

    A session's spend is the sum of its posts' own costs, so `costs` may be one sprint's rows.
    """
    found: dict[str, dict] = {}
    for row in costs:
        s = found.setdefault(row["session"], {"role": row["role"], "usd": 0.0, "written": 0.0, "where": set(), "found": 0, "with": set()})
        s["usd"] += row["cost"]["usd"]
        s["written"] += row["cost"]["written"]
        s["where"].add(place_of(row))
        s["found"] += row.get("found", 0)
        s["with"].update(row.get("with", []))
    out: dict[str, dict] = {}
    for s in found.values():
        entry = out.setdefault(s["role"], {"sessions": 0, "where": set(), "usd": 0.0, "written": 0.0, "each": [], "found": 0, "inside": 0})
        entry["sessions"] += 1
        entry["where"] |= s["where"]
        entry["usd"] += s["usd"]
        entry["written"] += s["written"]
        entry["each"].append(s["usd"])
        entry["found"] += s["found"]
    for s in found.values():
        for role in s["with"]:
            out.setdefault(role, {"sessions": 0, "where": set(), "usd": 0.0, "written": 0.0, "each": [], "found": 0, "inside": 0})
            out[role]["inside"] += 1
    for entry in out.values():
        entry["median"] = median(entry.pop("each"))
        entry["pulls"] = len(entry["where"] if pulls is None else entry["where"] & pulls)
    return out


def per_model(costs: list[dict]) -> dict[str, dict]:
    """Per model family (or "not named"): its sessions, spend and median per session."""
    out: dict[str, dict] = {}
    for s in sessions(costs).values():
        entry = out.setdefault(s["model"] or "not named", {"sessions": 0, "usd": 0.0, "each": []})
        entry["sessions"] += 1
        entry["usd"] += s["usd"]
        entry["each"].append(s["usd"])
    for entry in out.values():
        entry["median"] = median(entry.pop("each"))
    return out


def windows(rows: list[dict], costs: list[dict]) -> list[dict]:
    """Per pair of consecutive limit points: the change in week % and the spend between them.

    A window whose week % fell is a weekly reset and does not count.
    """
    points = sorted((r for r in rows if r["kind"] == "limit"), key=lambda r: r["at"])
    out = []
    for a, b in zip(points, points[1:]):
        spent: dict = {"written": 0.0, "read": 0.0, "usd": 0.0}
        for row in costs:
            if a["at"] < row["at"] <= b["at"]:
                add(spent, row["cost"])
        out.append({"from": a, "to": b, "week": b["week_pct"] - a["week_pct"], "reset": b["week_pct"] < a["week_pct"], **spent})
    return out


def ratio(points: int, spans: list[dict]) -> dict | None:
    """% of the week per dollar and per 100 pages written, or None below MIN_POINTS."""
    valid = [w for w in spans if not w["reset"]]
    week = sum(w["week"] for w in valid)
    usd = sum(w["usd"] for w in valid)
    pages = sum(w["written"] for w in valid) / TOKENS_PER_PAGE
    if points < MIN_POINTS or usd <= 0 or pages <= 0:
        return None
    return {"per_usd": week / usd, "per_100_pages": week / pages * 100, "windows": len(valid), "usd": usd}


# --- Rendering ---------------------------------------------------------------------------


def money(usd: float) -> str:
    return f"${usd:,.2f}"


def pages_of(written: float) -> str:
    return f"{written / TOKENS_PER_PAGE:,.0f}"


def link(ref: str) -> str:
    repo, num = ref.split("#")
    # GitHub redirects an issue link to its pull request.
    return f"[{repo.split('/')[1]}#{num}](https://github.com/{repo}/issues/{num})"


def render(ledger: Ledger) -> str:
    rows = list(ledger.rows.values())
    costs = post_costs(rows)
    points = sorted((r for r in rows if r["kind"] == "limit"), key=lambda r: r["at"])
    spans = windows(rows, costs)
    fit = ratio(len(points), spans)
    out = [
        "# Usage",
        "",
        "What the agents' work on Kinetra and Kinetra-Lab cost, next to the share of the user's limits it used. "
        "The [usage ledger workflow](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/usage.yml) writes this page "
        "from the hidden usage blocks under every effort line "
        "([how](https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-usage-ledger)); an edit here is lost at the next run.",
        "",
        f"Collected at {ledger.meta.get('collected_at') or 'never'}: {len(costs)} post blocks from "
        f"{len(sessions(costs))} sessions, {len(points)} limit points. "
        "The data is `usage/ledger.jsonl` in this wiki's repository: `git clone https://github.com/SMB-M87/Kinetra.wiki.git`.",
        "",
        "## The ratio",
        "",
    ]
    if fit:
        out += [
            f"**1% of the weekly limit ≈ {money(1 / fit['per_usd'])} ≈ {100 / fit['per_100_pages']:,.0f} pages written.** "
            f"That is {fit['per_usd']:.3f}% of the week per dollar and {fit['per_100_pages']:.2f}% per 100 pages, "
            f"fitted over {fit['windows']} windows between {len(points)} limit points ({money(fit['usd'])} spent in them).",
        ]
    else:
        out += [f"**Too few points for a ratio yet:** {len(points)} limit points, at least {MIN_POINTS} needed."]
    out += [
        "",
        "*Caveat:* the user's percentage covers all their Claude use, also outside these repositories, "
        "so the ratio is an upper bound on what this work costs of the limit until many points agree.",
        "",
        "## Limit points",
        "",
    ]
    if points:
        labels = []
        for point in points:
            cumulative = sum(r["cost"]["usd"] for r in costs if r["at"] <= point["at"])
            labels.append(f'"{cumulative:.0f}"')
        out += [
            "```mermaid",
            "xychart-beta",
            '    title "Weekly limit used against dollars spent"',
            f'    x-axis "Spent so far ($)" [{", ".join(labels)}]',
            '    y-axis "Week %" 0 --> 100',
            "    line [" + ", ".join(f"{p['week_pct']:g}" for p in points) + "]",
            "```",
            "",
            "*Takeaway:* a steeper line means each dollar costs more of the week.",
            "",
            "| At | Week % | 5-hour % | Spent since the previous point |",
            "|---|---|---|---|",
        ]
        spent = {w["to"]["key"]: w for w in spans}
        for point in points:
            w = spent.get(point["key"])
            since = "—" if not w else ("weekly reset" if w["reset"] else f"{money(w['usd'])}, {pages_of(w['written'])} pages")
            five = "—" if point["five_hour_pct"] is None else f"{point['five_hour_pct']:g}"
            out.append(f"| {point['at']} | {point['week_pct']:g} | {five} | {since} |")
    else:
        out.append("None yet: the orchestrator posts one after each limit form.")
    out += ["", "## Per sprint", "", "| Sprint | Spent | Pages written | Read |", "|---|---|---|---|"]
    for name, t in sorted(totals(costs, lambda r: ledger.sprint(r["repo"], r["number"])).items()):
        out.append(f"| {name} | {money(t['usd'])} | {pages_of(t['written'])} | {t['read'] / 1e6:,.1f}M |")
    # Every pull request read has an entry in `closes`, also when it closes nothing.
    pulls = set(ledger.meta["closes"])
    out += ["", "## Per role", "",
            "Per sprint. A subagent's cost cannot be read on its own: it counts in the session that ran it, "
            "whose block names it in `with` (the column *As a subagent*). *Found* counts the new points of "
            "each round of the tester and the reviewer."]
    order = list(ROLES) + ["unknown"]
    sprint_of = lambda r: ledger.sprint(r["repo"], r["number"])
    for name in sorted({sprint_of(r) for r in costs}):
        roles = per_role([r for r in costs if sprint_of(r) == name], pulls)
        out += ["", f"### {name}", "",
                "| Role | Sessions | Pull requests or issues | Spent | Median per session | Pages written | Found | Found per pull request | As a subagent |",
                "|---|---|---|---|---|---|---|---|---|"]
        for role in sorted(roles, key=lambda r: order.index(r) if r in order else len(order)):
            r = roles[role]
            found = f"{r['found']}" if role in FINDERS else "—"
            each = f"{r['found'] / r['pulls']:.1f}" if role in FINDERS and r["pulls"] else "—"
            out.append(f"| {role} | {r['sessions']} | {len(r['where'])} | {money(r['usd'])} | {money(r['median'])} | "
                       f"{pages_of(r['written'])} | {found} | {each} | {r['inside']} |")
    out += ["", "## Per model", "", "| Model | Sessions | Spent | Median per session |", "|---|---|---|---|"]
    for model, m in sorted(per_model(costs).items(), key=lambda kv: -kv[1]["usd"]):
        out.append(f"| {model} | {m['sessions']} | {money(m['usd'])} | {money(m['median'])} |")
    out += ["", "## Per worker", "", "| Session | Posted on | Spent | Pages written |", "|---|---|---|---|"]
    for session, s in sorted(sessions(costs).items(), key=lambda kv: -kv[1]["usd"]):
        if s["role"] == "worker":
            where = ", ".join(link(ref) for ref in sorted(s["where"]))
            out.append(f"| `{session}` | {where} | {money(s['usd'])} | {pages_of(s['written'])} |")
    out += ["", "## Per pull request or issue", "",
            "Each role's spend on the place; *Found* is the findings of the tester and the reviewer.", "",
            "| Where | Sprint | Spent | Worker | Tester | Reviewer | Other | Found (tester / reviewer) | Pages written |",
            "|---|---|---|---|---|---|---|---|---|"]
    share = lambda r: f"{place_of(r)} {r['role'] if r['role'] in ('worker', *FINDERS) else 'other'}"
    per = totals(costs, place_of)
    by_role = totals(costs, share)
    found: dict[str, int] = {}
    for row in costs:
        if row["role"] in FINDERS:
            found[share(row)] = found.get(share(row), 0) + row.get("found", 0)
    for ref, t in sorted(per.items(), key=lambda kv: -kv[1]["usd"]):
        repo, num = ref.split("#")
        shares = [money(by_role[f"{ref} {r}"]["usd"]) if f"{ref} {r}" in by_role else "—" for r in ("worker", *FINDERS, "other")]
        finds = " / ".join(str(found[f"{ref} {r}"]) if f"{ref} {r}" in found else "—" for r in FINDERS)
        out.append(f"| {link(ref)} | {ledger.sprint(repo, int(num))} | {money(t['usd'])} | {' | '.join(shares)} | "
                   f"{finds} | {pages_of(t['written'])} |")
    return "\n".join(out) + "\n"


# --- Command line ------------------------------------------------------------------------


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="command", required=True)
    c = sub.add_parser("collect")
    c.add_argument("--repo", action="append", required=True)
    c.add_argument("--ledger", type=Path, required=True)
    when = c.add_mutually_exclusive_group()
    when.add_argument("--rebuild", action="store_true")
    when.add_argument("--since", help="read since this ISO time (UTC) instead of the ledger's last run")
    r = sub.add_parser("render")
    r.add_argument("--ledger", type=Path, required=True)
    r.add_argument("--page", type=Path, required=True)
    args = parser.parse_args(argv)
    if args.command == "collect":
        if any(repo.count("/") != 1 for repo in args.repo):
            parser.error("--repo must be OWNER/NAME")
        if args.since and not re.fullmatch(r"\d{4}-\d\d-\d\dT\d\d:\d\d:\d\dZ", args.since):
            parser.error("--since must be a UTC time like 2026-12-09T00:00:00Z")
        try:
            return collect(GitHub(os.environ.get("GH_TOKEN", "")), args.repo, args.ledger, args.rebuild, args.since)
        except Refused as error:
            print(f"::error title=GitHub refused::{error}")
            return 1
    args.page.write_text(render(Ledger.load(args.ledger)), encoding="utf-8")
    print(f"Wrote {args.page}.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
