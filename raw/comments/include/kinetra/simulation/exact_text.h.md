# Comments of include/kinetra/simulation/exact_text.h

Raw material, not published: the comments removed from `include/kinetra/simulation/exact_text.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Numbers as text that reads back to the same bits, for a stored state such as a snapshot
````

Before: `namespace kinetra {`

## Line 13

````cpp
/// (snapshot.h): a float or double as the hexadecimal digits of its bits, so it reads back
````

Before: `namespace kinetra {`

## Line 14

````cpp
/// exactly on every platform, a whole number in decimal, a truth value as 0 or 1. A signaling
````

Before: `namespace kinetra {`

## Line 15

````cpp
/// NaN may come back quiet on a platform that quiets it when a float passes through a value,
````

Before: `namespace kinetra {`

## Line 16

````cpp
/// as WebAssembly may.
````

Before: `namespace kinetra {`

## Line 19

````cpp
/// `bits` as 16 lowercase hexadecimal digits.
````

Before: `inline std::string hex_text(std::uint64_t bits) {`

## Line 26

````cpp
/// The 32 bits of `value`, as hex_text().
````

Before: `inline std::string float_text(float value) {`

## Line 30

````cpp
/// The 64 bits of `value`, as hex_text().
````

Before: `inline std::string double_text(double value) {`

## Line 34

````cpp
/// x and y as float_text(), a space between.
````

Before: `inline std::string point_text(kinetra::Vec2 point) {`

## Line 39

````cpp
/// The whole number `word` holds, in `base`, all of it. Throws std::runtime_error naming `what`
````

Before: `template <class Number> Number number_of(std::string_view word, std::string_view what, int base = 10) {`

## Line 40

````cpp
/// otherwise, out of range included.
````

Before: `template <class Number> Number number_of(std::string_view word, std::string_view what, int base = 10) {`

## Line 48

````cpp
/// The float float_text() wrote. Throws std::runtime_error naming `what` for anything else.
````

Before: `inline float float_of(std::string_view word, std::string_view what) {`

## Line 55

````cpp
/// The double double_text() wrote. Throws std::runtime_error naming `what` for anything else.
````

Before: `inline double double_of(std::string_view word, std::string_view what) {`

## Line 61

````cpp
/// Whether `word` is "1"; "0" is false. Throws std::runtime_error for anything else.
````

Before: `inline bool flag_of(std::string_view word) {`

## Line 67

````cpp
/// " 1" or " 0": a flag as a word after a space.
````

Before: `inline std::string flag_text(bool on) {`

## Line 72

````cpp
// namespace kinetra
````
