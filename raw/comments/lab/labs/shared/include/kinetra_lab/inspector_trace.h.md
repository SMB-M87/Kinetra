# Comments of labs/shared/include/kinetra_lab/inspector_trace.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/inspector_trace.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The whole of `value` as a `Number` (number_argument), for the values of `--inspect`,
````

Before: `template <typename Number> Number inspector_argument(std::string_view value) {`

## Line 17

````cpp
/// `--ticks` and `--seed`; the error names the value.
````

Before: `template <typename Number> Number inspector_argument(std::string_view value) {`

## Line 22

````cpp
/// Write one JSON record for the completed tick. A missing snapshot writes null groups
````

Before: `inline void write_inspector_tick(std::ostream &output, std::uint64_t tick, std::string_view id,`

## Line 23

````cpp
/// for a requested agent that is absent at this tick. While a system of the tick is off
````

Before: `inline void write_inspector_tick(std::ostream &output, std::uint64_t tick, std::string_view id,`

## Line 24

````cpp
/// (kinetra::systems_off), the record also holds `"systems off"`, the labels of those
````

Before: `inline void write_inspector_tick(std::ostream &output, std::uint64_t tick, std::string_view id,`

## Line 25

````cpp
/// systems in tick order; a record of a run with every system on has no such field.
````

Before: `inline void write_inspector_tick(std::ostream &output, std::uint64_t tick, std::string_view id,`

## Line 45

````cpp
// namespace kinetra_lab
````
