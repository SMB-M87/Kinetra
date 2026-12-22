#!/usr/bin/env python3

from __future__ import annotations

import argparse
import io
import os
import re
import subprocess
import sys
import tarfile
import tempfile
from dataclasses import dataclass
from pathlib import Path
from urllib.parse import unquote, urlsplit

LINK = re.compile(r"!?\[(?:[^\[\]]|\[[^\]]*\])*\]\((<[^>]+>|[^)\s]+)(?:\s+\"[^\"]*\")?\)")
HEADING = re.compile(r"^ {0,3}(#{1,6})\s+(.*?)\s*#*\s*$")
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})")
INLINE_CODE = re.compile(r"(`+)(?:(?!\1).)+?\1")
EXTERNAL = ("http://", "https://", "mailto:", "ftp://")
BUDGET = Path(".agents") / "budget.txt"
REPOSITORY = Path(__file__).resolve().parents[1]
GITHUB = "https://github.com/SMB-M87/Kinetra/"
WIKI_SPECIAL = {"_history", "_pages", "_new", "_compare"}
RECORD_PAGES = {"usage", "review-lessons"}
RECORD_NAME = re.compile(r"(?:design-.+|\d{4}-\d{2}-\d{2}-.+)", re.IGNORECASE)
MAX_NODES = 12
MAX_PARTICIPANTS = 8
DIAGRAM_KINDS = "flowchart, sequenceDiagram, stateDiagram-v2 or classDiagram"
BASELINE = ".docs-baseline"
FAILING_CHECKS = ("mermaid-parse", "loose-node", "diagram-size", "table-page")
SHAPE_CHECKS = ("page-length", "long-paragraph", "issue-number", "code-first")
BASELINE_CHECKS = FAILING_CHECKS + SHAPE_CHECKS
MAX_PAGE_WORDS = 2000
MAX_PARAGRAPH_WORDS = 150
ISSUE_NUMBER = re.compile(
    r"(?<![^\W_])(?<![&/.-])(?:(?:SMB-M87/)?Kinetra(?:-Lab)?#\d+|(?:[\w.-]+/[\w.-]+)?#\d{2,5})(?![^\W_])"
    r"|SMB-M87/[\w.-]+/(?:pull|issues)/\d+",
    re.IGNORECASE,
)
PAGE_TARGET = re.compile(r"\]\((?!\S*/(?:pull|issues)/\d)[^)\s]*")
NO_OPENING = ("<!--", "![")
LIST_ITEM = re.compile(r"^\s*(?:[-*+]|\d+[.)])\s+")
THEMES = ".docs-themes"
MOVED = "moved"
SIDEBAR = "_Sidebar.md"
SIDEBAR_LINK = re.compile(r"\[((?:[^\[\]]|\[[^\]]*\])*)\]\((<[^>]+>|[^)\s]+)\)")
GENERIC_TITLES = {
    "about",
    "architecture",
    "decisions",
    "documentation",
    "examples",
    "findings",
    "general",
    "guide",
    "history",
    "index",
    "introduction",
    "miscellaneous",
    "notes",
    "overview",
    "reference",
    "releases",
    "rules",
    "testing",
    "tests",
    "tools",
    "way of working",
}
HISTORY = "history"


def record_page(name: str) -> bool:
    return name.lower() in RECORD_PAGES or RECORD_NAME.fullmatch(name) is not None


def main_pages(root: Path) -> dict[str, Path]:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    import wiki_publish

    try:
        pages = wiki_publish.pages_of(root)
    except subprocess.CalledProcessError:
        return {}
    repo = repository_url(root).removeprefix("https://github.com/").strip("/")
    return {page.name.lower(): root / page.source for page in pages if not wiki_publish.moves(page.source, repo)}


def markdown_files(root: Path) -> list[Path]:
    output = subprocess.run(
        ["git", "-C", str(root), "ls-files", "--cached", "--others", "--exclude-standard", "--", "*.md"],
        check=True,
        capture_output=True,
        text=True,
    ).stdout
    return sorted({root / line for line in output.splitlines() if line and (root / line).is_file()})


def prose_lines(text: str):
    fence = None
    for number, line in enumerate(text.splitlines(), start=1):
        match = FENCE.match(line)
        if match:
            marker = match.group(1)
            if fence is None:
                fence = marker[0] * len(marker)
            elif marker.startswith(fence):
                fence = None
            continue
        if fence is None:
            yield number, INLINE_CODE.sub("", line)


def without_emphasis(text: str) -> str:
    text = re.sub(r"[*~]{1,3}(\S(?:.*?\S)?)[*~]{1,3}", r"\1", text)
    return re.sub(r"(?<!\w)_{1,3}(\S(?:.*?\S)?)_{1,3}(?!\w)", r"\1", text)


def slug(heading: str) -> str:
    text = re.sub(r"!?\[([^\]]*)\]\([^)]*\)", r"\1", heading)
    text = text.replace("`", "")
    text = without_emphasis(re.sub(r"<[^>]+>", "", text))
    text = text.strip().lower()
    text = re.sub(r"[^\w\- ]", "", text)
    return text.replace(" ", "-")


_anchor_cache: dict[Path, set[str]] = {}


def anchors(path: Path) -> set[str]:
    if path not in _anchor_cache:
        seen: dict[str, int] = {}
        result: set[str] = set()
        for _, line in prose_lines(path.read_text(encoding="utf-8")):
            match = HEADING.match(line)
            if not match:
                continue
            base = slug(match.group(2))
            count = seen.get(base, 0)
            seen[base] = count + 1
            result.add(base if count == 0 else f"{base}-{count}")
        _anchor_cache[path] = result
    return _anchor_cache[path]


def check(root: Path) -> list[str]:
    problems: list[str] = []
    for source in markdown_files(root):
        text = source.read_text(encoding="utf-8")
        for number, line in prose_lines(text):
            for match in LINK.finditer(line):
                target = match.group(1).strip("<>")
                if target.startswith(EXTERNAL) or target.startswith("data:"):
                    continue
                path_part, _, fragment = target.partition("#")
                resolved = source if not path_part else (source.parent / unquote(path_part)).resolve()
                where = f"{source.relative_to(root)}:{number}"
                if not resolved.exists():
                    problems.append(f"{where}: missing target {target}")
                    continue
                if fragment and resolved.is_file() and resolved.suffix == ".md":
                    if unquote(fragment).lower() not in anchors(resolved):
                        problems.append(f"{where}: missing anchor #{fragment} in {path_part or source.name}")
    return problems


