# Comments of tools/capture/releases/v0_2_0/edit.py

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/edit.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Edits the v0.2.0 video from the footage of shoot.sh, the voice of speak.py and story.py.

It lays the scenes out on a timeline that the spoken lines set, draws the motion graphics
over each frame (labels that follow a creature or a camp, chapter cards, the title, charts and
the end card), mixes the voice with music.py's score, and writes the video with its chapters,
its transcript, its subtitles, its title and its description into KINETRA_FILM_OUTPUT.

Usage: edit.py [--preview SCENE...] [--every N]
  --preview  render only these scenes, into preview.mp4 in the work directory
  --every    render only every Nth frame (a quick look at the timing)
"""
````

Before: `from __future__ import annotations`

## Line 44

````python
# silence between two lines of a scene
````

Before: `FADE = 10`

## Line 45

````python
# frames of crossfade between scenes
````

Before: `INTRO = 1.6`

## Line 46

````python
# seconds a chapter card stays
````

Before: `FONT_DIR = Path("/usr/share/fonts/opentype/inter")`

## Line 60

````python
# ---------------------------------------------------------------- easing and text
````

Before: `def clamp(x: float, lo: float = 0.0, hi: float = 1.0) -> float:`

## Line 78

````python
"""Opacity of something shown from a to b: it fades in and out."""
````

Before: `if t < a or t > b:`

## Line 89

````python
"""Text with letter spacing; anchor l/m/r on x, a/m/s on y as Pillow's."""
````

Before: `widths = [draw.textlength(ch, font=fnt) for ch in text]`

## Line 109

````python
"""A label: a dark rounded box with a colored edge; (x, y) is the end of its leader line."""
````

Before: `fnt = font(size, "Bold")`

## Line 128

````python
"""A ring around a point on screen, a leader line and a label."""
````

Before: `if alpha <= 0 or p is None:`

## Line 136

````python
# Keep the label on screen: it needs its own width beyond the leader line.
````

Before: `need = r + 140 + text_width(text, font(30, "Bold"), 1.5) + 60`

## Line 155

````python
# ---------------------------------------------------------------- footage
````

Before: `class Shot:`

## Line 177

````python
"""The frame the camp the shot follows starts to burn."""
````

Before: `start = self.track[0]["camps"]`

## Line 183

````python
"""Decoded frames from `start`, as many as `count`; the last frame repeats past the end."""
````

Before: `cmd = ["ffmpeg", "-hide_banner", "-loglevel", "error", "-i", str(self.path), "-vf",`

## Line 225

````python
# ---------------------------------------------------------------- timeline
````

Before: `def wav_seconds(path: Path) -> float:`

## Line 234

````python
"""A time in a scene: seconds, 'fire', 'L2' (the start of line 2), with an optional +offset."""
````

Before: `if isinstance(value, (int, float)):`

## Line 283

````python
# ---------------------------------------------------------------- overlays on footage
````

Before: `def nearest_camp(d: dict, part: str):`

## Line 348

````python
# A part of a camp points its label away from the camp's center, so labels never cross.
````

Before: `ox, oy = camp[key][0] - camp["p"][0], camp[key][1] - camp["p"][1]`

## Line 374

````python
"""Their time and yours side by side, and how much faster theirs runs, from the telemetry."""
````

Before: `s = shot(scene["shot"])`

## Line 520

````python
# The frames of the hand shot that the director right-clicks in (feed= in shoot.sh): the first
````

Before: `HAND_CLICKS = (180, 300)`

## Line 521

````python
# falls on "a right click drops food".
````

Before: `HAND_CLICKS = (180, 300)`

## Line 531

````python
# The director right-clicks 1.5 units right and 1 up of the creature (director.inc).
````

Before: `x, y = d["sub"]["p"][0] + 1.5 * ppu, d["sub"]["p"][1] - 1.0 * ppu`

## Line 548

````python
# ---------------------------------------------------------------- brain: a push-in and two callouts
````

Before: `PANEL_BOX = (1659, 150, 1907, 653)`

## Line 551

````python
# the crop shown full screen while the panel is explained
````

Before: `def brain_zoom(img: Image.Image, z: float) -> Image.Image:`

## Line 615

````python
# ---------------------------------------------------------------- cards
````

Before: `def draw_chapter_card(img, draw, intro, t):`

## Line 680

````python
# The three parts of the question: the goal card asks them, the chapters answer them one by one,
````

Before: `PILLARS = [("1", "A CAMP", "that outlives", "its builder"),`

## Line 681

````python
# and the answer card gives each its verdict.
````

Before: `PILLARS = [("1", "A CAMP", "that outlives", "its builder"),`

## Line 724

````python
# The SCHOOLS row of the screenshot, scaled with the crop (1.2 times).
````

Before: `draw.rounded_rectangle((x + 140, y + 292, x + 820, y + 380), 8, outline=rgba(ACCENT, hot), width=5)`

## Line 747

````python
# How a habitat's school works, under the screenshot.
````

Before: `ca = window(t, say[1], 1e9)`

## Line 769

````python
# Calls.
````

Before: `ca = window(t, say[1] - 0.2, 1e9)`

## Line 783

````python
# Diligence.
````

Before: `da = window(t, say[2] - 0.2, 1e9)`

## Line 817

````python
"""A frame of one of the labs' clips in docs/media, looping."""
````

Before: `if name not in _GIFS:`

## Line 1025

````python
# ---------------------------------------------------------------- the frame
````

Before: `def hud(draw, scene, global_frame, total, chapters):`

## Line 1047

````python
# The SETTINGS button of Evo's window does not belong in the film.
````

Before: `ImageDraw.Draw(img).rectangle((0, 0, 72, 28), fill=img.getpixel((90, 40)))`

## Line 1103

````python
# ---------------------------------------------------------------- sound, texts and the file
````

Before: `def voice_track(scenes, total_seconds, rate=24000):`

## Line 1196

````python
"""What the voice claims about the footage, checked against the telemetry."""
````

Before: `by_id = {s["id"]: s for s in scenes}`

## Line 1205

````python
# The grazer on screen when the voice says what it knows.
````

Before: `knower = shot("knower").telemetry(learn["start"] + round((learn["line_starts"][0] + 1.5) * FPS))`
