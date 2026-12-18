# Comments of include/kinetra/view/modal_pause.h

Raw material, not published: the comments removed from `include/kinetra/view/modal_pause.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 5

````cpp
/// Pauses an application while a modal panel is open, and restores the pause state it had
````

Before: `class ModalPause {`

## Line 6

````cpp
/// when the panel opened.
````

Before: `class ModalPause {`

## Line 7

````cpp
///
````

Before: `class ModalPause {`

## Line 8

````cpp
/// Call update() once per frame, after the panel's own update, with the panel's visibility
````

Before: `class ModalPause {`

## Line 9

````cpp
/// and the current pause state, and apply the returned state. While the panel is open the
````

Before: `class ModalPause {`

## Line 10

````cpp
/// application cannot unpause, so no simulated time passes behind the panel. Headless: it
````

Before: `class ModalPause {`

## Line 11

````cpp
/// knows no panel, only whether one is open.
````

Before: `class ModalPause {`

## Line 14

````cpp
/// Returns the pause state to apply this frame.
````

Before: `bool update(bool open, bool paused) {`

## Line 29

````cpp
// namespace kinetra
````