def links(text: str):
    for number, line in prose_lines(text):
        for match in LINK.finditer(line):
            yield number, match.group(1).strip("<>")


PROXY_HOSTS = ("127.0.0.1", "localhost")
SCP_FORM = re.compile(r"^(?:[^@/:]+@)?([^/:]+):(.*)$")


def repository_path(path: str) -> str | None:
    path = path.strip("/").removesuffix(".git").removesuffix(".wiki")
    parts = path.split("/")
    if len(parts) != 2 or not all(parts) or ".." in parts or "." in parts:
        return None
    return f"https://github.com/{parts[0]}/{parts[1]}/"


def github_url(remote: str) -> str | None:
    remote = remote.strip()
    if "://" in remote:
        try:
            parsed = urlsplit(remote)
            host = (parsed.hostname or "").lower()
        except ValueError:
            return None
        if parsed.scheme not in ("https", "http", "ssh", "git", "git+ssh", "ssh+git"):
            return None
        if host == "github.com":
            return repository_path(parsed.path.rstrip("/"))
        if host in PROXY_HOSTS and parsed.path.startswith("/git/"):
            return repository_path(parsed.path.removeprefix("/git/").rstrip("/"))
        return None
    scp = SCP_FORM.match(remote)
    if scp and len(scp.group(1)) > 1:
        return repository_path(scp.group(2).rstrip("/")) if scp.group(1).lower() == "github.com" else None
    return None


def local_path(remote: str, directory: Path) -> Path | None:
    remote = remote.strip()
    if remote.startswith("file://"):
        try:
            return Path(unquote(urlsplit(remote).path))
        except ValueError:
            return None
    if not remote or "://" in remote:
        return None
    scp = SCP_FORM.match(remote)
    if scp and len(scp.group(1)) > 1:
        return None
    return directory / remote


def bare_repository(path: Path) -> bool:
    found = subprocess.run(
        ["git", "-C", str(path), "rev-parse", "--is-bare-repository"], capture_output=True, text=True
    )
    return found.returncode == 0 and found.stdout.strip() == "true"


def repository_top(path: Path) -> bool:
    found = subprocess.run(
        ["git", "-C", str(path), "rev-parse", "--is-bare-repository", "--absolute-git-dir"],
        capture_output=True,
        text=True,
    )
    lines = found.stdout.splitlines()
    if found.returncode != 0 or len(lines) != 2:
        return False
    if lines[0] == "true":
        return Path(lines[1]).resolve() == path.resolve()
    top = subprocess.run(["git", "-C", str(path), "rev-parse", "--show-toplevel"], capture_output=True, text=True)
    return top.returncode == 0 and Path(top.stdout.strip()).resolve() == path.resolve()


class UnparsedOrigin(Exception):
    pass


def origin_of(directory: Path, seen: tuple[Path, ...] = ()) -> str | None:
    found = subprocess.run(
        ["git", "-C", str(directory), "remote", "get-url", "origin"], capture_output=True, text=True
    )
    if found.returncode != 0:
        return None
    remote = found.stdout.strip()
    url = github_url(remote)
    if url is not None:
        return url
    clone = local_path(remote, directory)
    if clone is not None and clone.name == ".git" and clone.is_dir() and not bare_repository(clone):
        clone = clone.parent
    if clone is not None and clone.is_dir() and clone.resolve() not in seen and repository_top(clone):
        try:
            followed = origin_of(clone, (*seen, directory.resolve()))
        except UnparsedOrigin:
            followed = None
        if followed is not None:
            return followed
    raise UnparsedOrigin(f"origin {remote} of {directory} names no GitHub repository")


def repository_url(root: Path) -> str:
    return origin_of(root) or GITHUB


def after_prefix(url: str, prefix: str) -> str | None:
    return url[len(prefix) :] if url.lower().startswith(prefix.lower()) else None


def blob_path(url: str, repository: str) -> str | None:
    rest = after_prefix(url, repository + "blob/main/")
    return None if rest is None else unquote(rest.split("#", 1)[0].split("?", 1)[0])


def wiki_page_of(url: str, repository: str = GITHUB) -> tuple[str, str] | None:
    rest = after_prefix(url, repository + "wiki/")
    if rest is None:
        return None
    rest, _, fragment = rest.partition("#")
    page = unquote(rest.split("?", 1)[0].split("/", 1)[0])
    if not page or page in WIKI_SPECIAL:
        return None
    return page, fragment


def docs_branch() -> str:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    from wiki_publish import DOCS_BRANCH

    return DOCS_BRANCH


def docs_tree(root: Path, into: Path) -> Path | None:
    ref = f"origin/{docs_branch()}"
    found = subprocess.run(
        ["git", "-C", str(root), "rev-parse", "--verify", "--quiet", f"{ref}^{{commit}}"],
        capture_output=True,
        text=True,
    )
    if found.returncode != 0:
        return None
    archive = subprocess.run(["git", "-C", str(root), "archive", "--format=tar", ref], check=True, capture_output=True)
    with tarfile.open(fileobj=io.BytesIO(archive.stdout)) as tar:
        tar.extractall(into, filter="data")
    return into


def page_files(wiki: Path) -> dict[str, Path]:
    return {path.stem.lower(): path for path in wiki_pages(wiki)}


class OtherWiki:
    def __init__(self, url: str, wiki: Path) -> None:
        self.url = url
        self.name = url.removeprefix("https://github.com/").rstrip("/")
        self.pages = page_files(wiki)

    def moved(self, named: tuple[str, str]) -> str | None:
        linked = self.pages.get(named[0].lower())
        return moved_problem(named, linked, f" on {self.name}'s wiki") if linked is not None else None

    def problem(self, named: tuple[str, str]) -> str | None:
        place = f" on {self.name}'s wiki"
        linked = self.pages.get(named[0].lower())
        if linked is None:
            return None if record_page(named[0]) else f"no page {named[0]}{place}"
        if named[1] and unquote(named[1]).lower() not in anchors(linked):
            return f"no heading #{named[1]} in {named[0]} on {self.name}'s wiki"
        return None


def other_wiki(wiki: Path, own: str) -> OtherWiki | None:
    top = toplevel(wiki)
    checkout = top is not None and top.resolve() == wiki.resolve()
    url = (origin_of(wiki) if checkout else None) or repository_url(REPOSITORY)
    return None if url.lower() == own.lower() else OtherWiki(url, wiki)


def moved_to(path: Path) -> str | None:
    if path.parent.name != MOVED:
        return None
    for _, target in links(path.read_text(encoding="utf-8")):
        return target.partition("#")[0]
    return ""


