# Comments of include/kinetra/simulation/fingerprint.h

Raw material, not published: the comments removed from `include/kinetra/simulation/fingerprint.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// A 64-bit FNV-1a hash over the exact bits of the values added, in order: one number that
````

Before: `class Fingerprint {`

## Line 16

````cpp
/// stands for a state, so two runs that should be equal are compared tick by tick without
````

Before: `class Fingerprint {`

## Line 17

````cpp
/// storing either state.
````

Before: `class Fingerprint {`

## Line 18

````cpp
///
````

Before: `class Fingerprint {`

## Line 19

````cpp
/// Any change in arithmetic or in the order of updates changes the value; `-0.0f` and `0.0f`
````

Before: `class Fingerprint {`

## Line 20

````cpp
/// hash differently on purpose. Every value is added as eight bytes, low byte first, so the
````

Before: `class Fingerprint {`

## Line 21

````cpp
/// value is the same on every platform: a whole number as its value converted to
````

Before: `class Fingerprint {`

## Line 22

````cpp
/// std::uint64_t (a negative one as two's complement), a float as its 32 bits, a double as
````

Before: `class Fingerprint {`

## Line 23

````cpp
/// its 64 bits and a truth value as 0 or 1. Not a cryptographic hash: two states can share a
````

Before: `class Fingerprint {`

## Line 24

````cpp
/// value, rarely.
````

Before: `class Fingerprint {`

## Line 27

````cpp
/// Adds `value`'s eight bytes, low byte first.
````

Before: `constexpr void add(std::uint64_t value) {`

## Line 34

````cpp
/// Adds a whole number or a truth value of any other type, converted to std::uint64_t.
````

Before: `template <std::integral Integer>`

## Line 40

````cpp
/// Adds the 32 bits of `value`.
````

Before: `constexpr void add(float value) { add(std::uint64_t{std::bit_cast<std::uint32_t>(value)}); }`

## Line 42

````cpp
/// Adds the 64 bits of `value`.
````

Before: `constexpr void add(double value) { add(std::bit_cast<std::uint64_t>(value)); }`

## Line 44

````cpp
/// Adds x, then y.
````

Before: `constexpr void add(Vec2 value) {`

## Line 49

````cpp
/// Adds the length of `text`, then each of its bytes: "ab" then "c" differs from "a" then
````

Before: `constexpr void add(std::string_view text) {`

## Line 50

````cpp
/// "bc".
````

Before: `constexpr void add(std::string_view text) {`

## Line 57

````cpp
/// The hash of everything added so far; the FNV-1a offset basis when nothing was.
````

Before: `constexpr std::uint64_t value() const { return hash_; }`

## Line 65

````cpp
/// A state that hashes itself: `fingerprint()` returns one number for everything that decides
````

Before: `template <class T>`

## Line 66

````cpp
/// how it goes on, typically built with a Fingerprint. Equal states give equal numbers; a
````

Before: `template <class T>`

## Line 67

````cpp
/// state that a store and restore keeps gives the same number after it.
````

Before: `template <class T>`

## Line 73

````cpp
/// The first index at which two runs' fingerprints, one per tick, differ: where they part.
````

Before: `inline std::optional<std::size_t> first_difference(std::span<const std::uint64_t> one,`

## Line 74

````cpp
/// When one run is a prefix of the other, the length of the shorter; std::nullopt when both
````

Before: `inline std::optional<std::size_t> first_difference(std::span<const std::uint64_t> one,`

## Line 75

````cpp
/// are equal, in length too.
````

Before: `inline std::optional<std::size_t> first_difference(std::span<const std::uint64_t> one,`

## Line 87

````cpp
// namespace kinetra
````
