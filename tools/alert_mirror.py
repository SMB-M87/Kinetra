#!/usr/bin/env python3
"""Keeps one issue per open code-scanning alert of a repository, so agent sessions can read them.

Usage:
  alert_mirror.py --repo OWNER/NAME [--ref refs/heads/main] [--exclude PREFIX ...] [--dry-run]

Agent sessions get 403 on ``code-scanning/alerts``; a workflow's token with
``security-events: read`` does not (https://github.com/SMB-M87/Kinetra/wiki/Work-github#code-scanning). Each run reads every open
alert on the ref and makes the issues match:

- An open alert without an issue gets one: title ``Code scanning: <rule id> in <path>``, a body
  with the rule, file, line, message, severity and the alert's link, the labels ``area:ci`` and
  ``next``, and the milestone of the version in the making (the open milestone with the lowest
  ``vX.Y.Z`` title). Labels and milestone are set only then: after that, the issue is the
  sessions'.
- An issue is found by the hidden marker ``<!-- code-scanning-alert: <number> -->`` in its
  body, among all issues with ``area:ci``, open or closed, so a run never makes a second one.
- An open alert whose issue is closed reopens it. When what the body shows of the alert changes
  (a fingerprint of rule, file, line, severity and message in the marker), the body is
  rewritten; an edit of the body otherwise stays, but notes belong in comments.
- An open issue whose alert is no longer open on the ref (fixed, dismissed, or gone) gets a
  comment that says so and is closed.

The mirror never dismisses an alert: that stays with the user. Alerts whose path starts with
an ``--exclude`` prefix are left out and named in the log: vendored ``third_party/`` in both
repositories, and in Kinetra-Lab also ``external/Kinetra/``, which Kinetra scans itself.

Needs Python 3 and GH_TOKEN (or GITHUB_TOKEN) in the environment. Exit status: 0, 1 when
GitHub refuses, 2 for invalid arguments.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
import urllib.error
import urllib.request

API = "https://api.github.com"
PAGE = 100
AREA = "area:ci"
STATE = "next"
MARKER = "<!-- code-scanning-alert: {number} {fingerprint} -->"
MARKER_PATTERN = re.compile(r"<!-- code-scanning-alert: (\d+)(?: ([0-9a-f]+))? -->")
VERSION = re.compile(r"^v(\d+)\.(\d+)\.(\d+)$")


class Refused(Exception):
    """GitHub refused a call."""


class GitHub:
    """REST with one token. ``get`` answers None for a 404."""

    def __init__(self, token: str) -> None:
        self.token = token

    def send(self, path: str, payload: dict | None = None, method: str = "GET"):
        headers = {"Accept": "application/vnd.github+json", "User-Agent": "kinetra-alert-mirror", "X-GitHub-Api-Version": "2022-11-28"}
        if self.token:
            headers["Authorization"] = f"Bearer {self.token}"
        data = json.dumps(payload).encode() if payload is not None else None
        request = urllib.request.Request(f"{API}/{path}", data=data, headers=headers, method=method)
        try:
            with urllib.request.urlopen(request, timeout=60) as response:
                return json.load(response)
        except urllib.error.HTTPError as error:
            if error.code == 404 and method == "GET":
                return None
            detail = error.read().decode(errors="replace")[:300]
            raise Refused(f"{path} answered {error.code}: {detail}") from error
        except urllib.error.URLError as error:
            raise Refused(f"{path} could not be reached: {error.reason}") from error

    def get(self, path: str):
        return self.send(path)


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


def path_of(alert: dict) -> str:
    return alert.get("most_recent_instance", {}).get("location", {}).get("path", "")


def severity_of(alert: dict) -> str:
    rule = alert.get("rule", {})
    security = rule.get("security_severity_level")
    severity = rule.get("severity") or "unknown"
    return f"{security} (security), {severity}" if security else severity


def title_of(alert: dict) -> str:
    return f"Code scanning: {alert.get('rule', {}).get('id', '?')} in {path_of(alert) or '?'}"


def body_of(alert: dict) -> str:
    rule = alert.get("rule", {})
    instance = alert.get("most_recent_instance", {})
    location = instance.get("location", {})
    message = " ".join((instance.get("message", {}).get("text") or "").split())
    tool = alert.get("tool", {}).get("name") or "code scanning"
    line = location.get("start_line")
    lines = [
        f"{tool} reports [alert #{alert['number']}]({alert.get('html_url', '')}) on `{instance.get('ref', '')}`.",
        "",
        f"- **Rule:** `{rule.get('id', '?')}`: {rule.get('description', '')}",
        f"- **File:** `{location.get('path', '?')}`" + (f", line {line}" if line else ""),
        f"- **Severity:** {severity_of(alert)}",
        f"- **Message:** {message}",
        "",
        "Fix it in a pull request that closes this issue; the alert closes when the fix reaches the branch. "
        "If it is a false positive or will not be fixed, argue that here: dismissing an alert stays with the user, in the Security tab.",
        "",
        "_Kept by the `alert-mirror` workflow (https://github.com/SMB-M87/Kinetra/wiki/Work-github#code-scanning): it rewrites this body when the alert moves, so put notes in comments, and closes the issue when the alert is fixed or dismissed._",
        "",
        MARKER.format(number=alert["number"], fingerprint=fingerprint_of(alert)),
    ]
    return "\n".join(lines)


def fingerprint_of(alert: dict) -> str:
    """A short hash of what the body shows of the alert, so a run knows the alert moved without
    comparing the whole body, which sessions and the user may edit."""
    rule = alert.get("rule", {})
    instance = alert.get("most_recent_instance", {})
    location = instance.get("location", {})
    shown = [rule.get("id"), rule.get("description"), location.get("path"), location.get("start_line"),
             severity_of(alert), " ".join((instance.get("message", {}).get("text") or "").split()), instance.get("ref")]
    return hashlib.sha256(json.dumps(shown).encode()).hexdigest()[:12]


def marker_of(issue: dict) -> int | None:
    found = MARKER_PATTERN.search(issue.get("body") or "")
    return int(found.group(1)) if found else None


def marked_fingerprint(issue: dict) -> str | None:
    found = MARKER_PATTERN.search(issue.get("body") or "")
    return found.group(2) if found else None


def current_milestone(milestones: list[dict]) -> int | None:
    """The open milestone with the lowest vX.Y.Z title: the version in the making."""
    versions = []
    for milestone in milestones:
        match = VERSION.match(milestone.get("title", ""))
        if match and milestone.get("state", "open") == "open":
            versions.append((tuple(int(part) for part in match.groups()), milestone["number"]))
    return min(versions)[1] if versions else None


def closing_note(number: int, alert: dict | None) -> tuple[str, str]:
    """The comment and state_reason for an issue whose alert is no longer open."""
    if alert is None:
        return f"Alert #{number} no longer exists, so this issue closes.", "not_planned"
    state = alert.get("state", "?")
    if state == "fixed":
        return f"Alert #{number} is fixed, so this issue closes.", "completed"
    if state == "dismissed":
        reason = alert.get("dismissed_reason") or "no reason given"
        comment = alert.get("dismissed_comment")
        text = f"Alert #{number} was dismissed ({reason}{': ' + comment if comment else ''}), so this issue closes."
        return text, "not_planned"
    return f"Alert #{number} is no longer open on the branch (state `{state}`), so this issue closes.", "not_planned"


def mirror(github, repo: str, ref: str, exclude: list[str], dry_run: bool, log=print) -> int:
    """Makes the issues match the alerts. Returns the number of writes (made or, dry, planned)."""
    alerts = []
    for alert in get_all(github, f"repos/{repo}/code-scanning/alerts?state=open&ref={ref}"):
        if any(path_of(alert).startswith(prefix) for prefix in exclude):
            line = alert.get("most_recent_instance", {}).get("location", {}).get("start_line")
            log(f"leave out alert #{alert['number']} ({alert.get('rule', {}).get('id', '?')} at {path_of(alert)}:{line}): excluded path")
        else:
            alerts.append(alert)
    issues = [issue for issue in get_all(github, f"repos/{repo}/issues?labels={AREA}&state=all")
              if "pull_request" not in issue]
    by_alert: dict[int, dict] = {}
    for issue in sorted(issues, key=lambda issue: issue["number"]):
        number = marker_of(issue)
        if number is not None:
            by_alert.setdefault(number, issue)
    milestone = None
    writes = 0

    def write(what: str, path: str, payload: dict, method: str) -> None:
        nonlocal writes
        writes += 1
        log(("would " if dry_run else "") + what)
        if not dry_run:
            github.send(path, payload, method)

    open_numbers = set()
    for alert in sorted(alerts, key=lambda alert: alert["number"]):
        number = alert["number"]
        open_numbers.add(number)
        issue = by_alert.get(number)
        body = body_of(alert)
        if issue is None:
            if milestone is None:
                milestone = current_milestone(get_all(github, f"repos/{repo}/milestones?state=open"))
            payload = {"title": title_of(alert), "body": body, "labels": [AREA, STATE]}
            if milestone is not None:
                payload["milestone"] = milestone
            write(f"open an issue for alert #{number}: {payload['title']}", f"repos/{repo}/issues", payload, "POST")
            continue
        changes: dict = {}
        if issue.get("state") == "closed":
            changes["state"] = "open"
        if marked_fingerprint(issue) != fingerprint_of(alert):
            changes["body"] = body
        if changes:
            if "state" in changes:
                write(f"note on #{issue['number']} that alert #{number} is still open",
                      f"repos/{repo}/issues/{issue['number']}/comments",
                      {"body": f"Alert #{number} is still open on `{ref}`, so this issue reopens. To settle a false positive, the user dismisses the alert in the Security tab."}, "POST")
            write(f"update #{issue['number']} for alert #{number}: {', '.join(sorted(changes))}",
                  f"repos/{repo}/issues/{issue['number']}", changes, "PATCH")

    for number, issue in sorted(by_alert.items()):
        if number in open_numbers or issue.get("state") != "open":
            continue
        alert = github.get(f"repos/{repo}/code-scanning/alerts/{number}")
        if alert is not None and alert.get("state") == "open" and any(path_of(alert).startswith(prefix) for prefix in exclude):
            continue
        text, reason = closing_note(number, alert)
        write(f"note on #{issue['number']}: {text}", f"repos/{repo}/issues/{issue['number']}/comments", {"body": text}, "POST")
        write(f"close #{issue['number']} ({reason})", f"repos/{repo}/issues/{issue['number']}",
              {"state": "closed", "state_reason": reason}, "PATCH")

    log(f"{len(alerts)} open alert(s) on {ref}, {len(by_alert)} mirror issue(s), {writes} write(s){' planned' if dry_run else ''}.")
    return writes


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo", required=True, help="OWNER/NAME")
    parser.add_argument("--ref", default="refs/heads/main", help="the branch whose alerts are mirrored")
    parser.add_argument("--exclude", action="append", default=[], help="leave out alerts whose path starts with this")
    parser.add_argument("--dry-run", action="store_true", help="say what would change, change nothing")
    args = parser.parse_args(argv)
    if "/" not in args.repo:
        parser.error("--repo takes OWNER/NAME")
    token = os.environ.get("GH_TOKEN") or os.environ.get("GITHUB_TOKEN") or ""
    try:
        mirror(GitHub(token), args.repo, args.ref, args.exclude, args.dry_run)
    except Refused as error:
        print(f"GitHub refused: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
