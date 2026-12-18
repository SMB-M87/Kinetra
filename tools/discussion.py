#!/usr/bin/env python3
"""Writes in a repository's GitHub Discussions on behalf of an agent, from a workflow.

Usage:
  discussion.py categories --repo OWNER/NAME
  discussion.py open       --repo OWNER/NAME --category NAME --title TITLE --body-file FILE
  discussion.py comment    --repo OWNER/NAME --target NUMBER|TAG [--reply-to ID] --body-file FILE
  discussion.py announce   --repo OWNER/NAME --tag TAG --category NAME --short-body-file FILE

An agent's cloud session reads discussions through the REST API but cannot write them: GitHub
writes discussions only through GraphQL, which a session cannot reach. A workflow can, with
its own token, and a session may start a workflow. So the `discussion` workflow runs this
script (https://github.com/SMB-M87/Kinetra/wiki/Work-github#what-a-cloud-session-reaches).

``categories`` lists the categories. ``open`` opens a discussion and ``comment`` replies in
one: the target is a discussion's number or a release's tag, which finds the discussion that
the release links, and ``--reply-to`` answers a comment by its node ID. Both print the post's
link, and add a line that names the run that posted it (``--run-url``). ``announce`` gives a
version's release its discussion (SMB-M87/Kinetra-Lab#585): it names the category on the
release, so GitHub opens a discussion with the release's text and links the two; a text too
long for a discussion gets one with the short text and a link to the release instead, and the
release links that discussion in its text. A release that links a discussion already, such as
one made by hand with a category named, keeps it, and ``announce`` gives that discussion the
release's title and text where they differ, because GitHub copies them only once, when it opens
the discussion (SMB-M87/Kinetra-Lab#764). ``announce`` never fails a release: whatever goes
wrong becomes a warning and exit status 0.

The text is read from a file and sent as a GraphQL variable, never pasted into a query or a
command. Needs Python 3 and GH_TOKEN with discussions: write (and contents: write for
``announce``). Exit status: 0, 1 when GitHub refuses or the target is missing, 2 for invalid
arguments.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
import urllib.error
import urllib.request
from pathlib import Path

API = "https://api.github.com"
# What a discussion's text may hold, as the agent knows GitHub (an issue's text holds 65,536
# characters); a longer release text gets a discussion of its short text.
DISCUSSION_TEXT_LIMIT = 60_000
# The line `announce` adds to a release's text when it opened the discussion itself.
RELEASE_LINK_MARK = "**Discussion:**"


class Refused(Exception):
    """GitHub refused a call, or what was asked for does not exist."""


class GitHub:
    """REST and GraphQL with one token."""

    def __init__(self, token: str) -> None:
        self.token = token

    def _send(self, url: str, payload: dict | None, method: str) -> dict:
        headers = {"Accept": "application/vnd.github+json", "User-Agent": "kinetra-discussion", "X-GitHub-Api-Version": "2022-11-28"}
        if self.token:
            headers["Authorization"] = f"Bearer {self.token}"
        data = json.dumps(payload).encode() if payload is not None else None
        request = urllib.request.Request(url, data=data, headers=headers, method=method)
        try:
            with urllib.request.urlopen(request, timeout=60) as response:
                return json.load(response)
        except urllib.error.HTTPError as error:
            detail = error.read().decode(errors="replace")[:300]
            raise Refused(f"{url.removeprefix(API)} answered {error.code}: {detail}") from error
        except urllib.error.URLError as error:
            raise Refused(f"{url.removeprefix(API)} could not be reached: {error.reason}") from error

    def rest(self, path: str, payload: dict | None = None, method: str = "GET") -> dict:
        return self._send(f"{API}/{path}", payload, method)

    def graphql(self, query: str, **variables: object) -> dict:
        answer = self._send(f"{API}/graphql", {"query": query, "variables": variables}, "POST")
        if answer.get("errors"):
            raise Refused("; ".join(error.get("message", "?") for error in answer["errors"]))
        return answer["data"]


CATEGORIES = """
query($owner: String!, $name: String!) {
  repository(owner: $owner, name: $name) { id discussionCategories(first: 50) { nodes { id name slug } } }
}"""
DISCUSSION = """
query($owner: String!, $name: String!, $number: Int!) {
  repository(owner: $owner, name: $name) { discussion(number: $number) { id url title body } }
}"""
OPEN = """
mutation($repository: ID!, $category: ID!, $title: String!, $body: String!) {
  createDiscussion(input: {repositoryId: $repository, categoryId: $category, title: $title, body: $body}) {
    discussion { number url }
  }
}"""
UPDATE = """
mutation($discussion: ID!, $title: String!, $body: String!) {
  updateDiscussion(input: {discussionId: $discussion, title: $title, body: $body}) { discussion { url } }
}"""
COMMENT = """
mutation($discussion: ID!, $body: String!, $replyTo: ID) {
  addDiscussionComment(input: {discussionId: $discussion, body: $body, replyToId: $replyTo}) { comment { url } }
}"""


def split_repo(repo: str) -> tuple[str, str]:
    owner, _, name = repo.partition("/")
    if not owner or not name or "/" in name:
        raise ValueError(f"--repo must be OWNER/NAME, not {repo!r}")
    return owner, name


def categories(github: GitHub, repo: str) -> tuple[str, list[dict]]:
    """The repository's node ID and its discussion categories."""
    owner, name = split_repo(repo)
    found = github.graphql(CATEGORIES, owner=owner, name=name)["repository"]
    return found["id"], found["discussionCategories"]["nodes"]


