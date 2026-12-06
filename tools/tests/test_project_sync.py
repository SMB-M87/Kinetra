"""Tests of tools/project_sync.py against a board and repositories held in memory; no network.

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import os
import sys
import unittest
from pathlib import Path
from unittest import mock

TOOL = Path(__file__).resolve().parents[1] / "project_sync.py"
spec = importlib.util.spec_from_file_location("project_sync", TOOL)
project_sync = importlib.util.module_from_spec(spec)
sys.modules["project_sync"] = project_sync
spec.loader.exec_module(project_sync)

Item = project_sync.Item
Action = project_sync.Action


def issue(number: int, *labels: str, state: str = "open", milestone: str | None = None, title: str = "A step", repo: str = "acme/Engine", children: int = 0,
          assignees: tuple[str, ...] = ()) -> dict:
    return {
        "assignees": [{"login": login} for login in assignees],
        "number": number,
        "node_id": f"I_{repo}_{number}",
        "title": title,
        "state": state,
        "labels": [{"name": label} for label in labels],
        "milestone": {"title": milestone} if milestone else None,
        "repository_url": f"https://api.github.com/repos/{repo}",
        "sub_issues_summary": {"total": children},
    }


class StateTest(unittest.TestCase):
    def test_label_names_the_state(self):
        self.assertEqual(project_sync.state_of(issue(1, "area:docs", "next")), "Next")
        self.assertEqual(project_sync.state_of(issue(1, "idea")), "Idea")

    def test_the_state_furthest_along_wins(self):
        self.assertEqual(project_sync.state_of(issue(1, "later", "now")), "Now")

    def test_closed_is_done_whatever_its_label(self):
        self.assertEqual(project_sync.state_of(issue(1, "next", state="closed")), "Done")

    def test_no_state_label_is_no_status(self):
        self.assertIsNone(project_sync.state_of(issue(1, "area:docs")))


class VersionTest(unittest.TestCase):
    def test_kinetras_milestone_names_labs_version(self):
        self.assertEqual(project_sync.version_of(issue(1, milestone="Kinetra-Lab v0.3.0")), "v0.3.0")
        self.assertEqual(project_sync.version_of(issue(1, milestone="v0.3.0")), "v0.3.0")
        self.assertEqual(project_sync.version_of(issue(1)), "")

    def test_versions_sort_by_number_and_none_comes_last(self):
        versions = ["v0.10.0", "", "v0.2.0", "v0.9.0"]
        self.assertEqual(sorted(versions, key=project_sync.version_key), ["v0.2.0", "v0.9.0", "v0.10.0", ""])


class PlanTest(unittest.TestCase):
    def test_an_issue_that_is_missing_is_added_with_its_state(self):
        actions = project_sync.plan({"Engine#1": issue(1, "next")}, {})
        self.assertEqual(actions, [Action("add", "Engine#1", "Next")])

    def test_a_status_that_differs_follows_the_label(self):
        items = {"Engine#1": Item("i1", "Engine#1", "Later")}
        self.assertEqual(project_sync.plan({"Engine#1": issue(1, "now")}, items), [Action("set", "Engine#1", "Now")])

    def test_a_status_without_a_state_label_is_cleared(self):
        items = {"Engine#1": Item("i1", "Engine#1", "Next")}
        self.assertEqual(project_sync.plan({"Engine#1": issue(1, "area:docs")}, items), [Action("clear", "Engine#1")])

    def test_a_board_in_step_needs_nothing(self):
        issues = {"Engine#1": issue(1, "next"), "Engine#2": issue(2)}
        items = {"Engine#1": Item("i1", "Engine#1", "Next"), "Engine#2": Item("i2", "Engine#2", None)}
        self.assertEqual(project_sync.plan(issues, items), [])

    def test_an_item_whose_issue_closed_outside_the_versions_becomes_done(self):
        items = {"Engine#7": Item("i7", "Engine#7", "Now", closed=True), "Engine#8": Item("i8", "Engine#8", "Done", closed=True)}
        self.assertEqual(project_sync.plan({}, items), [Action("set", "Engine#7", "Done")])

    def test_an_open_item_that_is_no_issue_of_the_repositories_is_left_alone(self):
        self.assertEqual(project_sync.plan({}, {"Other#3": Item("i3", "Other#3", "Next")}), [])

    def test_issues_are_planned_in_the_order_of_their_number(self):
        issues = {"Engine#10": issue(10, "next"), "Engine#9": issue(9, "next")}
        self.assertEqual([action.key for action in project_sync.plan(issues, {})], ["Engine#9", "Engine#10"])


class TableTest(unittest.TestCase):
    def test_rows_go_by_version_then_by_how_far_along(self):
        issues = {
            "Engine#1": issue(1, "later", "area:docs", milestone="v0.10.0"),
            "Engine#2": issue(2, "next", milestone="v0.2.0"),
            "Engine#3": issue(3, "now", "area:ci", "area:docs", milestone="v0.2.0", title="A | in the title"),
            "Engine#4": issue(4, "idea"),
        }
        items = {key: Item(f"i{key}", key, project_sync.state_of(value)) for key, value in issues.items()}
        rows = project_sync.table(issues, items, {"Engine#2": "Engine#9"})
        self.assertEqual([row.split(" | ")[0] for row in rows[2:]], ["| Engine#3", "| Engine#2", "| Engine#1", "| Engine#4"])
        self.assertEqual(rows[2], "| Engine#3 | Now | v0.2.0 |  |  | ci, docs | A / in the title |")
        self.assertEqual(rows[3], "| Engine#2 | Next | v0.2.0 | Engine#9 |  |  | A step |")

    def test_a_milestone_that_is_no_version_comes_after_the_versions(self):
        names = ["", "after v0.11.0", "v0.11.0", "v0.2.0", "v0.10.0"]
        self.assertEqual(sorted(names, key=project_sync.version_key), ["v0.2.0", "v0.10.0", "v0.11.0", "after v0.11.0", ""])

    def test_an_open_issue_waits_on_its_assignees(self):
        issues = {
            "Engine#1": issue(1, "next", assignees=("user",)),
            "Engine#2": issue(2, "next", assignees=("user", "other")),
            "Engine#3": issue(3, "next", state="closed", assignees=("user",)),
            "Lab#4": issue(4, "idea"),
        }
        items = {key: Item(f"i{key}", key, project_sync.state_of(value)) for key, value in issues.items()}
        rows = project_sync.table(issues, items, {})
        self.assertIn("| Engine#2 | Next |  |  | other, user |  | A step |", rows)
        self.assertIn("| Engine#3 | Done |  |  |  |  | A step |", rows)
        self.assertEqual(project_sync.waiting(issues), ["- other: Engine#2", "- user: Engine#1, Engine#2"])
        self.assertEqual(project_sync.waiting({"Lab#4": issues["Lab#4"]}), ["- nobody"])

    def test_a_long_title_is_cut(self):
        issues = {"Engine#1": issue(1, title="x" * 200)}
        row = project_sync.table(issues, {"Engine#1": Item("i1", "Engine#1", None)}, {})[2]
        self.assertTrue(row.endswith("… |"))
        self.assertLess(len(row), 120)

    def test_counts_per_version(self):
        issues = {"Engine#1": issue(1, "next", milestone="v0.2.0"), "Engine#2": issue(2, "next", milestone="v0.2.0"), "Engine#3": issue(3)}
        items = {key: Item(f"i{key}", key, project_sync.state_of(value)) for key, value in issues.items()}
        rows = project_sync.counts(issues, items)
        self.assertEqual(rows[2], "| v0.2.0 | 0 | 0 | 2 | 0 | 0 | 0 |")
        self.assertEqual(rows[3], "| No version | 0 | 0 | 0 | 0 | 0 | 1 |")


class Board:
    """A board and two repositories in memory, with the calls project_sync makes."""

    def __init__(self, options: tuple[str, ...], issues: dict[str, list[dict]], items: list[dict]) -> None:
        self.options = {name: f"o-{name}" for name in options}
        self.issues = issues
        self.items = items  # {"id", "repo", "number", "closed", "status"}
        self.writes: list[tuple] = []

    def rest(self, path: str) -> list[dict]:
        repo = "/".join(path.split("/")[1:3])
        if "/sub_issues" in path:
            return [issue(8, repo=repo)] if path.split("/")[4] == "9" else []
        if "/milestones" in path:
            return [{"number": 1}]
        if "state=closed" in path:
            return [entry for entry in self.issues[repo] if entry["state"] == "closed"]
        return [entry for entry in self.issues[repo] if entry["state"] == "open"]

    def graphql(self, query: str, **variables: object) -> dict:
        if query == project_sync.BOARDS:
            return {"viewer": {"login": "someone"}, "user": {"projectsV2": {"nodes": [
                {"id": "P1", "number": 4, "title": "Roadmap", "url": "https://example.test/4", "public": True, "closed": False},
                {"id": "P2", "number": 5, "title": "Old", "url": "https://example.test/5", "public": False, "closed": True}]}}}
        if query == project_sync.FIELDS:
            return {"node": {"fields": {"nodes": [
                {"__typename": "ProjectV2Field", "id": "F0", "name": "Title", "dataType": "TITLE"},
                {"__typename": "ProjectV2SingleSelectField", "id": "F1", "name": "Status", "dataType": "SINGLE_SELECT",
                 "options": [{"id": value, "name": name} for name, value in self.options.items()]}]}}}
        if query == project_sync.LINKED:
            return {"node": {"repositories": {"nodes": [{"nameWithOwner": "acme/Engine"}]}}}
        if query == project_sync.SCHEMA:
            return {"field": {"inputFields": [{"name": "fieldId"}, {"name": "singleSelectOptions"}]}, "option": None}
        if query == project_sync.ITEMS:
            return {"node": {"items": {"pageInfo": {"hasNextPage": False, "endCursor": None}, "nodes": [
                {"id": entry["id"], "fieldValueByName": {"name": entry["status"]} if entry["status"] else None,
                 "content": {"__typename": "Issue", "number": entry["number"], "closed": entry["closed"], "repository": {"nameWithOwner": entry["repo"]}}}
                for entry in self.items] + [{"id": "draft", "content": {"__typename": "DraftIssue"}, "fieldValueByName": None}]}}}
        self.writes.append((query, variables))
        if query == project_sync.SET_OPTIONS:
            self.options = {option["name"]: option.get("id", f"n-{option['name']}") for option in variables["options"]}
            for entry in self.items:  # an item whose option is gone loses its Status
                entry["status"] = entry["status"] if entry["status"] in self.options else None
            return {"updateProjectV2Field": {"projectV2Field": {"options": [{"id": value, "name": name} for name, value in self.options.items()]}}}
        names = {value: name for name, value in self.options.items()}
        if query == project_sync.ADD:
            repo, number = variables["content"].split("_")[1:]
            self.items.append({"id": f"new-{number}", "repo": repo, "number": int(number), "closed": False, "status": None})
            return {"addProjectV2ItemById": {"item": {"id": f"new-{number}"}}}
        entry = next(entry for entry in self.items if entry["id"] == variables["item"])
        entry["status"] = names[variables["option"]] if query == project_sync.SET else None
        return {}

    def statuses(self) -> dict[str, str | None]:
        return {f"{entry['repo'].split('/')[-1]}#{entry['number']}": entry["status"] for entry in self.items}


class RunTest(unittest.TestCase):
    ALL = ("Idea", "Later", "Next", "Now", "Done")

    def setUp(self):
        patcher = mock.patch.object(project_sync, "PAUSE_SECONDS", 0)
        patcher.start()
        self.addCleanup(patcher.stop)

    def board(self, options: tuple[str, ...] = ALL) -> Board:
        issues = {
            "acme/Engine": [issue(9, "next", milestone="Kinetra-Lab v0.2.0", children=1), issue(8, "later"), issue(7, "now", state="closed", milestone="Kinetra-Lab v0.2.0"),
                            {**issue(6, "next"), "pull_request": {}}],
            "acme/Lab": [issue(3, "idea", repo="acme/Lab")],
        }
        items = [{"id": "i8", "repo": "acme/Engine", "number": 8, "closed": False, "status": "Next" if "Next" in options else None},
                 {"id": "i2", "repo": "acme/Engine", "number": 2, "closed": True, "status": "Now" if "Now" in options else None}]
        return Board(options, issues, items)

    def run_mode(self, board: Board, mode: str, title: str = "roadmap") -> tuple[int, str]:
        output = io.StringIO()
        with contextlib.redirect_stdout(output), mock.patch.dict(os.environ, {}, clear=False):
            os.environ.pop("GITHUB_STEP_SUMMARY", None)
            status = project_sync.run(board, mode, "acme", title, ["acme/Engine", "acme/Lab"])
        return status, output.getvalue()

    def test_check_reads_and_writes_nothing(self):
        board = self.board()
        status, text = self.run_mode(board, "check")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes, [])
        self.assertIn("Board *Roadmap*, number 4, public", text)
        self.assertIn("Linked to: acme/Engine.", text)
        self.assertIn("Schema, field input: fieldId, singleSelectOptions.", text)
        self.assertIn("4 issues should be on the board; it holds 2 items that are issues.", text)

    def test_dry_run_says_what_it_would_write_and_writes_nothing(self):
        board = self.board()
        status, text = self.run_mode(board, "dry-run")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes, [])
        for line in ("- add Engine#7, Done", "- add Engine#9, Next", "- add Lab#3, Idea", "- set Engine#8 to Later", "- set Engine#2 to Done"):
            self.assertIn(line, text)
        self.assertNotIn("Engine#6", text)  # a pull request is no item

    def test_sync_brings_the_board_in_step_and_a_second_run_writes_nothing(self):
        board = self.board()
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.statuses(), {"Engine#8": "Later", "Engine#2": "Done", "Engine#7": "Done", "Engine#9": "Next", "Lab#3": "Idea"})
        self.assertIn("| Engine#9 | Next | v0.2.0 |  |  |  | A step |", text)
        self.assertIn("| Engine#8 | Later |  | Engine#9 |  |  | A step |", text)
        self.assertIn("And 1 items of issues that closed outside the open versions.", text)
        board.writes.clear()
        self.assertEqual(self.run_mode(board, "sync")[0], 0)
        self.assertEqual(board.writes, [])

    def test_sync_sets_the_options_first_when_one_is_missing(self):
        board = self.board(options=("Todo", "In Progress", "Done"))
        board.items[1]["status"] = "Done"
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes[0][0], project_sync.SET_OPTIONS)
        self.assertNotIn("i2", [variables.get("item") for _query, variables in board.writes], "an item in a kept option is not written again")
        sent = board.writes[0][1]["options"]
        self.assertEqual([option["name"] for option in sent], list(self.ALL))
        self.assertEqual({option["name"]: option.get("id") for option in sent}, {"Idea": None, "Later": None, "Next": None, "Now": None, "Done": "o-Done"})
        self.assertEqual(board.statuses(), {"Engine#8": "Later", "Engine#2": "Done", "Engine#7": "Done", "Engine#9": "Next", "Lab#3": "Idea"})

    def test_a_board_that_is_not_there_stops_the_run(self):
        board = self.board()
        status, text = self.run_mode(board, "sync", title="Old")  # the closed board does not count
        self.assertEqual(status, 1)
        self.assertEqual(board.writes, [])
        self.assertIn("::error title=Board not found::", text)


class MainTest(unittest.TestCase):
    def test_without_the_token_it_stops_before_any_call(self):
        output = io.StringIO()
        with contextlib.redirect_stdout(output), mock.patch.dict(os.environ, {"PROJECT_TOKEN": ""}):
            self.assertEqual(project_sync.main(["--mode", "check"]), 1)
        self.assertIn("PROJECT_TOKEN is not set", output.getvalue())


if __name__ == "__main__":
    unittest.main()
