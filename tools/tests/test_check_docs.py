from __future__ import annotations

import contextlib
import io
import os
import re
import subprocess
import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import check_docs as cd  # noqa: E402

REPOSITORY_ROOT = Path(__file__).resolve().parents[2]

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
    def root_with(self, directory: str, budget: str, files: dict[str, str]) -> Path:
        root = Path(directory)
        for name, text in files.items():
            (root / name).parent.mkdir(parents=True, exist_ok=True)
            (root / name).write_text(text, encoding="utf-8")
        (root / ".agents").mkdir(exist_ok=True)
        (root / ".agents" / "budget.txt").write_text(budget, encoding="utf-8")
        return root

    def test_a_limit_that_is_no_number_is_reported_not_raised(self) -> None:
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
            with contextlib.redirect_stdout(output), contextlib.redirect_stderr(io.StringIO()):
                status = cd.main(["check_docs.py", str(root)])
        self.assertEqual(status, 1)
        self.assertIn("AGENTS.md: 9 bytes, over its budget of 4", output.getvalue())

    def test_main_exits_0_when_the_page_fits(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.root_with(directory, "AGENTS.md 9\n", {"AGENTS.md": "# Agents\n"})
            subprocess.run(["git", "-C", str(root), "init", "-q"], check=True)
            with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
                status = cd.main(["check_docs.py", str(root)])
        self.assertEqual(status, 0)


def write_pages(root: Path, pages: dict[str, str]) -> Path:
    for name, text in pages.items():
        (root / name).parent.mkdir(parents=True, exist_ok=True)
        (root / name).write_text(text, encoding="utf-8")
    return root


GOOD_WIKI = {
    "Home.md": "# Home\n\nSee [navigation](Engine-navigation#how-it-works) and [here](#home).\n",
    "Engine-navigation.md": (
        "# Engine navigation\n\n## How it works\n\n"
        "Code: [grid](https://github.com/SMB-M87/Kinetra/blob/main/AGENTS.md#rules), "
        "[home](https://github.com/SMB-M87/Kinetra/wiki/Home), [web](https://example.com/x).\n"
        "```\n[not a link](Gone)\n```\n"
    ),
    "_Sidebar.md": "- [Home](Home)\n- [Navigation](Engine-navigation)\n",
}


class WikiProblemsTest(unittest.TestCase):
    def check(self, changes: dict[str, str]) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, **changes})
            return cd.wiki_problems(root)

    def test_a_good_wiki_passes(self) -> None:
        self.assertEqual(self.check({}), [])

    def test_the_raw_comments_are_not_checked_as_pages(self) -> None:
        raw = "# Comments of src/a.cpp\n\n## Line 1\n\n[x](Gone)\n"
        self.assertEqual(self.check({"raw/comments/src/a.cpp.md": raw, "raw/names.md": "[y](Missing)\n"}), [])

    def test_a_broken_wiki_link_fails(self) -> None:
        problems = self.check({"Home.md": "# Home\n\n[x](Engine-navigaton) [y](Engine-navigation#gone)\n"})
        self.assertEqual(
            problems, ["Home.md:3: no page Engine-navigaton", "Home.md:3: no heading #gone in Engine-navigation"]
        )

    def test_a_wiki_url_to_a_missing_page_fails(self) -> None:
        problems = self.check({"Home.md": "# Home\n[x](https://github.com/SMB-M87/Kinetra/wiki/Nowhere)\n"})
        self.assertEqual(problems, ["Home.md:2: no page Nowhere"])

    def test_a_missing_title_fails_but_the_sidebar_needs_none(self) -> None:
        problems = self.check({"Home.md": "## Only a section\n"})
        self.assertEqual(problems, ["Home.md: no '# ' title"])

    def test_a_title_inside_code_does_not_count(self) -> None:
        self.assertEqual(self.check({"Home.md": "```\n# Home\n```\n"}), ["Home.md: no '# ' title"])

    def test_a_duplicate_page_name_ignoring_case_fails(self) -> None:
        problems = self.check({"Section/home.md": "# Home again\n"})
        self.assertEqual(len(problems), 1)
        self.assertIn("page name home is already used by Home.md", problems[0])

    def test_a_blob_main_link_to_a_missing_file_fails(self) -> None:
        link = "https://github.com/SMB-M87/Kinetra/blob/main/tools/gone.py"
        problems = self.check({"Home.md": f"# Home\n\n[gone]({link})\n"})
        self.assertEqual(problems, ["Home.md:3: no file tools/gone.py on main"])

    def test_pages_published_from_main_and_record_pages_count(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            main = write_pages(Path(directory) / "main", {"README.md": "# Kinetra\n\n## Build\n", "AGENTS.md": "# Agents\n", "docs/a.md": "# A\n"})
            subprocess.run(["git", "-C", str(main), "init", "-q"], check=True)
            subprocess.run(["git", "-C", str(main), "add", "-A"], check=True)
            wiki = write_pages(
                Path(directory) / "wiki",
                {
                    **GOOD_WIKI,
                    "Home.md": "# Home\n\n[o](Project-overview#build) [x](Project-overview#gone) [a](A)\n"
                    "[d](https://github.com/SMB-M87/Kinetra/wiki/2000-01-01-a-design) [u](https://github.com/SMB-M87/Kinetra/wiki/Usage)\n",
                },
            )
            problems = cd.wiki_problems(wiki, main)
        self.assertEqual(problems, ["Home.md:3: no heading #gone in Project-overview", "Home.md:3: no page A"])

    def test_main_exits_1_on_a_broken_wiki_and_2_without_a_directory(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, "Home.md": "# Home\n[x](Gone)\n"})
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(cd.main(["check_docs.py", "--wiki", str(root)]), 1)
            self.assertIn("Home.md:2: no page Gone", output.getvalue())
            with contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(cd.main(["check_docs.py", "--wiki", str(root / "missing")]), 2)


class WikiUrlProblemsTest(unittest.TestCase):
    def git(self, root: Path, *arguments: str) -> None:
        subprocess.run(["git", "-C", str(root), *arguments], check=True, capture_output=True)

    def repository(self, directory: str, readme: str) -> Path:
        root = write_pages(Path(directory), {"README.md": readme})
        self.git(root, "init", "-q")
        return root

    def test_a_link_to_a_missing_page_or_heading_fails_and_an_existing_one_passes(self) -> None:
        readme = (
            "# Kinetra\n\n[ok](https://github.com/SMB-M87/Kinetra/wiki/engine-navigation#how)\n"
            "[gone](https://github.com/SMB-M87/Kinetra/wiki/Gone)\n[root](https://github.com/SMB-M87/Kinetra/wiki)\n"
            "[heading](https://github.com/SMB-M87/Kinetra/wiki/Home#nowhere)\n"
        )
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(directory, readme)
            wiki = write_pages(
                Path(directory) / "wiki", {"Home.md": "# Home\n", "Engine-navigation.md": "# E\n\n## How\n"}
            )
            problems = cd.wiki_url_problems(root, cd.page_files(wiki))
        self.assertEqual(
            problems, ["README.md:4: no page Gone on the wiki branch", "README.md:6: no heading #nowhere in Home"]
        )

    def test_without_the_ref_the_check_is_skipped(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(directory, "# K\n[gone](https://github.com/SMB-M87/Kinetra/wiki/Gone)\n")
            self.assertIsNone(cd.docs_tree(root, Path(directory) / "out"))
            self.assertEqual(cd.wiki_url_problems(root, None), [])

    def test_the_pages_come_from_the_docs_branch_of_origin(self) -> None:
        import wiki_publish

        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(directory, "# K\n")
            write_pages(root, {"Home.md": "# Home\n", "Section/Engine-navigation.md": "# E\n", "a.png": ""})
            self.git(root, "add", "-A")
            self.git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "pages")
            self.git(root, "update-ref", f"refs/remotes/origin/{wiki_publish.DOCS_BRANCH}", "HEAD")
            out = Path(directory) / "out"
            out.mkdir()
            wiki = cd.docs_tree(root, out)
            self.assertEqual(set(cd.page_files(wiki)), {"readme", "home", "engine-navigation"})


class WikiContractTest(unittest.TestCase):
    def check(self, changes: dict[str, str]) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, **changes})
            return cd.wiki_problems(root)

    def test_a_missing_heading_on_the_same_page_fails(self) -> None:
        self.assertEqual(self.check({"Home.md": "# Home\n\n[x](#nowhere)\n"}), ["Home.md:3: no heading #nowhere in "])

    def test_a_page_in_a_folder_is_a_page_and_a_hidden_folder_holds_none(self) -> None:
        problems = self.check(
            {
                "Guides/Deep.md": "# Deep\n\n## Part\n",
                ".github/Hidden.md": "no title here\n",
                "Home.md": "# Home\n\n[d](deep#part) [h](Hidden)\n",
            }
        )
        self.assertEqual(problems, ["Home.md:3: no page Hidden"])

    def test_links_in_inline_code_are_not_checked(self) -> None:
        self.assertEqual(self.check({"Home.md": "# Home\n\nWrite `[x](Gone)` for a link.\n"}), [])

    def test_a_wiki_url_on_main_skips_code_special_addresses_and_other_wikis(self) -> None:
        readme = (
            "# K\n\n`[c](https://github.com/SMB-M87/Kinetra/wiki/Gone1)`\n"
            "```\n[f](https://github.com/SMB-M87/Kinetra/wiki/Gone2)\n```\n"
            "[h](https://github.com/SMB-M87/Kinetra/wiki/_history) "
            "[l](https://github.com/SMB-M87/Kinetra-Lab/wiki/Gone3) "
            "[u](https://github.com/SMB-M87/Kinetra/wiki/Usage) "
            "[d](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) "
            "[s](https://github.com/SMB-M87/Kinetra/wiki/Project-overview) "
            "[n](https://github.com/SMB-M87/Kinetra/wiki/HOME#x)\n"
            "[g](https://github.com/SMB-M87/Kinetra/wiki/Gone4)\n"
        )
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {"README.md": readme})
            subprocess.run(["git", "-C", str(root), "init", "-q"], check=True)
            subprocess.run(["git", "-C", str(root), "add", "-A"], check=True)
            wiki = write_pages(Path(directory) / "wiki", {"Home.md": "# Home\n\n## X\n"})
            problems = cd.wiki_url_problems(root, cd.page_files(wiki))
        self.assertEqual(problems, ["README.md:8: no page Gone4 on the wiki branch"])

    def test_main_runs_the_wiki_url_check_when_the_ref_exists(self) -> None:
        import wiki_publish

        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {"README.md": "# K\n\n[g](https://github.com/SMB-M87/Kinetra/wiki/Gone)\n"})
            git = ["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@t"]
            subprocess.run([*git, "init", "-q"], check=True)
            subprocess.run([*git, "add", "-A"], check=True)
            subprocess.run([*git, "commit", "-q", "-m", "main"], check=True)
            subprocess.run([*git, "update-ref", f"refs/remotes/origin/{wiki_publish.DOCS_BRANCH}", "HEAD"], check=True)
            output = io.StringIO()
            with contextlib.redirect_stdout(output), contextlib.redirect_stderr(io.StringIO()):
                status = cd.main(["check_docs.py", str(root)])
        self.assertEqual(status, 1)
        self.assertIn("README.md:3: no page Gone on the wiki branch", output.getvalue())


