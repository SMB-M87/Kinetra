# Comments of tools/evo_observe/night.py

Raw material, not published: the comments removed from `tools/evo_observe/night.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 32

````python
# Seconds at nightfall and at dawn.
````

Before: `falls: float`

## Line 35

````python
# Whether a fire burned at nightfall, the hunters that came, the grazers living then and at
````

Before: `fire: bool = False`

## Line 36

````python
# dawn, and the grazers born and caught in between.
````

Before: `fire: bool = False`

## Line 45

````python
"""The hunters' share of every grazer that lived that night, those born in it too."""
````

Before: `lived = self.at_dusk + self.born`

## Line 58

````python
"""The nights of a run of `seconds`: (nightfall, dawn) for each night that fell in it."""
````

Before: `if not run.get("night"):`

## Line 81

````python
# The line as it stands once every tick before `seconds` is whole.
````

Before: `living = 0`
