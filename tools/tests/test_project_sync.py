from __future__ import annotations

import contextlib
import importlib.util
import io
import os
import sys
import unittest
from pathlib import Path
from unittest import mock

try:
    import yaml

    HAVE_YAML = True
except ImportError:
    HAVE_YAML = False

TOOL = Path(__file__).resolve().parents[1] / "project_sync.py"
WORKFLOW = Path(__file__).resolve().parents[2] / ".github" / "workflows" / "project-sync.yml"
spec = importlib.util.spec_from_file_location("project_sync", TOOL)
project_sync = importlib.util.module_from_spec(spec)
sys.modules["project_sync"] = project_sync
spec.loader.exec_module(project_sync)

Item = project_sync.Item
Action = project_sync.Action


def issue(number: int, *labels: str, state: str = "open", milestone: str | None = None, title: str = "A step", repo: str = "acme/Engine", children: int = 0,
          assignees: tuple[str, ...] = (), milestone_state: str = "open", reason: str | None = None, description: str = "", created: str = "", closed: str = "") -> dict:
    return {
        "closed_at": closed or (f"2026-12-04T00:00:{number:02d}Z" if state == "closed" else None),
        "created_at": created or f"2026-12-01T00:00:{number:02d}Z",
        "state_reason": reason or ("completed" if state == "closed" else None),
        "assignees": [{"login": login} for login in assignees],
        "number": number,
        "node_id": f"I_{repo}_{number}",
        "title": title,
        "state": state,
        "labels": [{"name": label} for label in labels],
        "milestone": {"title": milestone, "state": milestone_state, "description": description} if milestone else None,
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


class HorizonTest(unittest.TestCase):
    def test_the_two_lowest_open_versions_are_the_sprint_and_the_next(self):
        issues = {"a": issue(1, milestone="Kinetra-Lab v0.10.0"), "b": issue(2, milestone="v0.4.0"), "c": issue(3, milestone="v0.3.0"),
                  "d": issue(4, milestone="v0.2.0", milestone_state="closed"), "e": issue(5, milestone="after v0.11.0"), "f": issue(6)}
        self.assertEqual(project_sync.horizons(issues), ("v0.3.0", "v0.4.0"))
        self.assertEqual(project_sync.horizons({}), ("", ""))

    def test_a_version_released_in_one_repository_is_released_in_both(self):
        issues = {"Lab#1": issue(1, state="closed", milestone="v0.2.0", milestone_state="closed", repo="acme/Lab"),
                  "Engine#2": issue(2, state="closed", milestone="Kinetra-Lab v0.2.0"), "Engine#3": issue(3, milestone="Kinetra-Lab v0.3.0")}
        self.assertEqual(project_sync.horizons(issues), ("v0.3.0", ""))
        self.assertEqual(project_sync.horizon_of(issues["Engine#2"], "v0.3.0", "", project_sync.released_versions(issues)), "Released")

    def test_an_issue_is_placed_by_its_milestone(self):
        horizon = lambda value: project_sync.horizon_of(value, "v0.3.0", "v0.4.0")
        self.assertEqual(horizon(issue(1, "next", milestone="Kinetra-Lab v0.3.0")), "Sprint")
        self.assertEqual(horizon(issue(1, "next", state="closed", milestone="v0.3.0")), "Sprint")
        self.assertEqual(horizon(issue(1, "next", milestone="v0.4.0")), "Next version")
        self.assertEqual(horizon(issue(1, "idea")), "Backlog")
        self.assertEqual(horizon(issue(1, "later", milestone="after v0.11.0")), "Backlog")
        self.assertEqual(horizon(issue(1, state="closed", milestone="v0.2.0", milestone_state="closed")), "Released")

    def test_a_closed_issue_outside_the_plan_has_no_horizon(self):
        horizon = lambda value: project_sync.horizon_of(value, "v0.3.0", "v0.4.0")
        self.assertIsNone(horizon(issue(1, state="closed")))
        self.assertIsNone(horizon(issue(1, state="closed", milestone="v0.2.0", milestone_state="closed", reason="not_planned")))


ORDER = """The version's sentence, which mentions #7 that moved to v0.4.0.

Order:
1. First #5, then acme/Lab#4.
2. #3 and #5 again, and the video (#9).
- #6
"""


class OrderTest(unittest.TestCase):
    def test_list_items_name_the_order_and_a_paragraph_does_not(self):
        self.assertEqual(project_sync.listed("acme/Engine", ORDER), ["Engine#5", "Lab#4", "Engine#3", "Engine#9", "Engine#6"])
        self.assertEqual(project_sync.listed("acme/Engine", ""), [])

    def test_a_link_or_an_anchor_is_no_reference(self):
        self.assertEqual(project_sync.listed("acme/Engine", "1. https://example.test/acme/Engine/pull/12#issuecomment-3 and x#4"), [])

    def test_listed_issues_come_first_and_the_rest_of_the_sprint_follows_oldest_first(self):
        sprint = lambda number, repo="acme/Engine", **extra: issue(number, "next", milestone="v0.3.0", repo=repo, description=ORDER if repo == "acme/Engine" else "", **extra)
        issues = {"Engine#3": sprint(3), "Lab#4": sprint(4, repo="acme/Lab"),
                  "Engine#8": sprint(8, created="2026-11-01T00:00:00Z"), "Engine#2": sprint(2),
                  "Engine#7": issue(7, "next", milestone="v0.4.0"), "Engine#6": issue(6, "idea")}
        self.assertEqual(project_sync.orders(issues, "v0.3.0"), {"Lab#4": 1, "Engine#3": 2, "Engine#8": 3, "Engine#2": 4})

    def test_one_numbering_runs_from_done_through_now_and_next(self):
        sprint = lambda number, label="next", **extra: issue(number, label, milestone="v0.3.0", description="1. #6\n2. #5\n3. #4\n4. #3", **extra)
        issues = {"Engine#1": sprint(1), "Engine#2": sprint(2, state="closed"), "Engine#3": sprint(3, state="closed"),
                  "Engine#4": sprint(4, "now"), "Engine#5": sprint(5), "Engine#6": sprint(6, "later"), "Engine#7": sprint(7, "now")}
        self.assertEqual(project_sync.orders(issues, "v0.3.0"), {"Engine#3": 1, "Engine#2": 2, "Engine#4": 3, "Engine#7": 4,
                                                                 "Engine#5": 5, "Engine#1": 6, "Engine#6": 7})

    def test_done_runs_newest_closed_first_and_the_open_columns_keep_their_order(self):
        listing = "1. #2\n2. #4\n3. #6\n4. #5"
        sprint = lambda number, label="next", repo="acme/Engine", **extra: issue(number, label, milestone="v0.3.0", repo=repo,
                                                                               description=listing if repo == "acme/Engine" else "", **extra)
        open_issues = {"Engine#5": sprint(5, "now"), "Engine#6": sprint(6), "Engine#7": sprint(7, created="2026-11-01T00:00:00Z"),
                       "Engine#8": sprint(8, "now")}
        closed = {"Engine#1": sprint(1, state="closed", closed="2026-12-10T09:00:00Z"),
                  "Engine#2": sprint(2, state="closed", closed="2026-12-02T09:00:00Z"),
                  "Engine#3": sprint(3, state="closed", closed="2026-12-18T20:00:00Z"),
                  "Engine#4": sprint(4, state="closed", closed="2026-12-10T09:00:00Z"),
                  "Lab#9": sprint(9, repo="acme/Lab", state="closed", closed="2026-12-18T19:59:59Z")}
        places = project_sync.orders(open_issues | closed, "v0.3.0")
        self.assertEqual(places, {"Engine#3": 1, "Lab#9": 2, "Engine#1": 3, "Engine#4": 4, "Engine#2": 5,
                                  "Engine#5": 6, "Engine#8": 7, "Engine#6": 8, "Engine#7": 9})
        done = sorted(closed, key=places.__getitem__)
        self.assertEqual([closed[key]["closed_at"] for key in done], sorted((issue["closed_at"] for issue in closed.values()), reverse=True))
        self.assertEqual(len(set(places.values())), len(places))
        without = project_sync.orders(open_issues, "v0.3.0")
        self.assertEqual({key: places[key] - len(closed) for key in open_issues}, without)

    def test_an_issue_that_closes_goes_to_the_top_of_done(self):
        issues = {"Engine#1": issue(1, "next", milestone="v0.3.0", description="1. #2\n2. #1"), "Engine#2": issue(2, state="closed", milestone="v0.3.0"),
                  "Engine#3": issue(3, state="closed", milestone="v0.3.0")}
        items = {"Engine#1": Item("i1", "Engine#1", "Next", horizon="Sprint", order=3), "Engine#2": Item("i2", "Engine#2", "Done", True, "Sprint", order=1),
                 "Engine#3": Item("i3", "Engine#3", "Next", False, "Sprint", order=2)}
        self.assertEqual(project_sync.plan(issues, items), [Action("set", "Engine#2", "2", "Order"), Action("set", "Engine#3", "Done", "Status"),
                                                            Action("set", "Engine#3", "1", "Order")])
        moved = {"Engine#1": Item("i1", "Engine#1", "Next", horizon="Sprint", order=3), "Engine#2": Item("i2", "Engine#2", "Done", True, "Sprint", order=2),
                 "Engine#3": Item("i3", "Engine#3", "Done", True, "Sprint", order=1)}
        self.assertEqual(project_sync.plan(issues, moved), [])

    def test_a_closed_issue_without_a_closing_time_sorts_as_the_oldest(self):
        issues = {"Engine#1": issue(1, state="closed", milestone="v0.3.0"), "Engine#2": issue(2, state="closed", milestone="v0.3.0")}
        issues["Engine#1"]["closed_at"] = None
        self.assertEqual(project_sync.orders(issues, "v0.3.0"), {"Engine#2": 1, "Engine#1": 2})

    def test_an_open_issue_with_an_old_closing_time_keeps_its_place_in_its_column(self):
        listing = "1. #2\n2. #1"
        issues = {"Engine#1": issue(1, "now", milestone="v0.3.0", description=listing, closed="2026-12-18T12:00:00Z"),
                  "Engine#2": issue(2, "now", milestone="v0.3.0", description=listing),
                  "Engine#3": issue(3, state="closed", milestone="v0.3.0", description=listing, closed="2026-12-05T00:00:00Z")}
        self.assertEqual(project_sync.orders(issues, "v0.3.0"), {"Engine#3": 1, "Engine#2": 2, "Engine#1": 3})

    def test_a_tie_in_closing_time_goes_by_repository_then_by_number_as_a_number(self):
        same = "2026-12-12T08:00:00Z"
        closed = lambda number, repo="acme/Engine", at=same: issue(number, state="closed", milestone="v0.3.0", repo=repo, closed=at)
        issues = {"Engine#10": closed(10), "Lab#2": closed(2, "acme/Lab"), "Engine#9": closed(9), "Engine#11": closed(11, at="2026-12-12T08:00:01Z")}
        self.assertEqual(project_sync.orders(issues, "v0.3.0"), {"Engine#11": 1, "Engine#9": 2, "Engine#10": 3, "Lab#2": 4})

    def test_without_a_sprint_nothing_has_an_order(self):
        self.assertEqual(project_sync.orders({"Engine#1": issue(1, "next")}, ""), {})

    def test_an_order_is_set_changed_and_cleared(self):
        issues = {"Engine#1": issue(1, "next", milestone="v0.3.0", description="1. #2\n2. #1"), "Engine#2": issue(2, "next", milestone="v0.3.0"),
                  "Engine#3": issue(3, "later")}
        items = {"Engine#1": Item("i1", "Engine#1", "Next", horizon="Sprint", order=1), "Engine#3": Item("i3", "Engine#3", "Later", horizon="Backlog", order=4)}
        self.assertEqual(project_sync.plan(issues, items), [
            Action("set", "Engine#1", "2", "Order"),
            Action("add", "Engine#2", "Next"), Action("set", "Engine#2", "Sprint", "Horizon"), Action("set", "Engine#2", "1", "Order"),
            Action("clear", "Engine#3", field="Order")])
        self.assertEqual(Action("set", "Engine#1", "2", "Order").line(), "set the order of Engine#1 to 2")
        self.assertEqual(Action("clear", "Engine#3", field="Order").line(), "clear the order of Engine#3")


class PlanTest(unittest.TestCase):
    def test_an_issue_that_is_missing_is_added_with_its_state_and_horizon(self):
        actions = project_sync.plan({"Engine#1": issue(1, "next")}, {})
        self.assertEqual(actions, [Action("add", "Engine#1", "Next"), Action("set", "Engine#1", "Backlog", "Horizon")])
        self.assertEqual(actions[1].line(), "set the horizon of Engine#1 to Backlog")

    def test_a_status_that_differs_follows_the_label(self):
        items = {"Engine#1": Item("i1", "Engine#1", "Later", horizon="Backlog")}
        self.assertEqual(project_sync.plan({"Engine#1": issue(1, "now")}, items), [Action("set", "Engine#1", "Now")])

    def test_a_status_without_a_state_label_is_cleared(self):
        items = {"Engine#1": Item("i1", "Engine#1", "Next", horizon="Backlog")}
        self.assertEqual(project_sync.plan({"Engine#1": issue(1, "area:docs")}, items), [Action("clear", "Engine#1")])

    def test_a_horizon_follows_the_milestone_when_a_version_is_released(self):
        issues = {"Engine#1": issue(1, state="closed", milestone="v0.2.0", milestone_state="closed"), "Engine#2": issue(2, "next", milestone="v0.3.0")}
        items = {"Engine#1": Item("i1", "Engine#1", "Done", True, "Sprint"), "Engine#2": Item("i2", "Engine#2", "Next", horizon="Next version")}
        self.assertEqual(project_sync.plan(issues, items), [Action("set", "Engine#1", "Released", "Horizon"), Action("set", "Engine#2", "Sprint", "Horizon"),
                                                            Action("set", "Engine#2", "1", "Order")])

    def test_a_board_in_step_needs_nothing(self):
        issues = {"Engine#1": issue(1, "next"), "Engine#2": issue(2)}
        items = {"Engine#1": Item("i1", "Engine#1", "Next", horizon="Backlog"), "Engine#2": Item("i2", "Engine#2", None, horizon="Backlog")}
        self.assertEqual(project_sync.plan(issues, items), [])

    def test_an_item_whose_issue_closed_outside_the_versions_becomes_done_without_a_horizon(self):
        items = {"Engine#7": Item("i7", "Engine#7", "Now", closed=True, horizon="Sprint"), "Engine#8": Item("i8", "Engine#8", "Done", closed=True)}
        items["Engine#7"] = Item("i7", "Engine#7", "Now", closed=True, horizon="Sprint", order=2)
        self.assertEqual(project_sync.plan({}, items), [Action("set", "Engine#7", "Done"), Action("clear", "Engine#7", field="Horizon"),
                                                        Action("clear", "Engine#7", field="Order")])

    def test_an_open_item_that_is_no_issue_of_the_repositories_is_left_alone(self):
        self.assertEqual(project_sync.plan({}, {"Other#3": Item("i3", "Other#3", "Next")}), [])

    def test_issues_are_planned_in_the_order_of_their_number(self):
        issues = {"Engine#10": issue(10, "next"), "Engine#9": issue(9, "next")}
        self.assertEqual([action.key for action in project_sync.plan(issues, {}) if action.kind == "add"], ["Engine#9", "Engine#10"])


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
        self.assertEqual(rows[2], "| Engine#3 | Now |  |  | v0.2.0 |  |  | ci, docs | A / in the title |")
        self.assertEqual(rows[3], "| Engine#2 | Next |  |  | v0.2.0 | Engine#9 |  |  | A step |")

    def test_within_a_state_the_order_comes_first(self):
        issues = {"Engine#1": issue(1, "next", milestone="v0.2.0"), "Engine#2": issue(2, "next", milestone="v0.2.0"), "Engine#3": issue(3, "next", milestone="v0.2.0")}
        items = {"Engine#1": Item("i1", "Engine#1", "Next", order=2), "Engine#2": Item("i2", "Engine#2", "Next"), "Engine#3": Item("i3", "Engine#3", "Next", order=1)}
        rows = project_sync.table(issues, items, {})
        self.assertEqual([row.split(" | ")[0] for row in rows[2:]], ["| Engine#3", "| Engine#1", "| Engine#2"])
        self.assertEqual(rows[2], "| Engine#3 | Next |  | 1 | v0.2.0 |  |  |  | A step |")

    def test_released_items_are_left_out_of_the_table(self):
        issues = {"Engine#1": issue(1, state="closed", milestone="v0.2.0", milestone_state="closed"), "Engine#2": issue(2, "next")}
        items = {"Engine#1": Item("i1", "Engine#1", "Done", True, "Released"), "Engine#2": Item("i2", "Engine#2", "Next", horizon="Backlog")}
        self.assertEqual(project_sync.table(issues, items, {})[2:], ["| Engine#2 | Next | Backlog |  |  |  |  |  | A step |"])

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
        self.assertIn("| Engine#2 | Next |  |  |  |  | other, user |  | A step |", rows)
        self.assertIn("| Engine#3 | Done |  |  |  |  |  |  | A step |", rows)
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


RELEASES = [{"tag_name": "untagged-1", "draft": True, "prerelease": False, "published_at": None},
            {"tag_name": "v0.2.1", "draft": False, "prerelease": True, "published_at": "2026-12-08T10:00:00Z"},
            {"tag_name": "v0.2.0", "draft": False, "prerelease": False, "published_at": "2026-12-05T10:00:00Z"},
            {"tag_name": "v0.1.0", "draft": False, "prerelease": False, "published_at": "2026-12-03T10:00:00Z"}]


class ReleaseTest(unittest.TestCase):
    released = project_sync.published(RELEASES)

    def test_drafts_are_no_release_and_a_prerelease_is_a_preview(self):
        self.assertEqual([name for _time, name in self.released], ["v0.1.0", "v0.2.0", "v0.2.1 (preview)"])

    def test_an_issue_gets_the_first_release_after_it_closed(self):
        self.assertEqual(project_sync.release_of(issue(1, state="closed", closed="2026-12-02T00:00:00Z"), self.released), "v0.1.0")
        self.assertEqual(project_sync.release_of(issue(1, state="closed", closed="2026-12-05T10:00:00Z"), self.released), "v0.2.0")
        self.assertEqual(project_sync.release_of(issue(1, state="closed", closed="2026-12-06T00:00:00Z"), self.released), "v0.2.1 (preview)")

    def test_a_published_milestone_wins_over_the_closing_time(self):
        self.assertEqual(project_sync.release_of(issue(578, state="closed", milestone="v0.2.0", closed="2026-12-06T00:00:00Z"), self.released), "v0.2.0")
        self.assertEqual(project_sync.release_of(issue(2, state="closed", milestone="Kinetra-Lab v0.2.0", closed="2026-12-06T00:00:00Z"), self.released), "v0.2.0")

    def test_a_preview_era_issue_gets_the_first_release_after_it_closed(self):
        self.assertEqual(project_sync.release_of(issue(1, state="closed", milestone="v0.3.0", closed="2026-12-06T00:00:00Z"), self.released), "v0.2.1 (preview)")
        self.assertIsNone(project_sync.release_of(issue(1, state="closed", milestone="v0.3.0", closed="2026-12-09T00:00:00Z"), self.released))
        self.assertIsNone(project_sync.release_of(issue(1, state="closed", reason="not_planned", milestone="v0.2.0", closed="2026-12-06T00:00:00Z"), self.released))

    def test_open_not_planned_and_unreleased_get_none(self):
        self.assertIsNone(project_sync.release_of(issue(1), self.released))
        self.assertIsNone(project_sync.release_of(issue(1, state="closed", reason="not_planned", closed="2026-12-02T00:00:00Z"), self.released))
        self.assertIsNone(project_sync.release_of(issue(1, state="closed", closed="2026-12-09T00:00:00Z"), self.released))

    def test_options_go_newest_first_by_version(self):
        names = ["v0.2.0", "v0.10.0", "v0.2.1 (preview)", "v0.9.3 (preview)"]
        self.assertEqual(project_sync.release_options(names), (("v0.10.0", "PURPLE"), ("v0.9.3 (preview)", "GRAY"), ("v0.2.1 (preview)", "GRAY"), ("v0.2.0", "PURPLE")))

    def test_the_release_is_set_changed_and_cleared(self):
        issues = {"Engine#1": issue(1, state="closed", closed="2026-12-04T00:00:00Z"), "Engine#2": issue(2, state="closed", reason="not_planned")}
        items = {"Engine#1": Item("i1", "Engine#1", "Done", True, release="v0.1.0"), "Engine#2": Item("i2", "Engine#2", "Done", True, release="v0.2.0"),
                 "Engine#3": Item("i3", "Engine#3", "Done", True, release="v0.2.0")}
        actions = project_sync.plan(issues, items, self.released)
        self.assertEqual(actions, [Action("set", "Engine#1", "v0.2.0", "Release"), Action("clear", "Engine#2", field="Release"),
                                   Action("clear", "Engine#3", field="Release")])
        self.assertEqual(actions[0].line(), "set the release of Engine#1 to v0.2.0")

    def test_without_releases_the_release_is_left_alone(self):
        self.assertEqual(project_sync.plan({"Engine#1": issue(1, state="closed")}, {"Engine#1": Item("i1", "Engine#1", "Done", True, release="v0.1.0")}), [])

    def test_the_log_lists_the_issues_per_release_newest_first(self):
        issues = {"Lab#4": issue(4, state="closed", closed="2026-12-06T00:00:00Z"), "Engine#1": issue(1, state="closed", closed="2026-12-04T00:00:00Z"),
                  "Engine#2": issue(2)}
        self.assertEqual(project_sync.release_log(issues, self.released), ["- v0.2.1 (preview): Lab#4", "- v0.2.0: Engine#1"])
        self.assertEqual(project_sync.release_log({}, self.released), ["- nothing released"])


class Board:
    def __init__(self, options: tuple[str, ...], issues: dict[str, list[dict]], items: list[dict], horizon: tuple[str, ...] | None = None,
                 order: bool = True) -> None:
        self.fields = {"F1": ("Status", {name: f"o-{name}" for name in options})}
        if horizon is not None:
            self.fields["F2"] = ("Horizon", {name: f"h-{name}" for name in horizon})
        self.order_field = "F3" if order else None
        self.releases = RELEASES
        self.extra: list[dict] = []
        self.issues = issues
        self.items = items
        self.pulls: list[dict] = []
        self.writes: list[tuple] = []

    @property
    def options(self) -> dict[str, str]:
        return self.fields["F1"][1]

    def rest(self, path: str) -> list[dict]:
        repo = "/".join(path.split("/")[1:3])
        if path.endswith("/releases"):
            return self.releases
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
            return {"node": {"fields": {"nodes": [{"__typename": "ProjectV2Field", "id": "F0", "name": "Title", "dataType": "TITLE"}] + [
                {"__typename": "ProjectV2SingleSelectField", "id": field, "name": name, "dataType": "SINGLE_SELECT",
                 "options": [{"id": value, "name": option} for option, value in options.items()]} for field, (name, options) in self.fields.items()]
                + ([{"__typename": "ProjectV2Field", "id": self.order_field, "name": "Order", "dataType": "NUMBER"}] if self.order_field else []) + self.extra}}}
        if query == project_sync.LINKED:
            return {"node": {"repositories": {"nodes": [{"nameWithOwner": "acme/Engine"}]}}}
        if query == project_sync.SCHEMA:
            return {"field": {"inputFields": [{"name": "fieldId"}, {"name": "singleSelectOptions"}]}, "option": None}
        if query == project_sync.ITEMS:
            value = lambda name: {"name": name} if name else None
            return {"node": {"items": {"pageInfo": {"hasNextPage": False, "endCursor": None}, "nodes": [
                {"id": entry["id"], "fieldValueByName": value(entry["status"]), "horizon": value(entry.get("horizon")), "release": value(entry.get("release")),
                 "order": {"number": float(entry["order"])} if entry.get("order") is not None else None,
                 "content": {"__typename": "Issue", "number": entry["number"], "closed": entry["closed"], "repository": {"nameWithOwner": entry["repo"]}}}
                for entry in self.items] + [{"id": "draft", "content": {"__typename": "DraftIssue"}, "fieldValueByName": None}]
                + [{"id": entry["id"], "fieldValueByName": {"name": "Done"},
                    "content": {"__typename": "PullRequest", "number": entry["number"], "repository": {"nameWithOwner": entry["repo"]}}}
                   for entry in self.pulls]}}}
        self.writes.append((query, variables))
        if query == project_sync.REMOVE:
            self.pulls = [entry for entry in self.pulls if entry["id"] != variables["item"]]
            return {"deleteProjectV2Item": {"deletedItemId": variables["item"]}}
        if query == project_sync.CREATE_NUMBER_FIELD:
            self.order_field = "F3"
            return {"createProjectV2Field": {"projectV2Field": {"id": "F3", "name": variables["name"]}}}
        if query == project_sync.CREATE_FIELD:
            field, prefix = ("F2", "h") if variables["name"] == "Horizon" else ("F4", "r")
            self.fields[field] = (variables["name"], {option["name"]: f"{prefix}-{option['name']}" for option in variables["options"]})
            return {"createProjectV2Field": {"projectV2Field": {"id": field, "name": variables["name"],
                                                                "options": [{"id": value, "name": name} for name, value in self.fields[field][1].items()]}}}
        if query == project_sync.SET_OPTIONS:
            name, _old = self.fields[variables["field"]]
            options = {option["name"]: option.get("id", f"n-{option['name']}") for option in variables["options"]}
            self.fields[variables["field"]] = (name, options)
            attribute = name.lower()
            for entry in self.items:
                entry[attribute] = entry.get(attribute) if entry.get(attribute) in options else None
            return {"updateProjectV2Field": {"projectV2Field": {"options": [{"id": value, "name": option} for option, value in options.items()]}}}
        if query == project_sync.ADD:
            repo, number = variables["content"].split("_")[1:]
            self.items.append({"id": f"new-{number}", "repo": repo, "number": int(number), "closed": False, "status": None, "horizon": None, "order": None})
            return {"addProjectV2ItemById": {"item": {"id": f"new-{number}"}}}
        if variables["field"] == self.order_field:
            entry = next(entry for entry in self.items if entry["id"] == variables["item"])
            entry["order"] = variables["number"] if query == project_sync.SET_NUMBER else None
            return {}
        name, options = self.fields[variables["field"]]
        names = {value: option for option, value in options.items()}
        entry = next(entry for entry in self.items if entry["id"] == variables["item"])
        entry[name.lower()] = names[variables["option"]] if query == project_sync.SET else None
        return {}

    def statuses(self) -> dict[str, str | None]:
        return {f"{entry['repo'].split('/')[-1]}#{entry['number']}": entry["status"] for entry in self.items}

    def horizons(self) -> dict[str, str | None]:
        return {f"{entry['repo'].split('/')[-1]}#{entry['number']}": entry.get("horizon") for entry in self.items}

    def released(self) -> dict[str, str]:
        return {f"{entry['repo'].split('/')[-1]}#{entry['number']}": entry["release"] for entry in self.items if entry.get("release")}

    def orders(self) -> dict[str, float]:
        return {f"{entry['repo'].split('/')[-1]}#{entry['number']}": entry["order"] for entry in self.items if entry.get("order") is not None}


class RunTest(unittest.TestCase):
    ALL = ("Idea", "Later", "Next", "Now", "Done")
    HORIZONS = ("Sprint", "Next version", "Backlog", "Released")
    STEP = {"Engine#8": "Later", "Engine#2": "Done", "Engine#7": "Done", "Engine#9": "Next", "Engine#5": "Done", "Lab#3": "Idea"}
    PLACED = {"Engine#8": "Backlog", "Engine#2": None, "Engine#7": "Sprint", "Engine#9": "Sprint", "Engine#5": "Released", "Lab#3": "Next version"}
    ORDERED = {"Engine#7": 1.0, "Engine#9": 2.0}
    RELEASED = {"Engine#7": "v0.2.0", "Engine#5": "v0.1.0"}

    def setUp(self):
        patcher = mock.patch.object(project_sync, "PAUSE_SECONDS", 0)
        patcher.start()
        self.addCleanup(patcher.stop)

    def board(self, options: tuple[str, ...] = ALL, horizon: tuple[str, ...] | None = HORIZONS, order: bool = True) -> Board:
        issues = {
            "acme/Engine": [issue(9, "next", milestone="Kinetra-Lab v0.2.0", children=1, description="1. #9"), issue(8, "later"), issue(7, "now", state="closed", milestone="Kinetra-Lab v0.2.0"),
                            issue(5, state="closed", milestone="Kinetra-Lab v0.1.0", milestone_state="closed"), {**issue(6, "next"), "pull_request": {}}],
            "acme/Lab": [issue(3, "idea", repo="acme/Lab", milestone="v0.3.0")],
        }
        items = [{"id": "i8", "repo": "acme/Engine", "number": 8, "closed": False, "status": "Next" if "Next" in options else None, "horizon": None},
                 {"id": "i2", "repo": "acme/Engine", "number": 2, "closed": True, "status": "Now" if "Now" in options else None, "horizon": "Sprint" if horizon else None}]
        return Board(options, issues, items, horizon, order)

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
        self.assertIn("5 issues should be on the board; it holds 2 items that are issues.", text)
        self.assertIn("Sprint: v0.2.0. Next version: v0.3.0.", text)

    def test_dry_run_says_what_it_would_write_and_writes_nothing(self):
        board = self.board()
        status, text = self.run_mode(board, "dry-run")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes, [])
        for line in ("- add Engine#7, Done", "- add Engine#9, Next", "- add Lab#3, Idea", "- set Engine#8 to Later", "- set Engine#2 to Done",
                     "- set the horizon of Engine#9 to Sprint", "- set the horizon of Engine#5 to Released", "- clear the horizon of Engine#2",
                     "Would create the field Release with the options v0.2.1 (preview), v0.2.0, v0.1.0.", "- set the release of Engine#7 to v0.2.0",
                     "## Release log", "- v0.2.0: Engine#7", "- v0.1.0: Engine#5", "- set the release of Engine#5 to v0.1.0"):
            self.assertIn(line, text)
        self.assertNotIn("Engine#6", text)

    def test_sync_brings_the_board_in_step_and_a_second_run_writes_nothing(self):
        board = self.board()
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.statuses(), self.STEP)
        self.assertEqual(board.horizons(), self.PLACED)
        self.assertEqual(board.orders(), self.ORDERED)
        self.assertEqual(board.released(), self.RELEASED)
        self.assertIn("Created the field Release with the options v0.2.1 (preview), v0.2.0, v0.1.0.", text)
        self.assertIn("- v0.2.0: Engine#7\n- v0.1.0: Engine#5", text)
        self.assertIn("| Engine#9 | Next | Sprint | 2 | v0.2.0 |  |  |  | A step |", text)
        self.assertIn("| Engine#8 | Later | Backlog |  |  | Engine#9 |  |  | A step |", text)
        self.assertNotIn("| Engine#5 |", text)
        self.assertIn("And 1 released items, in the view *Release log*.", text)
        self.assertIn("And 1 items of issues that closed outside the open versions.", text)
        board.writes.clear()
        self.assertEqual(self.run_mode(board, "sync")[0], 0)
        self.assertEqual(board.writes, [])

    def with_pulls(self) -> Board:
        board = self.board()
        board.pulls = [{"id": "p6", "repo": "acme/Engine", "number": 6}, {"id": "p4", "repo": "acme/Lab", "number": 4}]
        return board

    def test_check_and_dry_run_name_the_pull_request_cards_and_remove_none(self):
        for mode in ("check", "dry-run"):
            board = self.with_pulls()
            status, text = self.run_mode(board, mode)
            self.assertEqual(status, 0)
            self.assertEqual(board.writes, [])
            self.assertEqual(len(board.pulls), 2)
            self.assertIn("It holds 2 pull request cards: Engine#6, Lab#4.", text)
            self.assertEqual("Would remove 2 pull request cards." in text, mode == "dry-run")

    def test_sync_removes_every_pull_request_card_and_leaves_other_items(self):
        board = self.with_pulls()
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.pulls, [])
        self.assertEqual([variables["item"] for query, variables in board.writes if query == project_sync.REMOVE], ["p6", "p4"])
        self.assertIn("Removed 2 pull request cards: Engine#6, Lab#4.", text)
        self.assertEqual(board.statuses(), self.STEP)
        self.assertNotIn("Engine#6 |", text)
        board.writes.clear()
        status, text = self.run_mode(board, "sync")
        self.assertEqual(board.writes, [])
        self.assertIn("Removed 0 pull request cards.", text)

    def test_pull_request_cards_are_not_counted_as_issue_items(self):
        board = self.with_pulls()
        status, text = self.run_mode(board, "check")
        self.assertEqual(status, 0)
        self.assertIn("5 issues should be on the board; it holds 2 items that are issues.", text)
        self.assertIn("And 1 items of issues that closed outside the open versions.", text)
        self.assertNotIn("| Lab#4 |", text)

    def test_a_refused_removal_stops_the_sync_before_any_field_is_written(self):
        board = self.with_pulls()
        answer = board.graphql

        def refuse(query: str, **variables: object) -> dict:
            if query == project_sync.REMOVE:
                raise project_sync.Refused("deleteProjectV2Item answered 403")
            return answer(query, **variables)

        board.graphql = refuse
        output = io.StringIO()
        with contextlib.redirect_stdout(output), mock.patch.object(project_sync, "GitHub", return_value=board), \
                mock.patch.dict(os.environ, {"PROJECT_TOKEN": "token"}):
            os.environ.pop("GITHUB_STEP_SUMMARY", None)
            status = project_sync.main(["--mode", "sync", "--board", "roadmap", "--owner", "acme", "--repo", "acme/Engine", "--repo", "acme/Lab"])
        self.assertEqual(status, 1)
        self.assertIn("::error title=GitHub refused::deleteProjectV2Item answered 403", output.getvalue())
        self.assertEqual(len(board.pulls), 2)
        self.assertNotIn("Removed", output.getvalue())
        self.assertEqual([query for query, _variables in board.writes if query in (project_sync.SET, project_sync.ADD, project_sync.SET_NUMBER)], [])

    def test_sync_numbers_done_newest_closed_first_on_the_board_and_in_its_table(self):
        listing = "1. #1\n2. #2\n3. #3\n4. #4"
        sprint = lambda number, **extra: issue(number, milestone="v0.3.0", description=listing, **extra)
        issues = {"acme/Engine": [issue(4, "now", milestone="v0.3.0", description=listing),
                                  sprint(1, state="closed", closed="2026-12-05T00:00:00Z"),
                                  sprint(2, state="closed", closed="2026-12-18T10:00:00Z"),
                                  sprint(3, state="closed", closed="2026-12-10T00:00:00Z")],
                  "acme/Lab": []}
        board = Board(self.ALL, issues, [], self.HORIZONS)
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.orders(), {"Engine#2": 1.0, "Engine#3": 2.0, "Engine#1": 3.0, "Engine#4": 4.0})
        rows = [text.index(f"| Engine#{number} | {state} | Sprint | {place} | v0.3.0 |") for number, state, place in
                ((2, "Done", 1), (3, "Done", 2), (1, "Done", 3), (4, "Now", 4))]
        self.assertLess(rows[0], rows[1])
        self.assertLess(rows[1], rows[2])
        board.writes.clear()
        self.assertEqual(self.run_mode(board, "sync")[0], 0)
        self.assertEqual(board.writes, [])

    def test_sync_creates_the_horizon_field_when_the_board_lacks_it(self):
        board = self.board(horizon=None)
        status, text = self.run_mode(board, "dry-run")
        self.assertIn("Would create the field Horizon with the options Sprint, Next version, Backlog, Released.", text)
        self.assertEqual(board.writes, [])
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes[0][0], project_sync.CREATE_FIELD)
        self.assertEqual([option["name"] for option in board.writes[0][1]["options"]], list(self.HORIZONS))
        self.assertEqual(board.horizons(), self.PLACED)

    def test_sync_creates_the_order_field_when_the_board_lacks_it(self):
        board = self.board(order=False)
        status, text = self.run_mode(board, "dry-run")
        self.assertIn("Would create the number field Order.", text)
        self.assertIn("- set the order of Engine#7 to 1", text)
        self.assertIn("- set the order of Engine#9 to 2", text)
        self.assertEqual(board.writes, [])
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes[0][0], project_sync.CREATE_NUMBER_FIELD)
        self.assertEqual(board.orders(), self.ORDERED)

    def test_an_order_field_that_is_no_number_stops_the_run(self):
        board = self.board(order=False)
        board.fields["F3"] = ("Order", {"First": "x"})
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 1)
        self.assertEqual(board.writes, [])
        self.assertIn("::error title=Order is no number::", text)

    def test_sync_sets_the_options_first_when_one_is_missing(self):
        board = self.board(options=("Todo", "In Progress", "Done"))
        board.items[1]["status"] = "Done"
        board.releases = []
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes[0][0], project_sync.SET_OPTIONS)
        self.assertNotIn(("i2", "F1"), [(variables.get("item"), variables.get("field")) for _query, variables in board.writes],
                         "an item in a kept option is not written again")
        sent = board.writes[0][1]["options"]
        self.assertEqual([option["name"] for option in sent], list(self.ALL))
        self.assertEqual({option["name"]: option.get("id") for option in sent}, {"Idea": None, "Later": None, "Next": None, "Now": None, "Done": "o-Done"})
        self.assertEqual(board.statuses(), self.STEP)

    def test_a_new_release_adds_an_option_and_keeps_the_ids_of_the_others(self):
        board = self.board()
        self.run_mode(board, "sync")
        kept = dict(board.fields["F4"][1])
        board.releases = [{"tag_name": "v0.2.2", "draft": False, "prerelease": True, "published_at": "2026-12-09T10:00:00Z"}] + RELEASES
        board.writes.clear()
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 0)
        self.assertEqual(board.writes[0][0], project_sync.SET_OPTIONS)
        sent = board.writes[0][1]["options"]
        self.assertEqual([option["name"] for option in sent], ["v0.2.2 (preview)", "v0.2.1 (preview)", "v0.2.0", "v0.1.0"])
        self.assertEqual({option["name"]: option["id"] for option in sent if "id" in option}, kept)
        self.assertEqual(board.released(), self.RELEASED)
        self.assertEqual(len(board.writes), 1, "no item is written again")

    def test_a_release_field_that_is_no_single_select_stops_the_run(self):
        board = self.board()
        board.extra.append({"__typename": "ProjectV2Field", "id": "F5", "name": "Release", "dataType": "TEXT"})
        status, text = self.run_mode(board, "sync")
        self.assertEqual(status, 1)
        self.assertEqual(board.writes, [])
        self.assertIn("::error title=Release is no single select::", text)

    def test_a_board_that_is_not_there_stops_the_run(self):
        board = self.board()
        status, text = self.run_mode(board, "sync", title="Old")
        self.assertEqual(status, 1)
        self.assertEqual(board.writes, [])
        self.assertIn("::error title=Board not found::", text)


