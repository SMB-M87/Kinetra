# Comments of tools/alert_mirror.py

Raw material, not published: the comments removed from `tools/alert_mirror.py` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 53

````python
"""GitHub refused a call."""
````

Before: `class GitHub:`

## Line 57

````python
"""REST with one token. ``get`` answers None for a 404."""
````

Before: `def __init__(self, token: str) -> None:`

## Line 84

````python
"""Every page of a list."""
````

Before: `items: list = []`

## Line 137

````python
"""A short hash of what the body shows of the alert, so a run knows the alert moved without
    comparing the whole body, which sessions and the user may edit."""
````

Before: `rule = alert.get("rule", {})`

## Line 158

````python
"""The open milestone with the lowest vX.Y.Z title: the version in the making."""
````

Before: `versions = []`

## Line 168

````python
"""The comment and state_reason for an issue whose alert is no longer open."""
````

Before: `if alert is None:`

## Line 183

````python
"""Makes the issues match the alerts. Returns the number of writes (made or, dry, planned)."""
````

Before: `alerts = []`
