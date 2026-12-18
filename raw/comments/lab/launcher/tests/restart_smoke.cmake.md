# Comments of launcher/tests/restart_smoke.cmake

Raw material, not published: the comments removed from `launcher/tests/restart_smoke.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Runs the launcher twice over one data folder (`--data DIR`), as a person who closes it and
````

Before: `file(REMOVE_RECURSE "${DATA_DIR}")`

## Line 2

````cmake
# opens it again: the first run starts Dotio at HARD, the second without `--difficulty`. Fails
````

Before: `file(REMOVE_RECURSE "${DATA_DIR}")`

## Line 3

````cmake
# unless both draw their frames, the first leaves Dotio's last difficulty in the folder, and the
````

Before: `file(REMOVE_RECURSE "${DATA_DIR}")`

## Line 4

````cmake
# second reads it back without setting it aside (SMB-M87/Kinetra-Lab#475, step 4). That CALM MODE
````

Before: `file(REMOVE_RECURSE "${DATA_DIR}")`

## Line 5

````cmake
# and SOUND survive a restart is checked through the same files by kinetra_menu's restart case.
````

Before: `file(REMOVE_RECURSE "${DATA_DIR}")`
