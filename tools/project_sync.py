#!/usr/bin/env python3
"""Keeps a GitHub Projects board in step with the issues of Kinetra and Kinetra-Lab.

Usage:
  project_sync.py [--mode check|dry-run|sync] [--owner LOGIN] [--board TITLE] [--repo OWNER/NAME ...]

The board is a view: an issue's label is its state, its milestone its version and its parent
issue its bundle (docs/github.md#planning-by-version). Those are the issue's own fields, which
a board shows by itself. The one thing that lives on the board alone is *Status*, and this
script sets it from the label: ``idea``, ``later``, ``next`` and ``now`` become Idea, Later,
Next and Now, and a closed issue is Done.

``check`` reads the board and says what it found: whose token it is, the board, its fields
and how many items it holds. ``dry-run`` also says what a sync would write. ``sync`` writes
it: the options of *Status*, an item for every open issue of the repositories and for every
closed one in a version that is still open, and each item's *Status*. It never removes an
item, so a note that someone adds by hand stays. Every mode ends with the board as a table,
because an agent's cloud session cannot open a board and reads its state from this log.

Needs Python 3 and two tokens in the environment: PROJECT_TOKEN, a classic personal access
token with the scope ``project`` (the board belongs to an account, which a workflow's own
token cannot reach). It reads the issues with the same token, or with GH_TOKEN when that
is set. Exit status: 0, 1 when GitHub refuses or the board is missing, 2 for invalid arguments.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
import time
import urllib.error
import urllib.request
from dataclasses import dataclass

API = "https://api.github.com"
OWNER = "SMB-M87"
BOARD = "Kinetra roadmap"
REPOSITORIES = ("SMB-M87/Kinetra", "SMB-M87/Kinetra-Lab")
STATUS_FIELD = "Status"
# The label that is an issue's state, and the option of Status that shows it. When an issue
# carries two of them, the one furthest along wins.
STATES = (("now", "Now"), ("next", "Next"), ("later", "Later"), ("idea", "Idea"))
DONE = "Done"
# The options of Status in the order of the board's columns, with GitHub's color names.
OPTIONS = (("Idea", "GRAY"), ("Later", "BLUE"), ("Next", "YELLOW"), ("Now", "GREEN"), (DONE, "PURPLE"))
TITLE_WIDTH = 72
# A pause between writes and the tries of one call: GitHub slows a client that writes in a burst.
PAUSE_SECONDS = 0.3
TRIES = 4


class Refused(Exception):
    """GitHub answered with an error; the message says which call and why."""


@dataclass(frozen=True)
class Item:
    """An issue as the board holds it."""

    item_id: str
    key: str  # "Kinetra-Lab#574"
    status: str | None  # the name of the option of Status, or None
    closed: bool = False


@dataclass(frozen=True)
class Action:
    """One write to the board."""

    kind: str  # "add", "set" or "clear"
    key: str
    status: str | None = None

    def line(self) -> str:
        if self.kind == "add":
            return f"add {self.key}" + (f", {self.status}" if self.status else "")
        if self.kind == "set":
            return f"set {self.key} to {self.status}"
        return f"clear the status of {self.key}"


def key_of(repo: str, number: int) -> str:
    """The short reference of an issue: the repository's name and the number."""
    return f"{repo.split('/')[-1]}#{number}"


def state_of(issue: dict) -> str | None:
    """The option of Status an issue calls for, or None when no label names a state."""
    if issue.get("state") == "closed":
        return DONE
    labels = {label["name"] for label in issue.get("labels", [])}
    for label, option in STATES:
        if label in labels:
            return option
    return None


def version_of(issue: dict) -> str:
    """The version an issue is planned for: its milestone without Kinetra's prefix, or ""."""
    title = (issue.get("milestone") or {}).get("title", "")
    return title.removeprefix("Kinetra-Lab ").strip()


