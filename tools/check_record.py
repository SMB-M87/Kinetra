#!/usr/bin/env python3
"""Checks that a pull request carries a complete record before it merges (SMB-M87/Kinetra#230).

Usage:
  check_record.py --event PATH                     # in CI: the pull_request event payload
  check_record.py --body FILE [--range A..B]       # locally, before opening or updating a PR

The description is the record of a change and becomes its design page in the wiki
(https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-pull-request-description). It fails the check when a required section is
missing or empty: ``## What and why``, ``## Verification`` and ``## Review notes``, and with a
``## Problem`` also ``## Decisions`` and ``## Test plan``. Headings inside HTML comments and fenced
code do not count, so the template left unfilled fails. The effort line is not checked: the
placeholder ``Effort: counted by the orchestrator at the merge`` passes.

It warns, without failing, for each commit whose ``Co-Authored-By:`` names an agent but which has
no session trailer (``Claude-Session:`` or another ``*-Session:``), and for agent commits in a
pull request whose ``## Review notes`` have no ``Sessions:`` line (https://github.com/SMB-M87/Kinetra/wiki/Work-github#tracing-the-work-of-agents).
In GitHub Actions the findings become annotations; with ``$GITHUB_STEP_SUMMARY`` set they also go
into the run's summary.

Pull requests the automation opens pass untouched: Dependabot's, and the branches
``chore/kinetra-pointer`` (lab-pointer) and ``chore/wiki-history`` (wiki-history).

Exit status: 0 complete (warnings allowed) or skipped, 1 incomplete, 2 invalid arguments.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from dataclasses import dataclass
from typing import Callable, Mapping

REQUIRED = ("What and why", "Verification", "Review notes")
PLAN = ("Decisions", "Test plan")
SKIP_HEADS = {
    "chore/kinetra-pointer": "the lab-pointer workflow's pull request",
    "chore/wiki-history": "the wiki-history workflow's pull request",
}
# Words in a Co-Authored-By trailer that name an agent rather than a person.
AGENT_WORDS = ("claude", "anthropic", "copilot", "codex", "openai", "cursor", "devin", "gemini")

COMMENT = re.compile(r"<!--.*?(?:-->|\Z)", re.DOTALL)
FENCE = re.compile(r"^\s{0,3}(`{3,}|~{3,})")
HEADING = re.compile(r"^\s{0,3}##[ \t]+(.*?)[ \t#]*$")
TRAILER = re.compile(r"^([A-Za-z][A-Za-z0-9-]*):[ \t]*(.+)$")
# Searched in the Review notes only, where the template puts it and the warning says.
SESSIONS_LINE = re.compile(r"^\s*Sessions:", re.MULTILINE)


@dataclass
class Commit:
    sha: str
    message: str


@dataclass
class Result:
    skipped: str | None
    problems: list[str]
    warnings: list[str]


def sections(body: str) -> dict[str, str]:
    """The level-2 sections of a Markdown body, by heading, with their text stripped.

    HTML comments are removed first and headings inside fenced code are ignored. A repeated
    heading adds to the same section; a ``###`` heading belongs to the section above it.
    """
    found: dict[str, list[str]] = {}
    current: list[str] | None = None
    fence: str | None = None
    for line in COMMENT.sub("", body.replace("\r\n", "\n")).split("\n"):
        mark = FENCE.match(line)
        if fence is None and mark:
            fence = mark.group(1)
        elif fence is not None and mark and mark.group(1)[0] == fence[0] \
                and len(mark.group(1)) >= len(fence):
            fence = None
        elif fence is None:
            heading = HEADING.match(line)
            if heading:
                current = found.setdefault(heading.group(1).strip(), [])
                continue
        if current is not None:
            current.append(line)
    return {title: "\n".join(lines).strip() for title, lines in found.items()}


def unfenced(text: str) -> str:
    """The text without its fenced code blocks, fences included."""
    kept: list[str] = []
    fence: str | None = None
    for line in text.split("\n"):
        mark = FENCE.match(line)
        if fence is None and mark:
            fence = mark.group(1)
        elif fence is not None and mark and mark.group(1)[0] == fence[0] \
                and len(mark.group(1)) >= len(fence):
            fence = None
        elif fence is None:
            kept.append(line)
    return "\n".join(kept)


def body_problems(body: str) -> list[str]:
    """What the description lacks, one line per missing or empty section."""
    parts = sections(body)
    wanted = list(REQUIRED)
    if "Problem" in parts:
        wanted += PLAN
    problems = []
    for title in wanted:
        if title not in parts:
            why = " (a description with `## Problem` needs it)" if title in PLAN else ""
            problems.append(f"the description lacks `## {title}`{why}")
        elif not parts[title]:
            problems.append(f"`## {title}` in the description is empty")
    return problems


def trailers(message: str) -> list[tuple[str, str]]:
    """The trailers of a commit message: the ``Key: value`` lines of its last paragraph."""
    paragraphs = [p for p in re.split(r"\n\s*\n", message.strip()) if p.strip()]
    if len(paragraphs) < 2:
        return []
    found = []
    for line in paragraphs[-1].splitlines():
        match = TRAILER.match(line.strip())
        if match:
            found.append((match.group(1).lower(), match.group(2)))
    return found


def is_agent_commit(message: str) -> bool:
    return any(key == "co-authored-by" and any(w in value.lower() for w in AGENT_WORDS)
               for key, value in trailers(message))


def has_session(message: str) -> bool:
    return any(key.endswith("-session") for key, _ in trailers(message))


def commit_warnings(commits: list[Commit], body: str) -> list[str]:
    agents = [c for c in commits if is_agent_commit(c.message)]
    warnings = []
    for commit in agents:
        if not has_session(commit.message):
            subject = commit.message.strip().splitlines()[0] if commit.message.strip() else ""
            warnings.append(f"commit {commit.sha[:10]} ({subject}) has an agent as Co-Authored-By "
                            "but no session trailer such as Claude-Session:")
    if agents and not SESSIONS_LINE.search(unfenced(sections(body).get("Review notes", ""))):
        warnings.append("agent commits, but the description has no `Sessions:` line in its Review notes")
    return warnings


def skip_reason(author: str, head: str) -> str | None:
    """Why a pull request opened by the automation is not checked; None for any other."""
    if author == "dependabot[bot]" or head.startswith("dependabot/"):
        return "a Dependabot pull request"
    return SKIP_HEADS.get(head)


def check(body: str, commits: list[Commit], author: str = "", head: str = "") -> Result:
    reason = skip_reason(author, head)
    if reason:
        return Result(reason, [], [])
    return Result(None, body_problems(body), commit_warnings(commits, body))


def git_commits(revision_range: str) -> list[Commit]:
    """The commits in a range such as ``origin/main..HEAD``, oldest first."""
    out = subprocess.run(["git", "log", "--reverse", "--format=%H%x00%B%x1e", revision_range],
                         check=True, capture_output=True, text=True).stdout
    commits = []
    for record in out.split("\x1e"):
        if "\x00" in record:
            sha, message = record.split("\x00", 1)
            commits.append(Commit(sha.strip(), message))
    return commits


def summary(result: Result) -> str:
    lines = ["### Pull request record", ""]
    if result.skipped:
        return "\n".join(lines + [f"Skipped: {result.skipped}.", ""])
    if not result.problems and not result.warnings:
        lines.append("Complete.")
    for problem in result.problems:
        lines.append(f"- :x: {problem}")
    for warning in result.warnings:
        lines.append(f"- :warning: {warning}")
    if result.problems:
        lines += ["", "Template and rules: https://github.com/SMB-M87/Kinetra/wiki/Work-workflow#the-pull-request-description."]
    return "\n".join(lines + [""])


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Check a pull request's record.")
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--event", help="the pull_request event payload ($GITHUB_EVENT_PATH)")
    source.add_argument("--body", help="a file with the description")
    parser.add_argument("--range", dest="revision_range",
                        help="the commits to check, such as origin/main..HEAD")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None, env: Mapping[str, str] = os.environ,
         read_commits: Callable[[str], list[Commit]] = git_commits) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    author = head = ""
    revision_range = args.revision_range
    if args.event:
        with open(args.event, encoding="utf-8") as file:
            pull = json.load(file).get("pull_request") or {}
        body = pull.get("body") or ""
        author = (pull.get("user") or {}).get("login", "")
        head = (pull.get("head") or {}).get("ref", "")
        base_sha = (pull.get("base") or {}).get("sha")
        head_sha = (pull.get("head") or {}).get("sha")
        if not revision_range and base_sha and head_sha:
            revision_range = f"{base_sha}..{head_sha}"
    else:
        with open(args.body, encoding="utf-8") as file:
            body = file.read()

    commits: list[Commit] = []
    unread = None
    if revision_range and not skip_reason(author, head):
        try:
            commits = read_commits(revision_range)
        except (OSError, subprocess.CalledProcessError) as error:
            unread = f"could not read the commits {revision_range}: {error}"

    result = check(body, commits, author, head)
    if unread:
        result.warnings.append(unread)

    annotate = env.get("GITHUB_ACTIONS") == "true"
    if result.skipped:
        print(f"skipped: {result.skipped}")
    for problem in result.problems:
        print(f"::error::{problem}" if annotate else f"error: {problem}")
    for warning in result.warnings:
        print(f"::warning::{warning}" if annotate else f"warning: {warning}")
    if not result.skipped and not result.problems:
        print("record complete" + (f", {len(result.warnings)} warning(s)" if result.warnings else ""))
    if env.get("GITHUB_STEP_SUMMARY"):
        with open(env["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as file:
            file.write(summary(result))
    return 1 if result.problems else 0


if __name__ == "__main__":
    sys.exit(main())