def moved_problem(named: tuple[str, str], linked: Path, place: str = "") -> str | None:
    target = moved_to(linked)
    if target is None:
        return None
    return f"page {named[0]}{place} has moved" + (f" to {target}; link that page" if target else "; link its new name")


def wiki_url_problems(
    root: Path, pages: dict[str, Path] | None, other: OtherWiki | None = None, notices: list[str] | None = None
) -> list[str]:
    if pages is None and other is None:
        return []
    own = repository_url(root)
    staying = main_pages(root) if pages is not None else {}
    problems: list[str] = []
    moves = problems if notices is None else notices
    for source in markdown_files(root):
        for number, target in links(source.read_text(encoding="utf-8")):
            where = f"{source.relative_to(root)}:{number}"
            named = wiki_page_of(target, own) if pages is not None else None
            if named is not None and not record_page(named[0]):
                linked = pages.get(named[0].lower()) or staying.get(named[0].lower())
                if linked is None:
                    problems.append(f"{where}: no page {named[0]} on the wiki branch")
                elif moved := moved_problem(named, linked):
                    moves.append(f"{where}: {moved}")
                elif named[1] and unquote(named[1]).lower() not in anchors(linked):
                    problems.append(f"{where}: no heading #{named[1]} in {named[0]}")
                continue
            named = wiki_page_of(target, other.url) if other is not None else None
            if named is None:
                continue
            if moved := other.moved(named):
                moves.append(f"{where}: {moved}")
            elif problem := other.problem(named):
                problems.append(f"{where}: {problem}")
    return problems


def wiki_pages(wiki: Path) -> list[Path]:
    return sorted(
        path
        for path in wiki.rglob("*.md")
        if not any(part.startswith(".") for part in path.relative_to(wiki).parts[:-1])
        and path.relative_to(wiki).parts[0] != "raw"
    )


def wiki_problems(
    wiki: Path,
    main_root: Path = REPOSITORY,
    content: bool = True,
    other: OtherWiki | None = None,
    warnings: list[str] | None = None,
) -> list[str]:
    repository = repository_url(main_root)
    problems: list[str] = []
    pages = wiki_pages(wiki)
    by_name: dict[str, Path] = {}
    for page in pages:
        key = page.stem.lower()
        if key in by_name:
            problems.append(
                f"{page.relative_to(wiki)}: page name {page.stem} is already used by {by_name[key].relative_to(wiki)}"
            )
        else:
            by_name[key] = page
    staying = main_pages(main_root)
    for page in pages:
        text = page.read_text(encoding="utf-8")
        name = page.relative_to(wiki)
        titled = any(HEADING.match(line) and line.lstrip().startswith("# ") for _, line in prose_lines(text))
        if not page.stem.startswith("_") and not titled:
            problems.append(f"{name}: no '# ' title")
        for number, target in links(text):
            where = f"{name}:{number}"
            path = blob_path(target, repository)
            if path is not None:
                if not (main_root / path).exists():
                    problems.append(f"{where}: no file {path} on main")
                continue
            elsewhere = wiki_page_of(target, other.url) if other is not None else None
            if elsewhere is not None:
                if problem := other.problem(elsewhere):
                    problems.append(f"{where}: {problem}")
                continue
            named = wiki_page_of(target, repository)
            if named is None and target.startswith(EXTERNAL + ("data:",)):
                continue
            if named is None:
                path_part, _, fragment = target.partition("#")
                named = (unquote(path_part), fragment)
            if not named[0]:
                linked = page
            elif "." in named[0] and (page.parent / named[0]).exists():
                continue
            else:
                linked = by_name.get(named[0].lower()) or staying.get(named[0].lower())
            if linked is None and record_page(named[0]):
                continue
            if linked is None:
                problems.append(f"{where}: no page {named[0]}")
            elif named[1] and unquote(named[1]).lower() not in anchors(linked):
                problems.append(f"{where}: no heading #{named[1]} in {named[0]}")
    if content:
        problems += theme_problems(wiki, pages)
        problems += shelf_problems(wiki, pages, repository)
        problems += content_problems(wiki, pages, warnings)
    return problems


def read_themes(wiki: Path) -> tuple[dict[str, tuple[str, str]], list[str]]:
    path = wiki / THEMES
    themes: dict[str, tuple[str, str]] = {}
    problems = []
    if not path.is_file():
        return themes, problems
    for number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        folder, _, rest = (part.strip() for part in line.partition(":"))
        words = rest.split()
        folder = folder.strip("/")
        if not folder or len(words) != 2 or folder.split("/")[0] in ("", MOVED) or ".." in folder.split("/"):
            problems.append(f"{THEMES}:{number}: '{line}' is not '<folder>: <prefix> <index page>'")
            continue
        if folder in themes:
            problems.append(f"{THEMES}:{number}: folder {folder} is listed twice; name it on one line")
            continue
        themes[folder] = (words[0], words[1])
    return themes, problems


def theme_problems(wiki: Path, pages: list[Path]) -> list[str]:
    if not (wiki / THEMES).is_file():
        return []
    themes, problems = read_themes(wiki)
    present: set[tuple[str, str]] = set()
    for page in pages:
        relative = page.relative_to(wiki)
        folder = relative.parent.as_posix()
        if folder == "." or relative.parts[0] == MOVED or page.stem.startswith("_"):
            continue
        parents = [folder] + [parent.as_posix() for parent in relative.parent.parents if parent != Path(".")]
        theme = next((parent for parent in parents if parent in themes), None)
        if theme is None:
            problems.append(f"{relative}: folder {folder} is no theme; add the folder to {THEMES}")
            continue
        prefix, index = themes[theme]
        if page.stem == index:
            if folder == theme:
                present.add((theme, index))
        elif not page.stem.startswith(prefix + "-"):
            problems.append(f"{relative}: a page in {theme}/ is named {prefix}-<page> or {index}")
    for folder, (_, index) in themes.items():
        if (folder, index) not in present:
            problems.append(f"{THEMES}: folder {folder} has no index page {folder}/{index}.md")
    return problems


def plain_title(text: str) -> str:
    return " ".join(without_emphasis(text.replace("`", "")).split())


def title_key(title: str) -> str:
    return re.sub(r"^(?:the|an?) ", "", title.casefold())


def heading_of(page: Path) -> str | None:
    text = page.read_text(encoding="utf-8")
    lines = text.splitlines()
    for number, _ in prose_lines(text):
        match = HEADING.match(lines[number - 1])
        if match and match.group(1) == "#":
            return plain_title(match.group(2))
    return None