class ReadItemsTest(unittest.TestCase):
    PAGES = [
        {"pageInfo": {"hasNextPage": True, "endCursor": "c1"}, "nodes": [
            {"id": "i1", "fieldValueByName": {"name": "Now"}, "content": {"__typename": "Issue", "number": 1, "closed": False, "repository": {"nameWithOwner": "acme/Engine"}}},
            {"id": "p2", "fieldValueByName": {"name": "Done"}, "content": {"__typename": "PullRequest", "number": 2, "repository": {"nameWithOwner": "acme/Engine"}}}]},
        {"pageInfo": {"hasNextPage": False, "endCursor": None}, "nodes": [
            {"id": "p3", "fieldValueByName": None, "content": {"__typename": "PullRequest", "number": 3, "repository": {"nameWithOwner": "acme/Lab"}}},
            {"id": "d1", "fieldValueByName": None, "content": {"__typename": "DraftIssue"}},
            {"id": "x1", "fieldValueByName": None, "content": None},
            {"id": "i4", "fieldValueByName": None, "content": {"__typename": "Issue", "number": 4, "closed": True, "repository": {"nameWithOwner": "acme/Lab"}}}]},
    ]

    def pages(self) -> mock.Mock:
        github = mock.Mock()
        github.graphql.side_effect = [{"node": {"items": page}} for page in self.PAGES]
        return github

    def test_pull_request_cards_on_every_page_are_collected_and_drafts_and_hidden_items_are_not(self):
        pulls: dict[str, str] = {}
        items = project_sync.read_items(self.pages(), "P1", pulls)
        self.assertEqual(pulls, {"p2": "Engine#2", "p3": "Lab#3"})
        self.assertEqual(sorted(items), ["Engine#1", "Lab#4"])

    def test_without_a_map_pull_request_cards_are_skipped(self):
        items = project_sync.read_items(self.pages(), "P1")
        self.assertEqual(sorted(items), ["Engine#1", "Lab#4"])
        self.assertEqual(items["Lab#4"].item_id, "i4")


