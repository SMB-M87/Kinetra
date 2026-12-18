#!/usr/bin/env python3
"""Move finished history from a repository's docs to its GitHub wiki, and relink.

Usage:
  wiki_history.py move   --repo OWNER/NAME --sha COMMIT --wiki OWNER/NAME=DIR... [--root DIR] [--dry-run]
  wiki_history.py relink --repo OWNER/NAME --wiki OWNER/NAME=DIR... [--root DIR] [--dry-run]

``move`` writes every ``docs/wiki/<Page>.md``, the outbox for finished history, as the
wiki page ``<Page>``, replacing a page of that name, removes the file and then relinks. A
page named ``YYYY-MM-DD-<topic>`` is a design document and lands in the wiki folder
``design/YYYY-MM/YYYY-MM-DD/``; any other page in ``history/``. Before it writes, it moves
history pages that are not in their folder there, so the dated pages that once sat at the
top of the wiki or in ``design/`` follow. GitHub serves a wiki page by its file name in
any folder, so a link to a page never changes when it moves. ``wiki_publish.py``
publishes the rest of the documentation and the design indexes next to these pages, and
``wiki_design.py`` adds a page for every merged pull request.

``relink`` only rewrites links: every link to ``docs/wiki/<Page>.md``, or to a
``docs/design/<name>.md`` from the time design documents lived in the repository, of a
repository whose wiki clone has that page becomes a link to it, relative (also through a
submodule) or as a ``github.com/<repo>/blob/<ref>/`` URL. A moved page's other relative
links point at the file on GitHub at COMMIT, so they keep working when the repository
changes.

Each ``--wiki`` names a repository and a local clone of its wiki; ``move`` writes to the
one of ``--repo``. Needs Python 3 and Git; no network. The workflow
``.github/workflows/wiki-history.yml`` and ``tools/lab_pointer.sh`` clone, push and open
pull requests. Exit status: 0, or 2 for invalid arguments.
"""

from __future__ import annotations

import argparse
import posixpath
import re
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path

# Where design documents lived until 2026-12; links to them are still relinked.
DESIGN_DIR = "docs/design"
OUTBOX_DIR = "docs/wiki"
# The design index that tools/wiki_publish.py generates; an older hand-kept copy is dropped.
INDEX_PAGE = "Design-documents"
# Wiki folders of the history pages; tools/wiki_publish.py lists them in the sidebar.
DESIGN_FOLDER = "design"
HISTORY_FOLDER = "history"
# Wiki pages that GitHub or tools/wiki_publish.py keep at the top of the wiki.
TOP_PAGES = {"Home", "_Sidebar", "_Footer"}
# The first line of a page that tools/wiki_publish.py wrote; arrange() leaves those alone.
PUBLISHED_MARK = "<!-- wiki_publish:"
NAME = r"\d{4}-\d{2}-\d{2}-[A-Za-z0-9_.-]+?"
PAGE = r"[A-Za-z0-9][A-Za-z0-9_-]*"
# A path in a repository that becomes a wiki page; group 1 or 2 is the page name.
MOVABLE = rf"(?:{DESIGN_DIR}/({NAME})|{OUTBOX_DIR}/(?!README\.md)({PAGE}))\.md"

# "Status: implemented · ..." or the older "**Status** Implemented · ...", near the top.
STATUS = re.compile(r"^(?:Status:|\*\*Status:?\*\*:?)\s*([A-Za-z]+)", re.MULTILINE)
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})")
INLINE_CODE = re.compile(r"(`+)(?:(?!\1).)+?\1")
# The target of an inline link or image, and of a reference definition.
LINK_TARGET = re.compile(r"(\]\()(<?)([^)\s>]+)(>?)")
REFERENCE = re.compile(r"^( {0,3}\[[^\]]+\]:\s*)(<?)(\S+?)(>?)(?=\s|$)")
BLOB_URL = re.compile(
    rf"https://github\.com/([\w.-]+/[\w.-]+)/(?:blob|tree)/[^/\s)>#]+/({MOVABLE})(#[\w.-]*)?"
)
# A path in code or a text file, read from the repository root.
BARE_PATH = re.compile(rf"(?<![\w/.:-])((?:[\w.-]+/)*{MOVABLE})(#[\w.-]*)?")
# Cheap test for a file that can hold such a link, also a sibling design's relative one.
MAYBE_LINK = re.compile(rb"\d{4}-\d{2}-\d{2}-[\w.-]+\.md|wiki/[\w-]+\.md")
SCHEMES = ("http://", "https://", "mailto:", "ftp://", "#")