@dataclass(frozen=True)
class Listed:
    line: int
    label: str
    page: str
    folds: tuple

    @property
    def where(self) -> str:
        return f"{SIDEBAR}:{self.line}"


def sidebar_entries(wiki: Path) -> list:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    import wiki_publish

    return wiki_publish.sidebar_entries((wiki / SIDEBAR).read_text(encoding="utf-8"))


def listed_pages(entries: list, repository: str) -> list[Listed]:
    found = []
    for entry in entries:
        for label, raw in SIDEBAR_LINK.findall(entry.text):
            target = raw.strip("<>")
            named = wiki_page_of(target, repository)
            if named is None and target.startswith(EXTERNAL):
                continue
            page = named[0] if named else unquote(target.partition("#")[0])
            found.append(Listed(entry.line, plain_title(label), page, entry.folds))
    return found


def shelf_problems(wiki: Path, pages: list[Path], repository: str) -> list[str]:
    if not (wiki / THEMES).is_file():
        return []
    held = {
        page.stem.lower(): page.relative_to(wiki)
        for page in pages
        if page.stem != "Home" and not page.stem.startswith("_") and page.relative_to(wiki).parts[0] != MOVED
    }
    titles = {name: heading_of(wiki / page) for name, page in held.items()}
    problems = title_problems(held, titles) + root_problems(held)
    if not (wiki / SIDEBAR).is_file():
        return problems + [f"{SIDEBAR}: missing; list every page in it, by section and group"]
    entries = sidebar_entries(wiki)
    problems += fold_problems(entries)
    listed = listed_pages(entries, repository)
    known = {page.stem.lower(): page.relative_to(wiki) for page in pages}
    problems += entry_problems(listed, held, known, titles)
    first: dict[str, Listed] = {}
    for entry in listed:
        if entry.page.lower() in held:
            first.setdefault(entry.page.lower(), entry)
    return problems + place_problems(list(first.values()), held, list(read_themes(wiki)[0]))


def fold_problems(entries: list) -> list[str]:
    problems = []
    first: dict[tuple, object] = {}
    for folds in dict.fromkeys(entry.folds[:depth] for entry in entries for depth in range(1, len(entry.folds) + 1)):
        fold = folds[-1]
        kind = "section" if len(folds) == 1 else "group"
        if not fold.title:
            problems.append(f"{SIDEBAR}:{fold.line}: {kind} without a title; give it a <summary> on one line")
            continue
        used = first.setdefault((*folds[:-1], fold.title.casefold()), fold)
        if used != fold:
            problems.append(
                f"{SIDEBAR}:{fold.line}: {kind} '{fold.title}' has the title of the {kind} on line {used.line}; "
                "give each its own"
            )
    return problems


def title_problems(held: dict[str, Path], titles: dict[str, str | None]) -> list[str]:
    problems = []
    used: dict[str, Path] = {}
    for name, page in held.items():
        title = titles[name]
        if title is None:
            continue
        if title_key(title) in GENERIC_TITLES:
            problems.append(f"{page}: title '{title}' is generic; name the page's subject, such as \"Dotio's tests\"")
        elif title.casefold() in used:
            problems.append(f"{page}: title '{title}' is also {used[title.casefold()]}'s; say in each what sets it apart")
        used.setdefault(title.casefold(), page)
    return problems


def root_problems(held: dict[str, Path]) -> list[str]:
    return [
        f"{page}: a page at the root; move it into its theme's folder ({THEMES})"
        for page in held.values()
        if page.parent == Path(".")
    ]


def entry_problems(
    listed: list[Listed], held: dict[str, Path], known: dict[str, Path], titles: dict[str, str | None]
) -> list[str]:
    problems = []
    first: dict[str, Listed] = {}
    for entry in listed:
        name = entry.page.lower()
        if name not in held:
            if name not in known:
                problems.append(f"{entry.where}: {entry.page} is no page of this branch; remove the entry")
            elif known[name].parts[0] == MOVED:
                problems.append(f"{entry.where}: {entry.page} is a stub in {MOVED}/; list the page it names")
            continue
        if name in first:
            problems.append(f"{entry.where}: {entry.page} is already on line {first[name].line}; keep one entry")
            continue
        first[name] = entry
        if titles[name] is not None and entry.label != titles[name]:
            problems.append(
                f"{entry.where}: label '{entry.label}' differs from the title '{titles[name]}' of {held[name]}; "
                "make them equal"
            )
    missing = [page for name, page in held.items() if name not in first]
    return problems + [f"{page}: not in {SIDEBAR}; add it to the group of its folder" for page in missing]


def shelf_of(page: Path, themes: list[str]) -> tuple[str, str] | None:
    folder = page.parent
    theme = next((parent.as_posix() for parent in (folder, *folder.parents) if parent.as_posix() in themes), None)
    if theme is None:
        return None
    inner = folder.relative_to(theme).as_posix()
    return theme, "" if inner == "." else inner


def depth_problem(entry: Listed, page: Path, theme: str, inner: str) -> str | None:
    if "/" in inner:
        return f"{page}: folder {theme}/{inner} is too deep; a theme has one level of subfolders"
    if not entry.folds:
        return f"{entry.where}: {entry.page} stands outside every section; move it into the section of {theme}/"
    if len(entry.folds) > 2:
        return f"{entry.where}: {entry.page} is in a group inside a group; a section has one level of groups"
    group = entry.folds[-1].title
    if inner and len(entry.folds) == 1:
        return f"{entry.where}: {entry.page} is in folder {theme}/{inner} but in no group; move it into that folder's group"
    if not inner and len(entry.folds) == 2:
        return (
            f"{entry.where}: {entry.page} is in group '{group}' but directly in {theme}/; "
            "move the page into the group's subfolder, or the entry out of the group"
        )
    return None


class Shelves:
    def __init__(self, kind: str) -> None:
        self.kind = kind
        self.folder_of: dict[object, str] = {}
        self.fold_of: dict[str, object] = {}

    def problem(self, entry: Listed, fold, folder: str) -> str | None:
        owner = self.folder_of.setdefault(fold, folder)
        if owner != folder:
            return (
                f"{entry.where}: {entry.page} of {folder}/ is in {self.kind} '{fold.title}', which holds {owner}/; "
                f"give each folder its own {self.kind}"
            )
        home = self.fold_of.setdefault(folder, fold)
        if home != fold:
            return (
                f"{entry.where}: {entry.page} of {folder}/ is in {self.kind} '{fold.title}', but {folder}/ has "
                f"{self.kind} '{home.title}' on line {home.line}; keep a folder in one {self.kind}"
            )
        return None


