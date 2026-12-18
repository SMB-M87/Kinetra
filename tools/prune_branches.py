#!/usr/bin/env python3
"""Deletes the branches of a repository that hold no commits of their own.

Usage:
  prune_branches.py --repo OWNER/NAME [--min-age-days 7] [--dry-run]

Today a branch disappears only when its pull request merges; a branch pushed without commits of
its own and never given a pull request stays forever, and agent sessions cannot delete it (their
proxy refuses a branch delete). The ``prune-branches`` workflow runs this script weekly
(SMB-M87/Kinetra#443). A branch is deleted only when all of these hold:

- it is not the default branch and not protected;
- no open pull request has it as its head or as its base (a stacked pull request);
- it is 0 commits ahead of the default branch;
- its head commit is older than ``--min-age-days`` (7), so a branch a session has just made
  is left alone.

A branch without a common ancestor with the default branch (``bench-data``, ``media/*``) never
matches: GitHub cannot compare it, so the script skips it and says so. Every branch gets one
line in the log: kept and why, or deleted (``would delete`` in a dry run).

Needs Python 3 and GH_TOKEN (or GITHUB_TOKEN) with ``contents: write`` (``contents: read`` for a
dry run) and ``pull-requests: read``. Exit status: 0, 1 when GitHub refuses, 2 for invalid
arguments.
"""

from __future__ import annotations

import argparse
import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request
from datetime import datetime, timedelta, timezone

API = "https://api.github.com"
PAGE = 100


class Refused(Exception):
    """GitHub refused a call."""


class GitHub:
    """REST with one token. ``get`` answers None for a 404."""

    def __init__(self, token: str) -> None:
        self.token = token

    def send(self, path: str, method: str = "GET"):
        headers = {"Accept": "application/vnd.github+json", "User-Agent": "kinetra-prune-branches", "X-GitHub-Api-Version": "2022-11-28"}
        if self.token:
            headers["Authorization"] = f"Bearer {self.token}"
        request = urllib.request.Request(f"{API}/{path}", headers=headers, method=method)
        try:
            with urllib.request.urlopen(request, timeout=60) as response:
                body = response.read()
                return json.loads(body) if body else None
        except urllib.error.HTTPError as error:
            if error.code == 404 and method == "GET":
                return None
            detail = error.read().decode(errors="replace")[:300]
            raise Refused(f"{path} answered {error.code}: {detail}") from error
        except urllib.error.URLError as error:
            raise Refused(f"{path} could not be reached: {error.reason}") from error

    def get(self, path: str):
        return self.send(path)

    def delete(self, path: str) -> None:
        self.send(path, method="DELETE")


def get_all(github, path: str) -> list:
    """Every page of a list."""
    items: list = []
    page = 1
    while True:
        joiner = "&" if "?" in path else "?"
        batch = github.get(f"{path}{joiner}per_page={PAGE}&page={page}") or []
        items.extend(batch)
        if len(batch) < PAGE:
            return items
        page += 1


def quote(branch: str) -> str:
    """A branch name as one path segment; ``/`` in it is kept, as the refs routes expect."""
    return urllib.parse.quote(branch, safe="/")


def parse_time(text: str) -> datetime:
    return datetime.fromisoformat(text.replace("Z", "+00:00"))


def verdict(branch: dict, default: str, guards: dict[str, str], compare: dict | None, now: datetime, min_age: timedelta) -> tuple[bool, str]:
    """Whether to delete one branch, and why. ``compare`` is GitHub's answer to
    ``compare/<default>...<branch>``, or None when there is no common ancestor. ``guards`` maps
    the branches an open pull request uses to the reason they are kept."""
    name = branch["name"]
    if name == default:
        return False, "the default branch"
    if branch.get("protected"):
        return False, "protected"
    if name in guards:
        return False, guards[name]
    if compare is None:
        return False, f"no common ancestor with {default}, cannot compare"
    ahead = compare.get("ahead_by", 0)
    if ahead:
        return False, f"{ahead} commit{'s' if ahead != 1 else ''} ahead of {default}"
    head = compare.get("merge_base_commit") or {}
    if head.get("sha") != branch["commit"]["sha"]:
        return False, "head commit not found in the comparison"
    date = parse_time(head["commit"]["committer"]["date"])
    age = now - date
    if age < min_age:
        return False, f"0 ahead, but head commit is only {age.days} day{'s' if age.days != 1 else ''} old"
    return True, f"0 ahead of {default}, head commit {age.days} days old"


def prune(github, repo: str, dry_run: bool, min_age: timedelta, now: datetime | None = None, log=print) -> list[str]:
    """Deletes (or in a dry run names) the empty branches; answers their names."""
    now = now or datetime.now(timezone.utc)
    info = github.get(f"repos/{repo}")
    if info is None:
        raise Refused(f"repos/{repo} answered 404")
    default = info["default_branch"]
    pulls = get_all(github, f"repos/{repo}/pulls?state=open")
    # A pull request from a fork has a head of the same name in another repository: only this
    # repository's own heads guard a branch. GitHub keeps the owner's and name's case, which
    # --repo need not match. A base is always in this repository: a stacked pull request's base
    # is a branch that a merge must still find.
    guards: dict[str, str] = {}
    for pull in pulls:
        base = (pull.get("base") or {}).get("ref")
        if base:
            guards.setdefault(base, "base of an open pull request")
        if ((pull["head"].get("repo") or {}).get("full_name") or "").lower() == repo.lower():
            guards[pull["head"]["ref"]] = "head of an open pull request"
    branches = get_all(github, f"repos/{repo}/branches")
    pruned: list[str] = []
    for branch in sorted(branches, key=lambda b: b["name"]):
        name = branch["name"]
        compare = None
        if name != default and not branch.get("protected") and name not in guards:
            compare = github.get(f"repos/{repo}/compare/{quote(default)}...{quote(name)}")
        delete, why = verdict(branch, default, guards, compare, now, min_age)
        if not delete:
            log(f"keep {name}: {why}")
            continue
        if dry_run:
            log(f"would delete {name}: {why}")
        else:
            github.delete(f"repos/{repo}/git/refs/heads/{quote(name)}")
            log(f"deleted {name}: {why}")
        pruned.append(name)
    action = "would delete" if dry_run else "deleted"
    log(f"{repo}: {len(branches)} branches, {action} {len(pruned)}")
    return pruned


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", required=True, help="OWNER/NAME")
    parser.add_argument("--min-age-days", type=int, default=7, help="leave a branch whose head commit is younger")
    parser.add_argument("--dry-run", action="store_true", help="say what would be deleted, delete nothing")
    args = parser.parse_args(argv)
    if "/" not in args.repo:
        parser.error("--repo takes OWNER/NAME")
    if args.min_age_days < 1:
        parser.error("--min-age-days takes 1 or more")
    token = os.environ.get("GH_TOKEN") or os.environ.get("GITHUB_TOKEN") or ""
    try:
        prune(GitHub(token), args.repo, args.dry_run, timedelta(days=args.min_age_days))
    except Refused as error:
        print(f"GitHub refused: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
