"""Checks tools/verify/impact.md, Kinetra's table of targeted tests, against the build and the
sources; no build, no network.

Kinetra-Lab's tools/verify/verify_impact.py reads the table on a pointer move, so it keeps
Lab's format: the columns of HEADER, globs in code spans, one CTest regex per row. Here the
table must also be complete: every suite has a row, every source file has a row, each row's
regex selects exactly its suites, and a row that applies to a file names every suite that
exercises it, by the include graph (a suite exercises the headers its sources include, the
implementation of each such header, and what that implementation includes in turn).

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import re
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "tools/verify/impact.md"
HEADER = ["Area", "Paths", "Level", "Preset", "Targets", "CTest regex", "Note"]
LEVELS = ("Docs", "Targeted", "Full")
# Kinetra has no fuzz preset; Lab's tool also accepts `fuzz`.
PRESETS = ("dev", "graphics")
CODE = re.compile(r"`([^`]*)`")
SUITE = re.compile(r"kinetra_add_doctest\(([^)]*)\)")
INCLUDE = re.compile(r'^#include [<"]([^>"]+)[>"]', re.M)
# Files that need a row: first-party sources and headers, and every file of tests/.
CODE_FILES = re.compile(r"^(src/(?!glad\.c).*\.(cpp|inc)|include/kinetra/.*\.h|tests/.*\.(cpp|h|txt))$")


def glob_regex(glob: str) -> re.Pattern[str]:
    """Lab's glob: `*` within a directory, `**` across directories, `?` one character."""
    out, i = [], 0
    while i < len(glob):
        if glob.startswith("**/", i):
            out.append("(?:.*/)?")
            i += 3
        elif glob.startswith("**", i):
            out.append(".*")
            i += 2
        elif glob[i] in "*?":
            out.append("[^/]*" if glob[i] == "*" else "[^/]")
            i += 1
        else:
            out.append(re.escape(glob[i]))
            i += 1
    return re.compile("".join(out) + r"\Z")


class Row:
    def __init__(self, number: int, cells: list[str]):
        self.number = number
        self.area, paths, self.level, self.preset, targets, regex, self.note = cells
        globs = CODE.findall(paths)
        self.include = [glob_regex(g) for g in globs if not g.startswith("!")]
        self.exclude = [glob_regex(g[1:]) for g in globs if g.startswith("!")]
        self.targets = [t for code in CODE.findall(targets) for t in code.split()]
        self.regexes = CODE.findall(regex)

    def applies(self, path: str) -> bool:
        return any(g.match(path) for g in self.include) and not any(g.match(path) for g in self.exclude)


def split_cells(line: str) -> list[str]:
    return [cell.strip().replace("\\|", "|") for cell in re.split(r"(?<!\\)\|", line.strip()[1:-1])]


def read_rows() -> list[Row]:
    lines = TABLE.read_text(encoding="utf-8").splitlines()
    start = next(i for i, line in enumerate(lines) if line.startswith("|") and split_cells(line) == HEADER)
    rows = []
    for number, line in enumerate(lines[start + 2 :], start + 3):
        if not line.startswith("|"):
            break
        rows.append(Row(number, split_cells(line)))
    return rows


def read_suites() -> dict[str, tuple[str, list[str], bool]]:
    """Every doctest suite of CMakeLists.txt: its CTest prefix, sources and graphics label."""
    suites = {}
    for call in SUITE.findall((ROOT / "CMakeLists.txt").read_text(encoding="utf-8")):
        name, *words = call.split()
        options: dict[str, list[str]] = {}
        key = ""
        for word in words:
            if word in ("PREFIX", "SOURCES", "LIBRARIES", "LABELS", "TIMEOUT"):
                key = word
                options[key] = []
            else:
                options[key].append(word)
        suites[name] = (options["PREFIX"][0], options["SOURCES"], "graphics" in options.get("LABELS", []))
    return suites


def tracked_files() -> list[str]:
    listing = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, check=True)
    return listing.stdout.splitlines()


