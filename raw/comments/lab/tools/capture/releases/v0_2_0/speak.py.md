# Comments of tools/capture/releases/v0_2_0/speak.py

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/speak.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Speaks every line of story.py with the tour's Kokoro voice, one WAV per line.

A line's file is named by a hash of its text, so a changed line is spoken again and the others
are kept. Usage: speak.py (KINETRA_FILM_WORK and KINETRA_FILM_VOICE set by film.sh).
"""
````

Before: `import hashlib`

## Line 26

````python
# A hosted runner has four cores; two threads leave room for the encoder.
````

Before: `options = kwargs.get("sess_options") or rt.SessionOptions()`
