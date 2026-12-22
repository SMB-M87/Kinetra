# Writing the cards of explain mode

Rest the pointer on something in a game, and with explain mode on a small card appears: what you are looking at, why it behaves that way, and something to try. The text of a card is written once, in a Markdown file, and built into the game. This page tells how to write one.

## Table of contents

- [One card](#one-card)
- [The rules](#the-rules)
- [Where cards are kept](#where-cards-are-kept)

[Documentation guide](Work-documentation) · [Documentation index](Home)

## One card

````markdown
```card id=demo.layer.velocity
title: Velocity
what: Where each agent goes, and how fast.
why: The arrow's length is its share of MAX SPEED.
try: Turn on FORCES and see which push wins.
```
````

Four short lines that answer the questions of someone who sees an arrow for the first time. *What* describes what is on the screen. *Why* gives the mechanism behind it, and does not say *what* again in other words. *Try* sends the player off to see it happen. Write them in the same [plain tone](Work-documentation-writing#tone) as a page.

GitHub and the wiki show the block as plain text, so you can read it in the file as well.

## The rules

- **The first line** is `card id=<lab>.<kind>.<name>`. The three parts have only lowercase letters, digits and `_`, such as `i4sim.panel.throughput`. An id is used once, in all files together.
- **All four fields are there,** each once and each on one line. Any other line in the block is an error.
- **They are short.** A title has at most 40 characters and is the name the screen uses. The other three have at most 160 each. That keeps the card a few calm lines.
- **Use letters the font has:** ordinary ones, accented Western European ones and a few typographic marks ([the list](Tools-generated#what-the-font-settings-mean)). An arrow or `≥` shows as a missing letter.
- **An example of a card,** like the one above, goes inside a fence of four backticks, so that the tool skips it.

You do not write down where a card came from. The tool remembers the file and the heading above the block, so a card on the screen can point back to its source.

## Where cards are kept

Cards are kept in a file that holds nothing else, with one `##` heading per part of the screen. That file stays on `main` beside the code, because the build reads it. The page that explains the module is in the wiki and needs only one sentence about explain mode.

Each game in Lab that has cards keeps them in `labs/<game>/docs/cards.md`. Kinetra has cards only for what it puts on the screen itself, in `tools/cards/<module>.md`.

After you change a card, run the [script that builds them in](Tools-generated#the-explain-cards) and commit the header it writes. CI fails when the two do not match. How a game shows its cards is with the [UI kit](Engine-ui).
