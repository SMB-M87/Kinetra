#!/usr/bin/env python3
"""Design documents in a repository's GitHub wiki: a page per merged pull request, and indexes.

Usage:
  wiki_design.py record --repo OWNER/NAME --wiki DIR --pulls FILE [--since TIME] [--dry-run]

``record`` reads FILE, the JSON list that ``GET /repos/OWNER/NAME/pulls?state=closed``
returns, and writes every pull request that merged at or after TIME (default SINCE), that
no bot opened and that has impact, as a wiki page: its title, a line with its number, merge date and
branch, and its description, which holds the plan of a change with a design choice. The
page is named ``YYYY-MM-DD-<repo>-<number>-<title>`` after the merge date, so it sorts with
the design documents written before 2026-12, and lands in ``design/YYYY-MM/YYYY-MM-DD/``.
A pull request that has a page already is skipped, so a run can repeat. A pull request
without impact gets no page, and each run first removes the pages such pull requests got
before: one against ``wiki`` (a writer's), from a ``docs/`` branch (docs only), or one
that only moves Lab's Kinetra pointer (a branch ending in ``kinetra-pointer`` or starting
with ``chore/bump-kinetra``).

``index_pages`` and ``sidebar_lines`` are used by ``wiki_publish.py``: the index of all
design documents (``Design-documents``), one page per month (``Design-YYYY-MM``), per ISO
week (``Design-YYYY-Www``) and per day (``Design-YYYY-MM-DD``), and the sidebar's lines.

Needs Python 3; no network (``wiki_history.sh`` fetches FILE). Exit status: 0, or 2 for
invalid arguments.
"""

from __future__ import annotations

import argparse
import datetime as dt
import json
import re
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.dont_write_bytecode = True
import wiki_history as history  # noqa: E402

SINCE = "2026-12-01T11:00:00Z"
BOT_BRANCHES = {"chore/wiki-history", "chore/kinetra-pointer"}
INDEX_PAGE = history.INDEX_PAGE
NO_IMPACT_BASES = {"wiki"}
NO_IMPACT_REF = re.compile(r"^docs/|kinetra-pointer$|^chore/bump-kinetra")
FROM_REF = re.compile(r"^\*Pull request \[[^\]]+\]\([^)]+\), merged [\d-]+ from `([^`]+)`\.\*", re.MULTILINE)
PR_LINE = re.compile(r"^\*Pull request \[[\w.-]+/[\w.-]+#(\d+)\]\((https://github\.com/[^)]+)\)", re.MULTILINE)


@dataclass(frozen=True)
class Design:
    name: str
    title: str
    status: str
    pull: str

    @property
    def day(self) -> dt.date:
        return dt.date.fromisoformat(self.name[:10])

    def line(self) -> str:
        extra = " · ".join(part for part in (self.pull, self.status) if part)
        return f"- [{self.title}]({self.name})" + (f" · {extra}" if extra else "")


def slug(text: str, limit: int = 48) -> str:
    words = re.sub(r"[^a-z0-9]+", "-", text.lower()).strip("-")
    return words[:limit].rstrip("-") or "change"


def page_name(repo: str, number: int, merged: str, title: str) -> str:
    return f"{merged[:10]}-{repo.split('/')[1].lower()}-{number}-{slug(title)}"


def is_bot(pull: dict) -> bool:
    return pull["head"]["ref"] in BOT_BRANCHES or pull["user"].get("type") == "Bot"


def has_impact(pull: dict) -> bool:
    return pull.get("base", {}).get("ref") not in NO_IMPACT_BASES and not NO_IMPACT_REF.search(pull["head"]["ref"])


def prune(wiki: Path, dry_run: bool) -> list[str]:
    dropped = []
    for path in history.wiki_pages(wiki):
        if not re.fullmatch(history.NAME, path.stem) or history.is_published(path):
            continue
        ref = FROM_REF.search("\n".join(path.read_text(encoding="utf-8").splitlines()[:12]))
        if ref and NO_IMPACT_REF.search(ref.group(1)):
            dropped.append(path.stem)
            print(f"drop wiki page {path.stem}: no impact")
            if not dry_run:
                path.unlink()
    return dropped


def pull_page(repo: str, pull: dict) -> str:
    body = (pull.get("body") or "").replace("\r\n", "\n").strip()
    return (
        f"# {pull['title']}\n\n"
        f"*Pull request [{repo}#{pull['number']}]({pull['html_url']}), merged {pull['merged_at'][:10]} "
        f"from `{pull['head']['ref']}`.*\n\n" + (body + "\n" if body else "*No description.*\n")
    )


def record(repo: str, wiki: Path, pulls: list[dict], since: str, dry_run: bool) -> list[str]:
    have = {path.stem for path in history.wiki_pages(wiki)}
    repo_key = repo.split("/")[1].lower()
    written = []
    for pull in sorted(pulls, key=lambda p: p.get("merged_at") or ""):
        merged = pull.get("merged_at")
        if not merged or merged < since or is_bot(pull) or not has_impact(pull):
            continue
        if any(re.match(rf"\d{{4}}-\d{{2}}-\d{{2}}-{re.escape(repo_key)}-{pull['number']}-", name) for name in have):
            continue
        name = page_name(repo, pull["number"], merged, pull["title"])
        written.append(name)
        have.add(name)
        print(f"record {repo}#{pull['number']} -> wiki page {name}")
        if not dry_run:
            history.place(wiki, name).write_text(pull_page(repo, pull), encoding="utf-8")
    return written


