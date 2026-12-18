# Comments of labs/evo/include/evo/presentation/recording.h

Raw material, not published: the comments removed from `labs/evo/include/evo/presentation/recording.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// How a run is filmed.
````

Before: `struct Recording {`

## Line 14

````cpp
/// Simulated seconds to film, positive.
````

Before: `double seconds{120};`

## Line 16

````cpp
/// Simulated seconds per second of film, 1 to 1000: 4 shows a minute in fifteen seconds.
````

Before: `int speed{4};`

## Line 18

````cpp
/// Frames per second of film, 1 to 100.
````

Before: `int frames_per_second{20};`

## Line 20

````cpp
/// The film's pixels are the window's divided by this, 1 to 8.
````

Before: `int shrink{2};`

## Line 22

````cpp
/// Keep a creature selected, so the film shows a brain at work: whenever none is, the
````

Before: `bool brain{};`

## Line 23

````cpp
/// one with the most children.
````

Before: `bool brain{};`

## Line 27

````cpp
/// Films `session` in `runtime`'s window as an animated GIF written to `out`: every frame
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 28

````cpp
/// advances the meadow by `speed / frames_per_second` simulated seconds, running every tick
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 29

````cpp
/// that makes due, draws it as the window shows it and adds the picture to the film. Stops
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 30

````cpp
/// early when the window is closed. Returns the frames written. Throws std::invalid_argument
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 31

````cpp
/// for a value outside the ranges of Recording.
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 32

````cpp
///
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 33

````cpp
/// The same session and recording give the same film on one machine; across machines the
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 34

````cpp
/// pixels are the graphics driver's.
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 38

````cpp
// namespace evo
````
