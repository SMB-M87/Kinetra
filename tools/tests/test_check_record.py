"""Tests for tools/check_record.py: the required sections, the session trailers, the skipped
automation pull requests and the run's summary; no network, no git.

Run: python3 -B -m unittest discover -s tools/tests -p test_check_record.py
"""

from __future__ import annotations

import contextlib
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import check_record as cr  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
PLACEHOLDER = "Effort: counted by the orchestrator at the merge"
SESSIONS = "Sessions: [worker](https://claude.ai/code/session_a) · [orchestrator](https://claude.ai/code/session_b)"
BODY = f"""## What and why

Adds the record check.

Closes #230

## Verification

- `python3 -B -m unittest discover -s tools/tests`: passed

## Review notes

None.

{SESSIONS}
{PLACEHOLDER}
"""
AGENT_TRAILERS = "Co-Authored-By: Claude <noreply@anthropic.com>"
SESSION_TRAILER = "Claude-Session: https://claude.ai/code/session_a"


def commit(message: str, sha: str = "a" * 40) -> cr.Commit:
    return cr.Commit(sha, message)


def without(body: str, title: str) -> str:
    """The body with one section, heading and text, removed."""
    parts = body.split("## ")
    return "## ".join(p for p in parts if not p.startswith(title + "\n"))


class Sections(unittest.TestCase):
    def test_complete_body_passes_with_the_placeholder(self):
        self.assertEqual(cr.body_problems(BODY), [])

    def test_complete_body_passes_with_a_filled_effort_line(self):
        filled = BODY.replace(PLACEHOLDER, "Effort: 10.1k tokens written (≈ 15 pages) · 3.2M read · "
                              "$1.26 at 2026-12 prices, 23:00 UTC\n<!-- kinetra-usage {\"kind\":\"post\"} -->")
        self.assertEqual(cr.body_problems(filled), [])

    def test_each_required_section_missing_fails_by_name(self):
        for title in cr.REQUIRED:
            with self.subTest(title=title):
                self.assertEqual(cr.body_problems(without(BODY, title)),
                                 [f"the description lacks `## {title}`"])

    def test_an_empty_section_fails(self):
        body = BODY.replace("- `python3 -B -m unittest discover -s tools/tests`: passed", "")
        self.assertEqual(cr.body_problems(body), ["`## Verification` in the description is empty"])

    def test_a_comment_only_section_is_empty(self):
        body = BODY.replace("None.\n\n", "<!-- fill in -->\n").replace(SESSIONS + "\n" + PLACEHOLDER, "")
        self.assertEqual(cr.body_problems(body), ["`## Review notes` in the description is empty"])

    def test_empty_description_lacks_all(self):
        self.assertEqual(len(cr.body_problems("")), len(cr.REQUIRED))

    def test_problem_needs_decisions_and_test_plan(self):
        body = "## Problem\n\nSomething is missing.\n\n" + BODY
        problems = cr.body_problems(body)
        self.assertEqual(len(problems), 2)
        self.assertIn("`## Decisions`", problems[0])
        self.assertIn("`## Test plan`", problems[1])

    def test_problem_with_decisions_and_test_plan_passes(self):
        body = ("## Problem\n\nX.\n\n## Decisions\n\n| Decision | Choice | Why |\n| --- | --- | --- |\n"
                "| a | b | c |\n\n## Test plan\n\n| Goal | Check | Level |\n\n" + BODY)
        self.assertEqual(cr.body_problems(body), [])

    def test_headings_in_comments_and_fences_do_not_count(self):
        body = ("<!--\n## What and why\nx\n-->\n```markdown\n## Verification\ny\n```\n"
                "~~~\n## Review notes\nz\n~~~\n")
        self.assertEqual(len(cr.body_problems(body)), len(cr.REQUIRED))

    def test_a_heading_after_a_closed_fence_counts(self):
        body = "## What and why\n\n````\n```\n## Verification\n````\n\n## Verification\n\nok\n\n## Review notes\n\nok\n"
        self.assertEqual(cr.body_problems(body), [])

    def test_level_three_headings_belong_to_their_section(self):
        body = BODY.replace("None.\n", "### For the next worker\n\nA note.\n")
        self.assertEqual(cr.body_problems(body), [])

    def test_windows_line_endings(self):
        self.assertEqual(cr.body_problems(BODY.replace("\n", "\r\n")), [])

    def test_the_unfilled_template_fails(self):
        template = (ROOT / ".github" / "pull_request_template.md").read_text(encoding="utf-8")
        self.assertIn("`## Verification` in the description is empty", cr.body_problems(template))


