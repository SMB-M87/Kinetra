# Comments of tools/bench/build_info.cmake

Raw material, not published: the comments removed from `tools/bench/build_info.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Writes OUTPUT, a header with the commits of Lab (SOURCE_DIR) and Kinetra (its external/Kinetra)
````

Before: `function(commit_of dir variable)`

## Line 2

````cmake
# the build comes from, for run.json. Run at every build; the file is rewritten only when a commit
````

Before: `function(commit_of dir variable)`

## Line 3

````cmake
# changed, so only kinetra_bench's main.cpp recompiles then. Without Git, or outside a checkout,
````

Before: `function(commit_of dir variable)`

## Line 4

````cmake
# a commit is `unknown`; local changes add `-dirty`.
````

Before: `function(commit_of dir variable)`