def version_key(version: str) -> tuple:
    """Sorts v0.2.0 before v0.10.0, a milestone such as *after v0.11.0* behind the versions, and no version last."""
    numbers = [int(part) for part in re.findall(r"\d+", version)]
    if not numbers:
        return (2, [])
    return (0 if re.fullmatch(r"v\d+(\.\d+)*", version) else 1, numbers)


def waits_on(issue: dict) -> str:
    """Whom an open issue waits on: its assignees, since an agent's work has none."""
    return ", ".join(sorted(person["login"] for person in issue.get("assignees") or [])) if issue.get("state") != "closed" else ""


def plan(issues: dict[str, dict], items: dict[str, Item]) -> list[Action]:
    """The writes that bring the board in step: issues by key, and the board's items by key.

    An issue of ``issues`` that is not on the board is added. An item whose Status differs
    from the issue's label gets the label's. An item whose issue closed and is no longer in
    ``issues`` becomes Done. Any other item is left alone.
    """
    actions = []
    for key in sorted(issues, key=lambda k: (k.split("#")[0], int(k.split("#")[1]))):
        wanted = state_of(issues[key])
        item = items.get(key)
        if item is None:
            actions.append(Action("add", key, wanted))
        elif wanted is None and item.status is not None:
            actions.append(Action("clear", key))
        elif wanted is not None and item.status != wanted:
            actions.append(Action("set", key, wanted))
    for key, item in sorted(items.items()):
        if key not in issues and item.closed and item.status != DONE:
            actions.append(Action("set", key, DONE))
    return actions


def missing_options(options: dict[str, str]) -> list[str]:
    """The options of Status the board lacks, by name."""
    return [name for name, _color in OPTIONS if name not in options]


def table(issues: dict[str, dict], items: dict[str, Item], parents: dict[str, str]) -> list[str]:
    """The board as Markdown: one row per item that is an issue, by version, state and number."""
    order = {name: index for index, name in enumerate(("Now", "Next", "Later", "Idea", "", DONE))}

    def sort_key(key: str):
        issue = issues[key]
        repo, number = key.split("#")
        return (version_key(version_of(issue)), order.get(items[key].status or "", len(order)), repo, int(number))

    rows = ["| Item | Status | Version | Bundle | Waits on | Area | Title |", "| --- | --- | --- | --- | --- | --- | --- |"]
    for key in sorted((key for key in items if key in issues), key=sort_key):
        issue = issues[key]
        areas = ", ".join(sorted(label["name"][5:] for label in issue.get("labels", []) if label["name"].startswith("area:")))
        title = issue["title"].replace("|", "/")
        if len(title) > TITLE_WIDTH:
            title = title[: TITLE_WIDTH - 1] + "…"
        rows.append(f"| {key} | {items[key].status or ''} | {version_of(issue)} | {parents.get(key, '')} | {waits_on(issue)} | {areas} | {title} |")
    return rows


def waiting(issues: dict[str, dict]) -> list[str]:
    """Per person, the open issues that wait on them."""
    per_person: dict[str, list[str]] = {}
    for key, issue in issues.items():
        for person in filter(None, waits_on(issue).split(", ")):
            per_person.setdefault(person, []).append(key)
    return [f"- {person}: " + ", ".join(sorted(keys, key=lambda key: (key.split("#")[0], int(key.split("#")[1])))) for person, keys in sorted(per_person.items())] or ["- nobody"]


def counts(issues: dict[str, dict], items: dict[str, Item]) -> list[str]:
    """Per version, how many items the board holds in each state."""
    names = [name for name, _color in OPTIONS] + [""]
    per_version: dict[str, dict[str, int]] = {}
    for key, item in items.items():
        if key in issues:
            row = per_version.setdefault(version_of(issues[key]), dict.fromkeys(names, 0))
            row[item.status if item.status in row else ""] += 1
    rows = ["| Version | " + " | ".join(name or "No status" for name in names) + " |", "| --- |" + " ---: |" * len(names)]
    for version in sorted(per_version, key=version_key):
        rows.append(f"| {version or 'No version'} | " + " | ".join(str(per_version[version][name]) for name in names) + " |")
    return rows


