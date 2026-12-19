# Comments of labs/evo/src/random_state.h

Raw material, not published: the comments removed from `labs/evo/src/random_state.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The state of a std::mt19937 as text that every standard library reads back.
````

Before: `#include <array>`

## Line 3

````cpp
//
````

Before: `#include <array>`

## Line 4

````cpp
// The C++ standard prescribes the engine's text as its last 624 words, oldest first; libc++
````

Before: `#include <array>`

## Line 5

````cpp
// writes that. libstdc++ writes the 624 words of its current batch and then its position in
````

Before: `#include <array>`

## Line 6

````cpp
// it, 625 numbers, which libc++ cannot read and which libstdc++ needs. These functions write
````

Before: `#include <array>`

## Line 7

````cpp
// the standard's form on both and read either form on both, so a stored world is the same
````

Before: `#include <array>`

## Line 8

````cpp
// file, and goes on the same way, whichever library wrote it or reads it.
````

Before: `#include <array>`

## Line 18

````cpp
/// The words of the standard's text: the last 624 words of `engine`, oldest first.
````

Before: `using Words = std::array<std::uint32_t, std::mt19937::state_size>;`

## Line 21

````cpp
/// The standard's words of `engine`, whichever library holds it.
````

Before: `Words words_of(const std::mt19937 &engine);`

## Line 23

````cpp
/// The standard's text of `engine`: its words with a space between each.
````

Before: `std::string text_of(const std::mt19937 &engine);`

## Line 25

````cpp
/// The engine `text` describes: the standard's 624 words, or libstdc++'s 625 numbers. Empty
````

Before: `std::optional<std::mt19937> engine_of(std::string_view text);`

## Line 26

````cpp
/// for anything else.
````

Before: `std::optional<std::mt19937> engine_of(std::string_view text);`

## Line 29

````cpp
// namespace evo::random_state
````
