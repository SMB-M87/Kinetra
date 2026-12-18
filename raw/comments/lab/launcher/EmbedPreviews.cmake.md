# Comments of launcher/EmbedPreviews.cmake

Raw material, not published: the comments removed from `launcher/EmbedPreviews.cmake` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cmake
# Embeds the launcher's stills, the PNG files of capture_stills.sh in `input_dir`, as bytes in
````

Before: `file(GLOB stills LIST_DIRECTORIES false "${input_dir}/*.png")`

## Line 2

````cmake
# the header `output`, so the launcher needs no asset lookup at runtime; launcher/src/stills.cpp
````

Before: `file(GLOB stills LIST_DIRECTORIES false "${input_dir}/*.png")`

## Line 3

````cmake
# decodes each on first use. A still's name is its file name without `.png`.
````

Before: `file(GLOB stills LIST_DIRECTORIES false "${input_dir}/*.png")`

## Line 19

````cmake
# Lines of eight bytes.
````

Before: `string(REGEX REPLACE "((0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,)(0x..,))" "\\1\n" bytes "${bytes}")`