def place_problems(listed: list[Listed], held: dict[str, Path], themes: list[str]) -> list[str]:
    problems = []
    sections = Shelves("section")
    groups = Shelves("group")
    sizes: dict[object, int] = {}
    for entry in listed:
        page = held[entry.page.lower()]
        shelf = shelf_of(page, themes)
        if shelf is None:
            continue
        theme, inner = shelf
        for fold in entry.folds[1:2]:
            sizes[fold] = sizes.get(fold, 0) + 1
        problem = depth_problem(entry, page, theme, inner)
        if problem is None:
            problem = sections.problem(entry, entry.folds[0], theme)
        if problem is None and inner:
            problem = groups.problem(entry, entry.folds[1], f"{theme}/{inner}")
        if problem is not None:
            problems.append(problem)
    alone = [fold for fold, size in sizes.items() if size == 1]
    return problems + [
        f"{SIDEBAR}:{fold.line}: group '{fold.title}' holds one page; a group has at least two" for fold in alone
    ]


def mermaid_blocks(text: str):
    fence = None
    block: tuple[int, list[str]] | None = None
    for number, line in enumerate(text.splitlines(), start=1):
        match = FENCE.match(line)
        if fence is None:
            if match:
                marker = match.group(1)
                fence = marker[0] * len(marker)
                info = line.lstrip()[len(marker) :].split()
                block = (number + 1, []) if info and info[0].lower() == "mermaid" else None
            continue
        if match and match.group(1).startswith(fence) and not line.strip().strip(fence[0]):
            if block is not None:
                yield block
            fence, block = None, None
        elif block is not None:
            block[1].append(line)
    if block is not None:
        yield block


class Diagram:
    def __init__(self, kind: str) -> None:
        self.kind = kind
        self.nodes: dict[str, int] = {}
        self.linked: set[str] = set()
        self.errors: list[tuple[int, str]] = []

    def node(self, name: str, number: int, linked: bool = False) -> None:
        self.nodes.setdefault(name, number)
        if linked:
            self.linked.add(name)


FLOW_SHAPES = (
    ("(((", (")))",)),
    ("([", ("])",)),
    ("[[", ("]]",)),
    ("[(", (")]",)),
    ("((", ("))",)),
    ("{{", ("}}",)),
    ("[/", ("/]", "\\]")),
    ("[\\", ("\\]", "/]")),
    ("[", ("]",)),
    ("(", (")",)),
    ("{", ("}",)),
    (">", ("]",)),
)
FLOW_ID = re.compile(r"\w+")
FLOW_ARROW = re.compile(r"[<xo]?(?:-{2,}|={2,}|-\.+-)[>xo]?|~~~")
FLOW_TEXT_LINK = {"--": re.compile(r"-{2,}[>xo]?"), "-.": re.compile(r"\.-+[>xo]?"), "==": re.compile(r"={2,}[>xo]?")}
FLOW_DIRECTIONS = {"TB", "TD", "BT", "RL", "LR"}
FLOW_SKIP = {"style", "classdef", "class", "linkstyle", "click", "direction", "end", "acctitle", "accdescr"}
SUBGRAPH = re.compile(r"subgraph\s+(\w+)\s*(?:\[.*\])?\s*$")

SEQUENCE_SKIP = {
    "note", "loop", "alt", "else", "opt", "par", "and", "rect", "critical", "option", "break", "end",
    "autonumber", "activate", "deactivate", "box", "title", "destroy", "link", "links", "properties", "details",
}
SEQUENCE_PARTICIPANT = re.compile(r"(?:create\s+)?(?:participant|actor)\s+([^\s:;,]+)(?:\s+as\s+.+)?$")
SEQUENCE_NAME = r"[^\s:;,<>+\-]+"
SEQUENCE_MESSAGE = re.compile(
    rf"({SEQUENCE_NAME})\s*(<<-{{1,2}}>>|-{{1,2}}>>|-{{1,2}}>|-{{1,2}}x|-{{1,2}}\))\s*[+-]?\s*({SEQUENCE_NAME})\s*:.*$"
)

STATE_NAME = r"\[\*\]|[\w.]+"
STATE_SKIP = {"classdef", "class", "style", "direction", "--", "}", "acctitle", "accdescr"}
STATE_TRANSITION = re.compile(rf"({STATE_NAME})\s*-->\s*({STATE_NAME})\s*(?::.*)?$")
STATE_DECLARATION = re.compile(r'state\s+(?:"[^"]*"\s+as\s+(\w+)|(\w+)(?:\s*<<\w+>>)?)\s*\{?\s*$')
STATE_DESCRIPTION = re.compile(r"([\w.]+)\s*:.*$|([\w.]+)$")

CLASS_NAME = r"\w+(?:~[^~]+~)?"
CLASS_SKIP = {
    "note",
    "direction",
    "classdef",
    "style",
    "cssclass",
    "click",
    "callback",
    "link",
    "}",
    "acctitle",
    "accdescr",
}
CLASS_DECLARATION = re.compile(rf'class\s+({CLASS_NAME})\s*(?:\["[^"]*"\])?\s*(?::::\w+)?\s*(\{{.*)?$')
CLASS_RELATION = re.compile(
    rf'({CLASS_NAME})\s*(?:"[^"]*"\s*)?'
    r"(<\|--|<\|\.\.|--\|>|\.\.\|>|\*--|--\*|o--|--o|<--|-->|<\.\.|\.\.>|--|\.\.)"
    rf'\s*(?:"[^"]*"\s*)?({CLASS_NAME})\s*(?::.*)?$'
)
CLASS_MEMBER = re.compile(rf"({CLASS_NAME})\s*:.*$")
CLASS_ANNOTATION = re.compile(r"<<[^>]+>>\s*\w+$")


def flow_node(line: str, at: int) -> tuple[str, int] | None:
    match = FLOW_ID.match(line, at)
    if match is None:
        return None
    name, at = match.group(0), match.end()
    for opener, closers in FLOW_SHAPES:
        if not line.startswith(opener, at):
            continue
        start = at + len(opener)
        if line.startswith('"', start):
            end = line.find('"', start + 1)
            if end < 0:
                continue
            rest = end + 1
            while rest < len(line) and line[rest] == " ":
                rest += 1
            closer = next((c for c in closers if line.startswith(c, rest)), None)
            if closer is not None:
                at = rest + len(closer)
                break
            continue
        ends = [(line.find(c, start), c) for c in closers if line.find(c, start) >= 0]
        if ends:
            end, closer = min(ends)
            at = end + len(closer)
            break
    if line.startswith(":::", at):
        style = FLOW_ID.match(line, at + 3)
        at = style.end() if style else at
    return name, at


