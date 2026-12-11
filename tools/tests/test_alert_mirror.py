"""Tests of tools/alert_mirror.py against a GitHub held in memory; no network.

The alerts come from fixtures/code_scanning_alerts.json, in the form of the REST answer of
``code-scanning/alerts`` (sessions get 403 on it, so the real answer is only seen on main).

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import copy
import importlib.util
import json
import sys
import unittest
from pathlib import Path
from urllib.parse import parse_qs, urlsplit

HERE = Path(__file__).resolve().parent
TOOL = HERE.parent / "alert_mirror.py"
spec = importlib.util.spec_from_file_location("alert_mirror", TOOL)
alert_mirror = importlib.util.module_from_spec(spec)
sys.modules["alert_mirror"] = alert_mirror
spec.loader.exec_module(alert_mirror)

ALERTS = json.loads((HERE / "fixtures" / "code_scanning_alerts.json").read_text())
REPO = "acme/Lab"
MILESTONES = [
    {"number": 3, "title": "v0.4.0", "state": "open"},
    {"number": 2, "title": "v0.3.0", "state": "open"},
    {"number": 9, "title": "Someday", "state": "open"},
]


class FakeGitHub:
    """Alerts, issues and milestones of one repository, and every write made."""

    def __init__(self, alerts: list[dict], issues: list[dict] | None = None, page: int | None = None) -> None:
        self.alerts = {alert["number"]: copy.deepcopy(alert) for alert in alerts}
        self.issues = {issue["number"]: issue for issue in (issues or [])}
        self.writes: list[tuple] = []
        self.page = page

    def _page(self, items: list, query: dict) -> list:
        size = int(query.get("per_page", ["30"])[0])
        number = int(query.get("page", ["1"])[0])
        return items[(number - 1) * size:number * size]

    def get(self, path: str):
        parts = urlsplit(path)
        query = parse_qs(parts.query)
        route = parts.path.removeprefix(f"repos/{REPO}/")
        if route == "code-scanning/alerts":
            assert query["ref"] == ["refs/heads/main"]
            items = [a for a in self.alerts.values() if a["state"] == query["state"][0]]
            return self._page(sorted(items, key=lambda a: a["number"]), query)
        if route.startswith("code-scanning/alerts/"):
            return copy.deepcopy(self.alerts.get(int(route.rsplit("/", 1)[1])))
        if route == "issues":
            assert query["labels"] == ["area:ci"] and query["state"] == ["all"]
            return self._page([copy.deepcopy(i) for i in self.issues.values()], query)
        if route == "milestones":
            return self._page(MILESTONES, query)
        raise AssertionError(f"unexpected GET {path}")

    def send(self, path: str, payload: dict | None = None, method: str = "GET"):
        self.writes.append((method, path, payload))
        route = path.removeprefix(f"repos/{REPO}/")
        if method == "POST" and route == "issues":
            number = 100 + len(self.issues)
            self.issues[number] = {"number": number, "state": "open", "title": payload["title"], "body": payload["body"],
                                   "labels": [{"name": n} for n in payload["labels"]], "milestone": payload.get("milestone")}
            return self.issues[number]
        if method == "POST" and route.endswith("/comments"):
            return {}
        if method == "PATCH" and route.startswith("issues/"):
            self.issues[int(route.split("/")[1])].update(payload)
            return {}
        raise AssertionError(f"unexpected {method} {path}")


def run(github: FakeGitHub, exclude: list[str] | None = None, dry_run: bool = False) -> int:
    return alert_mirror.mirror(github, REPO, "refs/heads/main", exclude or [], dry_run, log=lambda _: None)


class Mirror(unittest.TestCase):
    def test_each_open_alert_gets_one_issue_with_its_fields(self) -> None:
        github = FakeGitHub(ALERTS)
        run(github, exclude=["external/Kinetra/"])
        created = [payload for method, path, payload in github.writes if method == "POST"]
        self.assertEqual([p["title"] for p in created], [
            "Code scanning: cpp/unbounded-write in labs/evo/genome.cpp",
            "Code scanning: actions/missing-workflow-permissions in .github/workflows/ci.yml",
        ])
        first = created[0]
        self.assertEqual(first["labels"], ["area:ci", "next"])
        self.assertEqual(first["milestone"], 2)
        for text in ("`cpp/unbounded-write`", "`labs/evo/genome.cpp`, line 42", "high (security), error",
                     "with input from argv may overflow", "https://github.com/acme/Lab/security/code-scanning/3",
                     "<!-- code-scanning-alert: 3 "):
            self.assertIn(text, first["body"])
        self.assertIn("- **Severity:** warning", created[1]["body"])

    def test_excluded_path_makes_no_issue(self) -> None:
        github = FakeGitHub(ALERTS)
        lines: list[str] = []
        alert_mirror.mirror(github, REPO, "refs/heads/main", ["third_party/", "external/Kinetra/"], False, log=lines.append)
        self.assertFalse(any("world.cpp" in p["title"] for m, _, p in github.writes if m == "POST"))
        self.assertIn("leave out alert #8 (cpp/uninitialized-local at external/Kinetra/src/core/world.cpp:7): excluded path", lines)
        github = FakeGitHub(ALERTS)
        run(github)
        self.assertEqual(sum(m == "POST" for m, _, _ in github.writes), 3)

    def test_a_second_run_writes_nothing(self) -> None:
        github = FakeGitHub(ALERTS)
        run(github)
        github.writes.clear()
        self.assertEqual(run(github), 0)
        self.assertEqual(github.writes, [])

    def test_dry_run_writes_nothing(self) -> None:
        github = FakeGitHub(ALERTS)
        self.assertEqual(run(github, dry_run=True), 3)
        self.assertEqual(github.writes, [])

    def test_fixed_and_dismissed_alerts_close_their_issue(self) -> None:
        github = FakeGitHub(ALERTS)
        run(github)
        github.alerts[3]["state"] = "fixed"
        github.alerts[5].update(state="dismissed", dismissed_reason="false positive", dismissed_comment="permissions set at job level")
        github.writes.clear()
        run(github)
        closes = {path: payload for method, path, payload in github.writes if method == "PATCH"}
        comments = [payload["body"] for method, path, payload in github.writes if method == "POST"]
        self.assertEqual(closes[f"repos/{REPO}/issues/100"], {"state": "closed", "state_reason": "completed"})
        self.assertEqual(closes[f"repos/{REPO}/issues/101"], {"state": "closed", "state_reason": "not_planned"})
        self.assertIn("Alert #3 is fixed", comments[0])
        self.assertIn("dismissed (false positive: permissions set at job level)", comments[1])
        self.assertEqual(github.issues[102]["state"], "open")

    def test_a_vanished_alert_closes_its_issue(self) -> None:
        github = FakeGitHub(ALERTS[:1])
        run(github)
        del github.alerts[3]
        github.writes.clear()
        run(github)
        self.assertIn("no longer exists", github.writes[0][2]["body"])
        self.assertEqual(github.issues[100]["state"], "closed")

    def test_a_reopened_alert_reopens_its_issue(self) -> None:
        github = FakeGitHub(ALERTS[:1])
        run(github)
        github.alerts[3]["state"] = "fixed"
        run(github)
        github.alerts[3]["state"] = "open"
        github.writes.clear()
        run(github)
        self.assertEqual(github.issues[100]["state"], "open")
        self.assertEqual(sum(m == "POST" and "title" in p for m, _, p in github.writes), 0)
        self.assertIn("still open", github.writes[0][2]["body"])

    def test_a_moved_alert_rewrites_the_body_only(self) -> None:
        github = FakeGitHub(ALERTS[:1])
        run(github)
        github.issues[100]["labels"] = [{"name": "area:ci"}, {"name": "now"}]
        github.alerts[3]["most_recent_instance"]["location"]["start_line"] = 44
        github.writes.clear()
        run(github)
        self.assertEqual(len(github.writes), 1)
        method, path, payload = github.writes[0]
        self.assertEqual((method, list(payload)), ("PATCH", ["body"]))
        self.assertIn("line 44", payload["body"])

    def test_an_edited_body_stays_until_the_alert_moves(self) -> None:
        github = FakeGitHub(ALERTS[:1])
        run(github)
        github.issues[100]["body"] = "Triage: a real overflow.\n\n" + github.issues[100]["body"]
        github.writes.clear()
        self.assertEqual(run(github), 0)
        github.alerts[3]["most_recent_instance"]["message"]["text"] = "Another message."
        run(github)
        self.assertNotIn("Triage", github.issues[100]["body"])
        self.assertIn("Another message.", github.issues[100]["body"])

    def test_a_closed_issue_of_a_never_closed_alert_reopens(self) -> None:
        github = FakeGitHub(ALERTS[:1])
        run(github)
        github.issues[100]["state"] = "closed"
        github.writes.clear()
        run(github)
        self.assertEqual(github.issues[100]["state"], "open")
        self.assertIn("Alert #3 is still open on `refs/heads/main`", github.writes[0][2]["body"])

    def test_an_unknown_state_closes_as_not_planned(self) -> None:
        self.assertEqual(alert_mirror.closing_note(4, {"state": "closed"})[1], "not_planned")
        self.assertEqual(alert_mirror.closing_note(4, {"state": "fixed"})[1], "completed")

    def test_an_old_marker_without_fingerprint_is_found_and_rewritten(self) -> None:
        github = FakeGitHub(ALERTS[:1], issues=[{"number": 50, "state": "open", "body": "<!-- code-scanning-alert: 3 -->"}])
        run(github)
        self.assertEqual([(m, p) for m, p, _ in github.writes], [("PATCH", f"repos/{REPO}/issues/50")])

    def test_pages_are_all_read(self) -> None:
        many = []
        for number in range(1, 151):
            alert = copy.deepcopy(ALERTS[0])
            alert["number"] = number
            many.append(alert)
        github = FakeGitHub(many)
        run(github)
        self.assertEqual(sum(m == "POST" for m, _, _ in github.writes), 150)
        github.writes.clear()
        self.assertEqual(run(github), 0)

    def test_issues_without_the_marker_and_pull_requests_are_left_alone(self) -> None:
        github = FakeGitHub([], issues=[
            {"number": 7, "state": "open", "body": "Mentions code-scanning-alert: 3 in prose"},
            {"number": 8, "state": "open", "body": "<!-- code-scanning-alert: 3 -->", "pull_request": {}},
        ])
        self.assertEqual(run(github), 0)


class Milestone(unittest.TestCase):
    def test_the_lowest_open_version(self) -> None:
        self.assertEqual(alert_mirror.current_milestone(MILESTONES), 2)
        self.assertEqual(alert_mirror.current_milestone([{"number": 4, "title": "v0.10.0"}, {"number": 5, "title": "v0.9.1"}]), 5)
        self.assertIsNone(alert_mirror.current_milestone([{"number": 9, "title": "Someday"}]))

    def test_no_milestone_leaves_it_out(self) -> None:
        github = FakeGitHub(ALERTS[:1])
        original = MILESTONES[:]
        MILESTONES[:] = []
        try:
            run(github)
        finally:
            MILESTONES[:] = original
        self.assertNotIn("milestone", github.writes[0][2])


if __name__ == "__main__":
    unittest.main()