class GitHub:
    """The two ways this script talks to GitHub: REST to read issues, GraphQL for the board."""

    def __init__(self, project_token: str, issue_token: str) -> None:
        self.project_token = project_token
        self.issue_token = issue_token

    def _send(self, url: str, token: str, payload: dict | None) -> object:
        headers = {"Accept": "application/vnd.github+json", "User-Agent": "kinetra-project-sync", "X-GitHub-Api-Version": "2022-11-28"}
        if token:
            headers["Authorization"] = f"Bearer {token}"
        data = json.dumps(payload).encode() if payload is not None else None
        for attempt in range(1, TRIES + 1):
            request = urllib.request.Request(url, data=data, headers=headers, method="POST" if data else "GET")
            try:
                with urllib.request.urlopen(request, timeout=60) as response:
                    return json.load(response)
            except urllib.error.HTTPError as error:
                detail = error.read().decode(errors="replace")[:300]
                if error.code in (403, 429) and "rate limit" in detail.lower() and attempt < TRIES:
                    time.sleep(float(error.headers.get("Retry-After") or 30 * attempt))
                    continue
                raise Refused(f"{url.removeprefix(API)} answered {error.code}: {detail}") from error
            except urllib.error.URLError as error:
                raise Refused(f"{url.removeprefix(API)} could not be reached: {error.reason}") from error
        raise Refused(f"{url.removeprefix(API)} kept answering with a rate limit")

    def rest(self, path: str) -> list[dict]:
        """Every page of a REST list."""
        found, page = [], 1
        while True:
            batch = self._send(f"{API}/{path}{'&' if '?' in path else '?'}per_page=100&page={page}", self.issue_token, None)
            found.extend(batch)
            if len(batch) < 100:
                return found
            page += 1

    def graphql(self, query: str, **variables: object) -> dict:
        """One GraphQL call with the board's token; GitHub's errors become Refused."""
        answer = self._send(f"{API}/graphql", self.project_token, {"query": query, "variables": variables})
        if answer.get("errors"):
            raise Refused("; ".join(error.get("message", "?") for error in answer["errors"]))
        return answer["data"]


BOARDS = """
query($owner: String!) {
  viewer { login }
  user(login: $owner) { projectsV2(first: 50) { nodes { id number title url public closed } } }
}"""

FIELDS = """
query($board: ID!) {
  node(id: $board) { ... on ProjectV2 {
    fields(first: 50) { nodes {
      __typename
      ... on ProjectV2FieldCommon { id name dataType }
      ... on ProjectV2SingleSelectField { options { id name } }
    } }
  } }
}"""

LINKED = """
query($board: ID!) {
  node(id: $board) { ... on ProjectV2 { repositories(first: 20) { nodes { nameWithOwner } } } }
}"""

ITEMS = """
query($board: ID!, $after: String) {
  node(id: $board) { ... on ProjectV2 { items(first: 100, after: $after) {
    pageInfo { hasNextPage endCursor }
    nodes {
      id
      content { __typename ... on Issue { number closed repository { nameWithOwner } } }
      fieldValueByName(name: "Status") { ... on ProjectV2ItemFieldSingleSelectValue { name } }
    }
  } } }
}"""

# What the schema offers for changing a field's options; check prints it, so that a change
# on GitHub's side shows in a log before it breaks a sync.
SCHEMA = """
{
  field: __type(name: "UpdateProjectV2FieldInput") { inputFields { name } }
  option: __type(name: "ProjectV2SingleSelectFieldOptionInput") { inputFields { name } }
}"""

SET_OPTIONS = """
mutation($field: ID!, $options: [ProjectV2SingleSelectFieldOptionInput!]) {
  updateProjectV2Field(input: {fieldId: $field, singleSelectOptions: $options}) {
    projectV2Field { ... on ProjectV2SingleSelectField { options { id name } } }
  }
}"""

ADD = """
mutation($board: ID!, $content: ID!) {
  addProjectV2ItemById(input: {projectId: $board, contentId: $content}) { item { id } }
}"""

