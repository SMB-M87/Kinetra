# Comments of labs/shared/tests/control_session.py

Raw material, not published: the comments removed from `labs/shared/tests/control_session.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 36

````python
# Reads every line, so a program that logs to stderr never blocks on a full pipe.
````

Before: `for line in process.stderr:`
