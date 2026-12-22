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
section, with the long sections folded and each count written by the tool. Links between published files become links
between pages, also into the wiki of a submodule or of an ``--other`` repository; links
to code and images point at the file on ``main`` on GitHub. A page changes only when its
source, or a page name it links, changes; a page this tool wrote before whose source is
gone is removed. History pages are not touched: the design documents (from
``wiki_design.py`` and from before 2026-12) and the pages ``wiki_history.py`` moved, such as
the review lessons, unless the wiki branch has a page of the same name, which then replaces it.
For the design documents it writes an index of all of them and one per
month, ISO week and day; the sidebar lists the history pages and the design indexes.

With ``--docs`` (a checkout of the wiki branch, ``DOCS_BRANCH``) the explaining pages come from
there instead, copied as they are with a banner that sends an edit to a pull request against
that branch, each in its folder on the branch, or, for a page at the branch's root, in the folder
of its section in the branch's ``_Sidebar.md``; the files that stay on ``main`` (``STAYS``, a list per
repository: in Kinetra a skill's steps and other files, the impact table, ``README.md``, ``SECURITY.md``;
in Kinetra-Lab also the release texts, the cards and the media) are still published from the checkout, and the
sidebar merges the wiki branch's ``_Sidebar.md`` with theirs: its nested ``<details>`` groups and
indented entries stay in their order, and a count it holds is replaced by the real one. ``export`` writes the pages of the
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
import itertools
import posixpath
import re
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.dont_write_bytecode = True
import wiki_design as design  # noqa: E402
import wiki_history as history  # noqa: E402

DOCS_BRANCH = "wiki"
EXCLUDED_FILES = {"AGENTS.md", "CLAUDE.md"}
EXCLUDED_DIRS = (".github/", "docs/wiki/", "include/glad/", "include/KHR/", "third_party/", "external/Kinetra/")
KINETRA = "SMB-M87/Kinetra"
LAB = "SMB-M87/Kinetra-Lab"
STAYS = {
    KINETRA.lower(): re.compile(
        r"README\.md|SECURITY\.md|\.agents/skills/[^/]+/(?!README\.md$)[^/]+\.md|tools/verify/impact\.md|resources/fonts/README\.md"
    ),
    LAB.lower(): re.compile(
        r"README\.md|SECURITY\.md|docs/releases/v[^/]+\.md|docs/media/.+\.md|labs/[^/]+/docs/cards\.md"
        r"|labs/evo/docs/ui-study\.md|labs/i4sim/blueprints/README\.md|tools/verify/impact\.md"
    ),
}
DOCS_CHECK_TEMPLATE = Path(__file__).resolve().parent / "docs_branch" / "docs-check.yml"
SPECIAL_NAMES = {
    "docs/README.md": "Home",
    "README.md": "Project-overview",
    ".agents/README.md": "Agent-guide",
    ".agents/skills/README.md": "Skills",
}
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


