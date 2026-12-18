# Comments of tools/tests/test_check_docs.py

Raw material, not published: the comments removed from `tools/tests/test_check_docs.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests for checks of tools/check_docs.py: every YAML file in .github/ISSUE_TEMPLATE must
parse (SMB-M87/Kinetra#389), every file in .agents/budget.txt stays within its size limit
(SMB-M87/Kinetra#433), the wiki branch's pages and main's links to them hold (#436), and the
wiki's diagrams parse, stay small and leave no node loose, with no table page and a baseline, and
its pages sit in the theme folders of .docs-themes under their theme's prefix (#437).

Run: python3 -B -m unittest discover -s tools/tests -p test_check_docs.py
"""
````

Before: `from __future__ import annotations`

## Line 94

````python
"""The size budget of the mandatory reading in .agents/budget.txt (SMB-M87/Kinetra#433)."""
````

Before: `def check(self, budget: str | None, files: dict[str, str]) -> list[str]:`

## Line 137

````python
"""Edges of the budget check that a caller sees: odd input, several problems, and main's exit status."""
````

Before: `def root_with(self, directory: str, budget: str, files: dict[str, str]) -> Path:`

## Line 149

````python
# "²" passes str.isdigit() but int() refuses it: the check must report the line, not crash.
````

Before: `with tempfile.TemporaryDirectory() as directory:`

## Line 210

````python
"""--wiki <dir>: a checkout of the wiki branch in the wiki's layout (#436)."""
````

Before: `def check(self, changes: dict[str, str]) -> list[str]:`

## Line 261

````python
# docs/a.md leaves main, so its page must be on the branch.
````

Before: `self.assertEqual(problems, ["Home.md:3: no heading #gone in Project-overview", "Home.md:3: no page A"])`

## Line 276

````python
"""On main, a link to https://github.com/SMB-M87/Kinetra/wiki/<Page> names a wiki-branch page."""
````

Before: `def git(self, root: Path, *arguments: str) -> None:`

## Line 324

````python
"""Tester's cases for the --wiki check and main's wiki URLs, from the contract in check_docs.py (#436)."""
````

Before: `def check(self, changes: dict[str, str]) -> list[str]:`

## Line 385

````python
"""Main's check covers the wiki branch's pages and takes them from a directory; CI needs the ref (#473)."""
````

Before: `def main_repository(self, directory: str, files: dict[str, str]) -> Path:`

## Line 442

````python
# Another repository, such as Kinetra-Lab running this script, has no wiki branch to fetch.
````

Before: `self.assertEqual(self.run_main([str(root)], ci="true")[0], 0)`

## Line 457

````python
# Diagrams from the wiki branch, which GitHub renders (2026-12-18): Workflow, Architecture,
````

Before: `RENDERED = {`

## Line 458

````python
# Engine-launcher-overlays, Github, Simulation and a cut of Architecture's class diagram.
````

Before: `RENDERED = {`

## Line 538

````python
"""--wiki <dir>: Mermaid diagrams parse, stay small and have no loose node; no table page;
    a baseline excuses known failures and only shrinks (#437)."""
````

Before: `def check(self, pages: dict[str, str]) -> list[str]:`

## Line 659

````python
"""--wiki <dir>: pages sit in the theme folders of .docs-themes and carry their theme's prefix;
    the root and moved/ are exempt; without the file the rule is off (#437)."""
````

Before: `def check(self, changes: dict[str, str], drop: tuple[str, ...] = ()) -> list[str]:`

## Line 741

````python
"""--wiki <dir>, tester's cases (#437): the edges of the diagram, table, baseline and theme rules
    that a reader of the issue expects and a careless parser gets wrong."""
````

Before: `def check(self, changes: dict[str, str]) -> list[str]:`

## Line 758

````python
# Mermaid allows several statements on one line, split by ';'; GitHub renders this.
````

Before: `self.assertEqual(self.check({"Page.md": mermaid("flowchart LR\n    A --> B; B --> C\n")}), [])`

## Line 794

````python
# An unclosed fence runs to the end of the page, and GitHub renders the diagram.
````

Before: `page = "# Page\n\n'''mermaid\nflowchart LR\n    A --> B\n    C\n"`

## Line 807

````python
# GitHub renders a table whose rows do not start with '|'.
````

Before: `page = "# Page\n\na | b\n--|--\nc | d\ne | f\n"`

## Line 812

````python
# The baseline only shrinks; a repeated line would hide a removal.
````

Before: `table = "# Page\n\n| a |\n| - |\n| b |\n"`
