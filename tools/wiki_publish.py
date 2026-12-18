#!/usr/bin/env python3
"""Publish a repository's documentation to its GitHub wiki.

Usage:
  wiki_publish.py publish --repo OWNER/NAME --wiki DIR [--other OWNER/NAME...] [--root DIR] [--dry-run]
  wiki_publish.py check [--root DIR]

The repository stays the source: every page is rewritten from it, so an edit made in the
wiki is lost at the next run. ``publish`` writes each maintained Markdown file of the
checkout (``docs/``, module READMEs, ``.agents/``) as a wiki page in the folder of its
section, the documentation index as ``Home``, and a ``_Sidebar`` that lists every page by
section, with the long sections folded. Links between published files become links
between pages, also into the wiki of a submodule or of an ``--other`` repository; links
to code and images point at the file on ``main`` on GitHub. A page changes only when its
source, or a page name it links, changes; a page this tool wrote before whose source is
gone is removed. History pages are not touched: the design documents (from
``wiki_design.py`` and from before 2026-12) and the pages ``wiki_history.py`` moved, such as
the review lessons. For the design documents it writes an index of all of them and one per
month, ISO week and day; the sidebar lists the history pages and the design indexes.

``check`` fails when two files would get the same page name or a published file has no
``# `` title; ``check_docs.py`` runs it. Needs Python 3 and Git; no network. Exit status:
0, 1 when ``check`` finds a problem, 2 for invalid arguments.
"""

from __future__ import annotations

import argparse
import posixpath
import re
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.dont_write_bytecode = True  # no __pycache__ in the checkout
import wiki_design as design  # noqa: E402
import wiki_history as history  # noqa: E402  (sibling scripts, not a package)

# The branch that holds the explaining pages in the wiki's layout, mirrored to the wiki; the one
# place its name is written (check_docs.py imports it; workflows name it in one env var).
DOCS_BRANCH = "docs"
# Never published: the agents' entry stub, third-party provenance and the wiki outbox.
EXCLUDED_FILES = {"AGENTS.md", "CLAUDE.md"}
EXCLUDED_DIRS = (".github/", "docs/wiki/", "include/glad/", "include/KHR/", "third_party/", "external/Kinetra/")
# Files with a name of their own; every other name comes from the path (page_name).
SPECIAL_NAMES = {
    "docs/README.md": "Home",
    "README.md": "Project-overview",
    ".agents/README.md": "Agent-guide",
    ".agents/skills/README.md": "Skills",
}
# Directories a module path starts with that would only repeat itself in every name.
CONTAINERS = ("docs", "src", "labs")
WORKFLOW_PAGES = {f"docs/{name}.md" for name in ("agents", "workflow", "github", "conventions", "testing", "development", "documentation")}
IMAGE = re.compile(r"\.(?:png|gif|jpe?g|svg|webp)$", re.IGNORECASE)
HTML_TARGET = re.compile(r"""(\b(?:src|href)=")([^"]+)(")""")
FRONT_MATTER = re.compile(r"\A---\n(.*?)\n---\n", re.DOTALL)
TITLE = re.compile(r"^# (.+?)\s*$", re.MULTILINE)
BLOB_MD = re.compile(r"https://github\.com/([\w.-]+/[\w.-]+)/(?:blob|tree)/[^/\s)>#\"]+/([^\s)>#\"]+\.md)(#[\w.-]*)?")


@dataclass(frozen=True)
class Section:
    title: str
    folder: str
    folded: bool


# In sidebar order. Design documents and History hold pages that are not published from the
# repository: those of wiki_design.py and wiki_history.py, and the generated design indexes.
SECTIONS = [
    Section("Overview", "overview", False),
    Section("Labs", "labs", False),
    Section("Modules", "modules", False),
    Section("Tools", "tools", True),
    Section("Architecture and guides", "guides", False),
    Section("Releases", "releases", True),
    Section("Way of working", "working", False),
    Section("Skills", "skills", True),
    Section("Design documents", history.DESIGN_FOLDER, True),
    Section("History", history.HISTORY_FOLDER, True),
]
SECTION = {section.title: section for section in SECTIONS}


def excluded(path: str) -> bool:
    return path in EXCLUDED_FILES or path.startswith(EXCLUDED_DIRS) or not path.endswith(".md")


