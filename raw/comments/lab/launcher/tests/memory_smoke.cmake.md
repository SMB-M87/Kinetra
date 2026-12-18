# Comments of launcher/tests/memory_smoke.cmake

Raw material, not published: the comments removed from `launcher/tests/memory_smoke.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs the launcher with `--data memory` under a fresh home folder, and fails unless it draws its
````

Before: `file(REMOVE_RECURSE "${HOME_DIR}")`

## Line 2

````cmake
# frames and makes no data folder there: a run that keeps nothing writes nothing into a person's
````

Before: `file(REMOVE_RECURSE "${HOME_DIR}")`

## Line 3

````cmake
# saved data (kinetra_lab::run_store). HOME, XDG_DATA_HOME and APPDATA all point into the folder,
````

Before: `file(REMOVE_RECURSE "${HOME_DIR}")`

## Line 4

````cmake
# so the data folder of every platform (kinetra_lab::data_folder) would be inside it. Only the
````

Before: `file(REMOVE_RECURSE "${HOME_DIR}")`

## Line 5

````cmake
# data folders are checked: a graphics driver may keep its own cache under HOME.
````

Before: `file(REMOVE_RECURSE "${HOME_DIR}")`
