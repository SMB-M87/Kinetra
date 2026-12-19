# Comments of tools/capture/shorts/shorts_version.py

Raw material, not published: the comments removed from `tools/capture/shorts/shorts_version.py` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````python
"""The version whose shorts are made. film.sh sets KINETRA_SHORTS_VERSION, such as v0.2.0, and
that version's folder, v0_2_0, holds its catalog.py and its shortNN.py; importing this module
puts the folder first on the import path, so `import catalog` and `short01` are that version's.
"""
````

Before: `import importlib`

## Line 19

````python
"""The module of the version's short NUMBER (shortNN.py)."""
````

Before: `if not (FOLDER / f"short{number}.py").is_file():`
