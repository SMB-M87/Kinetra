# Comments of tools/capture/releases/v0_2_0/story.py

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/story.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""The script of the v0.2.0 video: what is shown, what is said and what is labeled.

Every scene is footage that shoot.sh recorded (`shot`), or a card drawn over a blurred
still of a shot. A scene lasts as long as its spoken lines need, plus `tail` seconds. Its
overlays are timed in seconds from the scene's start; `sync` puts a frame of the footage
under the start of one of its lines, so the voice says "now" when the picture shows it.

The numbers the voice says come from the footage's telemetry or from Evo's findings, and
edit.py checks the ones it can against the telemetry before it renders.
"""
````

Before: `TITLE = "Kinetra-Lab v0.2.0 | Can artificial life build something that outlives it?"`

## Line 14

````python
# Tribe order of the open world, and each tribe's color in Evo (presentation.cpp).
````

Before: `TRIBES = [("Meadow", "#f27350"), ("Maze", "#59b3f2"), ("Rift", "#f2cc4d"), ("Open", "#bf80f2")]`

## Line 17

````python
# When seed 1's tribe 0 found each craft, from the census in industrial.census.
````

Before: `LADDER = [("Fire", "1:41"), ("Huts", "4:47"), ("Fields", "7:16"), ("Carts", "8:03"),`

## Line 21

````python
# The chapter list of the description; YouTube needs every chapter to last ten seconds.
````

Before: `CHAPTERS_FOR_LIST = {`

## Line 36

````python
# One question carries the video: can these creatures build something that outlives them? The
````

Before: `SCENES = [`

## Line 37

````python
# hook asks it, the goal card splits it into three parts, each chapter answers one part with the
````

Before: `SCENES = [`

## Line 38

````python
# same tribe (seed 1, from its first fire to its mine), the open world turns it around, and the
````

Before: `SCENES = [`

## Line 39

````python
# answer card closes it. What a viewer needs to follow (where the brains come from, how they
````

Before: `SCENES = [`

## Line 40

````python
# remember, what simulated time is) is answered where the question comes up; what comes next is
````

Before: `SCENES = [`

## Line 41

````python
# told as the open questions the story leaves.
````

Before: `SCENES = [`

## Line 43

````python
# ---- Hook: the strongest picture first, and the question it raises.
````

Before: `dict(id="cold", shot="cold", start=0, chapter="Built to last?", tail=0.3, lines=[`

## Line 53

````python
# ---- Who tells it, what Evo is, and what it asks.
````

Before: `dict(id="who", shot="meadow", start=0, hud="What is Evo?", tail=0.2, lines=[`

## Line 65

````python
# ---- Where the brains come from: school in the other labs, then evolution.
````

Before: `dict(id="origins", card="origins", bg=("meadow", 600), chapter="Where their brains come from", tail=1.2, lines=[`

## Line 78

````python
# ---- The question, in three parts that the chapters answer one by one.
````

Before: `dict(id="goal", card="goal", bg=("fire", 700), chapter="The question", tail=1.2, lines=[`

## Line 87

````python
# ---- 1 A camp: the tribe of the hook, rewound to its first minutes.
````

Before: `dict(id="build", shot="fire", chapter="1 A camp", lead=1.5, tail=0.6, sync=(2, "fire", -0.4), lines=[`

## Line 100

````python
# ---- 2 Know-how: how anything passes on, then the same tribe twenty-five minutes on.
````

Before: `dict(id="memory", card="memory", bg=("knower", 300), chapter="2 Know-how", lead=1.5, tail=0.8, lines=[`

## Line 125

````python
# ---- Simulated time: the same tribe again, the clock sped up.
````

Before: `dict(id="clock", shot="clock", start=0, chapter="Simulated time", tail=0.8, lines=[`

## Line 136

````python
# ---- 3 A world: schools without a teacher, then all of them in one world, and the twist.
````

Before: `dict(id="schools", card="launcher", bg=("open", 0), chapter="3 A world", lead=1.5, tail=0.6, lines=[`

## Line 164

````python
# ---- Looking inside: the tools to find out, and the first clues.
````

Before: `dict(id="brain", shot="brain", start=0, chapter="Looking inside", tail=0.6, lines=[`

## Line 181

````python
# ---- The answer to the question of the goal card, part by part.
````

Before: `dict(id="answer", card="answer", bg=("industry", 420), chapter="The answer, so far", tail=1.0, lines=[`

## Line 189

````python
# ---- What comes next: every open question of the story becomes an experiment.
````

Before: `dict(id="next", card="next", bg=("later", 400), chapter="Open questions", tail=0.8, lines=[`

## Line 200

````python
# ---- The viewer's turn: what they can do now, what is planned, ideas, and the question back.
````

Before: `dict(id="hand", shot="hand", start=0, chapter="Your turn", tail=0.6, lines=[`
