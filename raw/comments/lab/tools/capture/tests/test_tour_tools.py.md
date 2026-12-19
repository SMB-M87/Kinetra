# Comments of tools/capture/tests/test_tour_tools.py

Raw material, not published: the comments removed from `tools/capture/tests/test_tour_tools.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Tests of tools/capture/tour_text.py and tools/capture/tour_voice.py.

Run: python3 -B -m unittest discover -s tools/capture/tests -v   (CTest: kinetra_capture_tour_tools)
The voice is a stand-in that returns a tone as long as the text, so no model is needed.
"""
````

Before: `from __future__ import annotations`

## Line 20

````python
# No __pycache__ next to the tools, where it would show up as an untracked changed path.
````

Before: `sys.dont_write_bytecode = True`

## Line 28

````python
# The stand-in voice speaks this many characters a second at speed 1.
````

Before: `CHARACTERS_PER_SECOND = 10`

## Line 41

````python
"""A tour transcript of `seconds` at 60 frames a second; three chapters unless given."""
````

Before: `if chapters is None:`

## Line 54

````python
"""A stand-in synthesizer: a tone of `value` as long as the text takes at its speed."""
````

Before: `def __init__(self, rate: int = RATE):`

## Line 67

````python
"""The exit status, standard output and standard error of `tool.main(arguments)`."""
````

Before: `out, err = io.StringIO(), io.StringIO()`

## Line 119

````python
# The paragraph below the list names the chapter without the mark.
````

Before: `self.assertIn("\nDemo: steering. What it shows.\n", text)`

## Line 183

````python
# Until the next line, or the end of the video, less the silence kept between lines.
````

Before: `self.assertEqual(`

## Line 191

````python
# 21 characters take 2.1 s; the next line leaves 2 s less the breath.
````

Before: `tour = transcript(lines=[line(1, "Twenty-one characters"), line(3, "Next.")])`

## Line 252

````python
"""A stand-in for the model's own reading: the text in brackets."""
````

Before: `return f"[{text}]"`

## Line 304

````python
# Without a stand-in the tool needs the voice package and the model; neither is
````

Before: `spoken = str(write_transcript(directory, transcript(lines=[line(1, "Hello.")])))`

## Line 305

````python
# there, and which one it misses first depends on the machine.
````

Before: `spoken = str(write_transcript(directory, transcript(lines=[line(1, "Hello.")])))`
