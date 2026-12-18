# Comments of labs/shared/include/kinetra_lab/arguments.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/arguments.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// Numbers from the command line, read the same way by every Lab executable. Headless and
````

Before: `namespace kinetra_lab {`

## Line 11

````cpp
/// without Kinetra: only the standard library.
````

Before: `namespace kinetra_lab {`

## Line 14

````cpp
/// The whole of `text` as a `Number` in [`minimum`, `maximum`], read without a locale.
````

Before: `template <typename Number>`

## Line 15

````cpp
///
````

Before: `template <typename Number>`

## Line 16

````cpp
/// Stricter than std::stoi and std::stoull: no space or plus sign before the number, nothing
````

Before: `template <typename Number>`

## Line 17

````cpp
/// after it, no minus sign for an unsigned type, and a value the type cannot hold is refused
````

Before: `template <typename Number>`

## Line 18

````cpp
/// instead of wrapped. Throws std::invalid_argument(`message`) for every other text, so a
````

Before: `template <typename Number>`

## Line 19

````cpp
/// program reports its own words for whatever was typed.
````

Before: `template <typename Number>`

## Line 32

````cpp
// namespace kinetra_lab
````
