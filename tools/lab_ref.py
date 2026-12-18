#!/usr/bin/env python3
"""Names the Kinetra-Lab commit that CI's `lab` job builds against a Kinetra change.

The job builds Kinetra-Lab with `external/Kinetra` replaced by the Kinetra commit under test,
so a Kinetra change that breaks Lab shows up on its own pull request (SMB-M87/Kinetra#369).
A Kinetra change that breaks Lab on purpose comes with a Lab pull request that links it and
moves `external/Kinetra`; the job builds that Lab pull request instead of Lab `main`.

    python3 tools/lab_ref.py --pr 370          # a Kinetra pull request
    python3 tools/lab_ref.py --commit <sha>    # a push to main: the pull request it merged

Only a Lab pull request whose branch is in Kinetra-Lab itself is paired, never a fork's: the
run on main saves the compiler cache that every pull request restores, so it must not build
code from outside the repositories.

Prints its notes, then `ref=<Lab ref>`, `pull=<Lab pull request or empty>` and
`kinetra_pr=<number or empty>`, one per line, on stdout (where Actions reads annotations),
and appends the three to $GITHUB_OUTPUT when that is set. Reads the public REST API, with
$GITHUB_TOKEN when set (for the rate limit). Any API failure falls back to Lab
`main` with a warning: a resolver that cannot read GitHub must not block a pull request on its
own, and Lab `main` is the build most changes need. See https://github.com/SMB-M87/Kinetra/wiki/Tools#lab_refpy.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
import urllib.request
from typing import Callable

KINETRA = "SMB-M87/Kinetra"
LAB = "SMB-M87/Kinetra-Lab"
# The branch of tools/lab_pointer.sh: its description lists the Kinetra pull requests it brings,
# but it is a pointer move, not a fix that belongs to one of them.
POINTER_BRANCH = "chore/kinetra-pointer"
POINTER_PATH = "external/Kinetra"
PAGE = 100

Api = Callable[[str], object]


def github_api(path: str) -> object:
    """One GET on the REST API; the decoded JSON."""
    request = urllib.request.Request(f"https://api.github.com/{path}")
    request.add_header("Accept", "application/vnd.github+json")
    token = os.environ.get("GITHUB_TOKEN")
    if token:
        request.add_header("Authorization", f"Bearer {token}")
    with urllib.request.urlopen(request, timeout=30) as answer:
        return json.load(answer)


def links(body: str | None, number: int, kinetra: str = KINETRA) -> bool:
    """Whether a description links Kinetra pull request `number`: `SMB-M87/Kinetra#n`,
    `Kinetra#n` or its URL. `Kinetra-Lab#n` and `#n` alone are Lab's own numbers."""
    owner, name = kinetra.split("/")
    short = rf"(?<![\w/-])(?:{re.escape(owner)}/)?{re.escape(name)}#{number}(?!\d)"
    url = rf"github\.com/{re.escape(kinetra)}/(?:pull|issues)/{number}(?!\d)"
    return re.search(f"{short}|{url}", body or "", re.IGNORECASE) is not None


def pages(api: Api, path: str) -> list:
    """Every item of a listing, page by page: `--paginate` style without gh."""
    items: list = []
    page = 1
    while True:
        batch = api(f"{path}{'&' if '?' in path else '?'}per_page={PAGE}&page={page}")
        if not isinstance(batch, list):
            raise RuntimeError(f"{path}: expected a list")
        items += batch
        if len(batch) < PAGE:
            return items
        page += 1


def kinetra_pr_of(api: Api, sha: str, kinetra: str = KINETRA) -> int | None:
    """The pull request a commit on main merged, or None for a direct push."""
    pulls = api(f"repos/{kinetra}/commits/{sha}/pulls")
    if not isinstance(pulls, list) or not pulls:
        return None
    merged = [p for p in pulls if p.get("merge_commit_sha") == sha] or pulls
    return int(merged[0]["number"])


def paired_lab_pulls(api: Api, number: int, kinetra: str = KINETRA, lab: str = LAB) -> list[int]:
    """Open Lab pull requests from Lab's own branches that link Kinetra pull request `number`
    and move the pointer, newest first. A fork's pull request is never built: see the top."""
    found = []
    for pull in pages(api, f"repos/{lab}/pulls?state=open"):
        head = pull.get("head") or {}
        if (head.get("repo") or {}).get("full_name") != lab or head.get("ref") == POINTER_BRANCH:
            continue
        if not links(pull.get("body"), number, kinetra):
            continue
        files = pages(api, f"repos/{lab}/pulls/{pull['number']}/files")
        if any(f.get("filename") == POINTER_PATH for f in files):
            found.append(int(pull["number"]))
    return sorted(found, reverse=True)


def resolve(api: Api, pr: int | None, commit: str | None, note: Callable[[str], None],
            kinetra: str = KINETRA, lab: str = LAB) -> dict[str, str]:
    """The Lab ref to build: the newest paired Lab pull request, else Lab main."""
    result = {"ref": "main", "pull": "", "kinetra_pr": ""}
    try:
        if pr is None and commit:
            pr = kinetra_pr_of(api, commit, kinetra)
            if pr is None:
                note(f"No pull request merged {commit[:7]}: building Lab main.")
                return result
        if pr is None:
            note("No Kinetra pull request given: building Lab main.")
            return result
        result["kinetra_pr"] = str(pr)
        pulls = paired_lab_pulls(api, pr, kinetra, lab)
    except Exception as error:  # noqa: BLE001 - any read failure falls back to Lab main
        note(f"::warning title=Lab pull requests not read::{error}; building Lab main.")
        return result
    if not pulls:
        note(f"No open {lab} pull request links {kinetra}#{pr} and moves {POINTER_PATH}: building Lab main.")
        return result
    if len(pulls) > 1:
        others = ", ".join(f"#{n}" for n in pulls[1:])
        note(f"::notice title=Several Lab pull requests::{lab}#{pulls[0]} is built; {others} also link {kinetra}#{pr}.")
    result["ref"] = f"refs/pull/{pulls[0]}/head"
    result["pull"] = str(pulls[0])
    note(f"{lab}#{pulls[0]} links {kinetra}#{pr} and moves {POINTER_PATH}: building it instead of Lab main.")
    return result


def main(argv: list[str] | None = None, api: Api = github_api) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    which = parser.add_mutually_exclusive_group()
    which.add_argument("--pr", type=int, help="the Kinetra pull request under test")
    which.add_argument("--commit", help="a commit on Kinetra main: the pull request it merged")
    args = parser.parse_args(argv)
    result = resolve(api, args.pr, args.commit, print)
    lines = [f"{key}={value}" for key, value in result.items()]
    print("\n".join(lines))
    output = os.environ.get("GITHUB_OUTPUT")
    if output:
        with open(output, "a", encoding="utf-8") as out:
            out.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
