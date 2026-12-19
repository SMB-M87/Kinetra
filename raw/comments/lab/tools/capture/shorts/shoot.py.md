# Comments of tools/capture/shorts/shoot.py

Raw material, not published: the comments removed from `tools/capture/shorts/shoot.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Films the shots of one short with the directed Evo build, and runs the short's measurement.

A shot is filmed as tools/capture/releases/v0_2_0/shoot.sh films one: Evo writes PAM frames into
a pipe that ffmpeg encodes, and the director (director.patch with shorts.patch) moves the camera
and writes a JSON line of telemetry per frame. The window takes the shot's size from
EVO_FILM_SIZE, so a short is filmed upright and not cropped from a wide frame.

A script may also ask for stored worlds (WORLDS) that its shots go on from, for scenes of the
other labs from kinetra_capture (CAPTURES), and for a measurement of its own (measure).

Usage: shoot.py KINETRA_EVO SHORT   (KINETRA_FILM_WORK set by film.sh; kinetra_capture beside it)
"""
````

Before: `from __future__ import annotations`

## Line 50

````python
"""The census of a run without a window: a row per report, by its column names."""
````

Before: `out = subprocess.run([evo, *args, "--seconds", str(seconds), "--report", str(every or seconds)],`

## Line 53

````python
# Four of the census's headers are two words ("mean gen", "max gen", "mut rate", "mut step").
````

Before: `two_words = ("mean gen", "max gen", "mut rate", "mut step")`

## Line 64

````python
"""Food eaten in a run without a window, from the census's last line."""
````

Before: `return int(census(evo, args, seconds)[-1]["eaten"])`

## Line 69

````python
"""A world run without a window and stored, for shots that go on from it (--load-world)."""
````

Before: `path = WORK / f"{name}.world"`

## Line 78

````python
"""A lab's scene from kinetra_capture, its own drawing at 15 frames a second, cropped to `crop`
    (ffmpeg's w:h:x:y), scaled to the frame's width and played at 30 frames a second."""
````

Before: `video, track = WORK / f"{name}.mp4", WORK / f"{name}.jsonl"`

## Line 94

````python
# A capture has no telemetry: a line per frame keeps the edit's footage alike.
````

Before: `track.write_text("".join(json.dumps(dict(f=i)) + "\n" for i in range(count)))`

## Line 107

````python
# The script's own runs: the numbers its voice says, checked again by cut.py.
````

Before: `result = script.measure(sys.modules[__name__], evo)`
