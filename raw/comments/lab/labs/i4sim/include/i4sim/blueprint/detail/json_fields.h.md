# Comments of labs/i4sim/include/i4sim/blueprint/detail/json_fields.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/blueprint/detail/json_fields.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// JSON field readers shared by the blueprint and scenario loaders. Private to
````

Before: `#include <cctype>`

## Line 3

````cpp
// kinetra_i4sim_logic. Every reader throws std::runtime_error with a short message;
````

Before: `#include <cctype>`

## Line 4

````cpp
// the loaders add the file path.
````

Before: `#include <cctype>`

## Line 17

````cpp
/// `s` in ASCII lower case; blueprint property names compare case-insensitively.
````

Before: `inline std::string lower(std::string s) {`

## Line 23

````cpp
/// Copy of `value` with every object key in lower case. Throws when two keys of one object
````

Before: `inline Json normalize(const Json &value) {`

## Line 24

````cpp
/// differ only in case. Any nesting depth: the copy keeps its own stack of values to visit,
````

Before: `inline Json normalize(const Json &value) {`

## Line 25

````cpp
/// as recursion overflowed the call stack on a file of a million nested arrays.
````

Before: `inline Json normalize(const Json &value) {`

## Line 28

````cpp
// Each source value with the slot its copy goes into. Slots stay in place: an object's
````

Before: `std::vector<std::pair<const Json *, Json *>> pending{{&value, &result}};`

## Line 29

````cpp
// keys and an array's size are complete before any of their children is copied.
````

Before: `std::vector<std::pair<const Json *, Json *>> pending{{&value, &result}};`

## Line 54

````cpp
/// A finite JSON number as float.
````

Before: `inline float number(const Json &v) {`

## Line 63

````cpp
/// An object with numbers `x` and `y`.
````

Before: `inline Vec2 vector(const Json &v) {`

## Line 67

````cpp
// namespace i4sim::json_fields
````
