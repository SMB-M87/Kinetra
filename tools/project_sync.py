#!/usr/bin/env python3
"""Keeps a GitHub Projects board in step with the issues of Kinetra and Kinetra-Lab.

Usage:
  project_sync.py [--mode check|dry-run|sync] [--owner LOGIN] [--board TITLE] [--repo OWNER/NAME ...]

The board is a view: an issue's label is its state, its milestone its version and its parent
issue its bundle (https://github.com/SMB-M87/Kinetra/wiki/Work-github#planning-by-version). Those are the issue's own fields, which
a board shows by itself. Four fields live on the board alone, and this script sets them:

- *Status*, from the label: ``idea``, ``later``, ``next`` and ``now`` become Idea, Later, Next
  and Now, and a closed issue is Done.
- *Horizon*, from the milestone: Sprint for the version in the making (the lowest open
  version), Next version for the one after it, Backlog for any other open issue, and Released
  for an issue completed in a version whose milestone is closed. The board's views filter on
  it, so that no view changes when a version is released.
- *Order*, from the description of the sprint's milestone: one number per sprint issue, unique
  over the whole sprint, a lower number a higher priority. It starts at 1 in Done and runs on
  through Now and Next (then any other state) (SMB-M87/Kinetra#302). Done runs newest closed
  first, so the latest finished work tops its column (SMB-M87/Kinetra#476); within each other
  column, the issues its list items name come first, in the order they are named, then the
  others, oldest first.
- *Release*, from Kinetra-Lab's releases: for an issue closed as completed, its milestone's
  version when that is published, otherwise the first release published after it closed, a
  preview marked "(preview)". A milestone cannot say this: the
  milestone of v0.3.0 stays open while its previews v0.2.1, v0.2.2, … come out. One option
  per release, newest first, so that the view *Release log* groups by it in that order.

``check`` reads the board and says what it found: whose token it is, the board, its fields
and how many items it holds. ``dry-run`` also says what a sync would write. ``sync`` writes
it: the fields *Horizon*, *Order* and *Release* when the board lacks them, the options of
Status, Horizon and Release, an item for every open issue of the repositories and for every closed one in a
version, and each item's four fields. It removes every pull request card, since the board holds issues alone, and no other
item, so a note that someone adds by hand stays; ``check`` and ``dry-run`` name those cards without removing them. Every mode ends with the board as a table,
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
from datetime import datetime

API = "https://api.github.com"
OWNER = "SMB-M87"
BOARD = "Kinetra roadmap"
REPOSITORIES = ("SMB-M87/Kinetra", "SMB-M87/Kinetra-Lab")
RELEASES = "SMB-M87/Kinetra-Lab"
STATUS_FIELD = "Status"
HORIZON_FIELD = "Horizon"
ORDER_FIELD = "Order"
RELEASE_FIELD = "Release"
PREVIEW = " (preview)"
STATES = (("now", "Now"), ("next", "Next"), ("later", "Later"), ("idea", "Idea"))
DONE = "Done"
OPTIONS = (("Idea", "GRAY"), ("Later", "BLUE"), ("Next", "YELLOW"), ("Now", "GREEN"), (DONE, "PURPLE"))
SPRINT, NEXT_VERSION, BACKLOG, RELEASED = "Sprint", "Next version", "Backlog", "Released"
HORIZON_OPTIONS = ((SPRINT, "GREEN"), (NEXT_VERSION, "YELLOW"), (BACKLOG, "GRAY"), (RELEASED, "PURPLE"))
FIELD_OPTIONS = {STATUS_FIELD: OPTIONS, HORIZON_FIELD: HORIZON_OPTIONS}
TITLE_WIDTH = 72
PAUSE_SECONDS = 0.3
TRIES = 4


class Refused(Exception):
    pass


@dataclass(frozen=True)
class Item:
    item_id: str
    key: str
    status: str | None
    closed: bool = False
    horizon: str | None = None
    order: int | None = None
    release: str | None = None


@dataclass(frozen=True)
class Action:
    kind: str
    key: str
    value: str | None = None
    field: str = STATUS_FIELD

    def line(self) -> str:
        if self.kind == "add":
            return f"add {self.key}" + (f", {self.value}" if self.value else "")
        if self.field in (HORIZON_FIELD, ORDER_FIELD, RELEASE_FIELD):
            name = self.field.lower()
            return f"set the {name} of {self.key} to {self.value}" if self.kind == "set" else f"clear the {name} of {self.key}"
        if self.kind == "set":
            return f"set {self.key} to {self.value}"
        return f"clear the status of {self.key}"


def key_of(repo: str, number: int) -> str:
    return f"{repo.split('/')[-1]}#{number}"


def state_of(issue: dict) -> str | None:
    if issue.get("state") == "closed":
        return DONE
    labels = {label["name"] for label in issue.get("labels", [])}
    for label, option in STATES:
        if label in labels:
            return option
    return None


def version_of(issue: dict) -> str:
    title = (issue.get("milestone") or {}).get("title", "")
    return title.removeprefix("Kinetra-Lab ").strip()


def version_key(version: str) -> tuple:
    numbers = [int(part) for part in re.findall(r"\d+", version)]
    if not numbers:
        return (2, [])
    return (0 if re.fullmatch(r"v\d+(\.\d+)*", version) else 1, numbers)


def is_version(version: str) -> bool:
    return version_key(version)[0] == 0


def released_versions(issues: dict[str, dict]) -> set[str]:
    return {version_of(issue) for issue in issues.values() if (issue.get("milestone") or {}).get("state") == "closed" and is_version(version_of(issue))}


def horizons(issues: dict[str, dict]) -> tuple[str, str]:
    released = released_versions(issues)
    versions = sorted({version_of(issue) for issue in issues.values()
                       if issue.get("milestone") and issue["milestone"].get("state", "open") == "open" and is_version(version_of(issue))} - released, key=version_key)
    return (versions + ["", ""])[0], (versions + ["", ""])[1]


def horizon_of(issue: dict, sprint: str, next_version: str, released: set[str] | frozenset[str] = frozenset()) -> str | None:
    version = version_of(issue)
    if version and version == sprint:
        return SPRINT
    if version and version == next_version:
        return NEXT_VERSION
    if issue.get("state") != "closed":
        return BACKLOG
    milestone = issue.get("milestone") or {}
    if (milestone.get("state") == "closed" or version in released) and issue.get("state_reason") != "not_planned":
        return RELEASED
    return None


def published(releases: list[dict]) -> list[tuple[str, str]]:
    return sorted((release["published_at"], release["tag_name"] + (PREVIEW if release.get("prerelease") else ""))
                  for release in releases if release.get("published_at") and not release.get("draft"))


def release_of(issue: dict, releases: list[tuple[str, str]]) -> str | None:
    closed = issue.get("closed_at")
    if issue.get("state") != "closed" or issue.get("state_reason") != "completed" or not closed:
        return None
    version = version_of(issue)
    if any(name == version for _time, name in releases):
        return version
    return next((name for time, name in releases if time >= closed), None)


def release_options(names) -> tuple[tuple[str, str], ...]:
    newest_first = sorted(set(names), key=lambda name: ([int(part) for part in re.findall(r"\d+", name)], not name.endswith(PREVIEW)), reverse=True)
    return tuple((name, "GRAY" if name.endswith(PREVIEW) else "PURPLE") for name in newest_first)


LIST_ITEM = re.compile(r"^\s*(?:\d+[.)]|[-*])\s")
REFERENCE = re.compile(r"(?<![\w/#])(?:([\w.-]+/[\w.-]+))?#(\d+)\b")


def listed(repo: str, description: str) -> list[str]:
    keys: list[str] = []
    for line in (description or "").splitlines():
        if LIST_ITEM.match(line):
            for other, number in REFERENCE.findall(line):
                key = key_of(other or repo, int(number))
                if key not in keys:
                    keys.append(key)
    return keys


def orders(issues: dict[str, dict], sprint: str) -> dict[str, int]:
    members = {key for key, issue in issues.items() if sprint and version_of(issue) == sprint}
    ranked: list[str] = []
    seen_repos: list[str] = []
    for key, issue in issues.items():
        repo = issue["repository_url"].split("/repos/")[-1]
        if key in members and repo not in seen_repos:
            seen_repos.append(repo)
            for named in listed(repo, (issue.get("milestone") or {}).get("description") or ""):
                if named in members and named not in ranked:
                    ranked.append(named)
    columns = {DONE: 0, "Now": 1, "Next": 2}

    def rank(key: str) -> tuple:
        column = columns.get(state_of(issues[key]) or "", len(columns))
        repo, number = key.split("#")[0], int(key.split("#")[1])
        if column == columns[DONE]:
            return (column, -closed_seconds(issues[key]), repo, number)
        position = ranked.index(key) if key in ranked else len(ranked)
        return (column, position, issues[key].get("created_at") or "", repo, number)

    return {key: place for place, key in enumerate(sorted(members, key=rank), start=1)}


def closed_seconds(issue: dict) -> float:
    closed = issue.get("closed_at")
    return datetime.fromisoformat(closed.replace("Z", "+00:00")).timestamp() if closed else float("-inf")


def waits_on(issue: dict) -> str:
    return ", ".join(sorted(person["login"] for person in issue.get("assignees") or [])) if issue.get("state") != "closed" else ""


def plan(issues: dict[str, dict], items: dict[str, Item], releases: list[tuple[str, str]] | None = None) -> list[Action]:
    sprint, next_version = horizons(issues)
    released = released_versions(issues)
    places = orders(issues, sprint)
    actions = []
    for key in sorted(issues, key=lambda k: (k.split("#")[0], int(k.split("#")[1]))):
        wanted = state_of(issues[key])
        horizon = horizon_of(issues[key], sprint, next_version, released)
        place = places.get(key)
        release = release_of(issues[key], releases) if releases is not None else None
        item = items.get(key)
        if item is None:
            actions.append(Action("add", key, wanted))
            if horizon:
                actions.append(Action("set", key, horizon, HORIZON_FIELD))
            if place:
                actions.append(Action("set", key, str(place), ORDER_FIELD))
            if release:
                actions.append(Action("set", key, release, RELEASE_FIELD))
            continue
        if wanted is None and item.status is not None:
            actions.append(Action("clear", key))
        elif wanted is not None and item.status != wanted:
            actions.append(Action("set", key, wanted))
        if horizon is None and item.horizon is not None:
            actions.append(Action("clear", key, field=HORIZON_FIELD))
        elif horizon is not None and item.horizon != horizon:
            actions.append(Action("set", key, horizon, HORIZON_FIELD))
        if place is None and item.order is not None:
            actions.append(Action("clear", key, field=ORDER_FIELD))
        elif place is not None and item.order != place:
            actions.append(Action("set", key, str(place), ORDER_FIELD))
        if releases is not None and item.release != release:
            actions.append(Action("set", key, release, RELEASE_FIELD) if release else Action("clear", key, field=RELEASE_FIELD))
    for key, item in sorted(items.items()):
        if key not in issues and item.closed:
            if item.status != DONE:
                actions.append(Action("set", key, DONE))
            if item.horizon is not None:
                actions.append(Action("clear", key, field=HORIZON_FIELD))
            if item.order is not None:
                actions.append(Action("clear", key, field=ORDER_FIELD))
            if item.release is not None:
                actions.append(Action("clear", key, field=RELEASE_FIELD))
    return actions


def missing_options(options: dict[str, str], wanted: tuple[tuple[str, str], ...] = OPTIONS) -> list[str]:
    return [name for name, _color in wanted if name not in options]


def table(issues: dict[str, dict], items: dict[str, Item], parents: dict[str, str]) -> list[str]:
    order = {name: index for index, name in enumerate(("Now", "Next", "Later", "Idea", "", DONE))}

    def sort_key(key: str):
        issue = issues[key]
        repo, number = key.split("#")
        return (version_key(version_of(issue)), order.get(items[key].status or "", len(order)), items[key].order or sys.maxsize, repo, int(number))

    rows = ["| Item | Status | Horizon | Order | Version | Bundle | Waits on | Area | Title |", "| --- | --- | --- | ---: | --- | --- | --- | --- | --- |"]
    for key in sorted((key for key in items if key in issues and items[key].horizon != RELEASED), key=sort_key):
        issue = issues[key]
        areas = ", ".join(sorted(label["name"][5:] for label in issue.get("labels", []) if label["name"].startswith("area:")))
        title = issue["title"].replace("|", "/")
        if len(title) > TITLE_WIDTH:
            title = title[: TITLE_WIDTH - 1] + "…"
        rows.append(f"| {key} | {items[key].status or ''} | {items[key].horizon or ''} | {items[key].order or ''} | {version_of(issue)} | {parents.get(key, '')} | {waits_on(issue)} | {areas} | {title} |")
    return rows


def release_log(issues: dict[str, dict], releases: list[tuple[str, str]]) -> list[str]:
    per_release: dict[str, list[str]] = {}
    for key, issue in issues.items():
        release = release_of(issue, releases)
        if release:
            per_release.setdefault(release, []).append(key)
    return [f"- {name}: " + ", ".join(sorted(per_release[name], key=lambda key: (key.split("#")[0], int(key.split("#")[1]))))
            for name, _color in release_options(per_release)] or ["- nothing released"]


def waiting(issues: dict[str, dict]) -> list[str]:
    per_person: dict[str, list[str]] = {}
    for key, issue in issues.items():
        for person in filter(None, waits_on(issue).split(", ")):
            per_person.setdefault(person, []).append(key)
    return [f"- {person}: " + ", ".join(sorted(keys, key=lambda key: (key.split("#")[0], int(key.split("#")[1])))) for person, keys in sorted(per_person.items())] or ["- nobody"]


def counts(issues: dict[str, dict], items: dict[str, Item]) -> list[str]:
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
        found, page = [], 1
        while True:
            batch = self._send(f"{API}/{path}{'&' if '?' in path else '?'}per_page=100&page={page}", self.issue_token, None)
            found.extend(batch)
            if len(batch) < 100:
                return found
            page += 1

    def graphql(self, query: str, **variables: object) -> dict:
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
      content { __typename ... on Issue { number closed repository { nameWithOwner } } ... on PullRequest { number repository { nameWithOwner } } }
      fieldValueByName(name: "Status") { ... on ProjectV2ItemFieldSingleSelectValue { name } }
      horizon: fieldValueByName(name: "Horizon") { ... on ProjectV2ItemFieldSingleSelectValue { name } }
      order: fieldValueByName(name: "Order") { ... on ProjectV2ItemFieldNumberValue { number } }
      release: fieldValueByName(name: "Release") { ... on ProjectV2ItemFieldSingleSelectValue { name } }
    }
  } } }
}"""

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

