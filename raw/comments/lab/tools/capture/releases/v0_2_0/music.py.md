# Comments of tools/capture/releases/v0_2_0/music.py

Raw material, not published: the comments removed from `tools/capture/releases/v0_2_0/music.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""The score of the v0.2.0 video, synthesized, so the repository holds no recording.

A slow progression in A minor (Am, F, C, G) at 92 beats a minute: a soft pad from the first
frame, a bass, a muted pluck and a light pulse once the title has landed, a swell and a low
hit on every cue (the title and the chapter cards), and an ending that rings out. Under the
voice the music ducks by about 12 dB; the result is the mix of music and voice.
"""
````

Before: `from __future__ import annotations`

## Line 13

````python
# semitones from A2 for the pad; the root for the bass
````

Before: `([0, 12, 15, 19, 24], 0),`

## Line 14

````python
# Am
````

Before: `([-4, 8, 12, 15, 20], -4),`

## Line 15

````python
# F
````

Before: `([3, 15, 19, 22, 27], 3),`

## Line 16

````python
# C
````

Before: `([-2, 10, 14, 17, 22], -2),`

## Line 17

````python
# G
````

Before: `]`

## Line 27

````python
"""A gentle low-pass in the frequency domain: a second-order roll-off above `cutoff`."""
````

Before: `size = 1 << int(np.ceil(np.log2(len(x))))`

## Line 103

````python
# A dotted-eighth echo, quieter.
````

Before: `delay = int(eighth * 1.5 * rate)`

## Line 127

````python
"""A noise swell into each cue and a low hit on it."""
````

Before: `n = int(seconds * rate)`

## Line 156

````python
"""An envelope follower: rises in `attack` seconds, falls in `release`."""
````

Before: `level = np.abs(x)`

## Line 170

````python
"""The mix: music, ducked under `voice`, plus the voice; a stereo float array."""
````

Before: `n = len(voice)`

## Line 178

````python
# The groove fades in after the title and drops out on the last scene.
````

Before: `ramp = np.clip((np.arange(n) / rate - groove_begin) / 2.0, 0, 1)`

## Line 185

````python
# Fade in over the first second and out over the last three.
````

Before: `t = np.arange(n) / rate`
