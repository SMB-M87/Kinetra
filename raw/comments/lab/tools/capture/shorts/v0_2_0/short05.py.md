# Comments of tools/capture/shorts/v0_2_0/short05.py

Raw material, not published: the comments removed from `tools/capture/shorts/v0_2_0/short05.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""Short 05, "Directed itself": how these films are made, for developers.

One idea: nobody holds the camera. Evo writes a line of telemetry per frame, the director moves
the camera from it, the edit draws its labels where it says, the music is synthesized and the
voice generated; and the same seed gives the same film. The picture is a carrier of the release's
open world with its telemetry line under it, live; the shot is filmed twice and the two
telemetries must be the same, line for line.
"""
````

Before: `SPEC = "follow=carrier smooth=3 zoom=0:56 frames=1500"`

## Line 12

````python
# The same shot twice: "twin" is filmed only to compare its telemetry with the film's.
````

Before: `SHOTS = [("film", "1080x1920", SPEC, ARGS), ("twin", "1080x1920", SPEC, ARGS)]`

## Line 66

````python
# ---------------------------------------------------------------- drawing of this short
````

Before: `def line_of(d) -> list[str]:`

## Line 70

````python
"""The frame's telemetry, shortened to what the voice speaks of, as JSON lines."""
````

Before: `sub = d.get("sub", {})`

## Line 80

````python
"""The telemetry line of this very frame, and a thread from its "p" to the subject."""
````

Before: `import cut`

## Line 97

````python
# From the "p" of the line to where the subject is drawn.
````

Before: `px = x0 + 24 + draw.textlength(' "sub": {"id": %d, "p": ' % sub["id"], font=mono)`

## Line 105

````python
"""Both takes' telemetry line count, and that they match."""
````

Before: `import cut`