SECTIONS = [
    Section("Readme and policies", "readme-and-policies", False),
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


def other_of(repo: str) -> str:
    return KINETRA if repo.lower() == LAB.lower() else LAB


def moves(path: str, repo: str = KINETRA) -> bool:
    if page_name(path) is None or path.startswith("docs/design/"):
        return False
    stays = STAYS.get(repo.lower(), STAYS[KINETRA.lower()])
    return stays.fullmatch(path) is None


README_AND_POLICIES = {"README.md", "docs/README.md", "CONTRIBUTING.md", "SECURITY.md"}


def section_of(path: str) -> Section:
    if path in README_AND_POLICIES:
        return SECTION["Readme and policies"]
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
FOLD_TAG = re.compile(r"<details\b[^>]*>|</details>|<summary\b[^>]*>(.*?)</summary>", re.IGNORECASE)
FOLD_COUNT = re.compile(r"\s*\(\d+\)\s*$")
HIDDEN = re.compile(
    r"<!--.*?(?:-->|\Z)|^ {0,3}(`{3,}|~{3,})[^\n]*\n.*?(?:^ {0,3}\1[^\n]*$|\Z)", re.DOTALL | re.MULTILINE
)
LISTED = re.compile(r"\s*[-*+] ")


@dataclass(frozen=True)
class Fold:
    line: int
    title: str


@dataclass(frozen=True)
class Entry:
    line: int
    text: str
    folds: tuple[Fold, ...]


def fold_title(summary: str) -> str:
    return FOLD_COUNT.sub("", re.sub(r"<[^>]+>", "", summary)).strip()


def sidebar_entries(text: str) -> list[Entry]:
    text = HIDDEN.sub(lambda match: "\n" * match.group(0).count("\n"), text)
    found = []
    folds: list[Fold] = []
    for number, line in enumerate(text.splitlines(), start=1):
        for tag in FOLD_TAG.finditer(line):
            if tag.group(1) is not None:
                if folds:
                    folds[-1] = Fold(folds[-1].line, fold_title(tag.group(1)))
            elif tag.group(0).startswith("</"):
                del folds[-1:]
            else:
                folds.append(Fold(number, ""))
        if LISTED.match(line):
            found.append(Entry(number, line.rstrip(), tuple(folds)))
    return found


def grouped_lines(entries: list[Entry], depth: int = 1) -> list[str]:
    lines: list[str] = []
    for fold, run in itertools.groupby(entries, lambda entry: entry.folds[depth : depth + 1]):
        members = list(run)
        if not fold:
            lines += [entry.text for entry in members]
            continue
        summary = f"<summary>{fold[0].title} ({len(members)})</summary>"
        lines += ["", "<details>", summary, "", *grouped_lines(members, depth + 1), "", "</details>", ""]
    return lines


def sidebar_sections(text: str) -> dict[str, list[str]]:
    sections: dict[str, list[Entry]] = {}
    current = None
    for entry in sidebar_entries(text):
        current = entry.folds[0].title if entry.folds else current
        if current is not None:
            sections.setdefault(current, []).append(entry)
    return {title: grouped_lines(entries) for title, entries in sections.items()}


def listed_count(lines: list[str]) -> int:
    return sum(LISTED.match(line) is not None for line in lines)


def without_blank_runs(lines: list[str]) -> list[str]:
    return [line for before, line in zip(["", *lines], lines) if line or before]


class Publisher:
    def __init__(self, root: Path, repo: str, wiki: Path | None, others: list[str], docs: Path | None = None):
        self.root = root
        self.wiki = wiki
        self.docs = docs
        self.context = history.Context(root, repo, None, {repo: wiki} if wiki else {})
        for other in others:
            self.context.repository(other)
        self.pages = pages_of(root)
        self.by_source = {page.source: page for page in self.pages}
        self.replaced: set[str] = set()
        if docs is not None:
            self.pages = [page for page in self.pages if not moves(page.source, repo)]

    def page_url(self, repo: history.Repository, page: str, anchor: str) -> str:
        return f"{page}{anchor}" if repo is self.context.own else repo.wiki_url(page, anchor)

    def markdown_page(self, repo: history.Repository, inner: str) -> str | None:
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
        ref = "main"
        if IMAGE.search(inner):
            return f"https://github.com/{repo.name}/raw/{ref}/{inner}"
        if inner == "":
            return f"https://github.com/{repo.name}/tree/{ref}{anchor}"
        kind = "tree" if (self.root / full).is_dir() or path.endswith("/") else "blob"
        return f"https://github.com/{repo.name}/{kind}/{ref}/{inner.rstrip('/')}{anchor}"

    def url(self, url: str) -> str:
        match = BLOB_MD.fullmatch(url)
        if match:
            repo = self.context.repositories.get(match.group(1).lower())
            page = page_name(match.group(2)) if repo else None
            if page:
                return self.page_url(repo, page, match.group(3) or "")
        return history.rewrite_urls(self.context, url)

    def rewrite(self, source: str, text: str) -> str:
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

    def content(self, page: Page) -> str:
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
        repo = self.context.own.name
        note = (
            f"*Published from [`{source}`](https://github.com/{repo}/blob/{DOCS_BRANCH}/{source}) on the "
            f"`{DOCS_BRANCH}` branch. Edit it by a pull request against `{DOCS_BRANCH}`: this page is rewritten "
            "after every merge there.*\n\n"
        )
        return f"{history.PUBLISHED_MARK} {DOCS_BRANCH}:{source} -->\n" + with_note(text, note)

    def history_pages(self) -> list[tuple[str, str]]:
        found = []
        for path in history.wiki_pages(self.wiki):
            if path.stem in history.TOP_PAGES or history.is_published(path) or re.fullmatch(history.NAME, path.stem):
                continue
            if path.stem == history.INDEX_PAGE or path.stem in self.replaced:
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
            count = counts.get(section.title, listed_count(items))
            out += [f"<details{opened}>", f"<summary><b>{section.title}</b> ({count})</summary>", ""]
            out += without_blank_runs([*items, "", "</details>", ""])
        return "\n".join(out)

    def entries(self, pages: list[Page], docs: dict[str, list[str]] | None = None) -> dict[str, list[str]]:
        docs = docs or {}
        by_section: dict[str, list[Page]] = {}
        for page in sorted(pages, key=lambda p: (posixpath.dirname(p.source), not p.source.endswith("README.md"), p.source)):
            if page.name != "Home":
                by_section.setdefault(page.section.title, []).append(page)
        entries = {title: list(lines) for title, lines in docs.items()}
        for title, section_pages in by_section.items():
            entries.setdefault(title, []).extend(f"- [{page.title}]({page.name})" for page in section_pages)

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
            listed = entries.get("History", [])
            entries["History"] = listed + [
                f"- [{title}]({name})" for name, title in self.history_pages() if not any(f"]({name})" in line for line in listed)
            ]
        return entries

    def docs_pages(self) -> tuple[dict[str, tuple[str, str]], dict[str, list[str]]]:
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
        pages = [page for page in self.pages if moves(page.source, self.context.own.name)]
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
        docs_pages, docs_sidebar = self.docs_pages() if self.docs is not None else ({}, {})
        wiki_only = [path for path in history.wiki_pages(self.wiki) if not history.is_published(path)]
        self.replaced = {path.stem for path in wiki_only if path.stem in docs_pages and path.stem != "Home"}
        moved = {path.stem for path in wiki_only} - self.replaced
        self.pages = [page for page in self.pages if page.name == "Home" or page.name not in moved]
        self.by_source = {source: page for source, page in self.by_source.items() if page.name == "Home" or page.name not in moved}

        files: dict[Path, str] = {}
        folders = {
            target: SECTION[title].folder if title in SECTION else ""
            for title, lines in docs_sidebar.items()
            for line in lines
            for target in re.findall(r"\]\(([^)#\s]+)", line)
        }
        for name, (source, text) in docs_pages.items():
            if name == "Home" or name not in moved:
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

        for path in wiki_only:
            if path.stem in self.replaced and path not in files:
                print(f"replace {path.relative_to(self.wiki)} by the {DOCS_BRANCH} branch's page")
                if not dry_run:
                    path.unlink()
        stale = [
            path for path in history.wiki_pages(self.wiki) if history.is_published(path) and path not in files
        ]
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
    export.add_argument("--other", action="append", default=None, help="OWNER/NAME whose file links become its wiki's (default: the other of Kinetra and Kinetra-Lab)")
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
        others = [other_of(args.repo)] if args.other is None else args.other
        return Publisher(root, args.repo, None, others).export(args.out.resolve())
    return Publisher(root, args.repo, args.wiki, args.other, args.docs).publish(args.dry_run)


if __name__ == "__main__":
    sys.exit(main())
