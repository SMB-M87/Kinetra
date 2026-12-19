# Comments of tools/capture/shorts/v0_2_0/catalog.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/catalog.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""The shorts of v0.2.0 and the texts the user posts with them: ten in week 1, then in weeks 2 and
3 an explainer or a comparison of every showcase of Demo and i4sim, the comparisons in two series
(*Guess which one is my old code* and *I deleted one rule*).

Every short has a number, a slug (its file names are NN-slug.*), its hook, its layout, and the
texts of its posts: the YouTube title (at most 60 characters) and description, the X post (at
most 240 characters, the hook first, ending in a question) and the reply that carries the link,
and the alt text of the video. `release.py` writes them into the draft release with the posting
schedule; `check_texts()` refuses a text a platform would cut or that breaks the rules above.

A short whose script exists (`script` names its module) can be rendered; the others are planned,
and their texts are proposals until the user approves their hooks.
"""
````

Before: `from __future__ import annotations`

## Line 141

````python
# Weeks 2 and 3: one explainer or comparison per showcase of Demo and i4sim. The comparisons
````

Before: `dict(n="11", slug="i-broke-my-maze", layout="panel: Demo's Maze in its debug view",`

## Line 142

````python
# come in two series: "Guess which one is my old code" (Demo) and "I deleted one rule" (i4sim).
````

Before: `dict(n="11", slug="i-broke-my-maze", layout="panel: Demo's Maze in its debug view",`

## Line 457

````python
# The posting schedule of the week after the render: one or two a day, at Dutch time (CET).
````

Before: `SCHEDULE = [`

## Line 469

````python
# Weeks 2 and 3: two a day, at 12:30 and 18:00 (11:00 and 17:00 on holidays and weekends).
````

Before: `("Mon 21 Dec", "12:30", "30", "The sequel to 07, week 1's most watched: the same two robots, and the rule deleted."),`

## Line 470

````python
# Robot conflicts drew the most views of week 1 (07), so the two series open with them: the
````

Before: `("Mon 21 Dec", "12:30", "30", "The sequel to 07, week 1's most watched: the same two robots, and the rule deleted."),`

## Line 471

````python
# sequel to 07 first, then "I deleted one rule" and "Guess which one is my old code" by turns,
````

Before: `("Mon 21 Dec", "12:30", "30", "The sequel to 07, week 1's most watched: the same two robots, and the rule deleted."),`

## Line 472

````python
# each with its explainer close by for the viewers it brings in.
````

Before: `("Mon 21 Dec", "12:30", "30", "The sequel to 07, week 1's most watched: the same two robots, and the rule deleted."),`

## Line 515

````python
"""Refuses a text that a platform would cut or that breaks the rules of the posts."""
````

Before: `assert [s["n"] for s in SHORTS] == [f"{i:02}" for i in range(1, len(SHORTS) + 1)]`
