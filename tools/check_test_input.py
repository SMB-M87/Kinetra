#!/usr/bin/env python3

from __future__ import annotations

import re
import sys
from pathlib import Path

FIELDS = "pressed|held|clicked|mouse_down|right_clicked|right_mouse_down|wheel|text|focus_lost"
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
