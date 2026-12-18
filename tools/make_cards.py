#!/usr/bin/env python3
"""Collects the explain cards from the card blocks in the cards files and writes them as C++.

A card block is a fenced block with the info string `card id=<lab>.<kind>.<name>` and one
`key: value` line per field (format: https://github.com/SMB-M87/Kinetra/wiki/Work-documentation, "Card blocks"). The script finds
every block in the Markdown files it is given, checks each one, and writes a header that
returns them as a `kinetra::ui::CardCatalog` (include/kinetra/view/ui/explain.h), sorted by id.
Kinetra keeps its blocks as data in `tools/cards/<module>.md`, under the `##` heading of the
part of the screen they explain; without arguments the script reads only that directory.

    python3 tools/make_cards.py          # regenerate Kinetra's own cards from tools/cards/
    python3 tools/make_cards.py --check  # exit 1 if the committed header is stale

An application passes its own files and output:

    python3 external/Kinetra/tools/make_cards.py --root . --out labs/demo/src/cards.h \\
        --namespace demo --function demo_cards labs/demo/docs/cards.md

Standard library only; the output is the same bytes on every machine.
"""

from __future__ import annotations

import argparse
import os
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

REPOSITORY = Path(__file__).resolve().parents[1]
DEFAULT_OUTPUT = Path("include/kinetra/view/ui/kinetra_cards.h")
DEFAULT_NAMESPACE = "kinetra::ui"
DEFAULT_FUNCTION = "kinetra_cards"
# Kinetra's own card blocks: build input, kept on main apart from the pages that explain them.
DEFAULT_CARDS = Path("tools/cards")

# The fields of a block, in the order a card lists them, with the longest value a card shows.
# The limits keep a card a calm few lines on screen; the title is one line in the heading role.
FIELDS = {"title": 40, "what": 160, "why": 160, "try": 160}

# `<lab>.<kind>.<name>`: three parts of lowercase letters, digits and underscores.
ID_PATTERN = re.compile(r"[a-z][a-z0-9_]*\.[a-z][a-z0-9_]*\.[a-z0-9][a-z0-9_]*")
FENCE_PATTERN = re.compile(r"^ {0,3}(`{3,}|~{3,})(.*)$")
HEADING_PATTERN = re.compile(r"^ {0,3}(#{1,6})\s+(.*?)\s*#*\s*$")
# Directories never searched: hidden ones, build trees and other repositories' copies.
SKIPPED_DIRECTORIES = {"external", "third_party", "node_modules"}


class CardError(Exception):
    """A card block that breaks a rule; the message names the file and line."""


@dataclass(frozen=True)
class Card:
    id: str
    title: str
    what: str
    why: str
    try_this: str
    source: str
    where: str = field(default="", compare=False)  # `path:line`, for messages only


def anchor(heading: str, seen: dict[str, int]) -> str:
    """The anchor GitHub gives `heading`; a repeated heading gets `-1`, `-2` and so on."""
    text = re.sub(r"`|\*\*|__", "", heading).strip().lower()
    text = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", text)
    slug = re.sub(r"[^\w\- ]", "", text).replace(" ", "-")
    count = seen.get(slug, 0)
    seen[slug] = count + 1
    return slug if count == 0 else f"{slug}-{count}"


def is_card(info: str) -> bool:
    """Whether a fence's info string opens a card block (`card`, not `cards` or `cardano`)."""
    return info.split(maxsplit=1)[:1] == ["card"]


def parse_block(lines: list[str], info: str, where: str, source: str) -> Card:
    """One card from the lines inside its fence; `where` is `path:line` for messages."""
    match = re.fullmatch(r"card\s+id=(\S+)", info)
    if not match:
        raise CardError(f"{where}: a card block opens with 'card id=<lab>.<kind>.<name>'")
    card_id = match.group(1)
    if not ID_PATTERN.fullmatch(card_id):
        raise CardError(f"{where}: id '{card_id}' is not <lab>.<kind>.<name> in lowercase")
    values: dict[str, str] = {}
    for line in lines:
        if not line.strip():
            continue
        key, colon, value = line.partition(":")
        key = key.strip()
        if not colon or key not in FIELDS:
            raise CardError(f"{where}: '{line.strip()}' is not one of {', '.join(FIELDS)} with ': '")
        if key in values:
            raise CardError(f"{where}: {card_id} gives '{key}' twice")
        value = value.strip()
        if not value:
            raise CardError(f"{where}: {card_id} has an empty '{key}'")
        if len(value) > FIELDS[key]:
            raise CardError(
                f"{where}: {card_id}'s '{key}' has {len(value)} characters, at most {FIELDS[key]}"
            )
        values[key] = value
    missing = [key for key in FIELDS if key not in values]
    if missing:
        raise CardError(f"{where}: {card_id} lacks {', '.join(missing)}")
    return Card(card_id, values["title"], values["what"], values["why"], values["try"], source, where)


