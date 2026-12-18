#!/usr/bin/env python3
"""Publish a repository's documentation to its GitHub wiki.

Usage:
  wiki_publish.py publish --repo OWNER/NAME --wiki DIR [--docs DIR] [--other OWNER/NAME...] [--root DIR] [--dry-run]
  wiki_publish.py export OUT_DIR [--repo OWNER/NAME] [--other OWNER/NAME...] [--root DIR]
  wiki_publish.py check [--root DIR]
  wiki_publish.py branch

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

With ``--docs`` (a checkout of the wiki branch, ``DOCS_BRANCH``) the explaining pages come from
there instead, copied as they are with a banner that sends an edit to a pull request against
that branch, each in its folder on the branch, or, for a page at the branch's root, in the folder
of its section in the branch's ``_Sidebar.md``; the files that stay on ``main`` and were pages (a skill's steps and other files,
the impact table, ``README.md``, ``SECURITY.md``) are still published from the checkout, and the
sidebar merges the wiki branch's ``_Sidebar.md`` with theirs. ``export`` writes the pages of the
files that leave ``main`` (``moves``) in the wiki branch's layout: ``<Page>.md`` under today's
page names, links between pages as wiki links, links to anything else on ``main`` as
``blob/main`` URLs, a ``_Sidebar.md`` and the branch's ``docs-check`` workflow from
``tools/docs_branch/docs-check.yml``. ``branch`` prints the wiki branch's name.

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
DOCS_BRANCH = "wiki"
# Never published: the agents' entry stub, third-party provenance and the wiki outbox.
EXCLUDED_FILES = {"AGENTS.md", "CLAUDE.md"}
EXCLUDED_DIRS = (".github/", "docs/wiki/", "include/glad/", "include/KHR/", "third_party/", "external/Kinetra/")
# What leaves main for the wiki branch besides docs/ (#436); every other file that is a page stays.
MOVED_FILES = {"CONTRIBUTING.md", "tests/README.md", "tools/README.md", ".agents/README.md", ".agents/skills/README.md"}
MOVED_PATTERN = re.compile(r"(?:src/[^/]+|\.agents/skills/[^/]+)/README\.md")
DOCS_CHECK_TEMPLATE = Path(__file__).resolve().parent / "docs_branch" / "docs-check.yml"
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
    Section("Engine", "engine", False),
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


def moves(path: str) -> bool:
    """Whether a published file leaves main for the wiki branch: an explaining page, not a file a
    tool, a test or a skill loader reads, and not a design document (wiki_history.py moves those)."""
    if page_name(path) is None or path.startswith("docs/design/"):
        return False
    return path.startswith("docs/") or path in MOVED_FILES or MOVED_PATTERN.fullmatch(path) is not None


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


def with_note(body: str, note: str) -> str:
    """The body with note after its '# ' title, blank lines at the top dropped."""
    lines = body.splitlines(keepends=True)
    while lines and not lines[0].strip():
        lines.pop(0)
    head = ""
    if lines and lines[0].startswith("# "):
        head = lines.pop(0) + "\n"
        while lines and not lines[0].strip():
            lines.pop(0)
    return f"{head}{note}{''.join(lines)}"


SUMMARY = re.compile(r"<summary><b>(.+?)</b>")


def sidebar_sections(text: str) -> dict[str, list[str]]:
    """The list items of a sidebar by the title of the section they are in."""
    found: dict[str, list[str]] = {}
    current = None
    for line in text.splitlines():
        match = SUMMARY.search(line)
        if match:
            current = match.group(1)
            found.setdefault(current, [])
        elif current is not None and line.startswith("- "):
            found[current].append(line)
    return found


class Publisher:
    """Rewrites the checkout's Markdown into the pages of one wiki clone."""

    def __init__(self, root: Path, repo: str, wiki: Path | None, others: list[str], docs: Path | None = None):
        self.root = root
        self.wiki = wiki
        self.docs = docs
        self.context = history.Context(root, repo, None, {repo: wiki} if wiki else {})
        for other in others:
            self.context.repository(other)
        self.pages = pages_of(root)
        # Links resolve against every page, also one that the wiki branch now publishes.
        self.by_source = {page.source: page for page in self.pages}
        if docs is not None:
            self.pages = [page for page in self.pages if not moves(page.source)]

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

    def content(self, page: Page) -> str:
        """The page's text with its links rewritten and its front matter's description as a quote."""
        text = (self.root / page.source).read_text(encoding="utf-8")
        front = FRONT_MATTER.match(text)
        intro = ""
        if front:
            text = text[front.end() :]
            description = re.search(r"^description:\s*(.+)$", front.group(1), re.MULTILINE)
            if description:
                intro = f"> {description.group(1).strip().strip(chr(34))}\n\n"
        return with_note(self.rewrite(page.source, text), intro)

    def render(self, page: Page) -> str:
        repo = self.context.own.name
        note = (
            f"*Published from [`{page.source}`](https://github.com/{repo}/blob/main/{page.source}). "
            "Edit it there: this page is rewritten after every merge to `main`.*\n\n"
        )
        return f"{history.PUBLISHED_MARK} {page.source} -->\n" + with_note(self.content(page), note)

    def render_docs(self, source: str, text: str) -> str:
        """A page of the wiki branch as it is (`source`: its path on the branch), under the mark and a
        banner that says where to edit it."""
        repo = self.context.own.name
        note = (
            f"*Published from [`{source}`](https://github.com/{repo}/blob/{DOCS_BRANCH}/{source}) on the "
            f"`{DOCS_BRANCH}` branch. Edit it by a pull request against `{DOCS_BRANCH}`: this page is rewritten "
            "after every merge there.*\n\n"
        )
        return f"{history.PUBLISHED_MARK} {DOCS_BRANCH}:{source} -->\n" + with_note(text, note)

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

    def sidebar(self, entries: dict[str, list[str]], mark: bool = True) -> str:
        repo = self.context.own.name
        out = [f"{history.PUBLISHED_MARK} sidebar -->"] if mark else []
        out += [
            f"**[Home](Home)** · [Repository](https://github.com/{repo}) · [Issues](https://github.com/{repo}/issues)",
            "",
        ]
        counts = {"Design documents": len(design.designs(self.wiki))} if self.wiki else {}
        known = {section.title for section in SECTIONS}
        extra = [Section(title, "", False) for title in entries if title not in known]
        for section in SECTIONS + extra:
            items = entries.get(section.title, [])
            if not items:
                continue
            opened = "" if section.folded else " open"
            count = counts.get(section.title, len(items))
            out += [f"<details{opened}>", f"<summary><b>{section.title}</b> ({count})</summary>", ""]
            out += items
            out += ["", "</details>", ""]
        return "\n".join(out)

    def entries(self, pages: list[Page], docs: dict[str, list[str]] | None = None) -> dict[str, list[str]]:
        """The sidebar's list items by section title: a directory guide before its pages.

        With docs (the wiki branch's sidebar by section), its items come first in each section, and
        a skill's files from main join the line of its guide there.
        """
        docs = docs or {}
        by_section: dict[str, list[Page]] = {}
        for page in sorted(pages, key=lambda p: (posixpath.dirname(p.source), not p.source.endswith("README.md"), p.source)):
            if page.name != "Home":
                by_section.setdefault(page.section.title, []).append(page)
        entries = {title: list(lines) for title, lines in docs.items()}
        for title, section_pages in by_section.items():
            entries.setdefault(title, []).extend(f"- [{page.title}]({page.name})" for page in section_pages)

        # One line per skill: its guide, then its steps and other files.
        skills: dict[str, list[Page]] = {}
        for page in by_section.get("Skills", []):
            skills.setdefault(posixpath.dirname(page.source), []).append(page)
        lines = list(docs.get("Skills", []))
        for folder, files in skills.items():
            guide = page_name(posixpath.join(folder, "README.md")) or ""

            def links(rest: list[Page], guide: str = guide) -> str:
                return "".join(f" · [{p.name[len(guide) + 1 :] if p.name.startswith(guide + '-') else p.title}]({p.name})" for p in rest)

            index = next((i for i, line in enumerate(lines) if f"]({guide})" in line), None)
            if files[0].name != guide and index is not None:
                lines[index] += links(files)
            else:
                lines.append(f"- [{files[0].title}]({files[0].name})" + links(files[1:]))
        if lines:
            entries["Skills"] = lines

        if self.wiki is not None:
            entries["Design documents"] = design.sidebar_lines(self.wiki)
            entries["History"] = [f"- [{title}]({name})" for name, title in self.history_pages()]
        return entries

    def docs_pages(self) -> tuple[dict[str, tuple[str, str]], dict[str, list[str]]]:
        """The wiki branch's pages (name -> path on the branch, text) and its sidebar's items by
        section title."""
        assert self.docs is not None
        pages = {
            path.stem: (path.relative_to(self.docs).as_posix(), path.read_text(encoding="utf-8"))
            for path in sorted(self.docs.rglob("*.md"))
            if not path.stem.startswith("_")
            and not any(part.startswith(".") for part in path.relative_to(self.docs).parts[:-1])
        }
        sidebar = self.docs / "_Sidebar.md"
        return pages, sidebar_sections(sidebar.read_text(encoding="utf-8")) if sidebar.is_file() else {}

    def export(self, out: Path) -> int:
        """Write the pages of the files that leave main in the wiki branch's layout."""
        pages = [page for page in self.pages if moves(page.source)]
        files = {out / f"{page.name}.md": self.content(page) for page in pages}
        files[out / "_Sidebar.md"] = self.sidebar(self.entries(pages), mark=False)
        files[out / ".github/workflows/docs-check.yml"] = DOCS_CHECK_TEMPLATE.read_text(encoding="utf-8")
        for path, text in files.items():
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8")
        print(f"Exported {len(pages)} pages, the sidebar and the docs-check workflow to {out}.")
        return 0

    def publish(self, dry_run: bool) -> int:
        for page in history.arrange(self.wiki, dry_run):
            where = "removed" if page == history.INDEX_PAGE else f"-> {history.history_folder(page)}/"
            print(f"arrange wiki page {page} {where}")
        # A current design whose page is history already (moved, its removal not merged yet).
        moved = {path.stem for path in history.wiki_pages(self.wiki) if not history.is_published(path)}
        self.pages = [page for page in self.pages if page.name == "Home" or page.name not in moved]
        self.by_source = {source: page for source, page in self.by_source.items() if page.name == "Home" or page.name not in moved}

        files: dict[Path, str] = {}
        docs_pages, docs_sidebar = self.docs_pages() if self.docs is not None else ({}, {})
        folders = {
            target: SECTION[title].folder if title in SECTION else ""
            for title, lines in docs_sidebar.items()
            for line in lines
            for target in re.findall(r"\]\(([^)#\s]+)", line)
        }
        for name, (source, text) in docs_pages.items():
            if name == "Home" or name not in moved:
                # A page in a folder of the branch keeps it; one at its root takes its sidebar section's.
                folder = posixpath.dirname(source) or ("" if name == "Home" else folders.get(name, ""))
                folder = folder + "/" if folder else ""
                files[self.wiki / f"{folder}{name}.md"] = self.render_docs(source, text)
        self.pages = [page for page in self.pages if page.name not in docs_pages]
        for page in self.pages:
            folder = "" if page.name == "Home" else page.section.folder + "/"
            files[self.wiki / f"{folder}{page.name}.md"] = self.render(page)
        for path, text in design.index_pages(self.wiki, f"{history.PUBLISHED_MARK} design index -->").items():
            files[self.wiki / path] = text
        files[self.wiki / "_Sidebar.md"] = self.sidebar(self.entries(self.pages, docs_sidebar if self.docs else None))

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
    pub.add_argument("--docs", type=Path, default=None, help=f"a checkout of the {DOCS_BRANCH} branch, whose pages are published as they are")
    pub.add_argument("--dry-run", action="store_true", help="print what would change, write nothing")
    export = sub.add_parser("export")
    export.add_argument("out", type=Path, help="the folder to write the wiki branch's files into")
    export.add_argument("--repo", default="SMB-M87/Kinetra", help="OWNER/NAME of the repository at --root")
    export.add_argument("--other", action="append", default=None, help="OWNER/NAME whose file links become its wiki's")
    check = sub.add_parser("check")
    sub.add_parser("branch")
    for p in (pub, export, check):
        p.add_argument("--root", type=Path, default=None, help="the repository checkout (default: the current one)")
    args = parser.parse_args(argv)
    if args.command == "branch":
        print(DOCS_BRANCH)
        return 0

    root = (args.root or Path(history.git(Path.cwd(), "rev-parse", "--show-toplevel").strip())).resolve()
    found = problems(root)
    for problem in found:
        print(problem, file=sys.stderr)
    if args.command == "check" or found:
        return 1 if found else 0
    if args.command == "export":
        others = ["SMB-M87/Kinetra-Lab"] if args.other is None else args.other
        return Publisher(root, args.repo, None, others).export(args.out.resolve())
    return Publisher(root, args.repo, args.wiki, args.other, args.docs).publish(args.dry_run)


if __name__ == "__main__":
    sys.exit(main())
