"""Tests for tools/usage_ledger.py: parsing, the author filter, the ledger, the differences, the
totals, the limit windows, the ratio and the page; no network.

Run: python3 -B -m unittest discover -s tools/tests -p test_usage_ledger.py
"""

from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import usage_ledger as ul  # noqa: E402

REPO = "SMB-M87/Kinetra"


def post_block(session: str, usd: float, written: int, at: str, role: str = "worker") -> str:
    data = {"kind": "post", "session": session, "role": role, "written": written, "read": written * 100, "usd": usd, "at": at}
    return f"<!-- kinetra-usage {json.dumps(data)} -->"


def limit_block(week: float, at: str, five: float | None = 40) -> str:
    return f"<!-- kinetra-usage {json.dumps({'kind': 'limit', 'week_pct': week, 'five_hour_pct': five, 'at': at})} -->"


def post(url: str, body: str, number: int = 1, association: str = "OWNER", login: str = "someone") -> dict:
    return {"url": url, "repo": REPO, "number": number, "body": body, "association": association, "login": login}


class Parsing(unittest.TestCase):
    def test_post_and_limit_blocks(self):
        body = "text\n" + post_block("s1", 1.5, 1000, "2026-12-09T10:00:00Z") + "\n" + limit_block(92, "2026-12-09T10:05:00Z")
        blocks = ul.parse_blocks(body)
        self.assertEqual([b["kind"] for b in blocks], ["post", "limit"])
        self.assertEqual(blocks[0]["usd"], 1.5)
        self.assertEqual(blocks[1]["week_pct"], 92)

    def test_invalid_blocks_are_skipped(self):
        body = "\n".join([
            "<!-- kinetra-usage {not json} -->",
            '<!-- kinetra-usage {"kind":"post","session":"s","written":1,"read":1,"at":"x"} -->',  # no usd
            '<!-- kinetra-usage {"kind":"limit","at":"x"} -->',  # no week_pct
            '<!-- kinetra-usage {"kind":"other","at":"x"} -->',
            '<!-- kinetra-usage {"kind":"post","session":"s","written":true,"read":1,"usd":1,"at":"x"} -->',
        ])
        self.assertEqual(ul.parse_blocks(body), [])

    def test_blocks_in_code_are_examples(self):
        example = post_block("example", 9.0, 9, "2026-01-01T00:00:00Z")
        body = f"```text\n{example}\n```\nand `{example}` inline\n" + post_block("real", 1.0, 1, "2026-01-01T00:00:00Z")
        self.assertEqual([b["session"] for b in ul.parse_blocks(body)], ["real"])

    def test_unknown_role(self):
        body = '<!-- kinetra-usage {"kind":"post","session":"s","role":"boss","written":1,"read":1,"usd":1,"at":"x"} -->'
        self.assertEqual(ul.parse_blocks(body)[0]["role"], "unknown")

    def test_only_trusted_authors_count(self):
        body = post_block("s", 1.0, 1, "2026-01-01T00:00:00Z")
        self.assertEqual(len(ul.rows_of(post("u", body, association="NONE"))), 0)
        self.assertEqual(len(ul.rows_of(post("u", body, association="CONTRIBUTOR"))), 0)
        self.assertEqual(len(ul.rows_of(post("u", body, association="MEMBER"))), 1)
        self.assertEqual(len(ul.rows_of(post("u", body, association="NONE", login="github-actions[bot]"))), 1)

    def test_closes(self):
        self.assertEqual(ul.closes_of(REPO, "Closes #262 and fixes SMB-M87/Kinetra-Lab#7"),
                         [f"{REPO}#262", "SMB-M87/Kinetra-Lab#7"])


class LedgerFile(unittest.TestCase):
    def test_replace_and_round_trip(self):
        ledger = ul.Ledger()
        two = post_block("a", 1.0, 10, "2026-01-01T00:00:00Z") + post_block("b", 2.0, 20, "2026-01-01T00:00:00Z")
        self.assertEqual(ledger.replace(post("https://x/1", two)), 2)
        self.assertEqual(sorted(ledger.rows), ["https://x/1#0", "https://x/1#1"])
        # The post was edited: its rows are replaced, not added to.
        self.assertEqual(ledger.replace(post("https://x/1", post_block("a", 1.0, 10, "2026-01-01T00:00:00Z"))), 1)
        self.assertEqual(list(ledger.rows), ["https://x/1#0"])
        ledger.meta["milestones"][f"{REPO}#1"] = "v0.3.0"
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "usage/ledger.jsonl"
            ledger.save(path)
            again = ul.Ledger.load(path)
        self.assertEqual(again.rows, ledger.rows)
        self.assertEqual(again.meta["milestones"], {f"{REPO}#1": "v0.3.0"})

    def test_sprint_through_the_closed_issue(self):
        ledger = ul.Ledger()
        ledger.meta["milestones"] = {f"{REPO}#262": "v0.3.0", f"{REPO}#270": None}
        ledger.meta["closes"] = {f"{REPO}#270": [f"{REPO}#262"]}
        self.assertEqual(ledger.sprint(REPO, 262), "v0.3.0")
        self.assertEqual(ledger.sprint(REPO, 270), "v0.3.0")
        self.assertEqual(ledger.sprint(REPO, 1), ul.NO_SPRINT)