def designs(wiki: Path) -> list[Design]:
    found = []
    for path in history.wiki_pages(wiki):
        if not re.fullmatch(history.NAME, path.stem) or history.is_published(path):
            continue
        text = path.read_text(encoding="utf-8")
        title = re.search(r"^# (.+?)\s*$", text, re.MULTILINE)
        head = "\n".join(text.splitlines()[:12])
        status = history.STATUS.search(head)
        pull = PR_LINE.search(head)
        found.append(
            Design(
                path.stem,
                title.group(1) if title else path.stem,
                status.group(1).lower() if status else "",
                f"[#{pull.group(1)}]({pull.group(2)})" if pull else "",
            )
        )
    return sorted(found, key=lambda d: (d.name[:10], d.name), reverse=True)


def week_of(day: dt.date) -> str:
    year, week, _ = day.isocalendar()
    return f"{year}-W{week:02d}"


def month_title(month: str) -> str:
    return dt.date.fromisoformat(f"{month}-01").strftime("%B %Y")


def week_title(week: str) -> str:
    year, number = int(week[:4]), int(week[6:])
    monday = dt.date.fromisocalendar(year, number, 1)
    return f"week {number} of {year} ({monday} to {monday + dt.timedelta(days=6)})"


def plural(count: int) -> str:
    return f"{count} document" + ("" if count == 1 else "s")


def group(items: list[Design], key) -> dict[str, list[Design]]:
    groups: dict[str, list[Design]] = {}
    for item in items:
        groups.setdefault(key(item), []).append(item)
    return groups


def index_pages(wiki: Path, mark: str) -> dict[str, str]:
    all_designs = designs(wiki)
    days = group(all_designs, lambda d: str(d.day))
    weeks = group(all_designs, lambda d: week_of(d.day))
    months = group(all_designs, lambda d: str(d.day)[:7])
    pages: dict[str, str] = {}

    lines = [
        mark,
        "# Design documents",
        "",
        "What changed, and why, newest first: the design documents written before 2026-12, and since then "
        "the description of every merged pull request. A month, a week and a day each have a page.",
        "",
    ]
    for month, items in months.items():
        lines += [f"## [{month_title(month)}](Design-{month}) · {plural(len(items))}", ""]
        month_weeks = [w for w in weeks if any(week_of(d.day) == w for d in items)]
        lines.append("Weeks: " + " · ".join(f"[{w[5:]}](Design-{w}) ({len([d for d in items if week_of(d.day) == w])})" for w in month_weeks))
        lines.append("")
    pages[f"{history.DESIGN_FOLDER}/{INDEX_PAGE}.md"] = "\n".join(lines)

    for month, items in months.items():
        lines = [mark, f"# Design documents of {month_title(month)}", "", f"[All design documents]({INDEX_PAGE})", ""]
        for week, week_items in group(items, lambda d: week_of(d.day)).items():
            lines += [f"## [{week_title(week).capitalize()}](Design-{week})", ""]
            for day, day_items in group(week_items, lambda d: str(d.day)).items():
                lines.append(f"- [{day}](Design-{day}) · {plural(len(day_items))}")
                lines += ["  " + item.line() for item in day_items]
            lines.append("")
        pages[f"{history.DESIGN_FOLDER}/{month}/Design-{month}.md"] = "\n".join(lines)

    for week, items in weeks.items():
        lines = [mark, f"# Design documents of {week_title(week)}", ""]
        week_months = sorted({str(d.day)[:7] for d in items}, reverse=True)
        lines += [" · ".join(f"[{month_title(m)}](Design-{m})" for m in week_months) + f" · [All design documents]({INDEX_PAGE})", ""]
        for day, day_items in group(items, lambda d: str(d.day)).items():
            lines += [f"## [{day}](Design-{day})", ""] + [item.line() for item in day_items] + [""]
        pages[f"{history.DESIGN_FOLDER}/weeks/Design-{week}.md"] = "\n".join(lines)

    for day, items in days.items():
        date = dt.date.fromisoformat(day)
        lines = [
            mark,
            f"# Design documents of {date.strftime('%A')} {day}",
            "",
            f"[{week_title(week_of(date)).capitalize()}](Design-{week_of(date)}) · "
            f"[{month_title(day[:7])}](Design-{day[:7]}) · [All design documents]({INDEX_PAGE})",
            "",
        ]
        lines += [item.line() for item in items] + [""]
        pages[f"{history.DESIGN_FOLDER}/{day[:7]}/{day}/Design-{day}.md"] = "\n".join(lines)
    return pages


def sidebar_lines(wiki: Path) -> list[str]:
    months = group(designs(wiki), lambda d: str(d.day)[:7])
    if not months:
        return []
    return [f"- [All design documents]({INDEX_PAGE})"] + [
        f"- [{month_title(month)}](Design-{month}) ({len(items)})" for month, items in months.items()
    ]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="command", required=True)
    rec = sub.add_parser("record")
    rec.add_argument("--repo", required=True, help="OWNER/NAME of the repository")
    rec.add_argument("--wiki", required=True, type=Path, help="a clone of the repository's wiki")
    rec.add_argument("--pulls", required=True, type=Path, help="JSON list of closed pull requests")
    rec.add_argument("--since", default=SINCE, help="record pull requests merged at or after this time")
    rec.add_argument("--dry-run", action="store_true", help="print what would be written, write nothing")
    args = parser.parse_args(argv)
    pulls = json.loads(args.pulls.read_text(encoding="utf-8"))
    dropped = prune(args.wiki, args.dry_run)
    written = record(args.repo, args.wiki, pulls, args.since, args.dry_run)
    if args.dry_run:
        print(f"Dry run: {len(written)} pull requests would be recorded, {len(dropped)} pages dropped.")
    else:
        print(f"{len(written)} pull requests recorded, {len(dropped)} pages dropped.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
