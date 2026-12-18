"""Tests for two checks of tools/check_docs.py: every YAML file in
.github/ISSUE_TEMPLATE must parse (SMB-M87/Kinetra#389), and every file in
.agents/budget.txt stays within its size limit (SMB-M87/Kinetra#433).

Run: python3 -B -m unittest discover -s tools/tests -p test_check_docs.py
"""

from __future__ import annotations

import os
import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import check_docs as cd  # noqa: E402

try:
    import yaml  # noqa: F401

    HAVE_YAML = True
except ImportError:
    HAVE_YAML = False


def write_forms(root: Path, forms: dict[str, str]) -> None:
    folder = root / ".github" / "ISSUE_TEMPLATE"
    folder.mkdir(parents=True)
    for name, text in forms.items():
        (folder / name).write_text(text, encoding="utf-8")


@unittest.skipUnless(HAVE_YAML, "PyYAML is missing")
class FormProblemsTest(unittest.TestCase):
    def check(self, forms: dict[str, str]) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            write_forms(root, forms)
            return cd.form_problems(root)

    def test_unquoted_colon_fails(self) -> None:
        problems = self.check({"brief.yml": "name: Brief\ndescription: One task: one pull request.\n"})
        self.assertEqual(len(problems), 1)
        self.assertIn(".github/ISSUE_TEMPLATE/brief.yml:2: not valid YAML", problems[0])

    def test_quoted_colon_passes(self) -> None:
        self.assertEqual(self.check({"brief.yaml": 'name: Brief\ndescription: "One task: one pull request."\n'}), [])

    def test_non_utf8_is_reported(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            write_forms(root, {})
            (root / ".github" / "ISSUE_TEMPLATE" / "latin.yml").write_bytes(b"name: caf\xe9\n")
            problems = cd.form_problems(root)
        self.assertEqual(len(problems), 1)
        self.assertIn("latin.yml: not UTF-8", problems[0])

    def test_other_files_are_ignored(self) -> None:
        self.assertEqual(self.check({"notes.txt": "a: b: c\n"}), [])

    def test_repository_forms_parse(self) -> None:
        self.assertEqual(cd.form_problems(Path(__file__).resolve().parents[2]), [])


class MissingYamlTest(unittest.TestCase):
    def run_without_yaml(self, ci: bool) -> list[str]:
        environment = {"CI": "true"} if ci else {}
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            write_forms(root, {"brief.yml": "name: Brief\n"})
            with (
                unittest.mock.patch.dict(sys.modules, {"yaml": None}),
                unittest.mock.patch.dict(os.environ, environment, clear=True),
                unittest.mock.patch("sys.stderr"),
            ):
                return cd.form_problems(root)

    def test_skipped_locally(self) -> None:
        self.assertEqual(self.run_without_yaml(ci=False), [])

    def test_fails_under_ci(self) -> None:
        self.assertEqual(len(self.run_without_yaml(ci=True)), 1)


if __name__ == "__main__":
    unittest.main()


class BudgetProblemsTest(unittest.TestCase):
    """The size budget of the mandatory reading in .agents/budget.txt (SMB-M87/Kinetra#433)."""

    def check(self, budget: str | None, files: dict[str, str]) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for name, text in files.items():
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_text(text, encoding="utf-8")
            if budget is not None:
                (root / ".agents").mkdir(exist_ok=True)
                (root / ".agents" / "budget.txt").write_text(budget, encoding="utf-8")
            return cd.budget_problems(root)

    def test_without_budget_file_nothing_is_checked(self) -> None:
        self.assertEqual(self.check(None, {"AGENTS.md": "x" * 9000}), [])

    def test_at_the_limit_passes(self) -> None:
        self.assertEqual(self.check("AGENTS.md 100\n", {"AGENTS.md": "x" * 100}), [])

    def test_one_byte_over_fails(self) -> None:
        problems = self.check("# comment\n\nAGENTS.md 100  # the kernel\n", {"AGENTS.md": "x" * 101})
        self.assertEqual(len(problems), 1)
        self.assertIn("AGENTS.md: 101 bytes, over its budget of 100 (.agents/budget.txt:3)", problems[0])

    def test_size_counts_bytes_not_characters(self) -> None:
        self.assertEqual(len(self.check("AGENTS.md 4\n", {"AGENTS.md": "ëë·"})), 1)

    def test_missing_file_fails(self) -> None:
        problems = self.check("skills/gone.md 10\n", {})
        self.assertEqual(problems, [".agents/budget.txt:1: missing file skills/gone.md"])

    def test_malformed_line_fails(self) -> None:
        problems = self.check("AGENTS.md six-kilobytes\nREADME.md\n", {"AGENTS.md": "", "README.md": ""})
        self.assertEqual(len(problems), 2)
        self.assertTrue(all("expected '<path> <limit in bytes>'" in p for p in problems))

    def test_repository_budget_holds(self) -> None:
        root = Path(__file__).resolve().parents[2]
        self.assertTrue((root / cd.BUDGET).is_file(), "Kinetra keeps a budget")
        self.assertEqual(cd.budget_problems(root), [])