@dataclass
class Repository:
    """A GitHub repository, the commit its links point at, and where its wiki is cloned."""

    name: str
    sha: str | None = None
    wiki: Path | None = None
    moving: set[str] = field(default_factory=set)

    def has_page(self, page: str) -> bool:
        return page in self.moving or (self.wiki is not None and page_file(self.wiki, page) is not None)

    def wiki_url(self, page: str, anchor: str = "") -> str:
        return f"https://github.com/{self.name}/wiki/{page}{anchor}"


class Context:
    """The checkout being changed, its submodules, and the repositories whose wikis are known."""

    def __init__(self, root: Path, repo: str, sha: str | None, wikis: dict[str, Path]):
        self.root = root
        self.repositories: dict[str, Repository] = {}
        for name, path in wikis.items():
            self.repository(name).wiki = path
        self.own = self.repository(repo)
        self.own.sha = sha
        # Submodule path -> repository; a link into it points at the commit it records.
        self.submodules: dict[str, Repository] = {}
        for path, url in submodule_urls(root).items():
            match = re.search(r"github\.com[/:]([\w.-]+/[\w.-]+?)(?:\.git)?/?$", url)
            if match:
                sub = self.repository(match.group(1))
                sub.sha = sub.sha or gitlink(root, path)
                self.submodules[path] = sub

    def repository(self, name: str) -> Repository:
        key = name.lower()
        if key not in self.repositories:
            self.repositories[key] = Repository(name)
        return self.repositories[key]

    def locate(self, path: str) -> tuple[Repository, str]:
        """The repository and the path in it of a path relative to the root."""
        for sub_path, sub in self.submodules.items():
            if path == sub_path or path.startswith(sub_path + "/"):
                return sub, path[len(sub_path) + 1 :]
        return self.own, path

    def wiki_link(self, repo: Repository, path: str, anchor: str) -> str | None:
        """The wiki URL for a path of repo that is now a page of its wiki, else None."""
        match = re.fullmatch(MOVABLE, path)
        page = match and (match.group(1) or match.group(2))
        if page and repo.has_page(page):
            return repo.wiki_url(page, anchor)
        return None


def wiki_pages(wiki: Path) -> list[Path]:
    """Every page file of a wiki clone, in any folder."""
    return sorted(
        p for p in wiki.rglob("*.md") if ".git" not in p.relative_to(wiki).parts and p.relative_to(wiki).parts[0] != "raw"
    )


def page_file(wiki: Path, page: str) -> Path | None:
    """The file of a wiki page, in whichever folder it is, or None."""
    return next((p for p in wiki_pages(wiki) if p.stem == page), None)


def is_published(path: Path) -> bool:
    with path.open(encoding="utf-8") as file:
        return file.readline().startswith(PUBLISHED_MARK)


def history_folder(page: str) -> str:
    """The wiki folder of a history page: a design document's day folder, or history/."""
    if re.fullmatch(NAME, page):
        return f"{DESIGN_FOLDER}/{page[:7]}/{page[:10]}"
    return HISTORY_FOLDER


def place(wiki: Path, page: str) -> Path:
    """The file to write a history page to; removes a copy of it in another folder."""
    target = wiki / history_folder(page) / f"{page}.md"
    for other in wiki_pages(wiki):
        if other.stem == page and other != target:
            other.unlink()
    target.parent.mkdir(parents=True, exist_ok=True)
    return target


def arrange(wiki: Path, dry_run: bool = False) -> list[str]:
    """Moves history pages that are not in their folder there; returns their names.

    The hand-kept design index of before 2026-12 is removed: the publisher generates it.
    """
    moved = []
    for path in wiki_pages(wiki):
        if path.parent == wiki and path.stem in TOP_PAGES or is_published(path):
            continue
        if path.stem == INDEX_PAGE:
            moved.append(path.stem)
            if not dry_run:
                path.unlink()
            continue
        target = wiki / history_folder(path.stem) / path.name
        if path == target:
            continue
        moved.append(path.stem)
        if not dry_run:
            target.parent.mkdir(parents=True, exist_ok=True)
            path.rename(target)
    return moved


def git(root: Path, *args: str) -> str:
    return subprocess.run(["git", "-C", str(root), *args], check=True, capture_output=True, text=True).stdout