SET = """
mutation($board: ID!, $item: ID!, $field: ID!, $option: String!) {
  updateProjectV2ItemFieldValue(input: {projectId: $board, itemId: $item, fieldId: $field, value: {singleSelectOptionId: $option}}) { projectV2Item { id } }
}"""

CLEAR = """
mutation($board: ID!, $item: ID!, $field: ID!) {
  clearProjectV2ItemFieldValue(input: {projectId: $board, itemId: $item, fieldId: $field}) { projectV2Item { id } }
}"""


def read_issues(github: GitHub, repositories: list[str]) -> tuple[dict[str, dict], dict[str, str]]:
    """The issues the board should hold, by key, and each sub-issue's parent, by key.

    Open issues, and closed ones whose milestone is still open, so that a version in the
    making shows what it already delivered. Pull requests are left out: an issue's card
    shows the pull request that is linked to it.
    """
    issues: dict[str, dict] = {}
    parents: dict[str, str] = {}
    for repo in repositories:
        found = github.rest(f"repos/{repo}/issues?state=open")
        for milestone in github.rest(f"repos/{repo}/milestones?state=open"):
            found += github.rest(f"repos/{repo}/issues?state=closed&milestone={milestone['number']}")
        for issue in found:
            if "pull_request" not in issue:
                issues[key_of(repo, issue["number"])] = issue
    for key, issue in issues.items():
        if (issue.get("sub_issues_summary") or {}).get("total"):
            repo = issue["repository_url"].split("/repos/")[-1]
            for child in github.rest(f"repos/{repo}/issues/{issue['number']}/sub_issues"):
                child_repo = child["repository_url"].split("/repos/")[-1]
                parents[key_of(child_repo, child["number"])] = key
    return issues, parents


def read_items(github: GitHub, board: str) -> dict[str, Item]:
    """The board's items that are issues, by key."""
    items: dict[str, Item] = {}
    after = None
    while True:
        page = github.graphql(ITEMS, board=board, after=after)["node"]["items"]
        for node in page["nodes"]:
            content = node.get("content") or {}
            if content.get("__typename") == "Issue":
                key = key_of(content["repository"]["nameWithOwner"], content["number"])
                items[key] = Item(node["id"], key, (node.get("fieldValueByName") or {}).get("name"), bool(content.get("closed")))
        if not page["pageInfo"]["hasNextPage"]:
            return items
        after = page["pageInfo"]["endCursor"]


def say(lines: list[str] | str) -> None:
    """Writes to the log, and to the run's summary page when GitHub gives one."""
    text = lines if isinstance(lines, str) else "\n".join(lines)
    print(text, flush=True)
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary:
        with open(summary, "a", encoding="utf-8") as page:
            page.write(text + "\n\n")


