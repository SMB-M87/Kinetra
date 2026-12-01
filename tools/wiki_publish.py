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
gone is removed. History pages that ``wiki_history.py`` moved to the wiki
(finished design documents, review lessons) are not touched; the sidebar lists them too.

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
import wiki_history as history  # noqa: E402  (a sibling script, not a package)

# Never published: the agents' entry stub, third-party provenance and the wiki outbox.
EXCLUDED_FILES = {"AGENTS.md", "CLAUDE.md"}
EXCLUDED_DIRS = (".github/", "docs/wiki/", "include/glad/", "include/KHR/", "third_party/", "external/Kinetra/")
# Files with a name of their own; every other name comes from the path (page_name).
SPECIAL_NAMES = {
    "docs/README.md": "Home",
    "README.md": "Project-overview",
    ".agents/README.md": "Agent-guide",
    ".agents/skills/README.md": "Skills",
    "docs/design/README.md": "Design-guide",
}
# Directories a module path starts with that would only repeat itself in every name.
CONTAINERS = ("docs", "src", "labs")
WORKFLOW_PAGES = {f"docs/{name}.md" for name in ("workflow", "conventions", "testing", "development", "documentation")}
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


# In sidebar order. Design documents and history hold the pages of wiki_history.py too.
SECTIONS = [
    Section("Overview", "overview", False),
    Section("Modules and tools", "modules", False),
    Section("Architecture and guides", "guides", False),
    Section("Way of working", "working", False),
    Section("Skills", "skills", True),
    Section("Decisions", "decisions", True),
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


def section_of(path: str) -> Section:
    if path in ("README.md", "docs/README.md", "docs/roadmap.md"):
        return SECTION["Overview"]
    if path.startswith(".agents/skills/"):
        return SECTION["Skills"]
    if path == ".agents/README.md" or path in WORKFLOW_PAGES:
        return SECTION["Way of working"]
    if path.startswith("docs/decisions/"):
        return SECTION["Decisions"]
    if path.startswith("docs/design/"):
        return SECTION["Design documents"]
    if path.startswith("docs/"):
        return SECTION["Architecture and guides"]
    return SECTION["Modules and tools"]


def title_of(text: str, fallback: str) -> str:
    match = TITLE.search(FRONT_MATTER.sub("", text, count=1))
    return match.group(1) if match else fallback


def label(page: Page) -> str:
    """A page's sidebar label: its title, with the number of a decision in front."""
    number = re.match(r"Decisions-(\d{4})-", page.name)
    if number and not page.title.startswith(number.group(1)):
        return f"{number.group(1)}: {page.title}"
    return page.title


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
        if page.name in (history.INDEX_PAGE, "_Sidebar", "_Footer") or page.name.startswith("_"):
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

    def history_pages(self, published: set[str]) -> dict[str, list[tuple[str, str]]]:
        """(page, title) of the pages wiki_history.py moved, by section title."""
        found: dict[str, list[tuple[str, str]]] = {"Design documents": [], "History": []}
        for path in history.wiki_pages(self.wiki):
            if path.stem in history.TOP_PAGES or path.stem in published or history.is_published(path):
                continue
            text = path.read_text(encoding="utf-8")
            folder = history.history_folder(path.stem)
            key = "Design documents" if folder == history.DESIGN_FOLDER else "History"
            found[key].append((path.stem, title_of(text, path.stem.replace("-", " "))))
        return found

    def sidebar(self, entries: dict[str, list[str]]) -> str:
        repo = self.context.own.name
        out = [
            f"{history.PUBLISHED_MARK} sidebar -->",
            f"**[Home](Home)** · [Repository](https://github.com/{repo})",
            "",
        ]
        for section in SECTIONS:
            items = entries.get(section.title, [])
            if not items:
                continue
            opened = "" if section.folded else " open"
            out += [f"<details{opened}>", f"<summary><b>{section.title}</b> ({len(items)})</summary>", ""]
            out += items
            out += ["", "</details>", ""]
        return "\n".join(out)

    def entries(self) -> dict[str, list[str]]:
        """The sidebar's list items by section title: a directory guide before its pages."""
        by_section: dict[str, list[Page]] = {}
        for page in sorted(self.pages, key=lambda p: (posixpath.dirname(p.source), not p.source.endswith("README.md"), p.source)):
            if page.name != "Home":
                by_section.setdefault(page.section.title, []).append(page)
        entries = {title: [f"- [{label(page)}]({page.name})" for page in pages] for title, pages in by_section.items()}

        # One line per skill: its README, then its steps and other files.
        skills: dict[str, list[Page]] = {}
        for page in by_section.get("Skills", []):
            skills.setdefault(posixpath.dirname(page.source), []).append(page)
        entries["Skills"] = [
            f"- [{pages[0].title}]({pages[0].name})"
            + "".join(f" · [{p.name[len(pages[0].name) + 1 :]}]({p.name})" for p in pages[1:])
            for pages in skills.values()
        ]

        moved = self.history_pages({page.name for page in self.pages})
        current = [p for p in by_section.get("Design documents", []) if re.fullmatch(history.NAME, p.name)]
        dated = [(p.name, p.title, "current") for p in current]
        dated += [(name, title, "") for name, title in moved["Design documents"] if name != history.INDEX_PAGE]
        lines = [f"- [Lifecycle and template]({p.name})" for p in by_section.get("Design documents", []) if p not in current]
        if any(name == history.INDEX_PAGE for name, _ in moved["Design documents"]):
            lines.append(f"- [Index of finished documents]({history.INDEX_PAGE})")
        # Newest first, the current ones before the finished ones of the same day.
        for name, title, state in sorted(dated, key=lambda e: (e[0][:10], e[2]), reverse=True):
            lines.append(f"- {name[:10]} [{title}]({name})" + (f" *({state})*" if state else ""))
        entries["Design documents"] = lines
        entries["History"] = [f"- [{title}]({name})" for name, title in moved["History"]]
        return entries

    def publish(self, dry_run: bool) -> int:
        for page in history.arrange(self.wiki, dry_run):
            print(f"arrange wiki page {page} -> {history.history_folder(page)}/")
        # A current design whose page is history already (moved, its removal not merged yet).
        moved = {path.stem for path in history.wiki_pages(self.wiki) if not history.is_published(path)}
        self.pages = [page for page in self.pages if page.name == "Home" or page.name not in moved]
        self.by_source = {page.source: page for page in self.pages}

        files: dict[Path, str] = {}
        for page in self.pages:
            folder = "" if page.name == "Home" else page.section.folder + "/"
            files[self.wiki / f"{folder}{page.name}.md"] = self.render(page)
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