def submodule_urls(root: Path) -> dict[str, str]:
    if not (root / ".gitmodules").is_file():
        return {}
    output = git(root, "config", "--file", ".gitmodules", "--get-regexp", r"^submodule\..*\.(path|url)$")
    paths: dict[str, str] = {}
    urls: dict[str, str] = {}
    for line in output.splitlines():
        key, _, value = line.partition(" ")
        name, kind = key[len("submodule.") :].rsplit(".", 1)
        (paths if kind == "path" else urls)[name] = value
    return {paths[name]: urls.get(name, "") for name in paths}


def gitlink(root: Path, path: str) -> str | None:
    try:
        return git(root, "rev-parse", f"HEAD:{path}").strip() or None
    except subprocess.CalledProcessError:
        return None


def split_anchor(target: str) -> tuple[str, str]:
    path, hash_mark, anchor = target.partition("#")
    return path, hash_mark + anchor


def resolve(source: str, target_path: str) -> str | None:
    """A link's target as a path from the root, or None when it leaves the repository."""
    joined = posixpath.normpath(posixpath.join(posixpath.dirname(source), target_path))
    if joined == ".":
        return ""
    return None if joined.startswith("..") else joined


def rewrite_urls(context: Context, text: str) -> str:
    """github.com blob URLs of pages that a known wiki has become wiki URLs."""

    def replace(match: re.Match[str]) -> str:
        repo = context.repositories.get(match.group(1).lower())
        if repo is None:
            return match.group(0)
        return context.wiki_link(repo, match.group(2), match.group(5) or "") or match.group(0)

    return BLOB_URL.sub(replace, text)


def rewrite_target(context: Context, source: str, target: str, pin: bool) -> str:
    """A link target of the Markdown file source, rewritten.

    Designs in a known wiki become wiki URLs. With pin, every other relative target
    becomes a github.com URL at the commit of the repository it lies in.
    """
    if target.startswith(SCHEMES):
        return rewrite_urls(context, target)
    path, anchor = split_anchor(target)
    full = resolve(source, path)
    if full is None:
        return target
    repo, inner = context.locate(full)
    wiki = context.wiki_link(repo, inner, anchor)
    if wiki is not None:
        return wiki
    if not pin or repo.sha is None:
        return target
    if inner == "":
        return f"https://github.com/{repo.name}/tree/{repo.sha}{anchor}"
    kind = "tree" if (context.root / full).is_dir() or path.endswith("/") else "blob"
    return f"https://github.com/{repo.name}/{kind}/{repo.sha}/{inner.rstrip('/')}{anchor}"


def rewrite_markdown(context: Context, source: str, text: str, pin: bool) -> str:
    """Link targets and URLs in prose; fenced blocks and code spans stay as written."""
    out: list[str] = []
    fence = None
    for line in text.splitlines(keepends=True):
        match = FENCE.match(line)
        if match:
            marker = match.group(1)
            if fence is None:
                fence = marker[0] * len(marker)
            elif marker.startswith(fence):
                fence = None
            out.append(line)
            continue
        if fence is not None:
            out.append(line)
            continue

        def target(m: re.Match[str]) -> str:
            return m.group(1) + m.group(2) + rewrite_target(context, source, m.group(3), pin) + m.group(4)

        line = REFERENCE.sub(target, line)
        pieces: list[str] = []
        last = 0
        for code in INLINE_CODE.finditer(line):
            pieces.append(rewrite_urls(context, LINK_TARGET.sub(target, line[last : code.start()])))
            pieces.append(code.group(0))
            last = code.end()
        pieces.append(rewrite_urls(context, LINK_TARGET.sub(target, line[last:])))
        out.append("".join(pieces))
    return "".join(out)


def rewrite_text(context: Context, text: str) -> str:
    """Paths from the root and URLs in a file that is not Markdown, such as a code comment."""

    def replace(match: re.Match[str]) -> str:
        repo, inner = context.locate(match.group(1))
        return context.wiki_link(repo, inner, match.group(4) or "") or match.group(0)

    return rewrite_urls(context, BARE_PATH.sub(replace, text))


def text_files(root: Path) -> list[str]:
    """Tracked regular files; submodules and symbolic links are left out."""
    files = []
    for line in git(root, "ls-files", "-s", "-z").split("\0"):
        if not line:
            continue
        meta, _, path = line.partition("\t")
        if meta.split()[0] in ("100644", "100755") and (root / path).is_file():
            files.append(path)
    return files