class WikiBothWaysTest(unittest.TestCase):
    def main_repository(self, directory: str, files: dict[str, str]) -> Path:
        root = write_pages(Path(directory) / "main", files)
        git = ["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@t"]
        subprocess.run([*git, "init", "-q"], check=True)
        subprocess.run([*git, "add", "-A"], check=True)
        subprocess.run([*git, "commit", "-q", "-m", "main"], check=True)
        return root

    def run_main(self, arguments: list[str], ci: str | None = None, own: Path | None = None) -> tuple[int, str]:
        output = io.StringIO()
        environment = {key: value for key, value in os.environ.items() if key != "CI"}
        if ci is not None:
            environment["CI"] = ci
        with contextlib.ExitStack() as stack:
            stack.enter_context(unittest.mock.patch.dict(os.environ, environment, clear=True))
            if own is not None:
                stack.enter_context(unittest.mock.patch.object(cd, "REPOSITORY", own))
            stack.enter_context(contextlib.redirect_stdout(output))
            stack.enter_context(contextlib.redirect_stderr(io.StringIO()))
            status = cd.main(["check_docs.py", *arguments])
        return status, output.getvalue()

    def test_pages_from_a_directory_check_main_wiki_urls(self) -> None:
        readme = "# K\n\n[a](https://github.com/SMB-M87/Kinetra/wiki/Renamed#part)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.main_repository(directory, {"README.md": readme})
            pages = write_pages(Path(directory) / "pages", {"Renamed.md": "# R\n\n## Part\n"})
            self.assertEqual(self.run_main(["--pages", str(pages), str(root)])[0], 0)
            (pages / "Renamed.md").rename(pages / "New-name.md")
            status, output = self.run_main(["--pages", str(pages), str(root)])
        self.assertEqual(status, 1)
        self.assertIn("README.md:3: no page Renamed on the wiki branch", output)

    def test_pages_option_needs_a_directory(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            self.assertEqual(self.run_main(["--pages", str(Path(directory) / "missing")])[0], 2)

    def test_a_page_linking_a_file_main_removes_fails_on_main(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.main_repository(directory, {"README.md": "# K\n"})
            pages = write_pages(
                Path(directory) / "pages",
                {"Home.md": "# Home\n\n[x](https://github.com/SMB-M87/Kinetra/blob/main/gone.txt)\n"},
            )
            status, output = self.run_main(["--pages", str(pages), str(root)], own=root)
        self.assertEqual(status, 1)
        self.assertIn(f"{pages}: Home.md:3: no file gone.txt on main", output)

    def test_without_the_ref_ci_fails_and_a_developer_is_told(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.main_repository(directory, {"README.md": "# K\n"})
            self.assertEqual(self.run_main([str(root)], own=root)[0], 0)
            status, output = self.run_main([str(root)], ci="true", own=root)
            self.assertEqual(status, 1)
            self.assertIn("so the wiki checks cannot run", output)
            self.assertEqual(self.run_main([str(root)], ci="true")[0], 0)

    def test_with_the_ref_ci_checks_the_wiki_branch_against_main(self) -> None:
        import wiki_publish

        with tempfile.TemporaryDirectory() as directory:
            home = "# Home\n\n[x](https://github.com/SMB-M87/Kinetra/blob/main/gone.txt)\n"
            root = self.main_repository(directory, {"README.md": "# K\n", "Home.md": home})
            ref = f"refs/remotes/origin/{wiki_publish.DOCS_BRANCH}"
            subprocess.run(["git", "-C", str(root), "update-ref", ref, "HEAD"], check=True)
            status, output = self.run_main([str(root)], ci="true", own=root)
        self.assertEqual(status, 1)
        self.assertIn(f"origin/{wiki_publish.DOCS_BRANCH}: Home.md:3: no file gone.txt on main", output)

LAB = "https://github.com/SMB-M87/Kinetra-Lab/"
KINETRA = "https://github.com/SMB-M87/Kinetra/"
STUB = "# Architecture\n\nThis page moved to [Engine-architecture](Engine-architecture).\n\n## Part\n"


class RepositoryTest(unittest.TestCase):
    def lab(self, directory: str, files: dict[str, str]) -> Path:
        root = write_pages(Path(directory) / "lab", files)
        git = ["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@t"]
        subprocess.run([*git, "init", "-q"], check=True)
        subprocess.run([*git, "remote", "add", "origin", "https://github.com/SMB-M87/kinetra-lab.git"], check=True)
        subprocess.run([*git, "add", "-A"], check=True)
        subprocess.run([*git, "commit", "-q", "-m", "main"], check=True)
        return root

    def kinetra_pages(self, directory: str) -> Path:
        return write_pages(
            Path(directory) / "kinetra",
            {"Home.md": "# Home\n\n## Part\n", "moved/Architecture.md": STUB, "engine/Engine-architecture.md": "# E\n"},
        )

    def run_main(self, arguments: list[str]) -> tuple[int, str]:
        output = io.StringIO()
        environment = {key: value for key, value in os.environ.items() if key != "CI"}
        with contextlib.ExitStack() as stack:
            stack.enter_context(unittest.mock.patch.dict(os.environ, environment, clear=True))
            stack.enter_context(contextlib.redirect_stdout(output))
            stack.enter_context(contextlib.redirect_stderr(output))
            status = cd.main(["check_docs.py", *arguments])
        return status, output.getvalue()

    def test_the_pages_that_stay_on_main_follow_the_repository(self) -> None:
        files = {"README.md": "# Lab\n", "docs/releases/v1.md": "# V1\n", "docs/guide.md": "# Guide\n", "tools/README.md": "# Tools\n"}
        with tempfile.TemporaryDirectory() as directory:
            lab = self.lab(directory, files)
            self.assertEqual(sorted(cd.main_pages(lab)), ["project-overview", "releases-v1"])
            kinetra = write_pages(Path(directory) / "kinetra", files)
            subprocess.run(["git", "-C", str(kinetra), "init", "-q"], check=True)
            subprocess.run(["git", "-C", str(kinetra), "add", "-A"], check=True)
            self.assertEqual(sorted(cd.main_pages(kinetra)), ["project-overview"])

    def test_the_url_comes_from_any_form_of_origin(self) -> None:
        for remote in (
            "https://github.com/SMB-M87/Kinetra-Lab.git",
            "git@github.com:SMB-M87/Kinetra-Lab.git",
            "https://github.com/SMB-M87/Kinetra-Lab.wiki.git\n",
            "http://proxy@127.0.0.1:9/git/SMB-M87/Kinetra-Lab/",
            "ssh://git@github.com/SMB-M87/Kinetra-Lab.git",
            "git@GitHub.com:SMB-M87/Kinetra-Lab",
        ):
            self.assertEqual(cd.github_url(remote), LAB)
        self.assertIsNone(cd.github_url("nothing"))

    def test_an_origin_on_another_host_or_on_disk_names_no_github_repository(self) -> None:
        for remote in (
            "https://gitlab.com/a/b.git",
            "git@gitlab.com:a/b.git",
            "https://github.com.evil.example/a/b",
            "http://127.0.0.1:9/other/a/b",
            "https://github.com/a/b/c",
            "/home/user/Kinetra-Lab/external/Kinetra",
            "../Kinetra",
            "file:///home/user/Kinetra",
            "C:\\work\\a\\b",
        ):
            self.assertIsNone(cd.github_url(remote), remote)

    def test_a_local_clone_names_the_repository_of_its_own_origin(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            source = base / "lab"
            subprocess.run(["git", "init", "-q", str(source)], check=True)
            subprocess.run(["git", "-C", str(source), "remote", "add", "origin", LAB], check=True)
            for name, remote in (("absolute", str(source)), ("relative", "../lab"), ("file", source.as_uri())):
                clone = base / name
                subprocess.run(["git", "init", "-q", str(clone)], check=True)
                subprocess.run(["git", "-C", str(clone), "remote", "add", "origin", remote], check=True)
                self.assertEqual(cd.repository_url(clone), LAB, name)

    def test_a_malformed_origin_names_no_github_repository(self) -> None:
        self.assertIsNone(cd.github_url("https://[github.com/a/b"))

    def test_a_local_clone_of_a_git_directory_follows_its_work_tree(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            source = base / "lab"
            subprocess.run(["git", "init", "-q", str(source)], check=True)
            subprocess.run(["git", "-C", str(source), "remote", "add", "origin", LAB], check=True)
            clone = base / "clone"
            subprocess.run(["git", "init", "-q", str(clone)], check=True)
            subprocess.run(["git", "-C", str(clone), "remote", "add", "origin", str(source / ".git")], check=True)
            self.assertEqual(cd.repository_url(clone), LAB)

    def test_a_malformed_file_origin_is_unparsed(self) -> None:
        self.assertIsNone(cd.local_path("file://[host/x", Path("/")))
        with tempfile.TemporaryDirectory() as directory:
            clone = Path(directory) / "clone"
            subprocess.run(["git", "init", "-q", str(clone)], check=True)
            subprocess.run(["git", "-C", str(clone), "remote", "add", "origin", "file://[host/x"], check=True)
            with self.assertRaises(cd.UnparsedOrigin):
                cd.repository_url(clone)

    def test_a_local_clone_of_a_bare_repository_named_git_follows_it(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            parent = base / "holder"
            parent.mkdir()
            bare = parent / ".git"
            subprocess.run(["git", "init", "-q", "--bare", str(bare)], check=True)
            subprocess.run(["git", "-C", str(bare), "remote", "add", "origin", LAB], check=True)
            clone = base / "clone"
            subprocess.run(["git", "init", "-q", str(clone)], check=True)
            subprocess.run(["git", "-C", str(clone), "remote", "add", "origin", str(bare)], check=True)
            self.assertEqual(cd.repository_url(clone), LAB)

    def test_a_local_clone_whose_source_names_no_github_repository_is_unparsed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            for name, remote in (("plain", None), ("gitlab", "https://gitlab.com/a/b.git"), ("loop", "../loop")):
                subprocess.run(["git", "init", "-q", str(base / name)], check=True)
                if remote is not None:
                    subprocess.run(["git", "-C", str(base / name), "remote", "add", "origin", remote], check=True)
            for source in ("plain", "gitlab", "loop", "missing"):
                clone = base / f"clone-{source}"
                subprocess.run(["git", "init", "-q", str(clone)], check=True)
                subprocess.run(["git", "-C", str(clone), "remote", "add", "origin", f"../{source}"], check=True)
                with self.assertRaises(cd.UnparsedOrigin, msg=source):
                    cd.repository_url(clone)

    def test_without_origin_the_repository_is_kinetra(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            subprocess.run(["git", "-C", directory, "init", "-q"], check=True)
            self.assertEqual(cd.repository_url(Path(directory)), cd.GITHUB)

    def test_a_lab_page_tree_checks_lab_blob_links_and_leaves_kinetra_wiki_links_alone(self) -> None:
        home = (
            f"# Home\n\n[a]({LAB}blob/main/README.md) [b]({LAB.lower()}blob/main/gone.txt) "
            f"[c]({KINETRA}wiki/Gone) [d]({KINETRA}blob/main/nowhere.txt) [e]({LAB}wiki/Lost)\n"
        )
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": "# Lab\n"})
            pages = write_pages(Path(directory) / "pages", {"Home.md": home})
            problems = cd.wiki_problems(pages, root, content=False)
        self.assertEqual(problems, ["Home.md:3: no file gone.txt on main", "Home.md:3: no page Lost"])

    def test_other_pages_resolve_links_into_the_other_wiki(self) -> None:
        home = (
            f"# Home\n\n[a]({KINETRA}wiki/Home#part) [b]({KINETRA}wiki/Gone) "
            f"[c]({KINETRA}wiki/home#nowhere) [s]({KINETRA}wiki/Architecture)\n"
        )
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": "# Lab\n"})
            pages = write_pages(Path(directory) / "pages", {"Home.md": home})
            other = cd.other_wiki(self.kinetra_pages(directory), cd.repository_url(root))
            problems = cd.wiki_problems(pages, root, content=False, other=other)
        self.assertEqual(
            problems,
            [
                "Home.md:3: no page Gone on SMB-M87/Kinetra's wiki",
                "Home.md:3: no heading #nowhere in home on SMB-M87/Kinetra's wiki",
            ],
        )

    def test_a_link_from_main_to_a_moved_stub_fails_in_either_wiki(self) -> None:
        readme = f"# Lab\n\n[a]({KINETRA}wiki/Architecture#part)\n[b]({LAB}wiki/Old)\n[c]({LAB}wiki/New)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": readme})
            stub = "# Old\n\nThis page moved to [New](New).\n"
            own = write_pages(Path(directory) / "own", {"moved/Old.md": stub, "New.md": "# New\n"})
            other = cd.other_wiki(self.kinetra_pages(directory), cd.repository_url(root))
            problems = cd.wiki_url_problems(root, cd.page_files(own), other)
        self.assertEqual(
            problems,
            [
                "README.md:3: page Architecture on SMB-M87/Kinetra's wiki has moved to Engine-architecture; link that page",
                "README.md:4: page Old has moved to New; link that page",
            ],
        )

    def test_with_notices_a_link_to_a_moved_stub_is_a_notice_and_a_missing_page_still_fails(self) -> None:
        readme = f"# Lab\n\n[a]({KINETRA}wiki/Architecture)\n[b]({LAB}wiki/Old)\n[c]({LAB}wiki/Gone)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": readme})
            stub = "# Old\n\nThis page moved to [New](New).\n"
            own = write_pages(Path(directory) / "own", {"moved/Old.md": stub, "New.md": "# New\n"})
            other = cd.other_wiki(self.kinetra_pages(directory), cd.repository_url(root))
            notices: list[str] = []
            problems = cd.wiki_url_problems(root, cd.page_files(own), other, notices)
        self.assertEqual(problems, ["README.md:5: no page Gone on the wiki branch"])
        self.assertEqual(
            notices,
            [
                "README.md:3: page Architecture on SMB-M87/Kinetra's wiki has moved to Engine-architecture; link that page",
                "README.md:4: page Old has moved to New; link that page",
            ],
        )

    def test_the_wiki_pull_request_check_passes_main_links_to_its_moved_stubs_with_a_note(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": f"# Lab\n\n[a]({LAB}wiki/Old#part)\n"})
            stub = "# Old\n\nThis page moved to [New](New).\n\n## Part\n"
            pages = write_pages(Path(directory) / "pages", {"moved/Old.md": stub, "New.md": "# New\n\n## Part\n"})
            status, output = self.run_main(["--pages", str(pages), str(root)])
        self.assertEqual(status, 0, output)
        self.assertIn("note: README.md:3: page Old has moved to New; link that page", output)

    def run_main_split(self, arguments: list[str]) -> tuple[int, str, str]:
        output, errors = io.StringIO(), io.StringIO()
        environment = {key: value for key, value in os.environ.items() if key != "CI"}
        with contextlib.ExitStack() as stack:
            stack.enter_context(unittest.mock.patch.dict(os.environ, environment, clear=True))
            stack.enter_context(contextlib.redirect_stdout(output))
            stack.enter_context(contextlib.redirect_stderr(errors))
            status = cd.main(["check_docs.py", *arguments])
        return status, output.getvalue(), errors.getvalue()

    def test_main_own_check_still_fails_a_link_to_a_moved_stub_of_the_other_wiki(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": f"# Lab\n\n[a]({KINETRA}wiki/Architecture)\n"})
            status, output, errors = self.run_main_split(["--other-pages", str(self.kinetra_pages(directory)), str(root)])
        self.assertEqual(status, 1, output + errors)
        self.assertIn(
            "README.md:3: page Architecture on SMB-M87/Kinetra's wiki has moved to Engine-architecture; link that page",
            output,
        )
        self.assertNotIn("note: README.md:3", errors)

    def test_the_wiki_pull_request_check_notes_a_moved_stub_of_the_other_wiki_and_passes(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": f"# Lab\n\n[a]({KINETRA}wiki/Architecture#part)\n"})
            pages = write_pages(Path(directory) / "pages", {"Home.md": "# Home\n"})
            arguments = ["--pages", str(pages), "--other-pages", str(self.kinetra_pages(directory)), str(root)]
            status, output, errors = self.run_main_split(arguments)
        self.assertEqual(status, 0, output + errors)
        self.assertIn(
            "note: README.md:3: page Architecture on SMB-M87/Kinetra's wiki has moved to Engine-architecture; "
            "link that page, once the wiki pull request has merged",
            errors,
        )
        self.assertNotIn("has moved", output)

    def test_the_wiki_pull_request_check_still_fails_a_missing_heading_next_to_a_noted_stub(self) -> None:
        readme = f"# Lab\n\n[a]({LAB}wiki/Old)\n[b]({LAB}wiki/New#gone)\n[c]({KINETRA}wiki/Home#nowhere)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": readme})
            stub = "# Old\n\nThis page moved to [New](New).\n"
            pages = write_pages(Path(directory) / "pages", {"moved/Old.md": stub, "New.md": "# New\n"})
            arguments = ["--pages", str(pages), "--other-pages", str(self.kinetra_pages(directory)), str(root)]
            status, output, errors = self.run_main_split(arguments)
        self.assertEqual(status, 1, output + errors)
        self.assertIn("README.md:4: no heading #gone in New", output)
        self.assertIn("README.md:5: no heading #nowhere in Home on SMB-M87/Kinetra's wiki", output)
        self.assertIn("2 problem(s)", output)
        self.assertIn("note: README.md:3: page Old has moved to New; link that page", errors)

    def test_main_checks_main_against_the_other_pages_without_an_own_wiki(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": f"# Lab\n\n[a]({KINETRA}wiki/Home) [b]({LAB}wiki/Own)\n"})
            pages = self.kinetra_pages(directory)
            self.assertEqual(self.run_main(["--other-pages", str(pages), str(root)])[0], 0)
            (pages / "Home.md").unlink()
            status, output = self.run_main(["--other-pages", str(pages), str(root)])
        self.assertEqual(status, 1)
        self.assertIn("README.md:3: no page Home on SMB-M87/Kinetra's wiki", output)

    def test_main_runs_a_lab_page_tree_against_the_given_root(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.lab(directory, {"README.md": "# Lab\n"})
            pages = write_pages(Path(directory) / "pages", {"Home.md": f"# Home\n\n[a]({LAB}blob/main/gone.txt)\n"})
            status, output = self.run_main(["--wiki", str(pages), str(root)])
        self.assertEqual(status, 1)
        self.assertIn("Home.md:3: no file gone.txt on main", output)

    def test_other_pages_must_be_a_directory_of_another_repository(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            self.assertEqual(self.run_main(["--other-pages", str(Path(directory) / "missing")])[0], 2)
            pages = self.kinetra_pages(directory)
            status, output = self.run_main(["--other-pages", str(pages), str(REPOSITORY_ROOT)])
        self.assertEqual(status, 2)
        self.assertIn("cannot tell whose pages", output)



class RepositoryEdgeTest(unittest.TestCase):
    def repository(self, path: Path, origin: str | None, files: dict[str, str]) -> Path:
        root = write_pages(path, files)
        git = ["git", "-C", str(root), "-c", "user.name=t", "-c", "user.email=t@t"]
        subprocess.run([*git, "init", "-q"], check=True)
        if origin is not None:
            subprocess.run([*git, "remote", "add", "origin", origin], check=True)
        subprocess.run([*git, "add", "-A"], check=True)
        subprocess.run([*git, "commit", "-q", "-m", "main"], check=True)
        return root

    def run_main(self, arguments: list[str], cwd: Path | None = None) -> tuple[int, str]:
        output = io.StringIO()
        environment = {key: value for key, value in os.environ.items() if key != "CI"}
        with contextlib.ExitStack() as stack:
            stack.enter_context(unittest.mock.patch.dict(os.environ, environment, clear=True))
            stack.enter_context(contextlib.redirect_stdout(output))
            stack.enter_context(contextlib.redirect_stderr(output))
            if cwd is not None:
                stack.enter_context(contextlib.chdir(cwd))
            try:
                status = cd.main(["check_docs.py", *arguments])
            except SystemExit as error:
                status = error.code
        return status, output.getvalue()

    def test_a_wiki_page_may_link_a_moved_stub_of_the_other_wiki(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB[:-1] + ".git", {"README.md": "# Lab\n"})
            kinetra = write_pages(Path(directory) / "kinetra", {"moved/Architecture.md": STUB})
            pages = write_pages(Path(directory) / "pages", {"Home.md": f"# Home\n\n[a]({KINETRA}wiki/Architecture)\n"})
            other = cd.other_wiki(kinetra, cd.repository_url(root))
            self.assertEqual(cd.wiki_problems(pages, root, content=False, other=other), [])

    def test_a_moved_stub_without_a_link_asks_for_the_new_name(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(
                Path(directory) / "lab", LAB[:-1] + ".git", {"README.md": f"# Lab\n\n[a]({KINETRA}wiki/Old)\n"}
            )
            kinetra = write_pages(Path(directory) / "kinetra", {"moved/Old.md": "# Old\n\nGone.\n"})
            other = cd.other_wiki(kinetra, cd.repository_url(root))
            problems = cd.wiki_url_problems(root, None, other)
        self.assertEqual(problems, ["README.md:3: page Old on SMB-M87/Kinetra's wiki has moved; link its new name"])

    def test_a_record_page_of_the_other_wiki_needs_no_file(self) -> None:
        readme = f"# Lab\n\n[a]({KINETRA}wiki/usage) [b]({KINETRA}wiki/2026-01-02-notes) [c]({KINETRA}wiki/design-x)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB[:-1] + ".git", {"README.md": readme})
            other = cd.other_wiki(write_pages(Path(directory) / "kinetra", {"Home.md": "# H\n"}), LAB)
            self.assertEqual(cd.wiki_url_problems(root, None, other), [])

    def test_without_other_pages_lab_main_leaves_kinetra_wiki_links_alone(self) -> None:
        readme = f"# Lab\n\n[a]({KINETRA}wiki/Gone) [b]({LAB}wiki/Home)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB, {"README.md": readme})
            own = write_pages(Path(directory) / "own", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--pages", str(own), str(root)])
        self.assertEqual(status, 0, output)

    def test_a_link_to_the_own_wiki_in_another_case_is_still_checked(self) -> None:
        readme = f"# Lab\n\n[a]({LAB.lower()}wiki/Gone)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB, {"README.md": readme})
            own = write_pages(Path(directory) / "own", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--pages", str(own), str(root)])
        self.assertEqual(status, 1)
        self.assertIn("README.md:3: no page Gone on the wiki branch", output)

    def test_other_pages_checked_out_from_another_repository_take_its_name(self) -> None:
        readme = f"# Kinetra\n\n[a]({LAB}wiki/Home) [b]({LAB}wiki/Gone)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "kinetra", KINETRA, {"README.md": readme})
            lab_wiki = self.repository(Path(directory) / "labwiki", LAB[:-1] + ".wiki.git", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--other-pages", str(lab_wiki), str(root)])
        self.assertEqual(status, 1)
        self.assertIn("README.md:3: no page Gone on SMB-M87/Kinetra-Lab's wiki", output)
        self.assertNotIn("no page Home", output)

    def test_other_pages_of_the_same_repository_in_another_case_are_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB, {"README.md": "# Lab\n"})
            same = self.repository(Path(directory) / "wiki", LAB.lower()[:-1] + ".wiki.git", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--other-pages", str(same), str(root)])
        self.assertEqual(status, 2)
        self.assertIn("cannot tell whose pages", output)

    def test_wiki_and_pages_together_are_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            pages = write_pages(Path(directory) / "pages", {"Home.md": "# Home\n"})
            status, _ = self.run_main(["--wiki", str(pages), "--pages", str(pages)])
        self.assertEqual(status, 2)

    def test_an_origin_that_names_no_repository_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB + ".git", {"README.md": "# Lab\n"})
            status, output = self.run_main([str(root)])
        self.assertEqual(status, 2)
        self.assertIn(f"origin {LAB}.git of {root.resolve()} names no GitHub repository", output)

    def test_an_origin_on_another_host_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", "https://gitlab.com/a/b.git", {"README.md": "# Lab\n"})
            status, output = self.run_main([str(root)])
        self.assertEqual(status, 2)
        self.assertIn(f"origin https://gitlab.com/a/b.git of {root.resolve()} names no GitHub repository", output)

    def test_a_user_name_or_a_path_that_looks_like_github_names_no_github_repository(self) -> None:
        for remote in (
            "https://github.com@evil.example/a/b",
            "https://evil.example/github.com/a/b",
            "ssh://git@evil.example/github.com/a/b",
            "http://127.0.0.1:9/a/b",
            "http://localhost:9/git/a/b/c",
            "https://github.com/./b",
            "https://github.com/a/..",
            "ftp://github.com/a/b",
        ):
            self.assertIsNone(cd.github_url(remote), remote)

    def test_a_port_a_user_or_capitals_still_name_the_repository(self) -> None:
        for remote in (
            "https://github.com:443/SMB-M87/Kinetra-Lab.git",
            "HTTPS://GitHub.COM/SMB-M87/Kinetra-Lab",
            "ssh://git@github.com:22/SMB-M87/Kinetra-Lab.git",
            "https://token@github.com/SMB-M87/Kinetra-Lab.git/",
            "http://proxy@localhost:9/git/SMB-M87/Kinetra-Lab.git",
        ):
            self.assertEqual(cd.github_url(remote), LAB, remote)

    def test_an_absolute_scp_path_or_a_git_ssh_scheme_still_name_the_repository(self) -> None:
        for remote in (
            "git@github.com:/SMB-M87/Kinetra-Lab.git",
            "github.com:/SMB-M87/Kinetra-Lab",
            "git+ssh://git@github.com/SMB-M87/Kinetra-Lab.git",
            "ssh+git://git@github.com/SMB-M87/Kinetra-Lab",
        ):
            self.assertEqual(cd.github_url(remote), LAB, remote)

    def test_an_absolute_scp_path_or_a_git_ssh_scheme_elsewhere_names_no_repository(self) -> None:
        for remote in (
            "git@example.com:/SMB-M87/Kinetra-Lab.git",
            "git+ssh://git@example.com/SMB-M87/Kinetra-Lab.git",
            "git@github.com:/SMB-M87/Kinetra-Lab/extra",
        ):
            self.assertIsNone(cd.github_url(remote), remote)

    def test_a_local_clone_of_a_bare_source_names_the_repository_of_its_origin(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            source = self.repository(Path(directory) / "lab", LAB, {"README.md": "# Lab\n"})
            bare = Path(directory) / "lab.git"
            subprocess.run(["git", "clone", "-q", "--bare", str(source), str(bare)], check=True)
            subprocess.run(["git", "-C", str(bare), "remote", "set-url", "origin", LAB], check=True)
            clone = self.repository(Path(directory) / "clone", str(bare), {"README.md": "# Lab\n"})
            self.assertEqual(cd.repository_url(clone), LAB)

    def test_two_local_clones_that_name_each_other_are_unparsed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            first = self.repository(Path(directory) / "first", "../second", {"README.md": "# A\n"})
            self.repository(Path(directory) / "second", "../first", {"README.md": "# B\n"})
            with self.assertRaises(cd.UnparsedOrigin):
                cd.repository_url(first)

    def test_a_local_clone_of_a_plain_directory_inside_another_repository_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            lab = self.repository(Path(directory) / "lab", LAB, {"README.md": "# Lab\n"})
            empty_submodule = lab / "external" / "Kinetra"
            empty_submodule.mkdir(parents=True)
            clone = self.repository(Path(directory) / "clone", str(empty_submodule), {"README.md": "# Kinetra\n"})
            status, output = self.run_main([str(clone)])
        self.assertEqual(status, 2, output)
        self.assertIn(f"origin {empty_submodule} of {clone.resolve()} names no GitHub repository", output)

    def test_bad_arguments_return_2_instead_of_exiting(self) -> None:
        output = io.StringIO()
        with contextlib.redirect_stderr(output):
            status = cd.main(["check_docs.py", "--no-such-option"])
        self.assertEqual(status, 2)
        self.assertIn("unrecognized arguments: --no-such-option", output.getvalue())

    def run_split(self, arguments: list[str]) -> tuple[int, str, str]:
        out, err = io.StringIO(), io.StringIO()
        environment = {key: value for key, value in os.environ.items() if key != "CI"}
        with (
            unittest.mock.patch.dict(os.environ, environment, clear=True),
            contextlib.redirect_stdout(out),
            contextlib.redirect_stderr(err),
        ):
            status = cd.main(["check_docs.py", *arguments])
        return status, out.getvalue(), err.getvalue()

    def test_an_unparsed_origin_is_reported_on_stderr_as_one_line(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", "https://github.com/.git", {"README.md": "# Lab\n"})
            status, out, err = self.run_split([str(root)])
        self.assertEqual(status, 2)
        self.assertEqual(out, "")
        expected = f"check_docs.py: origin https://github.com/.git of {root.resolve()} names no GitHub repository\n"
        self.assertEqual(err, expected)

    def test_a_one_word_origin_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", "Kinetra", {"README.md": "# Lab\n"})
            status, output = self.run_main([str(root)])
        self.assertEqual(status, 2)
        self.assertIn("origin Kinetra of", output)

    def test_an_unparsed_origin_fails_in_wiki_mode_too(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB + ".git", {"README.md": "# Lab\n"})
            pages = write_pages(Path(directory) / "pages", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--wiki", str(pages), str(root)])
        self.assertEqual(status, 2)
        self.assertIn("names no GitHub repository", output)

    def test_wiki_mode_without_a_root_fails_on_the_tool_checkout_unparsed_origin(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            tools = self.repository(Path(directory) / "kinetra", KINETRA + ".git", {"README.md": "# Kinetra\n"})
            pages = write_pages(Path(directory) / "pages", {"Home.md": "# Home\n"})
            with unittest.mock.patch.object(cd, "REPOSITORY", tools):
                status, output = self.run_main(["--wiki", str(pages)])
        self.assertEqual(status, 2)
        self.assertIn(f"of {tools.resolve()} names no GitHub repository", output)

    def test_other_pages_whose_origin_names_no_repository_are_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB, {"README.md": "# Lab\n"})
            other = self.repository(Path(directory) / "wiki", "https://github.com/SMB-M87/.git", {"Home.md": "# H\n"})
            status, output = self.run_main(["--other-pages", str(other), str(root)])
        self.assertEqual(status, 2)
        self.assertIn(f"origin https://github.com/SMB-M87/.git of {other.resolve()} names no GitHub repository", output)

    def test_a_checkout_without_origin_is_still_checked_as_kinetra(self) -> None:
        readme = f"# Kinetra\n\n[a]({KINETRA}wiki/Home) [b]({KINETRA}wiki/Gone)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "kinetra", None, {"README.md": readme})
            own = write_pages(Path(directory) / "own", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--pages", str(own), str(root)])
        self.assertEqual(status, 1, output)
        self.assertIn("README.md:3: no page Gone on the wiki branch", output)
        self.assertNotIn("no page Home", output)

    def test_an_origin_with_git_and_a_slash_still_names_its_repository(self) -> None:
        readme = f"# Lab\n\n[a]({LAB}wiki/Home) [b]({LAB}wiki/Gone)\n"
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", LAB[:-1] + ".git/", {"README.md": readme})
            own = write_pages(Path(directory) / "own", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--pages", str(own), str(root)])
        self.assertEqual(status, 1, output)
        self.assertIn("README.md:3: no page Gone on the wiki branch", output)

    def test_a_malformed_origin_is_a_one_line_usage_error_without_a_traceback(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", "https://[github.com/a/b", {"README.md": "# Lab\n"})
            status, out, err = self.run_split([str(root)])
        self.assertEqual(status, 2)
        self.assertEqual(out, "")
        self.assertEqual(err, f"check_docs.py: origin https://[github.com/a/b of {root.resolve()} names no GitHub repository\n")

    def test_every_malformed_url_form_names_no_github_repository(self) -> None:
        for remote in ("http://[::1/x", "ssh://[github.com/a/b", "git://a]b/x/y", "https://[/a/b"):
            self.assertIsNone(cd.github_url(remote), remote)

    def test_a_well_formed_github_origin_still_resolves_after_the_malformed_guard(self) -> None:
        self.assertEqual(cd.github_url("https://github.com/SMB-M87/Kinetra-Lab.git"), LAB)
        self.assertEqual(cd.github_url("ssh://git@github.com/SMB-M87/Kinetra-Lab"), LAB)

    def test_a_git_directory_origin_whose_work_tree_has_no_github_origin_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            source = self.repository(base / "source", None, {"README.md": "# S\n"})
            clone = self.repository(base / "clone", str(source / ".git"), {"README.md": "# C\n"})
            status, out, err = self.run_split([str(clone)])
        self.assertEqual(status, 2)
        self.assertEqual(out, "")
        self.assertIn("names no GitHub repository", err)

    def test_a_git_directory_origin_is_followed_through_a_file_url(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            source = self.repository(base / "source", LAB, {"README.md": "# S\n"})
            clone = self.repository(base / "clone", (source / ".git").as_uri(), {"README.md": "# C\n"})
            self.assertEqual(cd.repository_url(clone), LAB)

    def test_a_relative_git_directory_origin_to_itself_ends_in_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = self.repository(Path(directory) / "lab", ".git", {"README.md": "# Lab\n"})
            status, out, err = self.run_split([str(root)])
        self.assertEqual(status, 2)
        self.assertIn("names no GitHub repository", err)

    def test_a_chain_of_git_directory_origins_is_followed_to_its_github_origin(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory)
            first = self.repository(base / "first", LAB, {"README.md": "# 1\n"})
            second = self.repository(base / "second", str(first / ".git"), {"README.md": "# 2\n"})
            third = self.repository(base / "third", str(second / ".git"), {"README.md": "# 3\n"})
            self.assertEqual(cd.repository_url(third), LAB)

    def test_help_returns_0_with_the_usage_on_stdout(self) -> None:
        status, out, _ = self.run_split(["--help"])
        self.assertEqual(status, 0)
        self.assertIn("usage: check_docs.py", out)

    def test_exclusive_options_return_2_without_raising(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            pages = write_pages(Path(directory) / "pages", {"Home.md": "# Home\n"})
            status, out, err = self.run_split(["--wiki", str(pages), "--pages", str(pages)])
        self.assertEqual(status, 2)
        self.assertEqual(out, "")
        self.assertIn("not allowed with argument", err)

    def test_an_option_without_its_value_returns_2(self) -> None:
        status, _, err = self.run_split(["--wiki"])
        self.assertEqual(status, 2)
        self.assertIn("expected one argument", err)

    def test_a_root_outside_git_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            status, output = self.run_main([directory])
        self.assertEqual(status, 2)
        self.assertIn("is not in a git repository", output)

    def test_wiki_with_a_named_root_outside_git_is_a_usage_error(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            pages = write_pages(Path(directory) / "pages", {"Home.md": "# Home\n"})
            status, output = self.run_main(["--wiki", str(pages), str(Path(directory) / "typo")])
        self.assertEqual(status, 2, output)

    def test_wiki_outside_git_checks_against_the_tools_repository(self) -> None:
        home = f"# Home\n\n[a]({KINETRA}blob/main/tools/check_docs.py) [b]({KINETRA}blob/main/gone.txt)\n"
        with tempfile.TemporaryDirectory() as directory:
            pages = write_pages(Path(directory) / "pages", {"Home.md": home})
            with unittest.mock.patch.object(cd, "repository_url", return_value=KINETRA):
                status, output = self.run_main(["--wiki", str(pages)], cwd=Path(directory))
        self.assertEqual(status, 1)
        self.assertIn("Home.md:3: no file gone.txt on main", output)
        self.assertNotIn("check_docs.py on main", output)

    def test_wiki_inside_a_checkout_of_the_pages_checks_against_the_tools_repository(self) -> None:
        home = f"# Home\n\n[a]({KINETRA}blob/main/tools/check_docs.py) [b]({KINETRA}blob/main/gone.txt)\n"
        with tempfile.TemporaryDirectory() as directory:
            pages = write_pages(Path(directory) / "pages", {"Home.md": home})
            subprocess.run(["git", "init", "-q", str(pages)], check=True)
            with unittest.mock.patch.object(cd, "repository_url", return_value=KINETRA):
                status, output = self.run_main(["--wiki", "."], cwd=pages)
        self.assertEqual(status, 1)
        self.assertIn("Home.md:3: no file gone.txt on main", output)
        self.assertNotIn("check_docs.py on main", output)


RENDERED = {
    "flowchart": """flowchart LR
    U[Understand: issue, code, checklist] --> P{design choice?}
    P -->|yes| Plan[Plan in a draft pull request: problem, decisions, test plan]
    P -->|no| T[Failing test or test plan]
    Plan -->|open decisions| G[grilling with the user]
    G --> Plan
    Plan --> T
    T --> I[Implement in small commits]
    I --> V[Verify by impact]
    V -->|fails| I
    V --> R[Author reviews the final diff]
    R -->|findings| I
    R --> C[Push, description complete]
    C --> CI[Required checks]
    CI -->|fails| I
    CI -->|green, merge rule met| M[Author merges]
    M --> W[wiki-history: the description becomes a design page]
""",
    "flowchart with subgraphs": """flowchart TD
    subgraph Launcher["Kinetra::Launcher"]
        Page -->|OPEN WORLD| Start((start))
        Valid -->|yes| Check{Start clear?}
    end
    Funnel -- "a segment not clear" --> Split["split at the middle waypoint<br/>tighten each half"]
    Short & Funnel --- Spline["centripetal Catmull-Rom, sampled every spacing"]
    Exp -.->|header-only random draws| Sim
    S1 -. "feedback on step 1:<br/>merge up" .-> S2
""",
    "sequence": """sequenceDiagram
    participant Main as run_session
    participant R as Runtime
    participant S as Application session
    participant C as FixedClock
    Main->>R: poll events and update Input
    Main->>S: advance(elapsed, input, camera)
    S->>C: advance(elapsed)
    loop consumed ticks while unpaused
        S->>S: application update and physics
    end
    alt menu, configurations or exit
        Main-->>Main: end the run without rendering
    else none
        Main->>S: render(runtime)
    end
    Note over Main,C: paused: no tick runs
""",
    "state": """stateDiagram-v2
    direction LR
    [*] --> Menu
    Menu --> Running: selection, factory succeeds
    Running --> Menu: request() == menu, or UiAction::menu if bound
    Running --> Shutdown: request() == exit, window closed, or Escape if close_on_escape()
    Menu --> Shutdown: Exit button, window closed, or Escape if escape_closes_menu
    Shutdown --> [*]
""",
    "class": """classDiagram
    class DetailReader["detail::FrameReader"]
    Runtime "1" *-- "1" Impl : unique_ptr
    Runtime "1" *-- "1" Renderer : value, renderer()
    Renderer ..> BatchRenderer : reference
    Impl "1" *-- "1" Window : value, first member
    Impl "1" *-- "1" DetailReader : value
    Window : owns SDL_GLContext
    Session <|-- ApplicationSession
    World "1" *-- "0..*" Body : values
""",
}


def mermaid(body: str) -> str:
    return f"# Page\n\nText.\n\n```mermaid\n{body}```\n"


def flowchart(nodes: int) -> str:
    return "flowchart LR\n" + "".join(f"    N{i} --> N{i + 1}\n" for i in range(nodes - 1))


class WikiContentTest(unittest.TestCase):
    def check(self, pages: dict[str, str]) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            return cd.wiki_problems(write_pages(Path(directory), {**GOOD_WIKI, **pages}))

    def test_diagrams_github_renders_pass(self) -> None:
        for kind, body in RENDERED.items():
            with self.subTest(kind=kind):
                self.assertEqual(self.check({"Page.md": mermaid(body)}), [])

    def test_the_parser_reads_every_node_of_each_kind(self) -> None:
        counts = {}
        for kind, body in RENDERED.items():
            diagram = cd.parse_mermaid(body.splitlines(), 1)
            counts[kind] = (diagram.kind, len(diagram.nodes))
        self.assertEqual(
            counts,
            {
                "flowchart": ("flowchart", 12),
                "flowchart with subgraphs": ("flowchart", 12),
                "sequence": ("sequenceDiagram", 4),
                "state": ("stateDiagram-v2", 3),
                "class": ("classDiagram", 10),
            },
        )

    def test_another_kind_fails_with_the_four_kinds(self) -> None:
        problems = self.check({"Page.md": mermaid('pie\n    "a" : 1\n')})
        self.assertEqual(
            problems,
            ["Page.md:6: mermaid: diagram kind pie is not supported; use " + cd.DIAGRAM_KINDS],
        )

    def test_a_line_the_parser_cannot_read_fails_with_its_page_line(self) -> None:
        bad = {
            "flowchart": "flowchart LR\n    A --> B\n    B -->\n",
            "sequence": "sequenceDiagram\n    A->>B: hello\n    A->>B hello\n",
            "state": "stateDiagram-v2\n    A --> B\n    A -> B\n",
            "class": "classDiagram\n    A <|-- B\n    A => B\n",
        }
        for kind, body in bad.items():
            with self.subTest(kind=kind):
                problems = self.check({"Page.md": mermaid(body)})
                self.assertEqual(len(problems), 1)
                self.assertTrue(problems[0].startswith("Page.md:8: mermaid: cannot parse"), problems[0])

    def test_skipped_statements_are_not_validated(self) -> None:
        body = (
            "%%{init: {'theme': 'dark'}}%%\nflowchart TD\n    %% a comment\n    A --> B\n"
            "    style A fill:#f9f\n    classDef warm fill:#fd0\n    class A warm\n"
            "    linkStyle 0 stroke:#f00\n    click A href \"https://example.com\"\n"
        )
        self.assertEqual(self.check({"Page.md": mermaid(body)}), [])

    def test_a_loose_node_fails_but_a_subgraph_or_a_lone_node_does_not(self) -> None:
        body = "flowchart TD\n    subgraph Group\n        A --> B\n        C[alone]\n    end\n    Group --> A\n"
        self.assertEqual(self.check({"Page.md": mermaid(body)}), ["Page.md:9: node C is on no edge"])
        self.assertEqual(self.check({"Page.md": mermaid("flowchart TD\n    A[only]\n")}), [])

    def test_a_flowchart_over_the_limit_fails_and_at_it_passes(self) -> None:
        self.assertEqual(self.check({"Page.md": mermaid(flowchart(cd.MAX_NODES))}), [])
        problems = self.check({"Page.md": mermaid(flowchart(cd.MAX_NODES + 1))})
        self.assertEqual(
            problems, ["Page.md:5: flowchart has 13 nodes, more than 12; split it into smaller diagrams"]
        )

    def test_a_sequence_over_the_limit_fails(self) -> None:
        messages = "".join(f"    P{i}->>P{i + 1}: hello\n" for i in range(cd.MAX_PARTICIPANTS))
        problems = self.check({"Page.md": mermaid("sequenceDiagram\n" + messages)})
        self.assertEqual(
            problems,
            ["Page.md:5: sequenceDiagram has 9 participants, more than 8; split it into smaller diagrams"],
        )

    def test_a_table_page_fails_but_the_sidebar_may_be_one(self) -> None:
        table = "| a | b |\n| --- | --- |\n| 1 | 2 |\n"
        problems = self.check({"Page.md": "# Page\n\n" + table, "_Sidebar.md": table})
        self.assertEqual(problems, ["Page.md: 3 of 4 lines are table rows; draw it or split it"])
        self.assertEqual(self.check({"Page.md": "# Page\n\nOne.\n\nTwo.\n\n" + table}), [])
        self.assertEqual(self.check({"Page.md": "# Page\n\n```\n" + table + "```\n"}), [])

    def test_a_baselined_failure_passes(self) -> None:
        table = "| a |\n| --- |\n| 1 |\n"
        pages = {
            "Page.md": "# Page\n\n" + table,
            "Big.md": mermaid(flowchart(13)),
            ".docs-baseline": "# known failures\nPage: table-page\nbig: diagram-size  # case does not matter\n",
        }
        self.assertEqual(self.check(pages), [])

    def test_a_stale_or_malformed_baseline_entry_fails(self) -> None:
        pages = {".docs-baseline": "Home: table-page\nHome: no-title\nnonsense\n"}
        checks = ", ".join(cd.BASELINE_CHECKS)
        self.assertEqual(
            self.check(pages),
            [
                f".docs-baseline:2: 'Home: no-title' is not '<page>: <check>' with a check of {checks}",
                f".docs-baseline:3: 'nonsense' is not '<page>: <check>' with a check of {checks}",
                ".docs-baseline:1: Home: table-page no longer fails; remove it from .docs-baseline",
            ],
        )

    def test_the_check_on_main_leaves_the_content_checks_out(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, "Page.md": mermaid("pie\n")})
            self.assertEqual(cd.wiki_problems(root, content=False), [])


class WikiShapeTest(unittest.TestCase):
    def check(self, pages: dict[str, str]) -> tuple[list[str], list[str]]:
        warnings: list[str] = []
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, **pages})
            return cd.wiki_problems(root, warnings=warnings), warnings

    def test_a_page_in_shape_gives_no_warning(self) -> None:
        paragraph = "word " * cd.MAX_PARAGRAPH_WORDS + "\n\n"
        page = "# Page\n\nPlain words first.\n\nThen `code`, for issue 12 and `#1234`.\n\n" + paragraph
        self.assertEqual(self.check({"Page.md": page}), ([], []))

    def test_each_shape_check_warns_and_never_fails(self) -> None:
        cases = {
            "page-length": "# Page\n\n" + ("word " * 100 + "\n\n") * (cd.MAX_PAGE_WORDS // 100),
            "long-paragraph": "# Page\n\n" + "word " * (cd.MAX_PARAGRAPH_WORDS + 1),
            "issue-number": "# Page\n\nPlain.\n\nFaster since #645.\n",
            "code-first": "# Page\n\n`Runtime` opens the window.\n",
        }
        self.assertEqual(tuple(cases), cd.SHAPE_CHECKS)
        for check_id, page in cases.items():
            with self.subTest(check_id):
                problems, warnings = self.check({"Page.md": page})
                self.assertEqual(problems, [])
                self.assertEqual(len(warnings), 1, warnings)
                self.assertTrue(warnings[0].startswith("Page.md:") and warnings[0].endswith(f"({check_id})"), warnings)

    def test_every_form_of_an_issue_number_warns(self) -> None:
        url = "https://github.com/SMB-M87/Kinetra"
        for text in ("(#645)", "_#645_", "SMB-M87/Kinetra-Lab#1055", f"[the change]({url}/pull/12)", f"[why]({url}/issues/7)"):
            with self.subTest(text):
                self.assertEqual(len(self.check({"Page.md": f"# Page\n\nPlain.\n\nAs {text} says.\n"})[1]), 1)

    def test_an_anchor_a_character_reference_or_a_color_is_no_issue_number(self) -> None:
        page = "# Page\n\nPlain.\n\n## 2026\n\n[That year](#2026) &#8594; here, in #112233.\n"
        self.assertEqual(self.check({"Page.md": page}), ([], []))

    def test_list_items_and_table_rows_are_no_single_paragraph(self) -> None:
        items = ("- " + "word " * 100 + "\n") * 3
        table = "| a |\n| --- |\n| " + "word " * (cd.MAX_PARAGRAPH_WORDS + 1) + "|\n"
        self.assertEqual(self.check({"Page.md": "# Page\n\nPlain.\n\n" + items + "\n" + table}), ([], []))

    def test_a_wrapped_paragraph_counts_as_one(self) -> None:
        wrapped = ("word " * 60 + "\n") * 3
        self.assertEqual(len(self.check({"Page.md": "# Page\n\n" + wrapped})[1]), 1)

    def test_history_and_moved_pages_keep_their_shape(self) -> None:
        page = "# Log\n\n`Runtime` changed in #645.\n"
        self.assertEqual(self.check({"history/Log.md": page, "moved/Old.md": page.replace("Log", "Old")}), ([], []))

    def test_a_baselined_warning_is_silent_and_a_stale_one_fails(self) -> None:
        page = "# Page\n\n`Runtime` opens the window.\n"
        self.assertEqual(self.check({"Page.md": page, ".docs-baseline": "Page: code-first\n"}), ([], []))
        problems, warnings = self.check({"Page.md": "# Page\n\nPlain.\n", ".docs-baseline": "Page: code-first\n"})
        self.assertEqual(warnings, [])
        self.assertEqual(problems, [".docs-baseline:1: Page: code-first no longer fails; remove it from .docs-baseline"])

    def test_the_command_prints_warnings_and_succeeds(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, "Page.md": "# Page\n\n`Runtime` opens it.\n"})
            tool = [sys.executable, "-B", cd.__file__, "--wiki", str(root)]
            done = subprocess.run(tool, capture_output=True, text=True, cwd=directory)
        self.assertEqual(done.returncode, 0, done.stdout + done.stderr)
        self.assertIn("warning: Page.md:3:", done.stderr)


class WikiShapeEdgeTest(unittest.TestCase):
    def check(self, pages: dict[str, str]) -> tuple[list[str], list[str]]:
        warnings: list[str] = []
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, **pages})
            return cd.wiki_problems(root, warnings=warnings), warnings

    def checks_named(self, page: str) -> list[str]:
        problems, warnings = self.check({"Page.md": page})
        self.assertEqual(problems, [])
        return [warning.rsplit("(", 1)[1].rstrip(")") for warning in warnings]

    def test_a_page_of_2000_words_is_silent_and_one_more_warns(self) -> None:
        paragraph = "word " * 100 + "\n\n"
        title = "# Page\n\n"
        for last, expected in ((99, []), (100, ["page-length"])):
            with self.subTest(words=1 + 19 * 100 + last):
                self.assertEqual(self.checks_named(title + paragraph * 19 + "word " * last + "\n"), expected)

    def test_a_list_marker_is_no_word_of_a_paragraph(self) -> None:
        for marker in ("- ", "* ", "1. "):
            for words, expected in ((150, []), (151, ["long-paragraph"])):
                with self.subTest(marker=marker, words=words):
                    page = "# Page\n\nPlain.\n\n" + marker + "word " * words + "\n"
                    self.assertEqual(self.checks_named(page), expected)

    def test_table_and_list_markup_is_no_word_of_a_page(self) -> None:
        plain = ("word " * 11 + "\n\n") * 90
        cases = {
            "list": ("- " + "word " * 10 + "\n") * 100,
            "table": "| a | b | c | d |\n| --- | --- | --- | --- |\n" + ("| word word " * 4 + "|\n") * 80,
        }
        for name, block in cases.items():
            with self.subTest(name):
                self.assertEqual(self.checks_named("# Page\n\n" + plain + block), [])

    def test_a_code_name_is_a_word_of_the_page_as_of_a_paragraph(self) -> None:
        paragraph = "word " * 50 + "`name` " * 60 + "\n\n"
        self.assertEqual(self.checks_named("# Page\n\nPlain.\n\n" + paragraph * 19), ["page-length"])

    def test_fenced_code_has_no_shape(self) -> None:
        for fence in ("```", "~~~"):
            with self.subTest(fence):
                code = f"{fence}text\n`Runtime` since #645\n" + "word " * 2100 + f"\n{fence}\n"
                self.assertEqual(self.checks_named("# Page\n\n" + code + "\nPlain words.\n"), [])

    def test_a_heading_a_table_or_a_fence_ends_a_paragraph(self) -> None:
        words = "word " * 100 + "\n"
        for name, between in {
            "blank line": "\n",
            "heading": "## Next\n",
            "table": "\n| a |\n| --- |\n| b |\n\n",
            "fence": "```text\ncode\n```\n",
        }.items():
            with self.subTest(name):
                self.assertEqual(self.checks_named("# Page\n\n" + words + between + words), [])

    def test_a_wrapped_list_item_is_one_paragraph(self) -> None:
        item = "- " + "word " * 80 + "\n  " + "word " * 80 + "\n"
        self.assertEqual(self.checks_named("# Page\n\nPlain.\n\n" + item), ["long-paragraph"])

    def test_an_issue_number_in_a_heading_or_a_table_warns(self) -> None:
        for name, text in {"heading": "## Since #645\n", "table": "One.\n\nTwo.\n\n| a |\n| --- |\n| #645 |\n"}.items():
            with self.subTest(name):
                self.assertEqual(self.checks_named("# Page\n\nPlain.\n\n" + text), ["issue-number"])

    def test_a_number_named_with_its_repository_warns(self) -> None:
        for text in ("SMB-M87/Kinetra#7", "Kinetra#364", "Kinetra-Lab#700"):
            with self.subTest(text):
                page = f"# Page\n\nPlain.\n\nThis came with {text} last year.\n"
                self.assertEqual(self.checks_named(page), ["issue-number"])

    def test_an_anchor_that_starts_with_a_number_is_no_issue_number(self) -> None:
        blob = "https://github.com/SMB-M87/Kinetra/blob/main"
        for target in (
            "https://example.com/page#42",
            "https://my-site.example/page#42",
            f"{blob}/way-of-working/log.md#2026-12-21",
        ):
            with self.subTest(target):
                files = {"way-of-working/log.md": "# Log\n\n## 2026-12-21\n"}
                with tempfile.TemporaryDirectory() as directory:
                    main_root = write_pages(Path(directory) / "main", files)
                    wiki = write_pages(
                        Path(directory) / "wiki",
                        {**GOOD_WIKI, "Page.md": f"# Page\n\nPlain.\n\nSee [the log]({target}).\n"},
                    )
                    warnings: list[str] = []
                    cd.wiki_problems(wiki, main_root, warnings=warnings)
                self.assertEqual(warnings, [])

    def test_an_image_or_a_comment_is_no_opening(self) -> None:
        for name, first in {"image": "![A map](map.png)", "comment": "<!-- Generated -->"}.items():
            with self.subTest(name), tempfile.TemporaryDirectory() as directory:
                page = f"# Page\n\n{first}\n\n`Runtime` opens it.\n"
                root = write_pages(Path(directory), {**GOOD_WIKI, "Page.md": page, "map.png": ""})
                warnings: list[str] = []
                cd.wiki_problems(root, warnings=warnings)
                self.assertEqual([w.rsplit("(", 1)[1] for w in warnings], ["code-first)"])

    def test_a_baseline_line_silences_only_its_page_and_check(self) -> None:
        page = "# Page\n\n`Runtime` changed in #645.\n"
        problems, warnings = self.check(
            {"Page.md": page, "Other.md": page.replace("Page", "Other"), ".docs-baseline": "Page: code-first\n"}
        )
        self.assertEqual(problems, [])
        self.assertEqual(
            sorted((w.split(":")[0], w.rsplit("(", 1)[1]) for w in warnings),
            [("Other.md", "code-first)"), ("Other.md", "issue-number)"), ("Page.md", "issue-number)")],
        )

    def test_only_the_shape_is_free_in_history(self) -> None:
        table = "| a |\n| --- |\n" + "| b |\n" * 60
        problems, warnings = self.check({"history/Log.md": "# Log\n\n" + table})
        self.assertEqual(warnings, [])
        self.assertEqual(len(problems), 1, problems)
        self.assertIn("history/Log.md", problems[0])

    def test_a_page_named_history_and_a_sidebar(self) -> None:
        text = "`Runtime` changed in #645.\n"
        problems, warnings = self.check({"History.md": "# History\n\n" + text, "_Footer.md": text})
        self.assertEqual(problems, [])
        self.assertEqual({w.split(":")[0] for w in warnings}, {"History.md"})

    def test_a_problem_still_fails_next_to_a_warning(self) -> None:
        page = "# Page\n\n`Runtime` opens [it](Nowhere).\n"
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, "Page.md": page})
            tool = [sys.executable, "-B", cd.__file__, "--wiki", str(root)]
            done = subprocess.run(tool, capture_output=True, text=True, cwd=directory)
        self.assertEqual(done.returncode, 1, done.stdout + done.stderr)
        self.assertIn("Nowhere", done.stdout)
        self.assertNotIn("code-first", done.stdout)
        self.assertIn("(code-first)", done.stderr)


THEMED = {
    ".docs-themes": "# folder: prefix index\nengine: Engine Engine\nlabs/evo: Evo Evo\n\n",
    "engine/Engine.md": "# Engine\n",
    "engine/Engine-runtime.md": "# Runtime\n",
    "labs/evo/Evo.md": "# Evo\n",
    "labs/evo/Evo-decisions.md": "# Evo's decisions\n",
    "moved/Runtime.md": "# Runtime\n\nMoved to [Engine-runtime](Engine-runtime).\n",
}


def sidebar_for(pages: dict[str, str]) -> str:
    sections: dict[str, dict[str, list[str]]] = {}
    for name, text in pages.items():
        path = Path(name)
        title = re.search(r"^# (.+)$", text, re.MULTILINE)
        if path.suffix != ".md" or path.parts[0] in ("Home.md", "_Sidebar.md", "moved") or title is None:
            continue
        theme = "labs/evo" if name.startswith("labs/evo/") else path.parts[0]
        inner = path.parent.as_posix().removeprefix(theme).strip("/")
        sections.setdefault(theme, {}).setdefault(inner, []).append(f"- [{title.group(1)}]({path.stem})")
    lines = ["**[Home](Home)**", ""]
    for theme, folders in sections.items():
        lines += ["<details>", f"<summary><b>{theme}</b> (99)</summary>", "", *folders.pop("", []), ""]
        for inner, entries in folders.items():
            lines += ["<details>", f"<summary>{inner}</summary>", "", *entries, "", "</details>", ""]
        lines += ["</details>", ""]
    return "\n".join(lines)


def themed_wiki(changes: dict[str, str], drop: tuple[str, ...] = ()) -> dict[str, str]:
    pages = {"Home.md": "# Home\n", **THEMED, **changes}
    pages = {name: text for name, text in pages.items() if name not in drop}
    return {"_Sidebar.md": sidebar_for(pages), **pages}


class WikiThemesTest(unittest.TestCase):
    def check(self, changes: dict[str, str], drop: tuple[str, ...] = ()) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            return cd.wiki_problems(write_pages(Path(directory), themed_wiki(changes, drop)))

    def test_pages_with_their_prefix_or_the_index_name_pass(self) -> None:
        self.assertEqual(self.check({}), [])

    def test_a_page_without_its_prefix_fails(self) -> None:
        self.assertEqual(
            self.check({"engine/Navigation.md": "# Navigation\n", "engine/Enginex.md": "# X\n"}),
            [
                "engine/Enginex.md: a page in engine/ is named Engine-<page> or Engine",
                "engine/Navigation.md: a page in engine/ is named Engine-<page> or Engine",
            ],
        )

    def test_a_page_in_an_unlisted_folder_fails(self) -> None:
        self.assertEqual(
            self.check({"tools/Tools-tests.md": "# Core tests\n"}),
            ["tools/Tools-tests.md: folder tools is no theme; add the folder to .docs-themes"],
        )

    def test_a_listed_folder_without_its_index_page_fails(self) -> None:
        self.assertEqual(
            self.check({}, drop=("labs/evo/Evo.md",)),
            [".docs-themes: folder labs/evo has no index page labs/evo/Evo.md"],
        )

    def test_an_index_page_in_a_subfolder_does_not_count(self) -> None:
        problems = self.check({"engine/deep/Engine.md": "# Engine\n", "engine/deep/Engine-x.md": "# X\n"}, drop=("engine/Engine.md",))
        self.assertEqual(problems, [".docs-themes: folder engine has no index page engine/Engine.md"])

    def test_a_malformed_line_fails_with_its_number(self) -> None:
        themes = THEMED[".docs-themes"] + "tools: Tools\nmoved: Moved Moved\n: X Y\n"
        self.assertEqual(
            self.check({".docs-themes": themes}),
            [
                ".docs-themes:5: 'tools: Tools' is not '<folder>: <prefix> <index page>'",
                ".docs-themes:6: 'moved: Moved Moved' is not '<folder>: <prefix> <index page>'",
                ".docs-themes:7: ': X Y' is not '<folder>: <prefix> <index page>'",
            ],
        )

    def test_the_deepest_listed_folder_decides(self) -> None:
        problems = self.check(
            {"labs/evo/Engine-x.md": "# X\n", "labs/evo/runs/Evo-run.md": "# Run\n", "labs/evo/runs/Evo-log.md": "# Log\n", "labs/Lab.md": "# Lab\n"}
        )
        self.assertEqual(
            problems,
            [
                "labs/Lab.md: folder labs is no theme; add the folder to .docs-themes",
                "labs/evo/Engine-x.md: a page in labs/evo/ is named Evo-<page> or Evo",
            ],
        )

    def test_moved_stubs_are_exempt_and_their_links_checked(self) -> None:
        self.assertEqual(self.check({"moved/deep/Old.md": "# Overview\n"}), [])
        self.assertEqual(
            self.check({"moved/Old.md": "# Old\n\n[new](Engine-runtime#gone)\n"}),
            ["moved/Old.md:3: no heading #gone in Engine-runtime"],
        )

    def test_without_the_file_the_rule_is_off(self) -> None:
        self.assertEqual(self.check({"tools/Anything.md": "# Anything\n"}, drop=(".docs-themes",)), [])

    def test_the_theme_rule_cannot_be_baselined(self) -> None:
        pages = {"engine/Navigation.md": "# Navigation\n", ".docs-baseline": "Navigation: themes\n"}
        problems = self.check(pages)
        self.assertIn("engine/Navigation.md: a page in engine/ is named Engine-<page> or Engine", problems)
        self.assertTrue(any(problem.startswith(".docs-baseline:1:") for problem in problems))

    def test_the_check_on_main_leaves_the_theme_rule_out(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = write_pages(Path(directory), {**GOOD_WIKI, **THEMED, "tools/X.md": "# X\n"})
            self.assertEqual(cd.wiki_problems(root, content=False), [])


GROUPED = """**[Home](Home)** · [Issues](https://github.com/SMB-M87/Kinetra/issues)

<details>
<summary><b>Engine</b></summary>

- [Engine](Engine)
- [Runtime](Engine-runtime)

<details>
<summary>Routes</summary>

- [How routes work](Engine-routes)
- [Smoothing a route](Engine-routes-smoothing)

</details>

</details>

<details>
<summary><b>Evo</b></summary>

- [Evo](Evo)
- [Evo's decisions](Evo-decisions)

</details>
"""
ROUTES = {
    "engine/routes/Engine-routes.md": "# How routes work\n",
    "engine/routes/Engine-routes-smoothing.md": "# Smoothing a route\n",
}


class WikiShelvesTest(unittest.TestCase):
    def check(self, changes: dict[str, str], *swaps: tuple[str, str], drop: tuple[str, ...] = ()) -> list[str]:
        sidebar = GROUPED
        for old, new in swaps:
            self.assertEqual(sidebar.count(old), 1, old)
            sidebar = sidebar.replace(old, new)
        pages = themed_wiki({**ROUTES, "_Sidebar.md": sidebar, **changes}, drop)
        with tempfile.TemporaryDirectory() as directory:
            return cd.wiki_problems(write_pages(Path(directory), pages))

    def test_a_grouped_wiki_passes(self) -> None:
        self.assertEqual(self.check({}), [])

    def test_counts_and_indented_entries_pass(self) -> None:
        swaps = (("Routes</summary>", "Routes (7)</summary>"), ("- [Smoothing", "  - [Smoothing"))
        self.assertEqual(self.check({}, *swaps), [])

    def test_a_generic_title_fails_in_any_case_and_with_an_article(self) -> None:
        for title in ("Overview", "way of Working", "The rules", "`Tests`"):
            problems = self.check({"engine/Engine-runtime.md": f"# {title}\n"}, ("[Runtime]", f"[{title}]"))
            self.assertEqual(len(problems), 1, problems)
            self.assertIn("engine/Engine-runtime.md: title", problems[0])
            self.assertIn("is generic; name the page's subject", problems[0])

    def test_a_title_that_names_its_subject_passes(self) -> None:
        title = "Tests of the runtime"
        self.assertEqual(self.check({"engine/Engine-runtime.md": f"# {title}\n"}, ("[Runtime]", f"[{title}]")), [])

    def test_a_label_that_differs_from_the_title_fails(self) -> None:
        self.assertEqual(
            self.check({}, ("[How routes work]", "[Overview]")),
            [
                "_Sidebar.md:12: label 'Overview' differs from the title 'How routes work' of "
                "engine/routes/Engine-routes.md; make them equal"
            ],
        )

    def test_a_title_with_code_and_brackets_equals_its_label(self) -> None:
        title = "The `Grid` [draft]"
        self.assertEqual(self.check({"engine/Engine-runtime.md": f"# {title}\n"}, ("[Runtime]", f"[{title}]")), [])

    def test_two_pages_with_one_title_fail(self) -> None:
        problems = self.check({"labs/evo/Evo-decisions.md": "# runtime\n"}, ("[Evo's decisions]", "[runtime]"))
        self.assertEqual(
            problems,
            [
                "labs/evo/Evo-decisions.md: title 'runtime' is also engine/Engine-runtime.md's; "
                "say in each what sets it apart"
            ],
        )

    def test_a_page_at_the_root_fails(self) -> None:
        problems = self.check({"Loose.md": "# Loose\n"}, ("- [Runtime]", "- [Loose](Loose)\n- [Runtime]"))
        self.assertEqual(problems, ["Loose.md: a page at the root; move it into its theme's folder (.docs-themes)"])

    def test_a_page_missing_from_the_sidebar_fails(self) -> None:
        problems = self.check({}, ("- [Runtime](Engine-runtime)\n", ""))
        self.assertEqual(problems, ["engine/Engine-runtime.md: not in _Sidebar.md; add it to the group of its folder"])

    def test_a_missing_sidebar_is_one_problem(self) -> None:
        pages = {name: text for name, text in themed_wiki(ROUTES).items() if name != "_Sidebar.md"}
        with tempfile.TemporaryDirectory() as directory:
            problems = cd.wiki_problems(write_pages(Path(directory), pages))
        self.assertEqual(problems, ["_Sidebar.md: missing; list every page in it, by section and group"])

    def test_an_entry_without_a_page_fails(self) -> None:
        problems = self.check({}, ("- [Runtime]", "- [Gone](Gone)\n- [Usage](Usage)\n- [Old](Runtime)\n- [Runtime]"))
        self.assertEqual(
            problems,
            [
                "_Sidebar.md:7: no page Gone",
                "_Sidebar.md:7: Gone is no page of this branch; remove the entry",
                "_Sidebar.md:8: Usage is no page of this branch; remove the entry",
                "_Sidebar.md:9: Runtime is a stub in moved/; list the page it names",
            ],
        )

    def test_an_entry_listed_twice_fails(self) -> None:
        problems = self.check({}, ("- [Evo](Evo)\n", "- [Evo](Evo)\n- [Runtime](Engine-runtime)\n"))
        self.assertEqual(problems, ["_Sidebar.md:23: Engine-runtime is already on line 7; keep one entry"])

    def test_a_page_of_the_theme_folder_in_a_group_fails(self) -> None:
        problems = self.check({}, ("- [Runtime](Engine-runtime)\n", ""), ("- [How", "- [Runtime](Engine-runtime)\n- [How"))
        self.assertEqual(
            problems,
            [
                "_Sidebar.md:11: Engine-runtime is in group 'Routes' but directly in engine/; "
                "move the page into the group's subfolder, or the entry out of the group"
            ],
        )

    def test_a_page_of_a_subfolder_outside_a_group_fails(self) -> None:
        problems = self.check(
            {"engine/routes/Engine-routes-grid.md": "# The grid\n"}, ("- [Runtime]", "- [The grid](Engine-routes-grid)\n- [Runtime]")
        )
        self.assertEqual(
            problems,
            ["_Sidebar.md:7: Engine-routes-grid is in folder engine/routes but in no group; move it into that folder's group"],
        )

    def test_a_group_with_pages_of_two_folders_fails(self) -> None:
        problems = self.check(
            {"engine/sound/Engine-sound.md": "# Playing sound\n"},
            ("- [Smoothing", "- [Playing sound](Engine-sound)\n- [Smoothing"),
        )
        self.assertEqual(
            problems,
            [
                "_Sidebar.md:13: Engine-sound of engine/sound/ is in group 'Routes', which holds engine/routes/; "
                "give each folder its own group"
            ],
        )

    def test_a_folder_in_two_groups_and_a_group_of_one_fail(self) -> None:
        split = "\n</details>\n\n<details>\n<summary>More routes</summary>\n\n- [Smoothing"
        self.assertEqual(
            self.check({}, ("- [Smoothing", split)),
            [
                "_Sidebar.md:19: Engine-routes-smoothing of engine/routes/ is in group 'More routes', but engine/routes/ "
                "has group 'Routes' on line 9; keep a folder in one group",
                "_Sidebar.md:9: group 'Routes' holds one page; a group has at least two",
                "_Sidebar.md:16: group 'More routes' holds one page; a group has at least two",
            ],
        )

    def test_a_page_in_another_themes_section_fails(self) -> None:
        problems = self.check({}, ("- [Evo's decisions](Evo-decisions)\n", ""), ("- [Runtime]", "- [Evo's decisions](Evo-decisions)\n- [Runtime]"))
        self.assertEqual(
            problems,
            [
                "_Sidebar.md:7: Evo-decisions of labs/evo/ is in section 'Engine', which holds engine/; "
                "give each folder its own section"
            ],
        )

    def test_an_entry_outside_every_section_fails(self) -> None:
        problems = self.check({}, ("- [Runtime](Engine-runtime)\n", ""), ("issues)\n", "issues)\n\n- [Runtime](Engine-runtime)\n"))
        self.assertEqual(
            problems, ["_Sidebar.md:3: Engine-runtime stands outside every section; move it into the section of engine/"]
        )

    def test_a_second_level_of_folders_or_groups_fails(self) -> None:
        deep = {"engine/routes/smooth/Engine-routes-smoothing.md": "# Smoothing a route\n"}
        self.assertEqual(
            self.check(deep, drop=("engine/routes/Engine-routes-smoothing.md",)),
            [
                "engine/routes/smooth/Engine-routes-smoothing.md: folder engine/routes/smooth is too deep; "
                "a theme has one level of subfolders"
            ],
        )
        inner = "\n<details>\n<summary>Deeper</summary>\n\n- [Smoothing a route](Engine-routes-smoothing)\n\n</details>\n"
        self.assertEqual(
            self.check({}, ("- [Smoothing a route](Engine-routes-smoothing)\n", inner)),
            [
                "_Sidebar.md:17: Engine-routes-smoothing is in a group inside a group; a section has one level of groups"
            ],
        )

    def test_two_sections_with_one_title_fail(self) -> None:
        problems = self.check({}, ("<b>Evo</b>", "<b>Engine</b>"))
        self.assertTrue(problems)
        for problem in problems:
            self.assertRegex(problem, r"^_Sidebar\.md:\d+: .*'Engine'")

    def test_two_groups_of_a_section_with_one_title_fail(self) -> None:
        sound = {
            "engine/sound/Engine-sound.md": "# Playing sound\n",
            "engine/sound/Engine-sound-mix.md": "# Mixing sound\n",
        }
        group = (
            "<details>\n<summary>routes</summary>\n\n- [Playing sound](Engine-sound)\n"
            "- [Mixing sound](Engine-sound-mix)\n\n</details>\n\n"
        )
        routes = "<details>\n<summary>Routes</summary>"
        self.assertEqual(
            self.check(sound, (routes, group + routes)),
            ["_Sidebar.md:17: group 'Routes' has the title of the group on line 9; give each its own"],
        )

    def test_a_section_or_group_without_a_title_fails(self) -> None:
        for summary in ("<summary>Routes</summary>\n", "<summary><b>Evo</b></summary>\n"):
            with self.subTest(summary):
                problems = self.check({}, (summary, ""))
                self.assertTrue(problems)
                for problem in problems:
                    self.assertRegex(problem, r"^_Sidebar\.md:\d+: ")

    def test_a_summary_with_an_attribute_names_its_group(self) -> None:
        self.assertEqual(self.check({}, ("<summary>Routes", '<summary class="x">Routes')), [])

    def test_a_generic_title_in_any_emphasis_fails(self) -> None:
        for title in ("*Overview*", "**Overview**", "_Overview_", "__Overview__"):
            with self.subTest(title):
                problems = self.check({"engine/Engine-runtime.md": f"# {title}\n"}, ("[Runtime]", f"[{title}]"))
                self.assertEqual(len(problems), 1, problems)
                self.assertIn("engine/Engine-runtime.md: title", problems[0])
                self.assertIn("is generic", problems[0])

    def test_a_title_keeps_the_underscores_inside_a_name(self) -> None:
        self.assertEqual(cd.plain_title("**The** `wiki_publish.py` _tool_"), "The wiki_publish.py tool")

    def test_an_entry_may_name_its_page_by_its_wiki_address(self) -> None:
        wiki = "https://github.com/SMB-M87/Kinetra/wiki"
        self.assertEqual(self.check({}, ("(Engine-runtime)", f"({wiki}/Engine-runtime)")), [])
        problems = self.check({}, ("- [Runtime]", f"- [Runtime]({wiki}/Engine-runtime)\n- [Runtime]"))
        self.assertEqual(problems, ["_Sidebar.md:8: Engine-runtime is already on line 7; keep one entry"])

    def test_an_entry_of_another_wiki_or_site_is_free(self) -> None:
        links = "- [Overview](https://github.com/SMB-M87/Kinetra-Lab/wiki/Evo)\n- [Site](https://example.com/Gone)\n"
        self.assertEqual(self.check({}, ("- [Runtime]", f"{links}- [Runtime]")), [])

    def test_an_entry_in_another_case_is_the_same_page(self) -> None:
        problems = self.check({}, ("- [Runtime]", "- [Runtime](engine-runtime)\n- [Runtime]"))
        self.assertEqual(problems, ["_Sidebar.md:8: Engine-runtime is already on line 7; keep one entry"])

    def test_a_commented_entry_is_missing(self) -> None:
        self.assertEqual(
            self.check({}, ("- [Runtime](Engine-runtime)\n", "<!--\n- [Runtime](Engine-runtime)\n-->\n")),
            ["engine/Engine-runtime.md: not in _Sidebar.md; add it to the group of its folder"],
        )

    def test_a_link_the_publisher_does_not_list_is_missing(self) -> None:
        for prefix in ("1. ", ""):
            with self.subTest(prefix):
                problems = self.check({}, ("- [Runtime]", f"\n{prefix}[Runtime]"))
                self.assertEqual(
                    problems, ["engine/Engine-runtime.md: not in _Sidebar.md; add it to the group of its folder"]
                )

    def test_two_folders_of_a_theme_each_have_their_own_group(self) -> None:
        sound = {
            "engine/sound/Engine-sound.md": "# Playing sound\n",
            "engine/sound/Engine-sound-mix.md": "# Mixing sound\n",
        }
        group = (
            "<details>\n<summary>Sound</summary>\n\n- [Playing sound](Engine-sound)\n"
            "- [Mixing sound](Engine-sound-mix)\n\n</details>\n\n"
        )
        routes = "<details>\n<summary>Routes</summary>"
        self.assertEqual(self.check(sound, (routes, group + routes)), [])

    def test_without_the_themes_file_the_rules_are_off(self) -> None:
        self.assertEqual(self.check({"Loose.md": "# Overview\n"}, drop=(".docs-themes",)), [])

    def test_the_rules_cannot_be_baselined(self) -> None:
        problems = self.check({"Loose.md": "# Loose\n", ".docs-baseline": "Loose: root\n"})
        self.assertIn("Loose.md: a page at the root; move it into its theme's folder (.docs-themes)", problems)


class WikiContentEdgeTest(unittest.TestCase):
    def check(self, changes: dict[str, str]) -> list[str]:
        with tempfile.TemporaryDirectory() as directory:
            return cd.wiki_problems(write_pages(Path(directory), {**GOOD_WIKI, **changes}))

    def test_a_lone_semicolon_line_is_skipped_in_every_kind(self) -> None:
        for diagram in ("sequenceDiagram\n    A->>B: hi\n    ;", "stateDiagram-v2\n    [*] --> A\n    ;", "classDiagram\n    A <|-- B\n    ;"):
            page = f"# Page\n\n```mermaid\n{diagram}\n```\n"
            self.assertEqual(self.check({"Page.md": page}), [], diagram)

    def test_a_header_with_a_semicolon_names_its_kind(self) -> None:
        page = "# Page\n\n```mermaid\nsequenceDiagram;\n    A->>B: hi\n```\n"
        self.assertEqual(self.check({"Page.md": page}), [])

    def test_statements_separated_by_semicolons_parse(self) -> None:
        self.assertEqual(self.check({"Page.md": mermaid("flowchart LR\n    A --> B; B --> C\n")}), [])

    def test_a_loose_node_inside_a_subgraph_fails(self) -> None:
        body = "flowchart LR\n    subgraph G [Group]\n        X\n    end\n    A --> B\n"
        self.assertEqual(self.check({"Page.md": mermaid(body)}), ["Page.md:8: node X is on no edge"])

    def test_an_edge_to_a_subgraph_links_its_source(self) -> None:
        body = "flowchart LR\n    subgraph G\n        X --> Y\n    end\n    A --> G\n"
        self.assertEqual(self.check({"Page.md": mermaid(body)}), [])

    def test_twelve_class_nodes_pass_and_thirteen_fail(self) -> None:
        def classes(count: int) -> str:
            return "classDiagram\n" + "".join(f"    C{i} <|-- C{i + 1}\n" for i in range(count - 1))

        self.assertEqual(self.check({"Page.md": mermaid(classes(12))}), [])
        self.assertEqual(
            self.check({"Page.md": mermaid(classes(13))}),
            ["Page.md:5: classDiagram has 13 nodes, more than 12; split it into smaller diagrams"],
        )

    def test_eight_sequence_participants_pass_and_nine_fail(self) -> None:
        def sequence(count: int) -> str:
            return "sequenceDiagram\n" + "".join(f"    P{i}->>P{i + 1}: m\n" for i in range(count - 1))

        self.assertEqual(self.check({"Page.md": mermaid(sequence(8))}), [])
        self.assertEqual(
            self.check({"Page.md": mermaid(sequence(9))}),
            ["Page.md:5: sequenceDiagram has 9 participants, more than 8; split it into smaller diagrams"],
        )

    def test_a_mermaid_example_inside_another_fence_is_not_a_diagram(self) -> None:
        page = "# Page\n\n````markdown\n```mermaid\nflowchart LR\n    A --> B\n    C\n```\n````\n"
        self.assertEqual(self.check({"Page.md": page}), [])

    def test_an_unclosed_mermaid_fence_is_still_checked(self) -> None:
        page = "# Page\n\n```mermaid\nflowchart LR\n    A --> B\n    C\n"
        self.assertEqual(self.check({"Page.md": page}), ["Page.md:6: node C is on no edge"])

    def test_a_page_of_exactly_half_table_rows_passes(self) -> None:
        page = "# Page\n\nText.\n\n| a | b |\n| - | - |\n"
        self.assertEqual(self.check({"Page.md": page}), [])
        self.assertEqual(
            self.check({"Page.md": page + "| c | d |\n"}),
            ["Page.md: 3 of 5 lines are table rows; draw it or split it"],
        )

    def test_a_table_without_outer_pipes_counts_as_table_rows(self) -> None:
        page = "# Page\n\na | b\n--|--\nc | d\ne | f\n"
        self.assertEqual(self.check({"Page.md": page}), ["Page.md: 4 of 5 lines are table rows; draw it or split it"])

    def test_a_repeated_baseline_entry_fails(self) -> None:
        table = "# Page\n\n| a |\n| - |\n| b |\n"
        problems = self.check({"Page.md": table, ".docs-baseline": "Page: table-page\nPage: table-page\n"})
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith(".docs-baseline:2:"), problems)

    def test_a_repeated_theme_folder_fails(self) -> None:
        themes = {**THEMED, ".docs-themes": "engine: Engine Engine\nengine: Eng Engine\nlabs/evo: Evo Evo\n"}
        problems = self.check(themes)
        self.assertTrue(any(problem.startswith(".docs-themes:2:") for problem in problems), problems)


if __name__ == "__main__":
    unittest.main()