def cards_in(text: str, page: str) -> list[Card]:
    """Every card block in one Markdown page. A fence inside another fence is an example, not a
    card, so documentation can show the format."""
    cards: list[Card] = []
    seen_anchors: dict[str, int] = {}
    heading = ""
    fence = ""  # the open fence's marker, empty outside a fence
    info = ""
    start = 0
    body: list[str] = []
    for number, line in enumerate(text.splitlines(), start=1):
        found = FENCE_PATTERN.match(line)
        if fence:
            closing = found and found.group(1)[0] == fence[0] and len(found.group(1)) >= len(fence)
            if closing and not found.group(2).strip():
                if is_card(info):
                    source = f"{page}#{heading}" if heading else page
                    cards.append(parse_block(body, info, f"{page}:{start}", source))
                fence = ""
            else:
                body.append(line)
            continue
        if found:
            fence, info, start, body = found.group(1), found.group(2).strip(), number, []
            continue
        title = HEADING_PATTERN.match(line)
        if title:
            heading = anchor(title.group(2), seen_anchors)
    if fence and is_card(info):
        raise CardError(f"{page}:{start}: a card block is never closed")
    return cards


def markdown_files(root: Path, paths: list[Path]) -> list[Path]:
    """The Markdown files under `paths` (files or directories), sorted, without duplicates."""
    found: set[Path] = set()
    for path in paths:
        path = path if path.is_absolute() else root / path
        if path.is_file():
            found.add(path.resolve())
            continue
        for directory, subdirectories, files in os.walk(path):
            subdirectories[:] = [
                name
                for name in subdirectories
                if not name.startswith((".", "build")) and name not in SKIPPED_DIRECTORIES
            ]
            found.update(Path(directory, name).resolve() for name in files if name.endswith(".md"))
    return sorted(found)


def collect(root: Path, paths: list[Path]) -> list[Card]:
    """Every card under `paths`, sorted by id; refuses a duplicate id."""
    cards: list[Card] = []
    for path in markdown_files(root, paths):
        if not path.is_relative_to(root.resolve()):
            raise CardError(f"{path}: outside the root {root}; pass --root")
        page = path.relative_to(root.resolve()).as_posix()
        cards.extend(cards_in(path.read_text(encoding="utf-8"), page))
    first: dict[str, Card] = {}
    for card in cards:
        if card.id in first:
            raise CardError(
                f"{card.where}: id {card.id} is already used at {first[card.id].where}"
            )
        first[card.id] = card
    return sorted(cards, key=lambda card: card.id)


def literal(text: str) -> str:
    """`text` as a C++ string literal: ASCII only, with octal escapes for UTF-8 bytes."""
    out = []
    for byte in text.encode("utf-8"):
        if byte in (0x22, 0x5C):
            out.append("\\" + chr(byte))
        elif 0x20 <= byte < 0x7F:
            out.append(chr(byte))
        else:
            out.append(f"\\{byte:03o}")
    return '"' + "".join(out) + '"'


def render(cards: list[Card], namespace: str, function: str) -> str:
    """The generated header."""
    lines = [
        "#pragma once",
        "// Generated by tools/make_cards.py from the card blocks it was given; do not edit.",
        "// Regenerate with the same command; its --check tells when this file is stale.",
        "",
        "#include <kinetra/view/ui/explain.h>",
        "",
        f"namespace {namespace} {{",
        "",
        f"/// The {len(cards)} explain card{'' if len(cards) == 1 else 's'} of these docs, sorted by id.",
        f"inline kinetra::ui::CardCatalog {function}() {{",
    ]
    if not cards:
        lines.append("    return kinetra::ui::CardCatalog{};")
    else:
        lines.append("    return kinetra::ui::CardCatalog({")
        for card in cards:
            lines.append("        kinetra::ui::ExplainCard{")
            for value in (card.id, card.title, card.what, card.why, card.try_this, card.source):
                lines.append(f"            {literal(value)},")
            lines.append("        },")
        lines.append("    });")
    lines += ["}", "", f"}} // namespace {namespace}", ""]
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("paths", nargs="*", type=Path, help="Markdown files or directories (default: tools/cards under the root)")
    parser.add_argument("--root", type=Path, default=REPOSITORY, help="repository root; sources are relative to it")
    parser.add_argument("--out", type=Path, default=DEFAULT_OUTPUT, help="the header to write, relative to the root")
    parser.add_argument("--namespace", default=DEFAULT_NAMESPACE, help="C++ namespace of the function")
    parser.add_argument("--function", default=DEFAULT_FUNCTION, help="name of the function that returns the catalog")
    parser.add_argument("--check", action="store_true", help="verify the committed header instead of writing")
    arguments = parser.parse_args(argv)

    root = arguments.root.resolve()
    output = arguments.out if arguments.out.is_absolute() else root / arguments.out
    try:
        cards = collect(root, arguments.paths or [root / DEFAULT_CARDS])
    except CardError as error:
        print(f"make_cards: {error}", file=sys.stderr)
        return 1
    text = render(cards, arguments.namespace, arguments.function)
    if arguments.check:
        current = output.read_text(encoding="utf-8") if output.is_file() else None
        if current != text:
            print(f"make_cards: {output} is stale; run make_cards.py again", file=sys.stderr)
            return 1
        print(f"make_cards: {output.name} matches {len(cards)} card(s)")
        return 0
    output.parent.mkdir(parents=True, exist_ok=True)
    with open(output, "w", encoding="utf-8", newline="\n") as file:
        file.write(text)
    print(f"make_cards: wrote {len(cards)} card(s) to {output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
