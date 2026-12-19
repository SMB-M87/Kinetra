# Comments of tools/capture/tour_text.py

Raw material, not published: the comments removed from `tools/capture/tour_text.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````python
"""Writes the title and the description of the tour video from the tour's transcript.

The transcript is the JSON that `kinetra_capture --tour ... --transcript FILE` writes: the
video's chapters and spoken lines with the times of the picture. The description's chapter list
uses those times, so it cannot drift from the video. See tools/capture/README.md#the-tour-video.

Usage: tour_text.py title TRANSCRIPT [--version V]
       tour_text.py description TRANSCRIPT [--version V]
  TRANSCRIPT  the tour's transcript
  --version   the release the video shows, such as v0.1.0; left out, the texts name none
Prints the text to standard output. Exits 1 with a message when the file is no transcript, when
its chapters would not show as a chapter list, or when a text breaks the platform's limits.
"""
````

Before: `from __future__ import annotations`

## Line 23

````python
# What a video platform accepts: YouTube shows a chapter list only when it starts at 0:00, has
````

Before: `FEWEST_CHAPTERS = 3`

## Line 24

````python
# at least three chapters and none shorter than ten seconds, and it refuses angle brackets and
````

Before: `FEWEST_CHAPTERS = 3`

## Line 25

````python
# texts over these lengths.
````

Before: `FEWEST_CHAPTERS = 3`

## Line 42

````python
# How the project is made is a chapter of the tour, with its own paragraph; this says how the
````

Before: `MAKING = (`

## Line 43

````python
# video is, and that its voice is not a person's.
````

Before: `MAKING = (`

## Line 51

````python
"""The transcript is not usable; the message says why."""
````

Before: `def load_transcript(path: Path) -> dict:`

## Line 55

````python
"""The tour's transcript from `path`, checked for the fields the texts and the voice need."""
````

Before: `try:`

## Line 82

````python
"""`seconds` as a chapter time: M:SS, or H:MM:SS from an hour on, rounded down."""
````

Before: `whole = int(seconds)`

## Line 89

````python
"""Raises TranscriptError when the chapters would not show as a chapter list."""
````

Before: `chapters = transcript["chapters"]`

## Line 117

````python
"""The video's description: what it is, the chapter list, a paragraph per chapter, how the
    project is made and the links. Raises TranscriptError for chapters that make no list and for a
    text the platform would refuse."""
````

Before: `check_chapters(transcript)`

## Line 125

````python
# The list above marks the chapters for programmers; here the summary says what they name.
````

Before: `"WHAT YOU SEE\n" + "\n".join(f"{c['title']}. {c['summary']}" for c in chapters),`
