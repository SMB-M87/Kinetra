# Comments of tools/project_sync.py

Raw material, not published: the comments removed from `tools/project_sync.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 59

````python
# The repository whose releases are the versions a user can download (https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-board).
````

Before: `RELEASES = "SMB-M87/Kinetra-Lab"`

## Line 66

````python
# The label that is an issue's state, and the option of Status that shows it. When an issue
````

Before: `STATES = (("now", "Now"), ("next", "Next"), ("later", "Later"), ("idea", "Idea"))`

## Line 67

````python
# carries two of them, the one furthest along wins.
````

Before: `STATES = (("now", "Now"), ("next", "Next"), ("later", "Later"), ("idea", "Idea"))`

## Line 70

````python
# The options of Status in the order of the board's columns, with GitHub's color names.
````

Before: `OPTIONS = (("Idea", "GRAY"), ("Later", "BLUE"), ("Next", "YELLOW"), ("Now", "GREEN"), (DONE, "PURPLE"))`

## Line 72

````python
# The options of Horizon: where an issue sits in the plan (https://github.com/SMB-M87/Kinetra/wiki/Work-github#the-board).
````

Before: `SPRINT, NEXT_VERSION, BACKLOG, RELEASED = "Sprint", "Next version", "Backlog", "Released"`

## Line 77

````python
# A pause between writes and the tries of one call: GitHub slows a client that writes in a burst.
````

Before: `PAUSE_SECONDS = 0.3`

## Line 83

````python
"""GitHub answered with an error; the message says which call and why."""
````

Before: `@dataclass(frozen=True)`

## Line 88

````python
"""An issue as the board holds it."""
````

Before: `item_id: str`

## Line 91

````python
# "Kinetra-Lab#574"
````

Before: `status: str | None`

## Line 92

````python
# the name of the option of Status, or None
````

Before: `closed: bool = False`

## Line 94

````python
# the name of the option of Horizon, or None
````

Before: `order: int | None = None`

## Line 95

````python
# the place in the sprint, or None
````

Before: `release: str | None = None`

## Line 96

````python
# the name of the option of Release, or None
````

Before: `@dataclass(frozen=True)`

## Line 101

````python
"""One write to the board."""
````

Before: `kind: str`

## Line 103

````python
# "add", "set" or "clear"
````

Before: `key: str`

## Line 105

````python
# the option to set, or for Order the number; for "add", the Status
````

Before: `field: str = STATUS_FIELD`

## Line 120

````python
"""The short reference of an issue: the repository's name and the number."""
````

Before: `return f"{repo.split('/')[-1]}#{number}"`

## Line 125

````python
"""The option of Status an issue calls for, or None when no label names a state."""
````

Before: `if issue.get("state") == "closed":`

## Line 136

````python
"""The version an issue is planned for: its milestone, without the prefix *Kinetra-Lab* that Kinetra's milestones had until 2026-12-07, or ""."""
````

Before: `title = (issue.get("milestone") or {}).get("title", "")`

## Line 142

````python
"""Sorts v0.2.0 before v0.10.0, a milestone such as *after v0.11.0* behind the versions, and no version last."""
````

Before: `numbers = [int(part) for part in re.findall(r"\d+", version)]`

## Line 150

````python
"""Whether a milestone names a version, such as v0.3.0, and not a horizon such as *after v0.11.0*."""
````

Before: `return version_key(version)[0] == 0`

## Line 155

````python
"""The versions with a closed milestone: released, even where the other repository's milestone of it is still open."""
````

Before: `return {version_of(issue) for issue in issues.values() if (issue.get("milestone") or {}).get("state") == "closed" and is_version(version_of(issue))}`

## Line 160

````python
"""The version in the making and the one after it: the two lowest unreleased versions with an open milestone, or ""."""
````

Before: `released = released_versions(issues)`

## Line 168

````python
"""The option of Horizon an issue calls for, or None for a closed issue outside the plan."""
````

Before: `version = version_of(issue)`

## Line 183

````python
"""The published releases as (time, name), oldest first: the tag, with "(preview)" after a prerelease's. A draft is no release."""
````

Before: `return sorted((release["published_at"], release["tag_name"] + (PREVIEW if release.get("prerelease") else ""))`

## Line 189

````python
"""The release of an issue closed as completed: its milestone's version when that is published, else the first release published after it closed; None when open, not planned, or not yet released."""
````

Before: `closed = issue.get("closed_at")`

## Line 200

````python
"""The options of Release, newest first by version: an official release purple, a preview gray."""
````

Before: `newest_first = sorted(set(names), key=lambda name: ([int(part) for part in re.findall(r"\d+", name)], not name.endswith(PREVIEW)), reverse=True)`

## Line 205

````python
# A list item in a milestone's description: "1. ...", "1) ...", "- ..." or "* ...".
````

Before: `LIST_ITEM = re.compile(r"^\s*(?:\d+[.)]|[-*])\s")`

## Line 207

````python
# A reference to an issue: "#648" in the milestone's own repository, or "SMB-M87/Kinetra#217".
````

Before: `REFERENCE = re.compile(r"(?<![\w/#])(?:([\w.-]+/[\w.-]+))?#(\d+)\b")`

## Line 212

````python
"""The issues the list items of a milestone's description name, by key, in the order they are named.

    Only list items count, so that a paragraph that mentions an issue, such as one that
    moved to another version, takes no place in the order.
    """
````

Before: `keys: list[str] = []`

## Line 228

````python
"""The place of each issue of the sprint, open or closed, from 1 and unique over the sprint.

    The places run through the columns of the board in turn: Done first, then Now, Next and any
    other state (SMB-M87/Kinetra#302). Done runs by closing time, newest first, ties by key, and
    ignores the list, so the board's one ascending sort on *Order* puts the latest finished work
    on top (SMB-M87/Kinetra#476). Within any other column, the issues the sprint's milestones
    list come first, in their order, then the others, oldest first.

    The descriptions are read in the order of the repositories in ``issues``; an issue that
    more than one lists keeps its first place. A listed issue outside the sprint takes no place.
    """
````

Before: `members = {key for key, issue in issues.items() if sprint and version_of(issue) == sprint}`

## Line 255

````python
# Newest closed first: a later closing time has fewer later ones, so a lower place.
````

Before: `return (column, -closed_seconds(issues[key]), repo, number)`

## Line 264

````python
"""When an issue closed, in seconds since the epoch; minus infinity without a closing time, so it sorts as the oldest."""
````

Before: `closed = issue.get("closed_at")`

## Line 270

````python
"""Whom an open issue waits on: its assignees, since an agent's work has none."""
````

Before: `return ", ".join(sorted(person["login"] for person in issue.get("assignees") or [])) if issue.get("state") != "closed" else ""`

## Line 275

````python
"""The writes that bring the board in step: issues by key, and the board's items by key.

    An issue of ``issues`` that is not on the board is added. An item whose Status differs
    from the issue's label gets the label's, and one whose Horizon differs from the issue's
    milestone gets the milestone's; likewise Order, from the sprint's order, and Release, from
    ``releases`` (``published``) when they are given. An item whose issue closed and is no longer
    in ``issues`` becomes Done and loses its Horizon, Order and Release. Any other item is left alone.
    """
````

Before: `sprint, next_version = horizons(issues)`

## Line 330

````python
"""The options of a field (Status by default) the board lacks, by name."""
````

Before: `return [name for name, _color in wanted if name not in options]`

## Line 335

````python
"""The board as Markdown: one row per item that is an issue and not yet released, by version, state, order and number."""
````

Before: `order = {name: index for index, name in enumerate(("Now", "Next", "Later", "Idea", "", DONE))}`

## Line 355

````python
"""Per release, newest first, the issues it delivered: what the view *Release log* shows."""
````

Before: `per_release: dict[str, list[str]] = {}`

## Line 366

````python
"""Per person, the open issues that wait on them."""
````

Before: `per_person: dict[str, list[str]] = {}`

## Line 375

````python
"""Per version, how many items the board holds in each state."""
````

Before: `names = [name for name, _color in OPTIONS] + [""]`

## Line 389

````python
"""The two ways this script talks to GitHub: REST to read issues, GraphQL for the board."""
````

Before: `def __init__(self, project_token: str, issue_token: str) -> None:`

## Line 416

````python
"""Every page of a REST list."""
````

Before: `found, page = [], 1`

## Line 426

````python
"""One GraphQL call with the board's token; GitHub's errors become Refused."""
````

Before: `answer = self._send(f"{API}/graphql", self.project_token, {"query": query, "variables": variables})`

## Line 470

````python
# What the schema offers for changing a field's options; check prints it, so that a change
````

Before: `SCHEMA = """`

## Line 471

````python
# on GitHub's side shows in a log before it breaks a sync.
````

Before: `SCHEMA = """`

## Line 521

````python
"""The issues the board should hold, by key, and each sub-issue's parent, by key.

    Open issues, and closed ones with a milestone, so that a version in the making shows what
    it already delivered and a released one what it held. Pull requests are left out: an
    issue's card shows the pull request that is linked to it.
    """
````

Before: `issues: dict[str, dict] = {}`

## Line 546

````python
"""The board's items that are issues, by key."""
````

Before: `items: dict[str, Item] = {}`

## Line 565

````python
"""Writes to the log, and to the run's summary page when GitHub gives one."""
````

Before: `text = lines if isinstance(lines, str) else "\n".join(lines)`

## Line 620

````python
# Every release is an option, and an option the board already has stays, so that no item loses its value.
````

Before: `field_options = FIELD_OPTIONS | {RELEASE_FIELD: release_options([name for _time, name in releases] + list(options.get(RELEASE_FIELD, {})))}`

## Line 654

````python
# GitHub makes no single-select field without an option
````

Before: `wanted = [{"name": name, "color": color, "description": ""} for name, color in field_options[RELEASE_FIELD]]`

## Line 663

````python
# An option that stays is sent with its id, so that the items in it keep their value.
````

Before: `wanted = [{"name": option, "color": color, "description": ""} | ({"id": options[name][option]} if option in options[name] else {})`

## Line 671

````python
# What the change did to the items' fields is read from the board, not assumed.
````

Before: `items = read_items(github, board["id"])`