CREATE_FIELD = """
mutation($board: ID!, $name: String!, $options: [ProjectV2SingleSelectFieldOptionInput!]) {
  createProjectV2Field(input: {projectId: $board, dataType: SINGLE_SELECT, name: $name, singleSelectOptions: $options}) {
    projectV2Field { ... on ProjectV2SingleSelectField { id name options { id name } } }
  }
}"""

CREATE_NUMBER_FIELD = """
mutation($board: ID!, $name: String!) {
  createProjectV2Field(input: {projectId: $board, dataType: NUMBER, name: $name}) {
    projectV2Field { ... on ProjectV2Field { id name } }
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

SET_NUMBER = """
mutation($board: ID!, $item: ID!, $field: ID!, $number: Float!) {
  updateProjectV2ItemFieldValue(input: {projectId: $board, itemId: $item, fieldId: $field, value: {number: $number}}) { projectV2Item { id } }
}"""

REMOVE = """
mutation($board: ID!, $item: ID!) {
  deleteProjectV2Item(input: {projectId: $board, itemId: $item}) { deletedItemId }
}"""

CLEAR = """
mutation($board: ID!, $item: ID!, $field: ID!) {
  clearProjectV2ItemFieldValue(input: {projectId: $board, itemId: $item, fieldId: $field}) { projectV2Item { id } }
}"""


def read_issues(github: GitHub, repositories: list[str]) -> tuple[dict[str, dict], dict[str, str]]:
    issues: dict[str, dict] = {}
    parents: dict[str, str] = {}
    for repo in repositories:
        found = github.rest(f"repos/{repo}/issues?state=open")
        for milestone in github.rest(f"repos/{repo}/milestones?state=all"):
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


def read_items(github: GitHub, board: str, pulls: dict[str, str] | None = None) -> dict[str, Item]:
    items: dict[str, Item] = {}
    after = None
    while True:
        page = github.graphql(ITEMS, board=board, after=after)["node"]["items"]
        for node in page["nodes"]:
            content = node.get("content") or {}
            if content.get("__typename") == "Issue":
                key = key_of(content["repository"]["nameWithOwner"], content["number"])
                number = (node.get("order") or {}).get("number")
                items[key] = Item(node["id"], key, (node.get("fieldValueByName") or {}).get("name"), bool(content.get("closed")),
                                  (node.get("horizon") or {}).get("name"), int(number) if number is not None else None,
                                  (node.get("release") or {}).get("name"))
            elif content.get("__typename") == "PullRequest" and pulls is not None:
                pulls[node["id"]] = key_of(content["repository"]["nameWithOwner"], content["number"])
        if not page["pageInfo"]["hasNextPage"]:
            return items
        after = page["pageInfo"]["endCursor"]


def say(lines: list[str] | str) -> None:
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
    horizon = fields.get(HORIZON_FIELD)
    if horizon is not None and "options" not in horizon:
        say(f"::error title=Horizon is no single select::The board's field '{HORIZON_FIELD}' is not a single-select field; rename or delete it.")
        return 1
    order = fields.get(ORDER_FIELD)
    if order is not None and order.get("dataType") != "NUMBER":
        say(f"::error title=Order is no number::The board's field '{ORDER_FIELD}' is not a number field; rename or delete it.")
        return 1
    release_field = fields.get(RELEASE_FIELD)
    if release_field is not None and "options" not in release_field:
        say(f"::error title=Release is no single select::The board's field '{RELEASE_FIELD}' is not a single-select field; rename or delete it.")
        return 1
    options = {name: {option["name"]: option["id"] for option in field["options"]}
               for name, field in ((STATUS_FIELD, status), (HORIZON_FIELD, horizon), (RELEASE_FIELD, release_field)) if field}
    for name in options:
        say(f"Options of {name}: " + ", ".join(options[name]) + ".")
    if mode != "sync":
        schema = github.graphql(SCHEMA)
        for name in ("field", "option"):
            inputs = ", ".join(entry["name"] for entry in (schema[name] or {}).get("inputFields") or []) or "not in the schema"
            say(f"Schema, {name} input: {inputs}.")

    issues, parents = read_issues(github, repositories)
    releases = published(github.rest(f"repos/{RELEASES}/releases"))
    field_options = FIELD_OPTIONS | {RELEASE_FIELD: release_options([name for _time, name in releases] + list(options.get(RELEASE_FIELD, {})))}
    pulls: dict[str, str] = {}
    items = read_items(github, board["id"], pulls)
    sprint, next_version = horizons(issues)
    say(f"{len(issues)} issues should be on the board; it holds {len(items)} items that are issues.")
    say(f"It holds {len(pulls)} pull request cards" + (": " + ", ".join(pulls.values()) if pulls else "") + ".")
    say(f"Sprint: {sprint or 'no version'}. Next version: {next_version or 'none'}.")
    say(f"Releases of {RELEASES}: " + (", ".join(name for name, _color in release_options(name for _time, name in releases)) or "none") + ".")

    lacking = {name: missing_options(options.get(name, {}), wanted) for name, wanted in field_options.items()}
    actions = plan(issues, items, releases) if mode != "check" else []
    if mode == "dry-run":
        if horizon is None:
            say(f"Would create the field {HORIZON_FIELD} with the options " + ", ".join(name for name, _color in HORIZON_OPTIONS) + ".")
        if order is None:
            say(f"Would create the number field {ORDER_FIELD}.")
        if release_field is None and releases:
            say(f"Would create the field {RELEASE_FIELD} with the options " + ", ".join(name for name, _color in field_options[RELEASE_FIELD]) + ".")
        for name, missing in lacking.items():
            if missing and name in options:
                say(f"Would set the options of {name} to " + ", ".join(option for option, _color in field_options[name]) + f" (missing: {', '.join(missing)}).")
        say(f"Would remove {len(pulls)} pull request cards.")
        say([f"Would write {len(actions)} changes:"] + [f"- {action.line()}" for action in actions])
    elif mode == "sync":
        field_ids = {STATUS_FIELD: status["id"]} | ({HORIZON_FIELD: horizon["id"]} if horizon else {}) | ({ORDER_FIELD: order["id"]} if order else {})
        if horizon is None:
            wanted = [{"name": name, "color": color, "description": ""} for name, color in HORIZON_OPTIONS]
            created = github.graphql(CREATE_FIELD, board=board["id"], name=HORIZON_FIELD, options=wanted)["createProjectV2Field"]["projectV2Field"]
            field_ids[HORIZON_FIELD] = created["id"]
            options[HORIZON_FIELD] = {option["name"]: option["id"] for option in created["options"]}
            say(f"Created the field {HORIZON_FIELD} with the options " + ", ".join(options[HORIZON_FIELD]) + ".")
        if order is None:
            field_ids[ORDER_FIELD] = github.graphql(CREATE_NUMBER_FIELD, board=board["id"], name=ORDER_FIELD)["createProjectV2Field"]["projectV2Field"]["id"]
            say(f"Created the number field {ORDER_FIELD}.")
        if release_field is not None:
            field_ids[RELEASE_FIELD] = release_field["id"]
        elif releases:
            wanted = [{"name": name, "color": color, "description": ""} for name, color in field_options[RELEASE_FIELD]]
            created = github.graphql(CREATE_FIELD, board=board["id"], name=RELEASE_FIELD, options=wanted)["createProjectV2Field"]["projectV2Field"]
            field_ids[RELEASE_FIELD] = created["id"]
            options[RELEASE_FIELD] = {option["name"]: option["id"] for option in created["options"]}
            say(f"Created the field {RELEASE_FIELD} with the options " + ", ".join(options[RELEASE_FIELD]) + ".")
        for item_id in pulls:
            github.graphql(REMOVE, board=board["id"], item=item_id)
            time.sleep(PAUSE_SECONDS)
        say(f"Removed {len(pulls)} pull request cards" + (": " + ", ".join(pulls.values()) if pulls else "") + ".")
        changed = False
        for name, missing in lacking.items():
            if missing and name in options and missing_options(options[name], field_options[name]):
                wanted = [{"name": option, "color": color, "description": ""} | ({"id": options[name][option]} if option in options[name] else {})
                          for option, color in field_options[name]]
                updated = github.graphql(SET_OPTIONS, field=field_ids[name], options=wanted)["updateProjectV2Field"]["projectV2Field"]
                options[name] = {option["name"]: option["id"] for option in updated["options"]}
                say(f"Set the options of {name} to " + ", ".join(options[name]) + ".")
                changed = True
        if changed:
            items = read_items(github, board["id"])
            actions = plan(issues, items, releases)
        added: dict[str, str] = {}
        for action in actions:
            item_id = added.get(action.key) or (items[action.key].item_id if action.key in items else None)
            if action.kind == "add":
                item_id = github.graphql(ADD, board=board["id"], content=issues[action.key]["node_id"])["addProjectV2ItemById"]["item"]["id"]
                added[action.key] = item_id
                time.sleep(PAUSE_SECONDS)
            if action.kind == "clear":
                github.graphql(CLEAR, board=board["id"], item=item_id, field=field_ids[action.field])
            elif action.field == ORDER_FIELD:
                github.graphql(SET_NUMBER, board=board["id"], item=item_id, field=field_ids[action.field], number=float(action.value))
            elif action.value:
                github.graphql(SET, board=board["id"], item=item_id, field=field_ids[action.field], option=options[action.field][action.value])
            time.sleep(PAUSE_SECONDS)
        say([f"Wrote {len(actions)} changes:"] + [f"- {action.line()}" for action in actions[:200]])
        items = read_items(github, board["id"])

    outside = sum(1 for key in items if key not in issues)
    released = sum(1 for key, item in items.items() if key in issues and item.horizon == RELEASED)
    say(["", "## The board, by version"] + counts(issues, items))
    say(["", "## Waiting on"] + waiting(issues))
    say(["", "## Release log", "", "The release of each issue closed as completed, newest first:"] + release_log(issues, releases))
    say(["", "## The board's items"] + table(issues, items, parents))
    if released:
        say(f"And {released} released items, in the view *Release log*.")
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
        print("::error title=No board token::PROJECT_TOKEN is not set; see https://github.com/SMB-M87/Kinetra/wiki/Tools#project_syncpy.")
        return 1
    github = GitHub(project_token, os.environ.get("GH_TOKEN") or project_token)
    try:
        return run(github, args.mode, args.owner, args.board, args.repo or list(REPOSITORIES))
    except Refused as refusal:
        print(f"::error title=GitHub refused::{refusal}")
        return 1


if __name__ == "__main__":
    sys.exit(main())