def page_name(path: str) -> str | None:
    """The wiki page of a Markdown path in its repository, or None when it is not published.

    Names come from the path, not the title, so that another repository can link a page
    without reading it: docs/engine/navigation.md is Engine-navigation, src/runtime/README.md
    is Runtime, a dated design document keeps its file name, as in the wiki's history.
    """
    if excluded(path):
        return None
    if path in SPECIAL_NAMES:
        return SPECIAL_NAMES[path]
    stem = path[: -len(".md")]
    parts = stem.split("/")
    if parts[:2] == ["docs", "design"] and re.fullmatch(history.NAME, parts[-1]):
        return parts[-1]
    if parts[-1] == "README":
        parts = parts[:-1]
    elif parts[-1] == "SKILL":
        parts[-1] = "steps"
    if parts[:2] == [".agents", "skills"]:
        parts = ["Skill", *parts[2:]]
    elif len(parts) > 1 and parts[0] in CONTAINERS:
        parts = parts[1:]
    name = "-".join(parts).lstrip(".")
    return name[:1].upper() + name[1:]


OVERVIEW_PAGES = {"README.md", "docs/README.md", "CONTRIBUTING.md", "SECURITY.md"}


def section_of(path: str) -> Section:
    """The sidebar section of a published path: a lab, a tool and a release each have their own."""
    if path in OVERVIEW_PAGES:
        return SECTION["Overview"]
    if path.startswith("labs/"):
        return SECTION["Labs"]
    if path.startswith("tools/"):
        return SECTION["Tools"]
    if path.startswith("docs/releases/"):
        return SECTION["Releases"]
    if path.startswith(".agents/skills/"):
        return SECTION["Skills"]
    if path == ".agents/README.md" or path in WORKFLOW_PAGES:
        return SECTION["Way of working"]
    if path.startswith("docs/"):
        return SECTION["Architecture and guides"]
    return SECTION["Modules"]


def title_of(text: str, fallback: str) -> str:
    match = TITLE.search(FRONT_MATTER.sub("", text, count=1))
    return match.group(1) if match else fallback


def markdown_files(root: Path) -> list[str]:
    output = history.git(root, "ls-files", "-z", "--", "*.md")
    return sorted(path for path in output.split("\0") if path and (root / path).is_file())


@dataclass
class Page:
    source: str
    name: str
    title: str
    section: Section


def pages_of(root: Path) -> list[Page]:
    pages = []
    for path in markdown_files(root):
        name = page_name(path)
        if name is not None:
            text = (root / path).read_text(encoding="utf-8")
            pages.append(Page(path, name, title_of(text, name.replace("-", " ")), section_of(path)))
    return pages


def problems(root: Path) -> list[str]:
    """Name clashes and missing titles that would break the published wiki."""
    found = []
    seen: dict[str, str] = {}
    for page in pages_of(root):
        if page.name in seen:
            found.append(f"{page.source}: wiki page {page.name} is also {seen[page.name]}; rename one")
        seen[page.name] = page.source
        if page.name == history.INDEX_PAGE or page.name.startswith(("_", "Design-")):
            found.append(f"{page.source}: wiki page {page.name} is reserved")
        text = (root / page.source).read_text(encoding="utf-8")
        if not TITLE.search(FRONT_MATTER.sub("", text, count=1)):
            found.append(f"{page.source}: no '# ' title for its wiki page")
    return found


