# Comments of labs/dotio/src/difficulty.cpp

Raw material, not published: the comments removed from `labs/dotio/src/difficulty.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Upper limit of a value that has none.
````

Before: `constexpr float unbounded = std::numeric_limits<float>::infinity();`

## Line 15

````cpp
/// Throws unless `value` is finite and lies in [minimum, maximum]; `name` goes in the message.
````

Before: `void require_range(float value, float minimum, float maximum, std::string_view name) {`

## Line 26

````cpp
/// Throws unless `value` is at least `minimum`; `name` goes in the message.
````

Before: `void require_at_least(int value, int minimum, std::string_view name) {`

## Line 34

````cpp
// namespace
````

Before: `void validate(const DifficultySettings &settings) {`

## Line 43

````cpp
// The only value with an open limit: aiming divides by the speed, so zero is out too.
````

Before: `if (!std::isfinite(settings.projectile_speed) || settings.projectile_speed <= 0)`

## Line 66

````cpp
// namespace dotio
````
