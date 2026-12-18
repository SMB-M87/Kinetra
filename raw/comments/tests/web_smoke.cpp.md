# Comments of tests/web_smoke.cpp

Raw material, not published: the comments removed from `tests/web_smoke.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The browser smoke test of the web build (tools/web_smoke.mjs runs it in headless Chromium).
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 2

````cpp
// The Runtime lives on main's stack, as in an application: on the web run_session() and
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 3

````cpp
// run_launcher() never return, and the browser calls each frame after main was left.
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 4

````cpp
// The page passes `--launcher` to run through run_launcher() instead of run_session(), and
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 5

````cpp
// `--touch` for the touch page: on-screen controls whose every change it prints with the time
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 6

````cpp
// of the frame, so the runner can touch it with two fingers and time each touch.
````

Before: `#include <kinetra/runtime/audio.h>`

## Line 29

````cpp
/// Clears every frame to `background`, checks one read-back pixel in frame `checked_frame`,
````

Before: `class SmokeSession final : public Session {`

## Line 30

````cpp
/// prints the outcome, and asks to exit.
````

Before: `class SmokeSession final : public Session {`

## Line 39

````cpp
// The frame whose request() ends the loop: the host draws it no more.
````

Before: `if (done_ && !exit_seen_) {`

## Line 46

````cpp
// Before any gesture, as a game's first sound: the page resumes the browser's
````

Before: `if (frames_ == 0)`

## Line 47

````cpp
// suspended AudioContext on the first tap or key (tools/web_smoke.mjs checks it).
````

Before: `if (frames_ == 0)`

## Line 59

````cpp
// 0.2, 0.6 and 0.9 of 255, with one step of rounding either way.
````

Before: `const auto near = [](int value, int expected) {`

## Line 86

````cpp
/// A move stick (bottom left) and a PLACE button (bottom right). Prints where they are once,
````

Before: `class TouchSession final : public Session {`

## Line 87

````cpp
/// then one line for each frame in which touch changed something:
````

Before: `class TouchSession final : public Session {`

## Line 88

````cpp
///   kinetra-web-smoke: touch <ms> fingers <n> move <x> <y> place <0|1> tap <x> <y>|none
````

Before: `class TouchSession final : public Session {`

## Line 89

````cpp
/// with <ms> the frame's time on the page's performance.now() clock.
````

Before: `class TouchSession final : public Session {`

## Line 133

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 154

````cpp
// Reached on Linux and Windows only.
````

Before: `std::printf("kinetra-web-smoke: returned after %d frames\n", frames);`
