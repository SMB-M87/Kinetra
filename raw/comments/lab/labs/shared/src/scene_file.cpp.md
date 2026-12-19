# Comments of labs/shared/src/scene_file.cpp

Raw material, not published: the comments removed from `labs/shared/src/scene_file.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// `name` as one token of a JSON pointer: `~` as `~0` and `/` as `~1` (RFC 6901).
````

Before: `std::string pointer_token(std::string_view name) {`

## Line 29

````cpp
/// Whether `value` is finite and has no fraction: a JSON number a person meant as a whole one.
````

Before: `bool whole(double value) {`

## Line 31

````cpp
// Every double from 2^53 up is whole; below, casting to an integer drops only a fraction.
````

Before: `constexpr double every_one_whole = 9007199254740992.0;`

## Line 38

````cpp
/// A bound as a person reads it: whole numbers without a fraction, others in their shortest form.
````

Before: `std::string shown(double value) {`

## Line 45

````cpp
/// What a value of the file is, for a message: `a string`, `an object`, …
````

Before: `std::string kind_of(const nlohmann::json &value) {`

## Line 54

````cpp
/// The message of a JSON library error, without its `[json.exception.…]` tag and with a parse
````

Before: `std::string parse_message(const std::exception &error) {`

## Line 55

````cpp
/// error's position first: `line 3, column 8: syntax error …`.
````

Before: `std::string parse_message(const std::exception &error) {`

## Line 66

````cpp
/// The version a scene file names, when it is a whole number; versions past int64 read as its
````

Before: `std::optional<std::int64_t> version_of(const nlohmann::json &version) {`

## Line 67

````cpp
/// largest value, newer than any build.
````

Before: `std::optional<std::int64_t> version_of(const nlohmann::json &version) {`

## Line 81

````cpp
// namespace
````

Before: `std::string describe(const SceneProblem &problem) {`

## Line 125

````cpp
// Compared as a double: exact for every int, and a value past int64 is still above `high`.
````

Before: `const auto value = value_->get<double>();`

## Line 339

````cpp
// A newer build's file may hold fields this build does not know: only its version is reported.
````

Before: `if (*version > current) {`

## Line 453

````cpp
// namespace kinetra_lab
````
