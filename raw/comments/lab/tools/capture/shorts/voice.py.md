# Comments of tools/capture/shorts/voice.py

Raw material, not published: the comments removed from `tools/capture/shorts/voice.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Speaks the lines of one short with the Kokoro voice of the v0.2.0 video (af_heart).

It runs that video's speak.py on the short's scenes: one WAV per line, named by a hash of its
text, so a changed line is spoken again and the others are kept.

Usage: voice.py SHORT   (KINETRA_FILM_WORK, KINETRA_FILM_VOICE and KINETRA_SHORTS_VERSION set by film.sh)
"""
````

Before: `import sys`

## Line 15

````python
# noqa: E402  the version's scripts
````

Before: `import speak`

## Line 17

````python
# noqa: E402  the v0.2.0 voice step
````

Before: `def main() -> None:`

## Line 22

````python
# A number among a scene's lines is a pause (cut.py), nothing to speak.
````

Before: `speak.SCENES = [dict(scene, lines=[line for line in scene["lines"] if isinstance(line, str)])`