def rows(*bodies: tuple[str, int, str]) -> list[dict]:
    ledger = ul.Ledger()
    for i, (body, num, _) in enumerate(bodies):
        ledger.replace(post(f"https://x/{i}", body, number=num))
    return list(ledger.rows.values())


class Deriving(unittest.TestCase):
    def setUp(self):
        self.rows = rows(
            (limit_block(90, "2026-12-09T09:00:00Z"), 1, ""),
            (post_block("orc", 10.0, 6500, "2026-12-09T09:30:00Z", "orchestrator"), 1, ""),
            (post_block("orc", 25.0, 13000, "2026-12-09T10:30:00Z", "orchestrator"), 2, ""),
            # The worker's block, quoted at the merge, and quoted again: costs once.
            (post_block("w1", 5.0, 3250, "2026-12-09T10:40:00Z"), 2, ""),
            (post_block("w1", 5.0, 3250, "2026-12-09T10:45:00Z"), 2, ""),
            (limit_block(92, "2026-12-09T11:00:00Z"), 1, ""),
            (post_block("orc", 30.0, 16250, "2026-12-09T11:30:00Z", "orchestrator"), 1, ""),
            (limit_block(3, "2026-12-09T12:00:00Z"), 1, ""),  # weekly reset
        )
        self.costs = ul.post_costs(self.rows)

    def test_post_costs_are_differences(self):
        by = [(r["session"], r["cost"]["usd"]) for r in self.costs]
        self.assertEqual(by, [("orc", 10.0), ("orc", 15.0), ("w1", 5.0), ("w1", 0.0), ("orc", 5.0)])

    def test_totals_per_place_and_session(self):
        per = ul.totals(self.costs, lambda r: r["number"])
        self.assertEqual(per[1]["usd"], 15.0)
        self.assertEqual(per[2]["usd"], 20.0)
        s = ul.sessions(self.costs)
        self.assertEqual(s["orc"]["usd"], 30.0)
        self.assertEqual(s["w1"]["role"], "worker")
        self.assertEqual(s["w1"]["where"], {f"{REPO}#2"})

    def test_windows(self):
        spans = ul.windows(self.rows, self.costs)
        self.assertEqual(len(spans), 2)
        self.assertEqual((spans[0]["week"], spans[0]["usd"], spans[0]["reset"]), (2, 30.0, False))
        self.assertTrue(spans[1]["reset"])

    def test_ratio_needs_enough_points(self):
        spans = ul.windows(self.rows, self.costs)
        self.assertIsNone(ul.ratio(3, spans))
        fit = ul.ratio(ul.MIN_POINTS, spans)
        self.assertAlmostEqual(fit["per_usd"], 2 / 30)
        # 30 dollars bought 6500 + 6500 + 3250 tokens = 25 pages, for 2%.
        self.assertAlmostEqual(fit["per_100_pages"], 2 / 25 * 100)
        self.assertEqual(fit["windows"], 1)


class Page(unittest.TestCase):
    def ledger(self, points: int) -> ul.Ledger:
        ledger = ul.Ledger()
        ledger.meta["milestones"] = {f"{REPO}#2": "v0.3.0"}
        for i in range(points):
            ledger.replace(post(f"https://x/l{i}", limit_block(10 + 2 * i, f"2026-12-09T{10 + i:02}:00:00Z")))
            ledger.replace(post(f"https://x/p{i}", post_block("w1", 10.0 * (i + 1), 650 * (i + 1), f"2026-12-09T{10 + i:02}:30:00Z"), number=2))
        return ledger

    def test_too_few_points(self):
        page = ul.render(self.ledger(2))
        self.assertIn("Too few points for a ratio yet", page)
        self.assertIn("xychart-beta", page)
        self.assertIn("| v0.3.0 | $20.00 |", page)
        self.assertIn("`w1`", page)

    def test_ratio_shown(self):
        page = ul.render(self.ledger(ul.MIN_POINTS))
        self.assertIn("1% of the weekly limit ≈ $5.00", page)
        self.assertIn(f"between {ul.MIN_POINTS} limit points", page)
        self.assertIn('line [10, 12, 14, 16, 18]', page)

    def test_empty(self):
        page = ul.render(ul.Ledger())
        self.assertIn("None yet", page)
        self.assertTrue(page.startswith("# Usage\n"))


if __name__ == "__main__":
    unittest.main()
