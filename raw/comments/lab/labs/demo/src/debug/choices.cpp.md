# Comments of labs/demo/src/debug/choices.cpp

Raw material, not published: the comments removed from `labs/demo/src/debug/choices.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cpp
// The ghost camera is a debug view; leaving debug mode returns the camera to the player.
````

Before: `if (!debug_mode)`

## Line 19

````cpp
// The ZOOM row's steps are taken even outside debug mode, so none is left over for the
````

Before: `commands.zoom_steps = (debug_mode && !pointer_captured ? wheel : 0) + zoom.take_steps();`

## Line 20

````cpp
// frame that switches it on.
````

Before: `commands.zoom_steps = (debug_mode && !pointer_captured ? wheel : 0) + zoom.take_steps();`

## Line 34

````cpp
// namespace demo
````
