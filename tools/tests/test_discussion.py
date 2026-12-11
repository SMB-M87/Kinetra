"""Tests of tools/discussion.py against a GitHub held in memory; no network.

Run: python3 -m unittest discover -s tools/tests
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
import sys
import tempfile
import unittest
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "discussion.py"
spec = importlib.util.spec_from_file_location("discussion", TOOL)
discussion = importlib.util.module_from_spec(spec)
sys.modules["discussion"] = discussion
spec.loader.exec_module(discussion)

CATEGORIES = [
    {"id": "C_general", "name": "General", "slug": "general"},
    {"id": "C_news", "name": "Announcements", "slug": "announcements"},
]


class FakeGitHub:
    """Releases and discussions of one repository, and every call made."""

    def __init__(self, releases: dict[str, dict] | None = None, refuse_patch: bool = False) -> None:
        self.releases = releases or {}
        self.discussions: dict[int, dict] = {7: {"id": "D_7", "url": "https://github.com/acme/Lab/discussions/7"}}
        self.calls: list[tuple] = []
        self.refuse_patch = refuse_patch

    def rest(self, path: str, payload: dict | None = None, method: str = "GET") -> dict:
        self.calls.append((method, path, payload))
        if path.startswith("repos/acme/Lab/releases/tags/"):
            tag = path.rsplit("/", 1)[1]
            if tag not in self.releases:
                raise discussion.Refused(f"{path} answered 404")
            return dict(self.releases[tag])
        release = next(r for r in self.releases.values() if path.endswith(f"/releases/{r['id']}"))
        if self.refuse_patch:
            raise discussion.Refused(f"{path} answered 422: discussion category not found")
        if "discussion_category_name" in payload:
            release["discussion_url"] = "https://github.com/acme/Lab/discussions/12"
        release.update({k: v for k, v in payload.items() if k == "body"})
        return dict(release)

    def graphql(self, query: str, **variables: object) -> dict:
        self.calls.append(("graphql", query.split("(")[0].split()[-1] if "(" in query else query, variables))
        if "discussionCategories" in query:
            return {"repository": {"id": "R_lab", "discussionCategories": {"nodes": CATEGORIES}}}
        if "createDiscussion" in query:
            number = 8
            self.discussions[number] = {"id": f"D_{number}", "url": f"https://github.com/acme/Lab/discussions/{number}", **variables}
            return {"createDiscussion": {"discussion": {"number": number, "url": self.discussions[number]["url"]}}}
        if "discussion(number" in query:
            return {"repository": {"discussion": self.discussions.get(variables["number"])}}
        if "updateDiscussion" in query:
            found = next(d for d in self.discussions.values() if d["id"] == variables["discussion"])
            found.update(title=variables["title"], body=variables["body"])
            return {"updateDiscussion": {"discussion": {"url": found["url"]}}}
        if "addDiscussionComment" in query:
            return {"addDiscussionComment": {"comment": {"url": f"https://github.com/acme/Lab/discussions/x#c-{len(self.calls)}"}}}
        raise AssertionError(query)

    def mutations(self) -> list[dict]:
        return [call[2] for call in self.calls if call[0] == "graphql" and ("body" in call[2])]


def release(tag: str = "v0.2.0", body: str = "What is new.", discussion_url: str | None = None) -> dict:
    return {"id": 41, "tag_name": tag, "name": f"Kinetra-Lab {tag}", "body": body, "html_url": f"https://github.com/acme/Lab/releases/tag/{tag}",
            "discussion_url": discussion_url}


def run(github: FakeGitHub, *argv: str, text: str = "A review.\n") -> tuple[int, str]:
    with tempfile.TemporaryDirectory() as directory:
        body = Path(directory) / "body.md"
        body.write_text(text, encoding="utf-8")
        args = [arg.replace("{body}", str(body)) for arg in argv]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            status = discussion.main(args, github)
    return status, out.getvalue()


class OpenAndComment(unittest.TestCase):
    def test_open_finds_the_category_in_any_case_and_names_the_run(self):
        github = FakeGitHub()
        status, out = run(github, "open", "--repo", "acme/Lab", "--category", "announcements", "--title", "Hello", "--body-file", "{body}",
                          "--run-url", "https://github.com/acme/Lab/actions/runs/5")
        self.assertEqual(status, 0)
        self.assertIn("discussions/8", out)
        posted = github.discussions[8]
        self.assertEqual(posted["category"], "C_news")
        self.assertEqual(posted["title"], "Hello")
        self.assertTrue(posted["body"].startswith("A review."))
        self.assertIn("actions/runs/5", posted["body"])

    def test_a_missing_category_is_refused_with_the_ones_there_are(self):
        status, out = run(FakeGitHub(), "open", "--repo", "acme/Lab", "--category", "Design", "--title", "x", "--body-file", "{body}")
        self.assertEqual(status, 1)
        self.assertIn("General, Announcements", out)

    def test_a_comment_finds_the_discussion_by_number(self):
        github = FakeGitHub()
        status, out = run(github, "comment", "--repo", "acme/Lab", "--target", "7", "--reply-to", "DC_1", "--body-file", "{body}")
        self.assertEqual(status, 0)
        sent = github.mutations()[-1]
        self.assertEqual((sent["discussion"], sent["replyTo"]), ("D_7", "DC_1"))

    def test_a_comment_finds_the_discussion_a_release_links(self):
        github = FakeGitHub({"v0.2.0": release(discussion_url="https://github.com/acme/Lab/discussions/7")})
        status, _ = run(github, "comment", "--repo", "acme/Lab", "--target", "v0.2.0", "--body-file", "{body}")
        self.assertEqual(status, 0)
        self.assertEqual(github.mutations()[-1]["discussion"], "D_7")

    def test_a_comment_finds_the_discussion_a_release_names_in_its_text(self):
        github = FakeGitHub({"v0.2.0": release(body="Long.\n\n**Discussion:** https://github.com/acme/Lab/discussions/7")})
        status, _ = run(github, "comment", "--repo", "acme/Lab", "--target", "v0.2.0", "--body-file", "{body}")
        self.assertEqual(status, 0)

    def test_a_release_without_a_discussion_is_refused(self):
        status, out = run(FakeGitHub({"v0.2.0": release()}), "comment", "--repo", "acme/Lab", "--target", "v0.2.0", "--body-file", "{body}")
        self.assertEqual(status, 1)
        self.assertIn("links no discussion", out)

    def test_empty_text_and_a_bad_repository_are_refused_before_any_call(self):
        github = FakeGitHub()
        self.assertEqual(run(github, "comment", "--repo", "acme/Lab", "--target", "7", "--body-file", "{body}", text=" \n")[0], 2)
        self.assertEqual(run(github, "categories", "--repo", "acme")[0], 2)
        self.assertEqual(github.calls, [])


class Announce(unittest.TestCase):
    def announce(self, github: FakeGitHub) -> tuple[int, str]:
        return run(github, "announce", "--repo", "acme/Lab", "--tag", "v0.2.0", "--category", "Announcements", "--short-body-file", "{body}",
                   text="The short text.")

    def test_a_release_names_the_category_and_github_opens_the_discussion(self):
        github = FakeGitHub({"v0.2.0": release()})
        status, out = self.announce(github)
        self.assertEqual(status, 0)
        self.assertIn("discussions/12", out)
        self.assertIn(("PATCH", "repos/acme/Lab/releases/41", {"discussion_category_name": "Announcements"}), github.calls)

    def linked(self, title: str, body: str, release_body: str = "What is new.") -> FakeGitHub:
        github = FakeGitHub({"v0.2.0": release(body=release_body, discussion_url="https://github.com/acme/Lab/discussions/3")})
        github.discussions[3] = {"id": "D_3", "url": "https://github.com/acme/Lab/discussions/3", "title": title, "body": body}
        return github

    def updates(self, github: FakeGitHub) -> list[tuple]:
        return [call for call in github.calls if call[0] == "graphql" and call[1] == "mutation" and "title" in call[2]]

    def test_a_discussion_that_matches_its_release_is_left_alone(self):
        github = self.linked("Kinetra-Lab v0.2.0", "What is new.\r\n")
        status, out = self.announce(github)
        self.assertEqual(status, 0)
        self.assertIn("discussions/3", out)
        self.assertFalse([call for call in github.calls if call[0] not in ("GET", "graphql")])
        self.assertFalse(self.updates(github))

    def test_a_release_made_by_hand_gives_its_discussion_the_later_title_and_text(self):
        # GitHub opened the discussion with the release's first title and an empty text.
        github = self.linked("v0.2.0: Merge pull request #748", "")
        status, out = self.announce(github)
        self.assertEqual(status, 0)
        self.assertIn("discussions/3", out)
        self.assertEqual(github.discussions[3]["title"], "Kinetra-Lab v0.2.0")
        self.assertEqual(github.discussions[3]["body"], "What is new.")
        self.assertEqual(len(github.discussions), 2)
        # Run again, as the second release workflow does: nothing more changes.
        before = len(self.updates(github))
        self.assertEqual(self.announce(github)[0], 0)
        self.assertEqual(len(self.updates(github)), before)

    def test_an_empty_or_too_long_release_text_leaves_the_discussion_text(self):
        github = self.linked("Old title", "Kept.", release_body="")
        self.assertEqual(self.announce(github)[0], 0)
        self.assertEqual(github.discussions[3], {**github.discussions[3], "title": "Kinetra-Lab v0.2.0", "body": "Kept."})
        github = self.linked("Old title", "Kept.", release_body="x" * (discussion.DISCUSSION_TEXT_LIMIT + 1))
        self.assertEqual(self.announce(github)[0], 0)
        self.assertEqual(github.discussions[3]["title"], "Old title")
        self.assertFalse(self.updates(github))

    def test_a_refused_update_warns_and_never_fails_the_release(self):
        github = FakeGitHub({"v0.2.0": release(discussion_url="https://github.com/acme/Lab/discussions/99")})
        status, out = self.announce(github)
        self.assertEqual(status, 0)
        self.assertIn("::warning title=Discussion of v0.2.0 not updated::", out)
        self.assertIn("discussions/99", out)

    def test_a_text_too_long_gets_a_discussion_of_the_short_text_linked_both_ways(self):
        github = FakeGitHub({"v0.2.0": release(body="x" * (discussion.DISCUSSION_TEXT_LIMIT + 1))})
        status, out = self.announce(github)
        self.assertEqual(status, 0)
        opened = github.discussions[8]
        self.assertTrue(opened["body"].startswith("The short text."))
        self.assertIn("releases/tag/v0.2.0", opened["body"])
        self.assertEqual(opened["title"], "Kinetra-Lab v0.2.0")
        self.assertTrue(github.releases["v0.2.0"]["body"].endswith("**Discussion:** https://github.com/acme/Lab/discussions/8"))
        # Run again, as the second release workflow does: nothing more is opened.
        before = len(github.discussions)
        self.assertEqual(self.announce(github)[0], 0)
        self.assertEqual(len(github.discussions), before)

    def test_a_refusal_warns_and_never_fails_the_release(self):
        status, out = self.announce(FakeGitHub({"v0.2.0": release()}, refuse_patch=True))
        self.assertEqual(status, 0)
        self.assertIn("::warning title=No discussion for v0.2.0::", out)
        status, out = self.announce(FakeGitHub())
        self.assertEqual(status, 0)
        self.assertIn("::warning", out)


if __name__ == "__main__":
    unittest.main()