def category_id(nodes: list[dict], wanted: str) -> str:
    """The category named `wanted`, by name or slug and in any case; Refused lists the others."""
    for node in nodes:
        if wanted.casefold() in (node["name"].casefold(), node["slug"].casefold()):
            return node["id"]
    names = ", ".join(node["name"] for node in nodes) or "none"
    raise Refused(f"no discussion category {wanted!r}; the repository has: {names}")


def discussion_number(target: str, github: GitHub, repo: str) -> int:
    """A discussion's number, given as itself or as the tag of the release that links it."""
    if target.isdigit():
        return int(target)
    release = github.rest(f"repos/{repo}/releases/tags/{target}")
    match = re.search(r"/discussions/(\d+)$", release.get("discussion_url") or "")
    if not match:
        match = re.search(re.escape(RELEASE_LINK_MARK) + r".*?/discussions/(\d+)", release.get("body") or "")
    if not match:
        raise Refused(f"the release {target} links no discussion")
    return int(match.group(1))


def with_trail(body: str, run_url: str) -> str:
    """The text as written, and a line that names the run that posted it."""
    body = body.rstrip()
    if run_url:
        body += f"\n\n<sub>Posted through the [discussion workflow]({run_url}).</sub>"
    return body


def open_discussion(github: GitHub, repo: str, category: str, title: str, body: str) -> str:
    repository, nodes = categories(github, repo)
    opened = github.graphql(OPEN, repository=repository, category=category_id(nodes, category), title=title, body=body)
    return opened["createDiscussion"]["discussion"]["url"]


def find_discussion(github: GitHub, repo: str, number: int) -> dict:
    owner, name = split_repo(repo)
    found = github.graphql(DISCUSSION, owner=owner, name=name, number=number)["repository"]["discussion"]
    if not found:
        raise Refused(f"{repo} has no discussion {number}")
    return found


def comment(github: GitHub, repo: str, target: str, body: str, reply_to: str | None) -> str:
    found = find_discussion(github, repo, discussion_number(target, github, repo))
    posted = github.graphql(COMMENT, discussion=found["id"], body=body, replyTo=reply_to)
    return posted["addDiscussionComment"]["comment"]["url"]


def announce(github: GitHub, repo: str, tag: str, category: str, short_body: str) -> str:
    """Gives the release of `tag` its discussion and returns the discussion's link."""
    release = github.rest(f"repos/{repo}/releases/tags/{tag}")
    text = release.get("body") or ""
    if release.get("discussion_url"):
        try:
            follow_release(github, repo, release)
        except (Refused, KeyError, TypeError, ValueError) as refusal:
            print(f"::warning title=Discussion of {tag} not updated::{refusal}. It keeps its title and text.")
        return release["discussion_url"]
    if RELEASE_LINK_MARK in text:
        return text[text.index(RELEASE_LINK_MARK):].split("\n", 1)[0].removeprefix(RELEASE_LINK_MARK).strip()
    if len(text) <= DISCUSSION_TEXT_LIMIT:
        # GitHub opens the discussion with the release's text and links it from the release.
        updated = github.rest(f"repos/{repo}/releases/{release['id']}", {"discussion_category_name": category}, "PATCH")
        if not updated.get("discussion_url"):
            raise Refused(f"the release {tag} names {category!r} but links no discussion")
        return updated["discussion_url"]
    body = f"{short_body.rstrip()}\n\nThe release, with its downloads and the full text: {release['html_url']}"
    url = open_discussion(github, repo, category, release.get("name") or tag, body)
    github.rest(f"repos/{repo}/releases/{release['id']}", {"body": f"{text.rstrip()}\n\n{RELEASE_LINK_MARK} {url}"}, "PATCH")
    return url