class IncludeGraph:
    """Which first-party files each suite exercises, by its includes."""

    def __init__(self, files: list[str]):
        self.files = set(files)
        self.implementation = {}
        for cpp in (f for f in files if re.match(r"src/.*\.cpp$", f)):
            header = next(
                (h for h in self.includes(cpp) if Path(h).stem == Path(cpp).stem),
                # A file without a header of its name implements the first one it includes.
                next(iter(self.includes(cpp)), None),
            )
            if header:
                self.implementation.setdefault(header, []).append(cpp)

    def includes(self, path: str) -> list[str]:
        found = []
        for name in INCLUDE.findall((ROOT / path).read_text(encoding="utf-8")):
            for candidate in (f"include/{name}", str(Path(path).parent / name)):
                if candidate in self.files and candidate.endswith(".h"):
                    found.append(candidate)
                    break
        return found

    def exercised(self, sources: list[str]) -> set[str]:
        seen: set[str] = set()
        pending = list(sources)
        while pending:
            path = pending.pop()
            if path in seen:
                continue
            seen.add(path)
            pending += self.includes(path) + self.implementation.get(path, [])
        return seen


class ImpactTable(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rows = read_rows()
        cls.suites = read_suites()
        cls.files = tracked_files()

    def test_rows_are_well_formed(self):
        self.assertTrue(self.rows, "the table has no rows")
        for row in self.rows:
            with self.subTest(line=row.number):
                self.assertTrue(row.area and row.include, "a row needs an area and a path glob")
                self.assertIn(row.level, LEVELS)
                self.assertIn(row.preset, PRESETS)
                self.assertLessEqual(len(row.regexes), 1, "the CTest regex must be one code span")
                for regex in row.regexes:
                    re.compile(regex)

    def test_every_target_is_a_suite_in_its_preset_and_every_suite_has_a_row(self):
        named = set()
        for row in self.rows:
            for target in row.targets:
                with self.subTest(line=row.number, target=target):
                    self.assertIn(target, self.suites, "not a kinetra_add_doctest suite in CMakeLists.txt")
                    graphics = self.suites[target][2]
                    self.assertEqual(row.preset, "graphics" if graphics else "dev", "a suite's preset")
                named.add(target)
        self.assertEqual(sorted(set(self.suites) - named), [], "suites without a row")

    def test_each_regex_selects_exactly_the_suites_of_its_row(self):
        for row in self.rows:
            with self.subTest(line=row.number):
                wanted = {self.suites[t][0] for t in row.targets if t in self.suites}
                selected = set()
                for regex in row.regexes:
                    selected = {p for p, _, _ in self.suites.values() if re.search(regex, f"{p}:case")}
                self.assertEqual(sorted(selected), sorted(wanted))

    def test_every_source_file_has_a_row(self):
        missing = [f for f in self.files if CODE_FILES.match(f) and not any(r.applies(f) for r in self.rows)]
        self.assertEqual(missing, [], "files without a row, which Lab's tool shows as unmapped")

    def test_rows_name_every_suite_that_exercises_a_file(self):
        graph = IncludeGraph(self.files)
        missing: dict[str, list[str]] = {}
        for suite, (_, sources, _) in self.suites.items():
            for path in sorted(graph.exercised(sources)):
                if not CODE_FILES.match(path):
                    continue
                if not any(suite in r.targets for r in self.rows if r.applies(path)):
                    missing.setdefault(path, []).append(suite)
        self.assertEqual(missing, {}, "add each suite to a row of its file")

    def test_tool_globs_match_like_labs(self):
        self.assertTrue(glob_regex("src/**/*.cpp").match("src/simulation/physics.cpp"))
        self.assertTrue(glob_regex("**/CMakeLists.txt").match("CMakeLists.txt"))
        self.assertFalse(glob_regex("src/*.cpp").match("src/simulation/physics.cpp"))


if __name__ == "__main__":
    unittest.main()