class MainTest(unittest.TestCase):
    def test_without_the_token_it_stops_before_any_call(self):
        output = io.StringIO()
        with contextlib.redirect_stdout(output), mock.patch.dict(os.environ, {"PROJECT_TOKEN": ""}):
            self.assertEqual(project_sync.main(["--mode", "check"]), 1)
        self.assertIn("PROJECT_TOKEN is not set", output.getvalue())


@unittest.skipUnless(HAVE_YAML, "PyYAML is missing")
class TriggerTest(unittest.TestCase):
    def setUp(self):
        workflow = yaml.safe_load(WORKFLOW.read_text())
        self.on = workflow.get("on", workflow.get(True))

    def test_a_label_or_milestone_change_on_an_issue_starts_no_run(self):
        types = set(self.on["issues"]["types"])
        self.assertEqual(types & {"labeled", "unlabeled", "milestoned", "demilestoned", "edited", "assigned", "unassigned"}, set())

    def test_an_issue_opened_or_closed_still_starts_a_run(self):
        self.assertLessEqual({"opened", "closed", "reopened", "transferred", "deleted"}, set(self.on["issues"]["types"]))

    def test_a_session_can_dispatch_the_sync_and_the_hourly_run_stays(self):
        self.assertEqual(self.on["workflow_dispatch"]["inputs"]["mode"]["default"], "sync")
        self.assertTrue(self.on["schedule"])
        self.assertIn("edited", self.on["milestone"]["types"])

    def test_writing_runs_wait_for_each_other_instead_of_being_cancelled(self):
        workflow = yaml.safe_load(WORKFLOW.read_text())
        self.assertIs(workflow["concurrency"]["cancel-in-progress"], False)


if __name__ == "__main__":
    unittest.main()