class Trailers(unittest.TestCase):
    def test_agent_commit_without_session_warns(self):
        warnings = cr.commit_warnings([commit(f"feat(x): y\n\nBody.\n\n{AGENT_TRAILERS}\n")], BODY)
        self.assertEqual(len(warnings), 1)
        self.assertIn("aaaaaaaaaa (feat(x): y)", warnings[0])

    def test_agent_commit_with_session_passes(self):
        message = f"feat(x): y\n\n{AGENT_TRAILERS}\n{SESSION_TRAILER}\n"
        self.assertEqual(cr.commit_warnings([commit(message)], BODY), [])

    def test_human_commit_passes(self):
        message = "fix(x): y\n\nCo-Authored-By: A Person <person@example.com>\n"
        self.assertEqual(cr.commit_warnings([commit(message), commit("docs: z\n")], BODY), [])

    def test_trailer_words_in_the_body_do_not_count(self):
        message = f"feat(x): y\n\n{AGENT_TRAILERS} was quoted here.\n\nSigned-off-by: A <a@example.com>\n"
        self.assertEqual(cr.commit_warnings([commit(message)], BODY), [])

    def test_agent_commits_without_a_sessions_line_warn(self):
        message = f"feat(x): y\n\n{AGENT_TRAILERS}\n{SESSION_TRAILER}\n"
        warnings = cr.commit_warnings([commit(message)], BODY.replace(SESSIONS, ""))
        self.assertEqual(len(warnings), 1)
        self.assertIn("`Sessions:`", warnings[0])

    def test_a_sessions_line_outside_the_review_notes_warns(self):
        message = f"feat(x): y\n\n{AGENT_TRAILERS}\n{SESSION_TRAILER}\n"
        moved = BODY.replace(SESSIONS, "").replace("Closes #230", f"Closes #230\n\n{SESSIONS}")
        warnings = cr.commit_warnings([commit(message)], moved)
        self.assertEqual(len(warnings), 1)
        self.assertIn("Review notes", warnings[0])

    def test_a_sessions_line_in_fenced_code_does_not_count(self):
        message = f"feat(x): y\n\n{AGENT_TRAILERS}\n{SESSION_TRAILER}\n"
        fenced = BODY.replace(SESSIONS, f"```\n{SESSIONS}\n```")
        self.assertEqual(len(cr.commit_warnings([commit(message)], fenced)), 1)

    def test_a_sessions_line_in_a_comment_does_not_count(self):
        message = f"feat(x): y\n\n{AGENT_TRAILERS}\n{SESSION_TRAILER}\n"
        hidden = BODY.replace(SESSIONS, f"<!-- {SESSIONS} -->")
        self.assertEqual(len(cr.commit_warnings([commit(message)], hidden)), 1)

    def test_other_agents(self):
        for trailer in ("Co-authored-by: Copilot <copilot@github.com>",
                        "Co-Authored-By: Codex <codex@openai.com>"):
            with self.subTest(trailer=trailer):
                self.assertTrue(cr.is_agent_commit(f"x\n\n{trailer}\n"))


