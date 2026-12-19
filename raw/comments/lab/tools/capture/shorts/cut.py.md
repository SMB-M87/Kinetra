# Comments of tools/capture/shorts/cut.py

Raw material, not published: the comments removed from `tools/capture/shorts/cut.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Edits one vertical short from its footage, its voice and its script (shortNN.py).

It builds on the edit of the v0.2.0 video (tools/capture/releases/v0_2_0/edit.py), whose
drawing helpers, fonts, colors, timeline rules and score it imports: a scene lasts as long as
its spoken lines, labels sit where the telemetry puts their subject in that frame, and the
music of music.py ducks under the voice. What is new here is the upright frame (1080 x 1920),
burned-in captions of every spoken word, two meadows stacked frame for frame, the zones the
apps' buttons cover, and a check of every claim before a frame is rendered.

Usage: cut.py SHORT OUTPUT-DIRECTORY   (KINETRA_FILM_WORK set by film.sh)
       cut.py --sheet SHORT                a contact sheet of every scene, into KINETRA_FILM_WORK
Writes NN-slug.mp4 and NN-slug-cover.png into OUTPUT-DIRECTORY; the captions are burned into the
picture, so no .srt is written.
"""
````

Before: `from __future__ import annotations`

## Line 35

````python
# noqa: E402  the version's catalog and scripts
````

Before: `import edit as base`

## Line 37

````python
# noqa: E402  the v0.2.0 edit: fonts, colors, easing, labels, timeline rules
````

Before: `import music  # noqa: E402`

## Line 45

````python
# Where the apps draw their buttons: no text below 80 % of the height, nor near the right edge.
````

Before: `SAFE_BOTTOM = int(H * 0.8)`

## Line 50

````python
# frames of crossfade between scenes
````

Before: `LOUDNESS = -14`

## Line 51

````python
# LUFS of the master
````

Before: `def safe(box, what: str) -> None:`

## Line 55

````python
"""Text must stay clear of the platforms' buttons: refuse a box that reaches into them."""
````

Before: `x0, y0, x1, y1 = box`

## Line 61

````python
# ---------------------------------------------------------------- footage of any size
````

Before: `class Footage:`

## Line 73

````python
# A lab's capture (shoot.py's CAPTURES) has a frame number and no more in its telemetry.
````

Before: `self.evo = "tick" in self.track[0]`

## Line 83

````python
"""The first frame at `ticks` simulated ticks: where a stacked shot stops and holds."""
````

Before: `return next(i for i, d in enumerate(self.track) if d["tick"] >= ticks)`

## Line 87

````python
"""Decoded frames from `start`; the last frame, or frame `hold`, repeats past the end."""
````

Before: `if hold is not None:`

## Line 104

````python
# Evo's SETTINGS button does not belong in the film.
````

Before: `ImageDraw.Draw(last).rectangle((0, 0, 72, 28), fill=last.getpixel((90, 40)))`

## Line 112

````python
"""`count` frames from `start`, starting over at the first frame when the footage ends."""
````

Before: `start %= len(self)`

## Line 145

````python
# ---------------------------------------------------------------- timeline
````

Before: `def wav_seconds(text: str) -> float:`

## Line 154

````python
"""A time in a scene: seconds, 'L1' (the start of line 1) or 'end', with an optional +/-offset."""
````

Before: `if isinstance(value, (int, float)):`

## Line 173

````python
# The scene goes on from the one before, and its first line starts at footage frame `cue`.
````

Before: `assert scene.get("start") == "on" and out, f"{scene['id']}: a cue needs start='on'"`

## Line 176

````python
# A number among the lines is a pause of that many seconds, a beat before the next line.
````

Before: `starts, texts, cursor = [], [], scene.get("lead", 0.4)`

## Line 190

````python
# The end plays the frames just before the one the short opens with, so it loops.
````

Before: `scene["start"] = getattr(script, "LOOP_FRAME", 0) - scene["frames"]`

## Line 192

````python
# A lab's clip loops by itself; a shot needs footage before LOOP_FRAME.
````

Before: `assert scene["start"] >= 0 or scene.get("panel"), "the loop needs more footage before LOOP_FRAME"`

## Line 195

````python
# on from where the scene before ended
````

Before: `elif scene.get("panel") and "start" not in scene:`

## Line 197

````python
# a lab's clip runs on from scene to scene
````

Before: `elif scene.get("stack") and "start" not in scene:`

## Line 204

````python
# The frames after the last scene's: a short that opens on where it ends, so it loops.
````

Before: `scene["start"] = out[-1]["start"] + out[-1]["frames"]`

## Line 209

````python
# ---------------------------------------------------------------- captions
````

Before: `CAPTION_FONT = ("Black", True)`

## Line 221

````python
"""The line in pieces of a few words that fit the safe zone, cut after punctuation where it can be."""
````

Before: `words, out, current = text.split(), [], ""`

## Line 231

````python
# A last word alone ("others.") joins the piece before it when the two fit.
````

Before: `for i in range(len(out) - 1, 0, -1):`

## Line 239

````python
"""Every caption with its start and end in the short, timed by its share of the line's letters."""
````

Before: `out = []`

## Line 243

````python
# A caption may write a spoken number as digits (CAPTIONS in the script).
````

