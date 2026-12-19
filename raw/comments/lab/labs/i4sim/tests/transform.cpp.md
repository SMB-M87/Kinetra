# Comments of labs/i4sim/tests/transform.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/transform.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Whether `length` is a whole number of `cell`s; the floors and offsets of the bundled
````

Before: `bool whole_cells(float length, float cell) {`

## Line 17

````cpp
/// blueprints are integers of millimeters, so the division is exact.
````

Before: `bool whole_cells(float length, float cell) {`

## Line 23

````cpp
/// The top-left corner of a box of size `size` with top-left corner `corner` on a floor of
````

Before: `Vec2 turned_corner(Vec2 corner, Vec2 size, float height) {`

## Line 24

````cpp
/// height `height`, after one quarter turn: the box's other corner on the Y axis becomes its
````

Before: `Vec2 turned_corner(Vec2 corner, Vec2 size, float height) {`

## Line 25

````cpp
/// new left edge.
````

Before: `Vec2 turned_corner(Vec2 corner, Vec2 size, float height) {`

## Line 38

````cpp
/// `blueprint` turned clockwise by one quarter turn.
````

Before: `Blueprint quarter_turn(Blueprint blueprint) {`

## Line 62

````cpp
/// The top-left corner of a box of size `size` with top-left corner `corner` on a floor of
````

Before: `Vec2 half_turned_corner(Vec2 corner, Vec2 size, Vec2 dimension) {`

## Line 63

````cpp
/// size `dimension`, after a half turn.
````

Before: `Vec2 half_turned_corner(Vec2 corner, Vec2 size, Vec2 dimension) {`

## Line 68

````cpp
/// `blueprint` turned by a half turn, which keeps every footprint's sides: any mover may turn so.
````

Before: `Blueprint half_turn(Blueprint blueprint) {`

## Line 84

````cpp
/// `blueprint` moved by `offset`: the floor keeps its coordinates, and its origin moves.
````

Before: `Blueprint moved(Blueprint blueprint, Vec2 offset) {`

## Line 90

````cpp
/// Throws unless `order` holds every index below `count` once.
````

Before: `void check_permutation(const std::vector<std::size_t> &order, std::size_t count) {`

## Line 101

````cpp
// namespace
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform) {`

## Line 110

````cpp
// A half turn at once, not two quarter turns: it rounds once, and needs no square movers.
````

Before: `if (transform.quarter_turns >= 2)`

## Line 135

````cpp
// A move changes the floor's origin, not its coordinates.
````

Before: `return point;`

## Line 148

````cpp
// Fisher-Yates with Kinetra's draw: std::shuffle may differ between standard libraries.
````

Before: `std::mt19937 random(seed ^ 0x52454C42u);`

## Line 207

````cpp
// Text that is no JSON object is left to parse_motion_settings(), which names its fault.
````

Before: `const auto object_or_null = nlohmann::json::parse(json, nullptr, false);`

## Line 228

````cpp
// namespace i4sim::test
````
