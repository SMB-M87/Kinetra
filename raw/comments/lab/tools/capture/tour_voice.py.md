# Comments of tools/capture/tour_voice.py

Raw material, not published: the comments removed from `tools/capture/tour_voice.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````python
"""Makes the voice track of the tour video from the tour's transcript.

The transcript (`kinetra_capture --tour ... --transcript FILE`) holds every spoken line with
the second it starts at in the picture. This tool lets a text-to-speech model speak each line
and places the recordings at those seconds in one WAV file as long as the video, which
capture_tour.sh joins with the picture. See tools/capture/README.md#the-tour-video.

Usage: tour_voice.py TRANSCRIPT OUTPUT.wav --model FILE --voices FILE [--voice NAME]
  TRANSCRIPT  the tour's transcript
  OUTPUT      the WAV file to write: mono, 16 bits, at the model's sample rate
  --model     the Kokoro ONNX model (kokoro-v1.0.onnx); setup_voice.sh downloads it
  --voices    the Kokoro voices (voices-v1.0.bin)
  --voice     the voice that speaks (default af_heart)
Needs the kokoro-onnx package (voice-requirements.txt). Prints one line per spoken line with
its length and the time that was free for it. Exits 1 when a line cannot fit its time even
when spoken faster; the message names the line, whose text or place tour_script.cpp changes.
"""
````

Before: `from __future__ import annotations`

## Line 37

````python
# A line that runs over its time is spoken again faster, up to this factor; beyond it the
````

Before: `FASTEST_SPEED = 1.15`

## Line 38

````python
# voice would sound hurried, and tour_script.cpp has to give the line more time.
````

Before: `FASTEST_SPEED = 1.15`

## Line 40

````python
# Silence kept between the end of a line and the start of the next, in seconds.
````

Before: `BREATH_SECONDS = 0.15`

## Line 43

````python
# How the voice says a name that the model says otherwise, in Kokoro's phonemes. The transcript
````

Before: `PRONUNCIATIONS = {"Kinetra": "kinˈeːtɹɑ"}`

## Line 44

````python
# and the description keep the written name. Kinetra as the user says it, "Kineeeetra" with the
````

Before: `PRONUNCIATIONS = {"Kinetra": "kinˈeːtɹɑ"}`

## Line 45

````python
# closed e of the French "nez", chosen by ear from five samples on 2026-12-06 (issue 541); the
````

Before: `PRONUNCIATIONS = {"Kinetra": "kinˈeːtɹɑ"}`

## Line 46

````python
# model's own reading is "KAIN-tra".
````

Before: `PRONUNCIATIONS = {"Kinetra": "kinˈeːtɹɑ"}`

## Line 49

````python
# Speaks `text` at `speed` (1 is the voice's own pace): 16-bit mono samples and their rate.
````

Before: `Synthesizer = Callable[[str, float], tuple[array, int]]`

## Line 55

````python
"""One spoken line in the track: where its recording starts and how it was spoken."""
````

Before: `text: str`

## Line 66

````python
"""The seconds each line may take: until the next line starts, or the video ends."""
````

Before: `lines = transcript["lines"]`

## Line 73

````python
"""Speaks every line of `transcript` and returns the placements with the sample rate.

    A line longer than its time is spoken once more, faster by what it lacks. Raises
    TranscriptError naming the first line that still does not fit, or when the model changes its
    sample rate between lines.
    """
````

Before: `placements: list[Placement] = []`

## Line 102

````python
"""A track of `seconds` at `rate` with every placement's samples at its start; silence
    elsewhere. Placements do not overlap, so a line replaces the silence it lies on."""
````

Before: `track = array("h", bytes(2 * round(seconds * rate)))`

## Line 107

````python
# A recording that would run past the end of the video is cut there.
````

Before: `samples = placement.samples[: max(0, len(track) - start)]`

## Line 114

````python
"""Writes `track` as a mono 16-bit WAV file."""
````

Before: `with wave.open(str(path), "wb") as out:`

## Line 126

````python
"""`text` as phonemes, with each name of `pronunciations` spoken as given; None when it names
    none of them, so the model reads the text as it is. The rest of the text is phonemized by
    `phonemize` in pieces between the names, and a possessive "'s" stays with its name."""
````

Before: `if not pronunciations:`

## Line 150

````python
"""A synthesizer that speaks with the Kokoro model in `model` and the voice `voice`."""
````

Before: `try:`

## Line 179

````python
"""Runs the tool; `voice_synthesizer` makes the synthesizer from --model, --voices, --voice."""
````

Before: `parser = argparse.ArgumentParser(description="Voice track of the tour video.")`