Before: `pieces = chunks(getattr(SCRIPT, "CAPTIONS", {}).get(text, text))`

## Line 266

````python
# ---------------------------------------------------------------- overlays
````

Before: `def draw_hook(draw, script, alpha: float, age: float) -> None:`

## Line 288

````python
"""The lower third: who speaks."""
````

Before: `if alpha <= 0:`

## Line 323

````python
"""The subject, the food it heads for (its attractor in the telemetry), and the line between."""
````

Before: `sub = d.get("sub")`

## Line 347

````python
# Below the subject, or above it where the label would reach the apps' buttons or the captions.
````

Before: `y = sy + 110 if sy + 110 + 130 < 1340 else sy - 110 - 122`

## Line 356

````python
# ---------------------------------------------------------------- one frame
````

Before: `def overlay(name: str):`

## Line 360

````python
"""The drawing function of an overlay kind: the script's OVERLAYS first, then this module's."""
````

Before: `fn = getattr(SCRIPT, "OVERLAYS", {}).get(name) or globals().get("ov_" + name)`

## Line 368

````python
"""Every overlay of the scene at `t`: fn(draw, img, scene, o, t, alpha, age, d), d the telemetry or None."""
````

Before: `for o in scene["overlays"]:`

## Line 403

````python
"""A fixed label: o["x"], o["y"], o["text"], o.get("sub"), o.get("color")."""
````

Before: `tag(draw, o["x"], o["y"], o["text"], o.get("sub"), alpha, getattr(base, o.get("color", "ACCENT")))`

## Line 408

````python
"""A label that counts up from footage frame o["from"]: o["text"] with {t} as m:ss, and o.get("sub").
    Before that frame it waits; footage plays at FPS frames a second, as fast as the simulation."""
````

Before: `seconds = (scene["start"] + t * FPS - o["from"]) / FPS`

## Line 417

````python
"""A small header at the top: where the picture comes from (o["text"], o.get("sub"))."""
````

Before: `spaced(draw, (SAFE_LEFT, 120), o["text"], font(34, "Mono"), rgba(ACCENT, alpha), 5, "lm")`

## Line 437

````python
"""The frame a stacked shot stops at and holds: the first at scene["hold_tick"], or its last."""
````

Before: `f = footage(name)`

## Line 442

````python
# the top of the upper and of the lower panel; a script may set its own
````

Before: `def stack_y() -> tuple[int, int]:`

## Line 450

````python
"""Two shots one above the other, frame for frame, each with its panel label (scene["panels"]).
    A scene shows them from footage frame scene["start"] (0, or "on" from the scene before)."""
````

Before: `t = local / FPS`

## Line 478

````python
"""A panel's title, subtitle and, when it has one, a number from its telemetry with its unit."""
````

Before: `color = getattr(base, panel.get("color", "ACCENT"))`

## Line 508

````python
# ---------------------------------------------------------------- render, sound and files
````

Before: `PANEL_Y = 600`

## Line 511

````python
# the top of a panel scene's clip
````

Before: `def panel_frame(scene, img, local, d) -> Image.Image:`

## Line 515

````python
"""A lab's wide clip across the upright frame, on its own blurred copy, with the scene's overlays."""
````

Before: `t = local / FPS`

## Line 533

````python
"""The scene's frames, without captions; with `only`, just that one frame (for a look)."""
````

Before: `span = range(scene["frames"]) if only is None else [only]`

## Line 551

````python
# Past a shot's hold frame the scene shows that frame.
````

Before: `top, bottom = (footage(n).frames(min(start, stack_hold(scene, n)), scene["frames"], stack_hold(scene, n))`

## Line 571

````python
# The cover is the hook's frame without its caption.
````

Before: `out.convert("RGB").save(cover)`

## Line 601

````python
"""Integrated loudness (LUFS) and true peak (dBTP) of a file's audio, by EBU R128."""
````

Before: `run = subprocess.run(["ffmpeg", "-hide_banner", "-nostats", "-i", str(video), "-map", "0:a:0", "-af",`

## Line 616

````python
# loudnorm in one pass falls short on a long short with quiet stretches and loud voice peaks (10
````

Before: `gain = 0.0`

## Line 617

````python
# came out at -14.9 with its true peak at -1.4): measure the master and correct it with a gain,
````

Before: `gain = 0.0`

## Line 618

````python
# the peaks it lifts caught by a limiter at -2 dBFS.
````

Before: `gain = 0.0`

## Line 635

````python
# ---------------------------------------------------------------- checks before the render
````

Before: `def check(script, scenes) -> None:`

## Line 639

````python
"""Every claim of the voice against the findings, the code or the measurement, and the
    footage against what the voice says it shows (the script's check). A failure stops the render."""
````

Before: `for claim in script.CLAIMS:`

## Line 659

````python
"""Whether the shot's subject is on screen in every frame of the scene."""
````

Before: `f = footage(scene["shot"])`

## Line 665

````python
"""One frame of the short, for a look: as render() draws it, without the crossfade."""
````

Before: `out = next(pictures(scene, local))`

## Line 676

````python
"""Frames from every scene side by side, a row per scene, for a look before the render."""
````

Before: `tiles = []`

## Line 698

````python
# A script's drawing functions `import cut` and get this module, not a second copy.
````

Before: `sys.modules["cut"] = sys.modules[__name__]`