def flow_group(line: str, at: int) -> tuple[list[str], int] | None:
    names = []
    while True:
        found = flow_node(line, skip_spaces(line, at))
        if found is None:
            return None
        names.append(found[0])
        at = skip_spaces(line, found[1])
        if not line.startswith("&", at):
            return names, at
        at += 1


def flow_link(line: str, at: int) -> int | None:
    opener = line[at : at + 2]
    if opener in FLOW_TEXT_LINK and at + 2 < len(line) and line[at + 2] == " ":
        start = skip_spaces(line, at + 2)
        if line.startswith('"', start):
            end = line.find('"', start + 1)
            if end < 0:
                return None
            start = end + 1
        closer = FLOW_TEXT_LINK[opener].search(line, start)
        return closer.end() if closer else None
    match = FLOW_ARROW.match(line, at)
    if match is None:
        return None
    at = skip_spaces(line, match.end())
    if line.startswith("|", at):
        start = at + 1
        if line.startswith('"', start):
            quote = line.find('"', start + 1)
            start = quote + 1 if quote >= 0 else start
        end = line.find("|", start)
        if end < 0:
            return None
        at = end + 1
    return at


def skip_spaces(line: str, at: int) -> int:
    while at < len(line) and line[at] in " \t":
        at += 1
    return at


def flow_statements(line: str) -> list[str]:
    parts, depth, quote, label, start = [], 0, False, False, 0
    for at, char in enumerate(line):
        if char == '"':
            quote = not quote
        elif quote:
            continue
        elif char in "([{":
            depth += 1
        elif char in ")]}":
            depth = max(depth - 1, 0)
        elif char == "|" and depth == 0:
            label = not label
        elif char == ";" and depth == 0 and not label:
            parts.append(line[start:at])
            start = at + 1
    parts.append(line[start:])
    return [part.strip() for part in parts if part.strip()]


def flowchart_line(diagram: Diagram, line: str, number: int, subgraphs: set[str]) -> bool:
    found = flow_group(line, 0)
    if found is None:
        return False
    groups, at = [found[0]], found[1]
    while at < len(line):
        end = flow_link(line, at)
        if end is None:
            return False
        found = flow_group(line, end)
        if found is None:
            return False
        groups.append(found[0])
        at = found[1]
    linked = len(groups) > 1
    for group in groups:
        for name in group:
            if name not in subgraphs:
                diagram.node(name, number, linked)
    return True


def parse_mermaid(lines: list[str], first: int) -> Diagram:
    numbered = [(first + index, line.strip()) for index, line in enumerate(lines)]
    numbered = [(n, s) for n, s in numbered if s and not s.startswith("%%")]
    if numbered and numbered[0][1] == "---":
        close = next((i for i, (_, s) in enumerate(numbered[1:], 1) if s == "---"), len(numbered) - 1)
        numbered = numbered[close + 1 :]
    if not numbered:
        diagram = Diagram("")
        diagram.errors.append((first, "an empty diagram"))
        return diagram
    number, header = numbered[0]
    words = header.replace(";", " ").split()
    kind = {"graph": "flowchart", "stateDiagram": "stateDiagram-v2"}.get(words[0], words[0])
    diagram = Diagram(kind)
    if kind not in ("flowchart", "sequenceDiagram", "stateDiagram-v2", "classDiagram"):
        diagram.errors.append((number, f"diagram kind {words[0]} is not supported; use {DIAGRAM_KINDS}"))
        return diagram
    if kind == "flowchart" and (len(words) > 2 or (len(words) == 2 and words[1].rstrip(";") not in FLOW_DIRECTIONS)):
        diagram.errors.append(
            (number, f"cannot parse '{header}': a flowchart's direction is one of TB, TD, BT, RL, LR")
        )
    subgraphs: set[str] = set()
    in_block = False
    body = numbered[1:]
    if kind == "flowchart":
        body = [(n, part) for n, s in body for part in flow_statements(s)]
    for number, line in body:
        line = line.rstrip(";").strip()
        if not line:
            continue
        word = line.split()[0].lower()
        parsed = True
        if kind == "flowchart":
            if word == "subgraph":
                match = SUBGRAPH.match(line)
                if match:
                    subgraphs.add(match.group(1))
                    diagram.nodes.pop(match.group(1), None)
            elif word not in FLOW_SKIP:
                parsed = flowchart_line(diagram, line, number, subgraphs)
        elif kind == "sequenceDiagram":
            if word not in SEQUENCE_SKIP:
                participant = SEQUENCE_PARTICIPANT.match(line)
                message = SEQUENCE_MESSAGE.match(line)
                if participant:
                    diagram.node(participant.group(1), number)
                elif message:
                    diagram.node(message.group(1), number, True)
                    diagram.node(message.group(3), number, True)
                else:
                    parsed = False
        elif kind == "stateDiagram-v2":
            if in_block:
                in_block = word != "end"
            elif word == "note":
                in_block = ":" not in line
            elif word not in STATE_SKIP:
                transition = STATE_TRANSITION.match(line)
                declaration = STATE_DECLARATION.match(line)
                description = STATE_DESCRIPTION.match(line)
                if transition:
                    for name in transition.group(1, 2):
                        if name != "[*]":
                            diagram.node(name, number, True)
                elif word == "state":
                    parsed = declaration is not None
                    if declaration:
                        diagram.node(declaration.group(1) or declaration.group(2), number)
                elif description:
                    diagram.node(description.group(1) or description.group(2), number)
                else:
                    parsed = False
        else:
            if in_block:
                in_block = "}" not in line
            elif word == "namespace":
                pass
            elif word == "class":
                declaration = CLASS_DECLARATION.match(line)
                parsed = declaration is not None
                if declaration:
                    diagram.node(declaration.group(1), number)
                    in_block = bool(declaration.group(2)) and "}" not in declaration.group(2)
            elif word not in CLASS_SKIP and not CLASS_ANNOTATION.match(line):
                relation = CLASS_RELATION.match(line)
                member = CLASS_MEMBER.match(line)
                if relation:
                    diagram.node(relation.group(1), number, True)
                    diagram.node(relation.group(3), number, True)
                elif member:
                    diagram.node(member.group(1), number)
                else:
                    parsed = False
        if not parsed:
            diagram.errors.append((number, f"cannot parse '{line}'"))
    for name in subgraphs:
        diagram.nodes.pop(name, None)
    return diagram