def run(github: GitHub, mode: str, owner: str, title: str, repositories: list[str]) -> int:
    found = github.graphql(BOARDS, owner=owner)
    boards = [node for node in found["user"]["projectsV2"]["nodes"] if not node["closed"]]
    matches = [node for node in boards if node["title"].strip().lower() == title.lower()]
    say(f"The token is {found['viewer']['login']}'s. Boards of {owner}: " + (", ".join(f"*{node['title']}*" for node in boards) or "none") + ".")
    if len(matches) != 1:
        say(f"::error title=Board not found::Expected one open board named '{title}' with {owner}, found {len(matches)}.")
        return 1
    board = matches[0]
    described = github.graphql(FIELDS, board=board["id"])["node"]
    fields = {node["name"]: node for node in described["fields"]["nodes"] if node.get("name")}
    say(f"Board *{board['title']}*, number {board['number']}, {'public' if board['public'] else 'private'}: {board['url']}")
    try:
        linked = sorted(node["nameWithOwner"] for node in github.graphql(LINKED, board=board["id"])["node"]["repositories"]["nodes"])
        say("Linked to: " + (", ".join(linked) or "no repository") + ".")
    except Refused as refusal:
        say(f"Which repositories it is linked to could not be read: {refusal}")
    say("Fields: " + ", ".join(f"{name} ({node.get('dataType', '?')})" for name, node in fields.items()) + ".")
    status = fields.get(STATUS_FIELD)
    if status is None or "options" not in status:
        say(f"::error title=No Status field::The board has no single-select field named '{STATUS_FIELD}'.")
        return 1
    options = {option["name"]: option["id"] for option in status["options"]}
    say(f"Options of {STATUS_FIELD}: " + ", ".join(options) + ".")
    if mode != "sync":
        schema = github.graphql(SCHEMA)
        for name in ("field", "option"):
            inputs = ", ".join(entry["name"] for entry in (schema[name] or {}).get("inputFields") or []) or "not in the schema"
            say(f"Schema, {name} input: {inputs}.")

    issues, parents = read_issues(github, repositories)
    items = read_items(github, board["id"])
    say(f"{len(issues)} issues should be on the board; it holds {len(items)} items that are issues.")

    lacking = missing_options(options)
    actions = plan(issues, items) if mode != "check" else []
    if mode == "dry-run":
        if lacking:
            say(f"Would set the options of {STATUS_FIELD} to " + ", ".join(name for name, _color in OPTIONS) + f" (missing: {', '.join(lacking)}).")
        say([f"Would write {len(actions)} changes:"] + [f"- {action.line()}" for action in actions])
    elif mode == "sync":
        if lacking:
            # An option that stays is sent with its id, so that the items in it keep their Status.
            wanted = [{"name": name, "color": color, "description": ""} | ({"id": options[name]} if name in options else {}) for name, color in OPTIONS]
            updated = github.graphql(SET_OPTIONS, field=status["id"], options=wanted)["updateProjectV2Field"]["projectV2Field"]
            options = {option["name"]: option["id"] for option in updated["options"]}
            say(f"Set the options of {STATUS_FIELD} to " + ", ".join(options) + ".")
            # What the change did to the items' Status is read from the board, not assumed.
            items = read_items(github, board["id"])
            actions = plan(issues, items)
        for action in actions:
            item_id = items[action.key].item_id if action.key in items else None
            if action.kind == "add":
                item_id = github.graphql(ADD, board=board["id"], content=issues[action.key]["node_id"])["addProjectV2ItemById"]["item"]["id"]
                time.sleep(PAUSE_SECONDS)
            if action.kind == "clear":
                github.graphql(CLEAR, board=board["id"], item=item_id, field=status["id"])
            elif action.status:
                github.graphql(SET, board=board["id"], item=item_id, field=status["id"], option=options[action.status])
            time.sleep(PAUSE_SECONDS)
        say([f"Wrote {len(actions)} changes:"] + [f"- {action.line()}" for action in actions[:200]])
        items = read_items(github, board["id"])

    outside = sum(1 for key in items if key not in issues)
    say(["", "## The board, by version"] + counts(issues, items))
    say(["", "## Waiting on"] + waiting(issues))
    say(["", "## The board's items"] + table(issues, items, parents))
    if outside:
        say(f"And {outside} items of issues that closed outside the open versions.")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--mode", choices=("check", "dry-run", "sync"), default="dry-run")
    parser.add_argument("--owner", default=OWNER, help="the account the board belongs to")
    parser.add_argument("--board", default=BOARD, help="the board's title")
    parser.add_argument("--repo", action="append", help="OWNER/NAME; repeat for more. Default: Kinetra and Kinetra-Lab")
    args = parser.parse_args(argv)
    project_token = os.environ.get("PROJECT_TOKEN", "")
    if not project_token:
        print("::error title=No board token::PROJECT_TOKEN is not set; see tools/README.md#project_syncpy.")
        return 1
    github = GitHub(project_token, os.environ.get("GH_TOKEN") or project_token)
    try:
        return run(github, args.mode, args.owner, args.board, args.repo or list(REPOSITORIES))
    except Refused as refusal:
        print(f"::error title=GitHub refused::{refusal}")
        return 1


if __name__ == "__main__":
    sys.exit(main())