class Publisher:
    """Rewrites the checkout's Markdown into the pages of one wiki clone."""

    def __init__(self, root: Path, repo: str, wiki: Path, others: list[str]):
        self.root = root
        self.wiki = wiki
        self.context = history.Context(root, repo, None, {repo: wiki})
        for other in others:
            self.context.repository(other)
        self.pages = pages_of(root)
        self.by_source = {page.source: page for page in self.pages}

    # Links.

    def page_url(self, repo: history.Repository, page: str, anchor: str) -> str:
        return f"{page}{anchor}" if repo is self.context.own else repo.wiki_url(page, anchor)

    def markdown_page(self, repo: history.Repository, inner: str) -> str | None:
        """The page of a path in repo, for a file or a directory with a README."""
        if repo is self.context.own:
            for candidate in (inner, posixpath.join(inner, "README.md") if inner else "README.md"):
                if candidate in self.by_source:
                    return self.by_source[candidate].name
            return None
        if inner.endswith(".md"):
            return page_name(inner)
        if not posixpath.splitext(inner)[1]:
            return page_name(posixpath.join(inner, "README.md") if inner else "README.md")
        return None

    def target(self, source: str, target: str) -> str:
        if target.startswith("#") or target.startswith(("mailto:", "ftp://")):
            return target
        if target.startswith(("http://", "https://")):
            return self.url(target)
        path, anchor = history.split_anchor(target)
        full = history.resolve(source, path)
        if full is None:
            return target
        repo, inner = self.context.locate(full.rstrip("/") if full else full)
        wiki = self.context.wiki_link(repo, inner, anchor)
        if wiki is not None and repo is not self.context.own:
            return wiki
        if wiki is not None:
            return inner.rsplit("/", 1)[-1][: -len(".md")] + anchor
        page = self.markdown_page(repo, inner)
        if page is not None:
            return self.page_url(repo, page, anchor)
        # main, not a commit: every merge republishes, so main is what the page describes.
        ref = "main"
        if IMAGE.search(inner):
            return f"https://github.com/{repo.name}/raw/{ref}/{inner}"
        if inner == "":
            return f"https://github.com/{repo.name}/tree/{ref}{anchor}"
        kind = "tree" if (self.root / full).is_dir() or path.endswith("/") else "blob"
        return f"https://github.com/{repo.name}/{kind}/{ref}/{inner.rstrip('/')}{anchor}"

    def url(self, url: str) -> str:
        """A github.com URL of a published Markdown file of a known repository, as its page."""
        match = BLOB_MD.fullmatch(url)
        if match:
            repo = self.context.repositories.get(match.group(1).lower())
            page = page_name(match.group(2)) if repo else None
            if page:
                return self.page_url(repo, page, match.group(3) or "")
        return history.rewrite_urls(self.context, url)

    def rewrite(self, source: str, text: str) -> str:
        """Link targets in prose and HTML attributes; code blocks and spans stay as written."""
        out = []
        fence = None
        for line in text.splitlines(keepends=True):
            match = history.FENCE.match(line)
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

            def link(m: re.Match[str]) -> str:
                return m.group(1) + m.group(2) + self.target(source, m.group(3)) + m.group(4)

            def attribute(m: re.Match[str]) -> str:
                return m.group(1) + self.target(source, m.group(2)) + m.group(3)

            line = history.REFERENCE.sub(link, line)
            pieces = []
            last = 0
            for code in history.INLINE_CODE.finditer(line):
                pieces.append(HTML_TARGET.sub(attribute, history.LINK_TARGET.sub(link, line[last : code.start()])))
                pieces.append(code.group(0))
                last = code.end()
            pieces.append(HTML_TARGET.sub(attribute, history.LINK_TARGET.sub(link, line[last:])))
            out.append("".join(pieces))
        return "".join(out)

    # Pages.

    def render(self, page: Page) -> str:
        text = (self.root / page.source).read_text(encoding="utf-8")
        front = FRONT_MATTER.match(text)
        intro = ""
        if front:
            text = text[front.end() :]
            description = re.search(r"^description:\s*(.+)$", front.group(1), re.MULTILINE)
            if description:
                intro = f"> {description.group(1).strip().strip(chr(34))}\n\n"
        body = self.rewrite(page.source, text)
        repo = self.context.own.name
        note = (
            f"*Published from [`{page.source}`](https://github.com/{repo}/blob/main/{page.source}). "
            "Edit it there: this page is rewritten after every merge to `main`.*\n\n"
        )
        lines = body.splitlines(keepends=True)
        while lines and not lines[0].strip():
            lines.pop(0)
        head = ""
        if lines and lines[0].startswith("# "):
            head = lines.pop(0) + "\n"
            while lines and not lines[0].strip():
                lines.pop(0)
        return f"{history.PUBLISHED_MARK} {page.source} -->\n{head}{note}{intro}{''.join(lines)}"

    def history_pages(self) -> list[tuple[str, str]]:
        """(page, title) of the history pages that are no design document, such as review lessons."""
        found = []
        for path in history.wiki_pages(self.wiki):
            if path.stem in history.TOP_PAGES or history.is_published(path) or re.fullmatch(history.NAME, path.stem):
                continue
            if path.stem == history.INDEX_PAGE:  # the hand-kept index that arrange() removes
                continue
            found.append((path.stem, title_of(path.read_text(encoding="utf-8"), path.stem.replace("-", " "))))
        return found

    def sidebar(self, entries: dict[str, list[str]]) -> str:
        repo = self.context.own.name
        out = [
            f"{history.PUBLISHED_MARK} sidebar -->",
            f"**[Home](Home)** · [Repository](https://github.com/{repo}) · [Issues](https://github.com/{repo}/issues)",
            "",
        ]
        counts = {"Design documents": len(design.designs(self.wiki))}
        for section in SECTIONS:
            items = entries.get(section.title, [])
            if not items:
                continue
            opened = "" if section.folded else " open"
            count = counts.get(section.title, len(items))
            out += [f"<details{opened}>", f"<summary><b>{section.title}</b> ({count})</summary>", ""]
            out += items
            out += ["", "</details>", ""]
        return "\n".join(out)

    def entries(self) -> dict[str, list[str]]:
        """The sidebar's list items by section title: a directory guide before its pages."""
        by_section: dict[str, list[Page]] = {}
        for page in sorted(self.pages, key=lambda p: (posixpath.dirname(p.source), not p.source.endswith("README.md"), p.source)):
            if page.name != "Home":
                by_section.setdefault(page.section.title, []).append(page)
        entries = {title: [f"- [{page.title}]({page.name})" for page in pages] for title, pages in by_section.items()}

        # One line per skill: its README, then its steps and other files.
        skills: dict[str, list[Page]] = {}
        for page in by_section.get("Skills", []):
            skills.setdefault(posixpath.dirname(page.source), []).append(page)
        entries["Skills"] = [
            f"- [{pages[0].title}]({pages[0].name})"
            + "".join(f" · [{p.name[len(pages[0].name) + 1 :]}]({p.name})" for p in pages[1:])
            for pages in skills.values()
        ]

        entries["Design documents"] = design.sidebar_lines(self.wiki)
        entries["History"] = [f"- [{title}]({name})" for name, title in self.history_pages()]
        return entries

    def publish(self, dry_run: bool) -> int:
        for page in history.arrange(self.wiki, dry_run):
            where = "removed" if page == history.INDEX_PAGE else f"-> {history.history_folder(page)}/"
            print(f"arrange wiki page {page} {where}")
        # A current design whose page is history already (moved, its removal not merged yet).
        moved = {path.stem for path in history.wiki_pages(self.wiki) if not history.is_published(path)}
        self.pages = [page for page in self.pages if page.name == "Home" or page.name not in moved]
        self.by_source = {page.source: page for page in self.pages}

        files: dict[Path, str] = {}
        for page in self.pages:
            folder = "" if page.name == "Home" else page.section.folder + "/"
            files[self.wiki / f"{folder}{page.name}.md"] = self.render(page)
        for path, text in design.index_pages(self.wiki, f"{history.PUBLISHED_MARK} design index -->").items():
            files[self.wiki / path] = text
        files[self.wiki / "_Sidebar.md"] = self.sidebar(self.entries())

        stale = [path for path in history.wiki_pages(self.wiki) if history.is_published(path) and path not in files]
        changed = [path for path, text in files.items() if not path.is_file() or path.read_text(encoding="utf-8") != text]
        for path in stale:
            print(f"remove {path.relative_to(self.wiki)}")
            if not dry_run:
                path.unlink()
        for path in changed:
            print(f"write {path.relative_to(self.wiki)}")
            if not dry_run:
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(files[path], encoding="utf-8")
        summary = f"{len(changed)} pages written and {len(stale)} removed of {len(files)} published"
        print(f"Dry run: {summary}; nothing written." if dry_run else f"{summary}.")
        return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="command", required=True)
    pub = sub.add_parser("publish")
    pub.add_argument("--repo", required=True, help="OWNER/NAME of the repository at --root")
    pub.add_argument("--wiki", required=True, type=Path, help="a clone of the repository's wiki")
    pub.add_argument("--other", action="append", default=[], help="OWNER/NAME whose file links become its wiki's")
    pub.add_argument("--dry-run", action="store_true", help="print what would change, write nothing")
    check = sub.add_parser("check")
    for p in (pub, check):
        p.add_argument("--root", type=Path, default=None, help="the repository checkout (default: the current one)")
    args = parser.parse_args(argv)

    root = (args.root or Path(history.git(Path.cwd(), "rev-parse", "--show-toplevel").strip())).resolve()
    found = problems(root)
    for problem in found:
        print(problem, file=sys.stderr)
    if args.command == "check" or found:
        return 1 if found else 0
    return Publisher(root, args.repo, args.wiki, args.other).publish(args.dry_run)


if __name__ == "__main__":
    sys.exit(main())