def diagram_problems(name: str, text: str) -> list[tuple[str, str]]:
    problems = []
    for first, lines in mermaid_blocks(text):
        diagram = parse_mermaid(lines, first)
        where = f"{name}:{first - 1}"
        for number, error in diagram.errors:
            problems.append(("mermaid-parse", f"{name}:{number}: mermaid: {error}"))
        if not diagram.kind or diagram.errors and not diagram.nodes:
            continue
        if diagram.kind == "flowchart" and len(diagram.nodes) > 1:
            for node, number in diagram.nodes.items():
                if node not in diagram.linked:
                    problems.append(("loose-node", f"{name}:{number}: node {node} is on no edge"))
        sequence = diagram.kind == "sequenceDiagram"
        limit = MAX_PARTICIPANTS if sequence else MAX_NODES
        if len(diagram.nodes) > limit:
            what = "participants" if sequence else "nodes"
            size = f"{diagram.kind} has {len(diagram.nodes)} {what}, more than {limit}"
            problems.append(("diagram-size", f"{where}: {size}; split it into smaller diagrams"))
    return problems


TABLE_DELIMITER = re.compile(r"^\s*\|?\s*:?-+:?\s*(\|\s*:?-+:?\s*)*\|?\s*$")


def table_cells(line: str) -> int:
    inner = line.strip()
    inner = inner[1:] if inner.startswith("|") else inner
    inner = inner[:-1] if inner.endswith("|") and not inner.endswith("\\|") else inner
    return len(re.split(r"(?<!\\)\|", inner))


def table_rows(text: str) -> set[int]:
    lines = list(prose_lines(text))
    rows = {number for number, line in lines if line.lstrip().startswith("|")}
    for index in range(1, len(lines)):
        (above, header), (number, delimiter) = lines[index - 1], lines[index]
        if (
            above + 1 != number
            or "|" not in delimiter
            or not TABLE_DELIMITER.match(delimiter)
            or "|" not in header
            or table_cells(header) != table_cells(delimiter)
        ):
            continue
        rows.update((above, number))
        for (before, _), (next_number, line) in zip(lines[index:], lines[index + 1 :]):
            if next_number != before + 1 or not line.strip() or "|" not in line:
                break
            rows.add(next_number)
    return rows


def table_problems(name: str, text: str) -> list[tuple[str, str]]:
    filled = sum(1 for line in text.splitlines() if line.strip())
    rows = len(table_rows(text))
    if rows * 2 > filled:
        return [("table-page", f"{name}: {rows} of {filled} lines are table rows; draw it or split it")]
    return []


def word_count(line: str) -> int:
    return sum(1 for word in line.split() if re.search(r"\w", word))


def paragraphs(text: str) -> list[tuple[int, str]]:
    found: list[tuple[int, list[str]]] = []
    open_block = False
    before = 0
    rows = table_rows(text)
    code = {number for number, _ in prose_lines(text)}
    for number, line in enumerate(text.splitlines(), start=1):
        if number not in code or number in rows or not line.strip() or HEADING.match(line):
            open_block = False
            continue
        if not open_block or before + 1 != number or LIST_ITEM.match(line):
            found.append((number, []))
        found[-1][1].append(LIST_ITEM.sub("", line).strip())
        open_block = True
        before = number
    return [(number, " ".join(lines)) for number, lines in found]


def shape_problems(name: str, text: str) -> list[tuple[str, str]]:
    problems = []
    prose = {number for number, _ in prose_lines(text)}
    words = sum(word_count(line) for number, line in enumerate(text.splitlines(), start=1) if number in prose)
    if words > MAX_PAGE_WORDS:
        problems.append(("page-length", f"{name}: {words} words, more than {MAX_PAGE_WORDS}; give a section its own page"))
    blocks = paragraphs(text)
    for number, block in blocks:
        size = word_count(block)
        if size > MAX_PARAGRAPH_WORDS:
            problems.append(("long-paragraph", f"{name}:{number}: {size} words, more than {MAX_PARAGRAPH_WORDS}; split it"))
    for number, line in prose_lines(text):
        if named := ISSUE_NUMBER.search(PAGE_TARGET.sub("](", line)):
            problems.append(("issue-number", f"{name}:{number}: {named.group()}: say what holds; the pull request is the record"))
    opening = next(((number, block) for number, block in blocks if not block.startswith(NO_OPENING)), None)
    if opening and INLINE_CODE.search(opening[1]):
        problems.append(("code-first", f"{name}:{opening[0]}: a code name in the opening; say what it is first"))
    return problems


def content_problems(wiki: Path, pages: list[Path], warnings: list[str] | None = None) -> list[str]:
    found: list[tuple[str, str, str]] = []
    for page in pages:
        text = page.read_text(encoding="utf-8")
        name = str(page.relative_to(wiki))
        for check_id, problem in diagram_problems(name, text):
            found.append((page.stem.lower(), check_id, problem))
        if not page.stem.startswith("_"):
            for check_id, problem in table_problems(name, text):
                found.append((page.stem.lower(), check_id, problem))
            if page.relative_to(wiki).parts[0] not in (MOVED, HISTORY):
                for check_id, problem in shape_problems(name, text):
                    found.append((page.stem.lower(), check_id, problem))
    baseline, problems = read_baseline(wiki)
    failing = {(page, check_id) for page, check_id, _ in found}
    for page, check_id, problem in found:
        if (page, check_id) in baseline:
            continue
        if check_id in FAILING_CHECKS:
            problems.append(problem)
        elif warnings is not None:
            warnings.append(f"{problem} ({check_id})")
    for (page, check_id), (number, entry) in baseline.items():
        if (page, check_id) not in failing:
            problems.append(f"{BASELINE}:{number}: {entry} no longer fails; remove it from {BASELINE}")
    return problems


def read_baseline(wiki: Path) -> tuple[dict[tuple[str, str], tuple[int, str]], list[str]]:
    path = wiki / BASELINE
    entries: dict[tuple[str, str], tuple[int, str]] = {}
    problems = []
    if not path.is_file():
        return entries, problems
    for number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        page, _, check_id = (part.strip() for part in line.partition(":"))
        if not page or check_id not in BASELINE_CHECKS:
            problems.append(
                f"{BASELINE}:{number}: '{line}' is not '<page>: <check>' with a check of {', '.join(BASELINE_CHECKS)}"
            )
            continue
        if (page.lower(), check_id) in entries:
            first = entries[(page.lower(), check_id)][0]
            problems.append(f"{BASELINE}:{number}: '{line}' repeats line {first}; keep one")
            continue
        entries[(page.lower(), check_id)] = (number, f"{page}: {check_id}")
    return entries, problems


