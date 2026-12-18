#!/usr/bin/env python3
"""Find tests that make or fill a ``kinetra::Input`` themselves.

Usage: python3 tools/check_test_input.py [PATH ...]

A test gets the ``Input`` of each frame from a ``kinetra::SyntheticInput``
(``include/kinetra/view/synthetic_input.h``), which reports every edge once. An ``Input``
filled by hand and reused reports its edge twice, or holds a key that was never pressed
(rule: https://github.com/SMB-M87/Kinetra/wiki/Tools-testing#rules-for-tests).

Searches every ``*.cpp`` and ``*.h`` file under each PATH (default: the ``tests`` directory
of the repository this script is in) and prints one ``path:line: reason`` per finding:

- an assignment to a field of an ``Input`` through an object: ``pressed``, ``held``,
  ``clicked``, ``mouse_down``, ``right_clicked``, ``right_mouse_down``, ``wheel``, ``text``,
  ``mouse`` and ``focus_lost``, or ``pressed.fill(...)`` and ``held.fill(...)``;
- an ``Input`` a test constructs: ``Input name;``, ``Input name{...}`` or ``Input{}``.

An ``Input`` initialized from a call (``Input frame = device.next_frame();``), a parameter
(``const Input &``) and a comparison (``==``) are fine. Comments are not searched.

What it cannot see: an empty ``{}`` passed where a function takes an ``Input``, and a field
of another type with one of these names; give such a field another name.

Exit status: 0 without findings, 1 with findings, 2 when a PATH does not exist.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

FIELDS = "pressed|held|clicked|mouse_down|right_clicked|right_mouse_down|wheel|text|focus_lost"
# A member reached through an object (`input.clicked`, `frame().held[i]`, `it->wheel`), then
# an assignment; `==` is a comparison. A designated initializer (`{.text = ...}`) has no object.
ASSIGNED = re.compile(
    rf"[\w\])](?:\.|->)(?:(?:{FIELDS})(?:\s*\[[^\]]*\])?|mouse(?:\.[xy])?)\s*(?:[-+*/]|<<|>>)?=(?!=)"
)
FILLED = re.compile(r"[\w\])](?:\.|->)(?:pressed|held)\.fill\s*\(")
DECLARED = re.compile(r"(?<![\w:<])(?:kinetra::)?Input\s+[A-Za-z_]\w*\s*(?:;|\{)")
TEMPORARY = re.compile(r"(?<![\w:<])(?:kinetra::)?Input\s*(?:\{\s*\}|\(\s*\))")
COMMENT = re.compile(r"//.*$")

CHECKS = (
    (ASSIGNED, "assigns a field of an Input"),
    (FILLED, "fills the keys of an Input"),
    (DECLARED, "constructs an Input"),
    (TEMPORARY, "constructs an Input"),
)


def findings(text: str) -> list[tuple[int, str]]:
    """The findings in one file's text, as (line number, reason), in line order."""
    found = []
    for number, line in enumerate(text.splitlines(), start=1):
        code = COMMENT.sub("", line)
        for pattern, reason in CHECKS:
            if pattern.search(code):
                found.append((number, reason))
                break
    return found


def main(arguments: list[str]) -> int:
    roots = [Path(argument) for argument in arguments] or [Path(__file__).resolve().parent.parent / "tests"]
    missing = [root for root in roots if not root.exists()]
    if missing:
        print("check_test_input: no such path: " + ", ".join(map(str, missing)), file=sys.stderr)
        return 2
    count = 0
    for root in roots:
        files = [root] if root.is_file() else sorted(p for p in root.rglob("*") if p.suffix in (".cpp", ".h"))
        for path in files:
            for number, reason in findings(path.read_text(encoding="utf-8")):
                print(f"{path}:{number}: {reason}; get it from a kinetra::SyntheticInput")
                count += 1
    if count:
        print(f"check_test_input: {count} finding(s); see https://github.com/SMB-M87/Kinetra/wiki/Tools-testing, Rules for tests", file=sys.stderr)
        return 1
    print(f"No test makes or fills an Input itself under {', '.join(map(str, roots))}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