class Skips(unittest.TestCase):
    def test_automation_is_skipped(self):
        for author, head in (("dependabot[bot]", "dependabot/github_actions/github-actions-1"),
                             ("someone", "dependabot/github_actions/x"),
                             ("SMB-M87", "chore/kinetra-pointer"),
                             ("SMB-M87", "chore/wiki-history")):
            with self.subTest(head=head):
                result = cr.check("", [], author, head)
                self.assertIsNotNone(result.skipped)
                self.assertEqual(result.problems, [])

    def test_a_topic_branch_is_checked(self):
        self.assertIsNone(cr.check(BODY, [], "SMB-M87", "ci/230-pr-check").skipped)


class Main(unittest.TestCase):
    def run_main(self, argv: list[str], env: dict, commits: list[cr.Commit] | None = None):
        seen: list[str] = []

        def read(revision_range: str) -> list[cr.Commit]:
            seen.append(revision_range)
            return commits or []

        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            status = cr.main(argv, env=env, read_commits=read)
        return status, out.getvalue(), seen

    def event(self, folder: str, body: str | None, author: str = "SMB-M87", head: str = "ci/x") -> str:
        path = Path(folder) / "event.json"
        path.write_text(json.dumps({"pull_request": {
            "body": body, "user": {"login": author},
            "head": {"ref": head, "sha": "h" * 40}, "base": {"ref": "main", "sha": "b" * 40}}}),
            encoding="utf-8")
        return str(path)

    def test_event_complete_with_a_warning_exits_zero(self):
        with tempfile.TemporaryDirectory() as folder:
            summary = Path(folder) / "summary.md"
            env = {"GITHUB_ACTIONS": "true", "GITHUB_STEP_SUMMARY": str(summary)}
            status, out, seen = self.run_main(["--event", self.event(folder, BODY)], env,
                                              [commit(f"feat: x\n\n{AGENT_TRAILERS}\n")])
            self.assertEqual(status, 0)
            self.assertEqual(seen, ["b" * 40 + ".." + "h" * 40])
            self.assertIn("::warning::commit aaaaaaaaaa", out)
            text = summary.read_text(encoding="utf-8")
            self.assertIn("### Pull request record", text)
            self.assertIn(":warning: commit aaaaaaaaaa", text)

    def test_event_incomplete_exits_one_with_annotations(self):
        with tempfile.TemporaryDirectory() as folder:
            status, out, _ = self.run_main(["--event", self.event(folder, None)], {"GITHUB_ACTIONS": "true"})
            self.assertEqual(status, 1)
            self.assertIn("::error::the description lacks `## What and why`", out)

    def test_dependabot_event_skips_without_reading_commits(self):
        with tempfile.TemporaryDirectory() as folder:
            summary = Path(folder) / "summary.md"
            path = self.event(folder, "Bumps actions/checkout.", "dependabot[bot]", "dependabot/github_actions/a")
            status, out, seen = self.run_main(["--event", path], {"GITHUB_STEP_SUMMARY": str(summary)})
            self.assertEqual((status, seen), (0, []))
            self.assertIn("skipped: a Dependabot pull request", out)
            self.assertIn("Skipped", summary.read_text(encoding="utf-8"))

    def test_local_body_and_range(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "body.md"
            path.write_text(BODY, encoding="utf-8")
            status, out, seen = self.run_main(["--body", str(path), "--range", "origin/main..HEAD"], {})
            self.assertEqual((status, seen), (0, ["origin/main..HEAD"]))
            self.assertIn("record complete", out)

    def test_unreadable_commits_warn_only(self):
        def fail(_: str) -> list[cr.Commit]:
            raise cr.subprocess.CalledProcessError(128, ["git", "log"])

        with tempfile.TemporaryDirectory() as folder:
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                status = cr.main(["--event", self.event(folder, BODY)], env={}, read_commits=fail)
            self.assertEqual(status, 0)
            self.assertIn("warning: could not read the commits", out.getvalue())


if __name__ == "__main__":
    unittest.main()
