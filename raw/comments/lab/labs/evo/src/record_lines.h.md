# Comments of labs/evo/src/record_lines.h

Raw material, not published: the comments removed from `labs/evo/src/record_lines.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The lines of the lab's text records, a stored generation (archive.cpp), a school's record
````

Before: `#include <bit>`

## Line 3

````cpp
// (graduates.cpp) and a stored world (world_state.cpp): a key word and its values, read
````

Before: `#include <bit>`

## Line 4

````cpp
// strictly, and floats as the digits of their bits. `kind` names the record in the message
````

Before: `#include <bit>`

## Line 5

````cpp
// of a refusal.
````

Before: `#include <bit>`

## Line 23

````cpp
/// The next word of `line` as a whole number of at most `most`.
````

Before: `inline std::uint64_t number(std::istringstream &line, std::string_view kind, const std::string &what,`

## Line 35

````cpp
/// Writes `value` as the eight hexadecimal digits of its bits, so it reads back bit for bit
````

Before: `inline void put_float(std::ostream &out, float value) {`

## Line 36

````cpp
/// on every platform.
````

Before: `inline void put_float(std::ostream &out, float value) {`

## Line 44

````cpp
/// The float put_float() wrote as `text`; refuses other text and a value that is not finite.
````

Before: `inline float float_of(std::string_view text, std::string_view kind, const std::string &what) {`

## Line 56

````cpp
/// The next line of `in`, which must start with the word `key`, without that word.
````

Before: `inline std::istringstream keyed_line(std::istream &in, std::string_view kind, std::string_view key) {`

## Line 68

````cpp
// namespace evo::record
````
