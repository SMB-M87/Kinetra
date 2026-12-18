"""Tests for two checks of tools/check_docs.py: every YAML file in
.github/ISSUE_TEMPLATE must parse (SMB-M87/Kinetra#389), and every file in
.agents/budget.txt stays within its size limit (SMB-M87/Kinetra#433).

Run: python3 -B -m unittest discover -s tools/tests -p test_check_docs.py
"""

from __future__ import annotations

import contextlib
import io
import os
import subprocess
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


class BudgetEdgesTest(unittest.TestCase):
    """Edges of the budget check that a caller sees: odd input, several problems, and main's exit status."""

    def root_with(self, directory: str, budget: str, files: dict[str, str]) -> Path:
        root = Path(directory)
        for name, text in files.items():
            (root / name).parent.mkdir(parents=True, exist_ok=True)
            (root / name).write_text(text, encoding="utf-8")
        (root / ".agents").mkdir(exist_ok=True)
        (root / ".agents" / "budget.txt").write_text(budget, encoding="utf-8")
        return root

    def test_a_limit_that_is_no_number_is_reported_not_raised(self) -> None:
        # "²" passes str.isdigit() but int() refuses it: the check must report the line, not crash.
        with tempfile.TemporaryDirectory() as directory:
            root = self.root_with(directory, "AGENTS.md \u00b2\n", {"AGENTS.md": "x"})
            problems = cd.budget_problems(root)
        self.assertEqual(len(problems), 1)
        self.assertIn(".agents/budget.txt:1: expected '<path> <limit in bytes>'", problems[0])

    def test_a_directory_named_in_the_budget_counts_as_missing(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.root_with(directory, "docs 10\n", {"docs/page.md": "x"})
            self.assertEqual(cd.budget_problems(root), [".agents/budget.txt:1: missing file docs"])

    def test_every_broken_line_is_reported(self) -> None:
        budget = "A.md 1\nB.md 5\nC.md 1\ngone.md 1\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.root_with(directory, budget, {"A.md": "xx", "B.md": "xx", "C.md": "xx"})
            problems = cd.budget_problems(root)
        self.assertEqual(len(problems), 3)
        self.assertTrue(problems[0].startswith("A.md: 2 bytes, over its budget of 1 (.agents/budget.txt:1)"))
        self.assertTrue(problems[1].startswith("C.md: 2 bytes, over its budget of 1 (.agents/budget.txt:3)"))
        self.assertEqual(problems[2], ".agents/budget.txt:4: missing file gone.md")

    def test_main_exits_1_on_a_page_over_its_budget(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.root_with(directory, "AGENTS.md 4\n", {"AGENTS.md": "# Agents\n"})
            subprocess.run(["git", "-C", str(root), "init", "-q"], check=True)
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                status = cd.main(["check_docs.py", str(root)])
        self.assertEqual(status, 1)
        self.assertIn("AGENTS.md: 9 bytes, over its budget of 4", output.getvalue())

    def test_main_exits_0_when_the_page_fits(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.root_with(directory, "AGENTS.md 9\n", {"AGENTS.md": "# Agents\n"})
            subprocess.run(["git", "-C", str(root), "init", "-q"], check=True)
            with contextlib.redirect_stdout(io.StringIO()):
                status = cd.main(["check_docs.py", str(root)])
        self.assertEqual(status, 0)


if __name__ == "__main__":
    unittest.main()
