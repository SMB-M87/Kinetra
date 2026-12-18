from __future__ import annotations

import contextlib
import importlib.util
import io
import sys
import tempfile
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "make_cards.py"
spec = importlib.util.spec_from_file_location("make_cards", TOOL)
make_cards = importlib.util.module_from_spec(spec)
sys.modules["make_cards"] = make_cards
spec.loader.exec_module(make_cards)

sys.path.insert(0, str(TOOL.parent))
import check_comments  # noqa: E402

VELOCITY = """# Demo

## Layers

```card id=demo.layer.velocity
title: Velocity
what: Where each agent goes, and how fast.
why: The arrow's length is its share of MAX SPEED.
try: Turn on FORCES and see which push wins.
```
"""


def block(card_id: str = "demo.layer.velocity", **fields: str) -> str:
    values = {"title": "Velocity", "what": "Where it goes.", "why": "Its speed.", "try": "Look."}
    values.update(fields)
    lines = [f"{key}: {value}" for key, value in values.items() if value is not None]
    return "\n".join([f"```card id={card_id}", *lines, "```", ""])


class ParseTests(unittest.TestCase):
    def test_a_block_becomes_a_card_with_its_source_heading(self):
        (card,) = make_cards.cards_in(VELOCITY, "labs/demo/README.md")
        self.assertEqual(card.id, "demo.layer.velocity")
        self.assertEqual(card.title, "Velocity")
        self.assertEqual(card.try_this, "Turn on FORCES and see which push wins.")
        self.assertEqual(card.source, "labs/demo/README.md#layers")

    def test_a_repeated_heading_gets_githubs_numbered_anchor(self):
        text = "## Layers\n\n## `Layers`\n\n" + block()
        (card,) = make_cards.cards_in(text, "a.md")
        self.assertEqual(card.source, "a.md#layers-1")

    def test_a_card_block_inside_another_fence_is_an_example(self):
        text = "````markdown\n" + block() + "````\n"
        self.assertEqual(make_cards.cards_in(text, "a.md"), [])

    def test_other_fences_are_ignored(self):
        text = "```cpp\ntitle: not a card\n```\n"
        self.assertEqual(make_cards.cards_in(text, "a.md"), [])

    def test_a_fence_named_like_card_is_not_a_card(self):
        for info in ("cards", "cardano id=x"):
            with self.subTest(info=info):
                self.assertEqual(make_cards.cards_in(f"```{info}\nanything\n```\n", "a.md"), [])
        self.assertEqual(make_cards.cards_in("```cards\nnever closed\n", "a.md"), [])

    def test_a_missing_field_is_refused(self):
        with self.assertRaisesRegex(make_cards.CardError, r"a\.md:1: .* lacks why"):
            make_cards.cards_in(block(why=None), "a.md")

    def test_an_empty_or_unknown_or_repeated_field_is_refused(self):
        for text, message in (
            (block(why=""), "empty 'why'"),
            (block().replace("try:", "tip:"), "not one of"),
            (block().replace("try: Look.", "try: Look.\ntry: Again."), "'try' twice"),
        ):
            with self.subTest(message=message):
                with self.assertRaisesRegex(make_cards.CardError, message):
                    make_cards.cards_in(text, "a.md")

    def test_a_field_over_its_length_is_refused(self):
        make_cards.cards_in(block(title="x" * 40), "a.md")
        with self.assertRaisesRegex(make_cards.CardError, "41 characters, at most 40"):
            make_cards.cards_in(block(title="x" * 41), "a.md")

    def test_an_id_must_have_three_lowercase_parts(self):
        for bad in ("demo.velocity", "Demo.layer.velocity", "demo.layer.velocity.x"):
            with self.subTest(id=bad):
                with self.assertRaisesRegex(make_cards.CardError, "not <lab>.<kind>.<name>"):
                    make_cards.cards_in(block(card_id=bad), "a.md")

    def test_an_unclosed_card_block_is_refused(self):
        with self.assertRaisesRegex(make_cards.CardError, "never closed"):
            make_cards.cards_in(block().rstrip("`\n"), "a.md")


class OutputTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name)
        self.cards = self.root / "tools" / "cards"
        self.cards.mkdir(parents=True)
        (self.cards / "a.md").write_text(VELOCITY, encoding="utf-8")
        (self.cards / "b.md").write_text(
            "## Obstacles\n\n" + block("demo.kind.obstacle", title="Obstacle — wall"), encoding="utf-8"
        )

    def tearDown(self):
        self.directory.cleanup()

    def run_tool(self, *arguments: str) -> int:
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            return make_cards.main(["--root", str(self.root), "--out", "cards.h", *arguments])

    def test_a_duplicate_id_across_pages_is_refused(self):
        (self.cards / "c.md").write_text(block(), encoding="utf-8")
        with self.assertRaisesRegex(make_cards.CardError, r"tools/cards/c\.md:1: .*already used at tools/cards/a\.md:5"):
            make_cards.collect(self.root, [self.root])

    def test_cards_are_sorted_by_id_and_escaped_as_ascii(self):
        self.assertEqual(self.run_tool(), 0)
        text = (self.root / "cards.h").read_text(encoding="utf-8")
        self.assertLess(text.index("demo.kind.obstacle"), text.index("demo.layer.velocity"))
        self.assertIn('"Obstacle \\342\\200\\224 wall"', text)
        self.assertIn('"The arrow\'s length is its share of MAX SPEED."', text)
        self.assertTrue(text.isascii())

    def test_the_header_holds_no_comment(self):
        self.assertEqual(self.run_tool(), 0)
        text = (self.root / "cards.h").read_text(encoding="utf-8")
        self.assertEqual(check_comments.comments_in("include/x/cards.h", text), [])
        self.assertTrue(text.endswith("}\n\n}\n"))

    def test_a_rerun_writes_the_same_bytes_and_check_passes(self):
        self.run_tool()
        first = (self.root / "cards.h").read_bytes()
        self.run_tool()
        self.assertEqual((self.root / "cards.h").read_bytes(), first)
        self.assertEqual(self.run_tool("--check"), 0)

    def test_check_fails_on_a_stale_or_missing_file(self):
        self.assertEqual(self.run_tool("--check"), 1)
        self.run_tool()
        (self.cards / "a.md").write_text(VELOCITY.replace("Velocity", "Speed"), encoding="utf-8")
        self.assertEqual(self.run_tool("--check"), 1)

    def test_a_broken_block_fails_the_run_without_writing(self):
        (self.cards / "c.md").write_text(block("demo.kind.other", what=None), encoding="utf-8")
        self.assertEqual(self.run_tool(), 1)
        self.assertFalse((self.root / "cards.h").exists())

    def test_a_page_outside_the_root_is_refused_with_a_message(self):
        with tempfile.TemporaryDirectory() as other:
            page = Path(other) / "x.md"
            page.write_text(block(), encoding="utf-8")
            with self.assertRaisesRegex(make_cards.CardError, "outside the root"):
                make_cards.collect(self.root, [page])

    def test_build_and_hidden_directories_are_skipped(self):
        for name in ("build-dev", ".git", "external"):
            (self.root / name).mkdir()
            (self.root / name / "x.md").write_text(block("demo.kind.skipped"), encoding="utf-8")
        ids = [card.id for card in make_cards.collect(self.root, [self.root])]
        self.assertEqual(ids, ["demo.kind.obstacle", "demo.layer.velocity"])


    def test_by_default_only_the_cards_directory_is_read(self):
        (self.root / "docs").mkdir()
        (self.root / "docs" / "guide.md").write_text(block("demo.kind.explained"), encoding="utf-8")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(self.run_tool(), 0)
        text = (self.root / "cards.h").read_text(encoding="utf-8")
        self.assertNotIn("demo.kind.explained", text)
        self.assertIn('"tools/cards/a.md#layers"', text)


class RepositoryTests(unittest.TestCase):
    def test_kinetras_committed_cards_are_current(self):
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(make_cards.main(["--check"]), 0)


if __name__ == "__main__":
    unittest.main()
