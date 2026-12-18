# Comments of tools/make_cards.py

Raw material, not published: the comments removed from `tools/make_cards.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 35

````python
# Kinetra's own card blocks: build input, kept on main apart from the pages that explain them.
````

Before: `DEFAULT_CARDS = Path("tools/cards")`

## Line 38

````python
# The fields of a block, in the order a card lists them, with the longest value a card shows.
````

Before: `FIELDS = {"title": 40, "what": 160, "why": 160, "try": 160}`

## Line 39

````python
# The limits keep a card a calm few lines on screen; the title is one line in the heading role.
````

Before: `FIELDS = {"title": 40, "what": 160, "why": 160, "try": 160}`

## Line 42

````python
# `<lab>.<kind>.<name>`: three parts of lowercase letters, digits and underscores.
````

Before: `ID_PATTERN = re.compile(r"[a-z][a-z0-9_]*\.[a-z][a-z0-9_]*\.[a-z0-9][a-z0-9_]*")`

## Line 46

````python
# Directories never searched: hidden ones, build trees and other repositories' copies.
````

Before: `SKIPPED_DIRECTORIES = {"external", "third_party", "node_modules"}`

## Line 51

````python
"""A card block that breaks a rule; the message names the file and line."""
````

Before: `@dataclass(frozen=True)`

## Line 62

````python
# `path:line`, for messages only
````

Before: `def anchor(heading: str, seen: dict[str, int]) -> str:`

## Line 66

````python
"""The anchor GitHub gives `heading`; a repeated heading gets `-1`, `-2` and so on."""
````

Before: `text = re.sub(r"'|\*\*|__", "", heading).strip().lower()`

## Line 76

````python
"""Whether a fence's info string opens a card block (`card`, not `cards` or `cardano`)."""
````

Before: `return info.split(maxsplit=1)[:1] == ["card"]`

## Line 81

````python
"""One card from the lines inside its fence; `where` is `path:line` for messages."""
````

Before: `match = re.fullmatch(r"card\s+id=(\S+)", info)`

## Line 113

````python
"""Every card block in one Markdown page. A fence inside another fence is an example, not a
    card, so documentation can show the format."""
````

Before: `cards: list[Card] = []`

## Line 118

````python
# the open fence's marker, empty outside a fence
````

Before: `info = ""`

## Line 146

````python
"""The Markdown files under `paths` (files or directories), sorted, without duplicates."""
````

Before: `found: set[Path] = set()`

## Line 164

````python
"""Every card under `paths`, sorted by id; refuses a duplicate id."""
````

Before: `cards: list[Card] = []`

## Line 182

````python
"""`text` as a C++ string literal: ASCII only, with octal escapes for UTF-8 bytes."""
````

Before: `out = []`

## Line 195

````python
"""The generated header."""
````

Before: `lines = [`