def form_problems(root: Path) -> list[str]:
    forms = sorted(
        path for pattern in ("*.yml", "*.yaml") for path in (root / ".github" / "ISSUE_TEMPLATE").glob(pattern)
    )
    if not forms:
        return []
    try:
        import yaml
    except ImportError:
        if os.environ.get("CI"):
            return ["PyYAML is missing, so the issue forms in .github/ISSUE_TEMPLATE cannot be checked"]
        print("note: PyYAML is missing; the issue forms were not parsed", file=sys.stderr)
        return []
    problems = []
    for form in forms:
        try:
            yaml.safe_load(form.read_text(encoding="utf-8"))
        except UnicodeDecodeError as error:
            problems.append(f"{form.relative_to(root)}: not UTF-8: {error.reason}")
        except yaml.YAMLError as error:
            mark = getattr(error, "problem_mark", None)
            line = f":{mark.line + 1}" if mark else ""
            reason = getattr(error, "problem", None) or str(error).splitlines()[0]
            problems.append(f"{form.relative_to(root)}{line}: not valid YAML: {reason}")
    return problems


def budget_problems(root: Path) -> list[str]:
    budget = root / BUDGET
    if not budget.is_file():
        return []
    problems = []
    for number, raw in enumerate(budget.read_text(encoding="utf-8").splitlines(), start=1):
        line = re.split(r"(?:^|\s)#", raw, maxsplit=1)[0].strip()
        if not line:
            continue
        where = f"{BUDGET.as_posix()}:{number}"
        parts = line.split()
        if len(parts) != 2 or not parts[1].isdecimal():
            problems.append(f"{where}: expected '<path> <limit in bytes>', got '{line}'")
            continue
        name, limit = parts[0], int(parts[1])
        path = root / name
        if not path.is_file():
            problems.append(f"{where}: missing file {name}")
            continue
        size = path.stat().st_size
        if size > limit:
            problems.append(
                f"{name}: {size} bytes, over its budget of {limit} ({where}); "
                "move what explains to the page that explains it, or raise the limit with its measurement"
            )
    return problems


def arguments_of(argv: list[str]) -> argparse.Namespace | None:
    parser = argparse.ArgumentParser(prog="check_docs.py")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--wiki", type=Path, help="check this directory of the wiki branch's pages")
    mode.add_argument("--pages", type=Path, help="the wiki branch's pages, instead of origin's docs branch")
    parser.add_argument("--other-pages", type=Path, help="the other repository's wiki pages")
    parser.add_argument("root", nargs="?", type=Path, help="the repository whose main is checked")
    arguments = parser.parse_args(argv[1:])
    for name in ("wiki", "pages", "other_pages"):
        directory = getattr(arguments, name)
        if directory is not None and not directory.is_dir():
            print(f"check_docs.py: --{name.replace('_', '-')} {directory} is no directory", file=sys.stderr)
            return None
    return arguments


def toplevel(directory: Path) -> Path | None:
    command = ["git", "-C", str(directory), "rev-parse", "--show-toplevel"]
    found = subprocess.run(command, capture_output=True, text=True)
    return Path(found.stdout.strip()) if found.returncode == 0 else None


def main(argv: list[str]) -> int:
    try:
        arguments = arguments_of(argv)
    except SystemExit as error:
        return 0 if error.code in (0, None) else 2
    if arguments is None:
        return 2
    try:
        return checked(arguments)
    except UnparsedOrigin as error:
        print(f"check_docs.py: {error}", file=sys.stderr)
        return 2


def checked(arguments: argparse.Namespace) -> int:
    given = (arguments.root or Path(".")).resolve()
    if arguments.wiki is not None and arguments.root is None:
        root = REPOSITORY.resolve()
    else:
        root = toplevel(given)
    if root is None:
        print(f"check_docs.py: {given} is not in a git repository", file=sys.stderr)
        return 2
    repository = repository_url(root)
    other = other_wiki(arguments.other_pages.resolve(), repository) if arguments.other_pages else None
    if arguments.other_pages and other is None:
        print(f"check_docs.py: cannot tell whose pages {arguments.other_pages} holds", file=sys.stderr)
        return 2
    if arguments.wiki is not None:
        wiki = arguments.wiki.resolve()
        warnings: list[str] = []
        problems = wiki_problems(wiki, root, other=other, warnings=warnings)
        for warning in warnings:
            print(f"warning: {warning}", file=sys.stderr)
        for problem in problems:
            print(problem)
        count = len(wiki_pages(wiki))
        if problems:
            print(f"{len(problems)} problem(s) in {count} wiki pages under {wiki}")
            return 1
        print(f"All links resolve in {count} wiki pages under {wiki}")
        return 0
    pages_dir = arguments.pages.resolve() if arguments.pages else None
    problems = check(root)
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    sys.dont_write_bytecode = True
    import wiki_publish

    problems += wiki_publish.problems(root)
    problems += form_problems(root)
    problems += budget_problems(root)
    with tempfile.TemporaryDirectory() as scratch:
        wiki = pages_dir or docs_tree(root, Path(scratch))
        own = root == REPOSITORY.resolve()
        notices: list[str] | None = [] if pages_dir else None
        problems += wiki_url_problems(root, page_files(wiki) if wiki is not None else None, other, notices)
        for notice in notices or []:
            print(f"note: {notice}, once the wiki pull request has merged", file=sys.stderr)
        if wiki is not None:
            if own:
                label = str(pages_dir) if pages_dir else f"origin/{docs_branch()}"
                problems += [f"{label}: {problem}" for problem in wiki_problems(wiki, root, content=False, other=other)]
        elif own and os.environ.get("CI"):
            branch = docs_branch()
            problems.append(
                f"no origin/{branch} ref, so the wiki checks cannot run; "
                f"fetch it first: git fetch --depth 1 origin {branch}:refs/remotes/origin/{branch}"
            )
        else:
            print(f"note: no origin/{docs_branch()} ref; the wiki checks were skipped", file=sys.stderr)
    for problem in problems:
        print(problem)
    count = len(markdown_files(root))
    if problems:
        print(f"{len(problems)} problem(s) in {count} Markdown files under {root}")
        return 1
    print(f"All links resolve in {count} Markdown files under {root}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
