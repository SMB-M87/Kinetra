# Comments of labs/i4sim/src/simulation/snapshot.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/snapshot.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The simulation's fingerprint, its stored state and its snapshot (SMB-M87/Kinetra#426).
````

Before: `#include "i4sim/simulation/snapshot.h"`

## Line 35

````cpp
/// The first line of a stored state, with its version.
````

Before: `constexpr std::string_view state_heading = "i4sim-state 1";`

## Line 38

````cpp
/// The line of `motion`: `motion` and every field of MotionSettings, in declaration order. A
````

Before: `std::string motion_line(const MotionSettings &motion) {`

## Line 39

````cpp
/// new field of MotionSettings, NumericsSettings or GeometrySettings joins it and motion_of(),
````

Before: `std::string motion_line(const MotionSettings &motion) {`

## Line 40

````cpp
/// and the state's version goes up.
````

Before: `std::string motion_line(const MotionSettings &motion) {`

## Line 54

````cpp
/// Text as its length in bytes, a space and the bytes, so it may hold anything.
````

Before: `std::string text_of(std::string_view text) {`

## Line 59

````cpp
/// Reads the words and texts of a stored blueprint, line by line.
````

Before: `class Reader {`

## Line 64

````cpp
/// The next line, split into words; throws at the end of the stream.
````

Before: `const std::vector<std::string_view> &line(std::string_view expected_first = {}) {`

## Line 86

````cpp
/// The words of the last line, checked to be `count`.
````

Before: `const std::vector<std::string_view> &words(std::size_t count) const {`

## Line 92

````cpp
/// A text written by text_of() after `key`, on its own line.
````

Before: `std::string text(std::string_view key) {`

## Line 105

````cpp
// A text may hold line breaks: read on until it has its length.
````

Before: `while (text.size() < size) {`

## Line 152

````cpp
/// Each list is at most this long: the blueprint files' own limit.
````

Before: `constexpr std::size_t most_units = 10000;`

## Line 234

````cpp
// namespace
````

Before: `std::uint64_t Simulation::fingerprint() const {`

## Line 295

````cpp
// The settings as configure_motion() leaves them; the state below holds what it changes.
````

Before: `auto &s = simulation;`

## Line 344

````cpp
// namespace i4sim
````
