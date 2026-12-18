# Comments of tools/capture/shorts/v0_2_0/showcases.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/showcases.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""The parts that the showcase shorts (11 to 36) share: one or two per showcase of Demo and i4sim.

Each showcase has an *explainer*, a *comparison*, or both. An explainer shows the lab's own clip
from the gallery as a panel and tells what the scene is about (like 02 and 07), with a conflict
as its hook. A comparison stacks two clips of the same scene from the same step, from
kinetra_capture's shorts gallery (shorts.h): the lab as it runs, and the same scene with one rule
switched off, so the difference is the rule. The comparisons come in two series:

- *Guess which one is my old code* (Demo): Demo's reciprocal avoidance against its legacy
  steering, labelled A and B until a beat reveals which is which; the old one is above in some
  and below in others, so the answer is not always the same.
- *I deleted one rule* (i4sim): the scene as it ships above, the same scene with one traffic
  rule off below, and a counter that runs while the robots below stand stuck.

The facts the series share are here, with their quotes, so every short says the same numbers
the same way.
"""
````

Before: `from __future__ import annotations`

## Line 20

````python
# Where a comparison takes its two clips: kinetra_capture's scenes `short-<lab>-<scene>-on-clip`
````

Before: `def pair(lab: str, scene: str, crop: str) -> list[tuple[str, str, str]]:`

## Line 21

````python
# and `-off-clip`, cropped alike.
````

Before: `def pair(lab: str, scene: str, crop: str) -> list[tuple[str, str, str]]:`

## Line 25

````python
"""The CAPTURES of a comparison: ("on", ...) and ("off", ...), the same crop of each."""
````

Before: `return [("on", f"short-{lab}-{scene}-on-clip", crop), ("off", f"short-{lab}-{scene}-off-clip", crop)]`

## Line 30

````python
"""The tops of two stacked clips `height` pixels high, a 10-pixel seam between them, as
    high as the hook allows and low enough that the lower one ends near the captions."""
````

Before: `top = max(110, min(300, 1540 - 2 * height - 10))`

## Line 37

````python
"""The labels of the two clips, the rule on and off: on in the accent color, off in red."""
````

Before: `return (dict(title=on_title, sub=on_sub, color="ACCENT", clock=False),`

## Line 42

````python
# Before the reveal of a guess: the upper clip is A, the lower B.
````

Before: `GUESS_PANELS = (dict(title="A", sub="old code or new?", color="FIRE", clock=False),`

## Line 56

````python
"""The hook from before the first frame to a second after its line, then who speaks."""
````

Before: `return [dict(k="hook", a=-1.0, b="end+1"), dict(k="lower", a="end-0.1", b="end+3.2")]`

## Line 65

````python
"""The clips are as long as the script expects (30 frames a second after shoot.py)."""
````

Before: `for name in names:`

## Line 71

````python
"""The two clips of a comparison record the same steps (shorts.h), so they last as long."""
````

Before: `assert len(c.footage(a)) == len(c.footage(b)), f"{a} and {b} differ in length"`

## Line 75

````python
# ---------------------------------------------------------------- Demo: guess which one is my old code
````

Before: `NEW_CODE = ("NEW CODE", "each takes half of every dodge")`

## Line 77

````python
# The same showcase under Kinetra's reciprocal avoidance (the default) and under legacy steering,
````

Before: `NEW_CODE = ("NEW CODE", "each takes half of every dodge")`

## Line 78

````python
# Demo's earlier force-based steering, which the voice calls my old code.
````

Before: `NEW_CODE = ("NEW CODE", "each takes half of every dodge")`

## Line 93

````python
# The measurement over every showcase, 30 seeds of 60 s: legacy touches more than four times as
````

Before: `LEGACY_NUMBERS = dict(`

## Line 94

````python
# often (10.15 against 2.30 contact episodes a run) and finishes 37 % fewer legs a minute.
````

Before: `LEGACY_NUMBERS = dict(`

## Line 103

````python
# Fleet and Swarm measure how far agents stray from their places: 0.76 against 0.32 units.
````

Before: `SLOT_CLAIM = dict(say="the old code kept its agents more than twice as far from their places",`

## Line 112

````python
# ---------------------------------------------------------------- i4sim: I deleted one rule
````

Before: `I4SIM_SAFETY = dict(say="nobody crashes either way: SAFETY STOP stops movers short instead of touching",`

## Line 123

````python
"""The labels of an i4sim comparison: the scene as it ships, and with its rule deleted."""
````

Before: `return panels(f"WITH {rule}", "the showcase as it ships", f"{rule}: DELETED", "same robots, same start")`

## Line 127

````python
# ---------------------------------------------------------------- the AIDS layer
````

Before: `DEMO_AIDS_CLAIM = dict(say="the aids layer draws each agent's trail (grey) and its encounters (pink rings); it changes "`

## Line 129

````python
# Doorway, Corridor, Crossing and every i4sim comparison show the AIDS layer for every body
````

Before: `DEMO_AIDS_CLAIM = dict(say="the aids layer draws each agent's trail (grey) and its encounters (pink rings); it changes "`

## Line 130

````python
# (shorts.cpp): what steering took into account in the last tick. In Demo the trails and the
````

Before: `DEMO_AIDS_CLAIM = dict(say="the aids layer draws each agent's trail (grey) and its encounters (pink rings); it changes "`

## Line 131

````python
# pink rings of an encounter stand out at this size, in i4sim the pink frame of the neighbor
````

Before: `DEMO_AIDS_CLAIM = dict(say="the aids layer draws each agent's trail (grey) and its encounters (pink rings); it changes "`

## Line 132

````python
# each mover answers.
````

Before: `DEMO_AIDS_CLAIM = dict(say="the aids layer draws each agent's trail (grey) and its encounters (pink rings); it changes "`

## Line 143

````python
"""The label that names the AIDS layer, above the seam, and what its voice points out."""
````

Before: `sub = sub or ("grey: where each one has been" if lab == "demo" else "pink: whom each robot watches")`

## Line 148

````python
# ---------------------------------------------------------------- the forms
````

Before: `def explainer(*, panel_y: int, header: dict, hook_at: int, hook: str | list, beats: list[tuple],`

## Line 153

````python
"""The scenes of an explainer over one looping clip named "clip": the hook on the clip at
    footage frame `hook_at`, then the clip from its start, a beat at a time, each beat
    (id, lines, labels) running on from the one before, then the question and the end card.
    Labels go above the clip, at y 250. A hook or end may be several lines; a number among
    lines is a pause."""
````

Before: `where = dict(panel="clip", panel_y=panel_y)`

## Line 173

````python
"""The scenes of a comparison of the clips "on" and "off", stacked: the hook at footage
    frame `hook_at`, where they differ most, then both from their first frame, a beat at a time
    (id, lines, labels), then the question and the end card. With `reveal`, the clips are A and
    B until beat number `reveal`; `old_on_top` puts "off" above. `keep` (beat number, overlay)
    shows the overlay from that beat to the end, such as a stuck_timer."""
````

Before: `stack = ("off", "on") if old_on_top else ("on", "off")`

## Line 207

````python
"""A label at the right of two stacked clips: `at` "upper" or "lower" in that clip under its
    panel label, or else just above the seam. A red label, about the clip with the rule off,
    goes into the lower clip unless `at` says otherwise."""
````

Before: `at = at or ("lower" if color == "RED" else "seam")`

## Line 216

````python
"""A red counter in the lower clip that runs from footage frame `frame`, where its robots
    stand stuck: nobody crashes, and nobody moves."""
````

Before: `return dict(k="timer", x=2000, y=ys[1] + 140, text="STUCK {t}", sub="no crash, no progress", color="RED",`

## Line 222

````python
# ---------------------------------------------------------------- crops of the 960 x 540 clips
````

Before: `DEMO_CROP, DEMO_HEIGHT = "784:512:88:14", 706`

## Line 224

````python
# Demo's field, frame and all, without the status line: 1080 x 706 on the upright frame.
````

Before: `DEMO_CROP, DEMO_HEIGHT = "784:512:88:14", 706`

## Line 226

````python
# i4sim's showcase floors, without the description and status lines below them.
````

Before: `I4SIM_CROPS = {`

## Line 232

````python
# above the description line
````

Before: `"make-way": ("880:400:40:80", 490),`

## Line 238

````python
"""A CAPTURES entry of the gallery's clip of i4sim's showcase scene `scene`."""
````

Before: `return (name, f"i4sim-showcase-{scene}-clip", I4SIM_CROPS[scene][0])`