def same_text(left: str, right: str) -> bool:
    """Equal apart from line endings and trailing white space, which GitHub may change."""
    return left.replace("\r\n", "\n").rstrip() == right.replace("\r\n", "\n").rstrip()


def follow_release(github: GitHub, repo: str, release: dict) -> None:
    """Gives the discussion the release links the release's title and text, where they differ.

    GitHub copies a release's title and text into its discussion once, when it opens it; a
    release made by hand gets its text later, from the release workflow (SMB-M87/Kinetra-Lab#764).
    A text too long for a discussion, or an empty one, is left as it is.
    """
    text = release.get("body") or ""
    if len(text) > DISCUSSION_TEXT_LIMIT:
        return
    match = re.search(r"/discussions/(\d+)$", release["discussion_url"])
    if not match:
        raise Refused(f"the release {release.get('tag_name')} links {release['discussion_url']!r}, not a discussion")
    found = find_discussion(github, repo, int(match.group(1)))
    title = release.get("name") or release.get("tag_name") or ""
    if not title or (found.get("title") == title and (not text or same_text(found.get("body") or "", text))):
        return
    github.graphql(UPDATE, discussion=found["id"], title=title, body=text or found.get("body") or "")


def say(line: str) -> None:
    print(line, flush=True)
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary:
        with open(summary, "a", encoding="utf-8") as file:
            file.write(line + "\n")


def run(args: argparse.Namespace, github: GitHub) -> int:
    started_by = os.environ.get("GITHUB_ACTOR", "someone")
    if args.action == "categories":
        _, nodes = categories(github, args.repo)
        for node in nodes:
            say(f"- {node['name']} (`{node['slug']}`)")
        return 0
    body = Path(args.body_file).read_text(encoding="utf-8") if getattr(args, "body_file", None) else ""
    if args.action in ("open", "comment") and not body.strip():
        print("::error title=No text::The text to post is empty.")
        return 2
    if args.action == "open":
        url = open_discussion(github, args.repo, args.category, args.title, with_trail(body, args.run_url))
    elif args.action == "comment":
        url = comment(github, args.repo, args.target, with_trail(body, args.run_url), args.reply_to)
    else:
        # Nothing here may fail a release: an unreadable file or an answer of another shape
        # warns like a refusal.
        try:
            short = Path(args.short_body_file).read_text(encoding="utf-8")
            url = announce(github, args.repo, args.tag, args.category, short)
        except (Refused, OSError, KeyError, TypeError, ValueError) as refusal:
            print(f"::warning title=No discussion for {args.tag}::{refusal}. The release stands without one.")
            return 0
    say(f"{args.action} in {args.repo}, started by {started_by}: {url}")
    return 0


def main(argv: list[str] | None = None, github: GitHub | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    actions = parser.add_subparsers(dest="action", required=True)
    for action in ("categories", "open", "comment", "announce"):
        sub = actions.add_parser(action)
        sub.add_argument("--repo", required=True, help="OWNER/NAME")
        sub.add_argument("--run-url", default="", help="the run that posts, named under the text")
        if action == "open":
            sub.add_argument("--category", required=True)
            sub.add_argument("--title", required=True)
        if action == "comment":
            sub.add_argument("--target", required=True, help="a discussion's number, or a release's tag")
            sub.add_argument("--reply-to", default=None, help="the node ID of the comment answered")
        if action in ("open", "comment"):
            sub.add_argument("--body-file", required=True)
        if action == "announce":
            sub.add_argument("--tag", required=True)
            sub.add_argument("--category", required=True)
            sub.add_argument("--short-body-file", required=True, help="the version's text without its list of pull requests")
    args = parser.parse_args(argv)
    try:
        split_repo(args.repo)
    except ValueError as error:
        print(f"::error title=Invalid arguments::{error}")
        return 2
    github = github or GitHub(os.environ.get("GH_TOKEN", ""))
    try:
        return run(args, github)
    except Refused as refusal:
        print(f"::error title=GitHub refused::{refusal}")
        return 1


if __name__ == "__main__":
    sys.exit(main())
