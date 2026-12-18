# Comments of src/simulation/progress_windows.cpp

Raw material, not published: the comments removed from `src/simulation/progress_windows.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// A time within this many windows of a boundary counts as on it. `tick / rate` rounds to the
````

Before: `constexpr double boundary_tolerance = 1e-9;`

## Line 9

````cpp
/// nearest double, and dividing it by the window can land a hair below a whole number (0.3 /
````

Before: `constexpr double boundary_tolerance = 1e-9;`

## Line 10

````cpp
/// 0.1 is 2.9999999999999996), which would move the boundary to the next tick. Far below one
````

Before: `constexpr double boundary_tolerance = 1e-9;`

## Line 11

````cpp
/// tick at any rate a simulation runs, and far above the rounding of a run of 10^6 windows.
````

Before: `constexpr double boundary_tolerance = 1e-9;`

## Line 13

````cpp
// namespace
````

Before: `ProgressWindows::ProgressWindows(const ProgressWindowSettings &settings) : settings_(settings) {`

## Line 32

````cpp
// The first observation opens a window only at its start; before that, every agent's
````

Before: `const bool boundary = window_ ? window != *window_ : at_start(now, window);`

## Line 33

````cpp
// window was already open when its observation began.
````

Before: `const bool boundary = window_ ? window != *window_ : at_start(now, window);`

## Line 82

````cpp
// The close reads only the position: the motion up to it happened under the window's
````

Before: `if (track.holds && distance(sample.position, track.start) <= settings_.distance) {`

## Line 83

````cpp
// conditions, and what the agent expects from now on belongs to the next window.
````

Before: `if (track.holds && distance(sample.position, track.start) <= settings_.distance) {`

## Line 95

````cpp
// namespace kinetra
````