def relink(context: Context, dry_run: bool, skip: frozenset[str] = frozenset()) -> list[str]:
    """Rewrite every link to a design in a known wiki; returns the changed paths."""
    changed = []
    for path in text_files(context.root):
        if path in skip:
            continue
        data = (context.root / path).read_bytes()
        # Any dated Markdown name can be a design, also a sibling's relative link.
        if b"\0" in data or not MAYBE_LINK.search(data):
            continue
        try:
            text = data.decode("utf-8")
        except UnicodeDecodeError:
            continue
        if path.endswith(".md"):
            new = rewrite_markdown(context, path, text, pin=False)
        else:
            new = rewrite_text(context, text)
        if new != text:
            changed.append(path)
            if not dry_run:
                (context.root / path).write_text(new, encoding="utf-8")
    return changed


def as_page(context: Context, source: str, text: str) -> str:
    """A repository Markdown file as a wiki page, with a line naming where it came from."""
    body = rewrite_markdown(context, source, text, pin=True)
    origin = f"https://github.com/{context.own.name}/blob/{context.own.sha}/{source}"
    note = f"*Moved from [`{source}`]({origin}) at commit {context.own.sha[:7]}.*\n"
    lines = body.splitlines(keepends=True)
    if lines and lines[0].startswith("# "):
        return lines[0] + "\n" + note + "".join(lines[1:])
    return note + "\n" + body


def outbox_pages(root: Path) -> list[str]:
    return sorted(
        path.stem for path in (root / OUTBOX_DIR).glob("*.md") if path.name != "README.md" and re.fullmatch(PAGE, path.stem)
    )


def move(context: Context, dry_run: bool) -> int:
    for page in arrange(context.own.wiki, dry_run):
        where = "removed" if page == INDEX_PAGE else f"-> {history_folder(page)}/"
        print(f"arrange wiki page {page} {where}")
    pages = outbox_pages(context.root)
    sources = {page: f"{OUTBOX_DIR}/{page}.md" for page in pages}
    context.own.moving.update(sources)
    for name, source in sources.items():
        print(f"move {source} -> wiki page {name}")
        if not dry_run:
            text = (context.root / source).read_text(encoding="utf-8")
            place(context.own.wiki, name).write_text(as_page(context, source, text), encoding="utf-8")
    if not dry_run:
        for source in sources.values():
            (context.root / source).unlink()
        outbox = context.root / OUTBOX_DIR
        if pages and outbox.is_dir() and not any(outbox.iterdir()):
            outbox.rmdir()
    for path in relink(context, dry_run, frozenset(sources.values())):
        print(f"relink {path}")
    count = f"{len(pages)} pages"
    print(f"Dry run: {count} would move; nothing written." if dry_run else f"{count} moved.")
    return 0


def parse_wikis(values: list[str]) -> dict[str, Path]:
    wikis = {}
    for value in values:
        name, sep, path = value.partition("=")
        if not sep or not re.fullmatch(r"[\w.-]+/[\w.-]+", name):
            raise SystemExit(f"--wiki expects OWNER/NAME=DIR, got {value!r}")
        wikis[name] = Path(path)
    return wikis


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="command", required=True)
    for command in ("move", "relink"):
        p = sub.add_parser(command)
        p.add_argument("--root", type=Path, default=None, help="the repository checkout (default: the current one)")
        p.add_argument("--repo", required=True, help="OWNER/NAME of the repository at --root")
        p.add_argument("--sha", required=command == "move", help="the commit a moved page's links point at")
        p.add_argument("--wiki", action="append", default=[], help="OWNER/NAME=DIR: a clone of that wiki")
        p.add_argument("--dry-run", action="store_true", help="print what would change, write nothing")
    args = parser.parse_args(argv)

    root = args.root or Path(git(Path.cwd(), "rev-parse", "--show-toplevel").strip())
    context = Context(root.resolve(), args.repo, args.sha, parse_wikis(args.wiki))
    if args.command == "move" and context.own.wiki is None:
        parser.error(f"--wiki {args.repo}=DIR is needed to write pages")

    if args.command == "move":
        return move(context, args.dry_run)
    changed = relink(context, args.dry_run)
    for path in changed:
        print(f"relink {path}")
    print(f"Dry run: {len(changed)} files would be relinked; nothing written." if args.dry_run else f"{len(changed)} files relinked.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
