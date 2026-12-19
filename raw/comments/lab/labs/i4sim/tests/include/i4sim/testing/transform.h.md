# Comments of labs/i4sim/tests/include/i4sim/testing/transform.h

Raw material, not published: the comments removed from `labs/i4sim/tests/include/i4sim/testing/transform.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The metamorphic transformations of an i4sim floor (#243, step 11): a quarter turn, a
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 3

````cpp
// translation and a relabeling of the movers. A transformed blueprint is the same factory seen
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 4

````cpp
// otherwise, so a correct simulation gives the transformed run: within a tolerance on a short
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 5

````cpp
// scenario, in distribution on a long run (design D13,
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 6

````cpp
// https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-03-optimization-test-foundation#metamorphic-tests).
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 7

````cpp
// The metamorphic suite and i4sim's adapter for kinetra_bench share these.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 16

````cpp
/// How a floor is transformed, applied in this order: turned, then moved, then its movers
````

Before: `struct FloorTransform {`

## Line 17

````cpp
/// relabeled. The default changes nothing.
````

Before: `struct FloorTransform {`

## Line 19

````cpp
/// Quarter turns clockwise as the floor is drawn (Y down), 0 to 3: a point (x, y) of a W by H
````

Before: `int quarter_turns{};`

## Line 20

````cpp
/// floor goes to (H - y, x) of an H by W floor. An odd count needs square movers, since a
````

Before: `int quarter_turns{};`

## Line 21

````cpp
/// mover model's footprint does not turn, and a floor and cell that swap their sides.
````

Before: `int quarter_turns{};`

## Line 23

````cpp
/// Millimeters the floor moves by in the world, at least zero and a whole number of cells on
````

Before: `Vec2 offset{};`

## Line 24

````cpp
/// each axis (of the turned floor), so that its route grid lies on the world's. It moves the
````

Before: `Vec2 offset{};`

## Line 25

````cpp
/// floor's origin (`Blueprint::origin`), not its coordinates: i4sim simulates in floor
````

Before: `Vec2 offset{};`

## Line 26

````cpp
/// coordinates, so a moved floor runs bit for bit as the unmoved one (#381).
````

Before: `Vec2 offset{};`

## Line 28

````cpp
/// The movers' new order: `order[i]` is the index in the original blueprint of the mover
````

Before: `std::vector<std::size_t> order;`

## Line 29

````cpp
/// at index i of the transformed one; empty for the original order. Indices decide ties
````

Before: `std::vector<std::size_t> order;`

## Line 30

````cpp
/// and priorities, so a relabeled floor is the same factory with other tie-breaks.
````

Before: `std::vector<std::size_t> order;`

## Line 33

````cpp
/// Whether this transform changes nothing.
````

Before: `bool identity() const { return quarter_turns == 0 && offset == Vec2{} && order.empty(); }`

## Line 37

````cpp
/// `blueprint` transformed by `transform`: floor, cells, movers, producers and their
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform);`

## Line 38

````cpp
/// processing places, and zones. Ids and models stay with their unit. Throws
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform);`

## Line 39

````cpp
/// std::invalid_argument when the transform does not apply: quarter turns outside 0 to 3, an
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform);`

## Line 40

````cpp
/// odd count with a mover model whose footprint is not square or a floor that is not a whole
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform);`

## Line 41

````cpp
/// number of cells, an offset that is negative, not finite or no whole number of cells, or an
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform);`

## Line 42

````cpp
/// order that is not a permutation of the movers.
````

Before: `Blueprint transformed(const Blueprint &blueprint, const FloorTransform &transform);`

## Line 45

````cpp
/// Where the point `point` of a floor of size `dimension` lies after `transform`, in the
````

Before: `Vec2 transformed_point(Vec2 point, Vec2 dimension, const FloorTransform &transform);`

## Line 46

````cpp
/// transformed floor's coordinates, in millimeters; for a mover's center or a goal. Neither the
````

Before: `Vec2 transformed_point(Vec2 point, Vec2 dimension, const FloorTransform &transform);`

## Line 47

````cpp
/// order nor a move changes the point: a move changes only the floor's origin.
````

Before: `Vec2 transformed_point(Vec2 point, Vec2 dimension, const FloorTransform &transform);`

## Line 50

````cpp
/// The order that reverses `movers` movers.
````

Before: `std::vector<std::size_t> reversed_order(std::size_t movers);`

## Line 53

````cpp
/// An order of `movers` movers drawn from `seed`, the same on every machine.
````

Before: `std::vector<std::size_t> shuffled_order(std::size_t movers, std::uint32_t seed);`

## Line 56

````cpp
/// The transform of a variant's `transform` object, as an experiment file writes it:
````

Before: `struct VariantTransform {`

## Line 57

````cpp
/// `rotate` (degrees: 0, 90, 180 or 270), `translate` (`{"x": mm, "y": mm}`) and `relabel`
````

Before: `struct VariantTransform {`

## Line 58

````cpp
/// (`"none"`, `"reverse"`, or `"shuffle"`, an order drawn from the run's seed). `relabel` is
````

Before: `struct VariantTransform {`

## Line 59

````cpp
/// returned apart, since a shuffle needs the floor and the seed; `context` names the object
````

Before: `struct VariantTransform {`

## Line 60

````cpp
/// in an error. Throws std::runtime_error naming an unknown property or an invalid value.
````

Before: `struct VariantTransform {`

## Line 67

````cpp
/// Whether the transform changes nothing.
````

Before: `bool identity() const { return quarter_turns == 0 && offset == Vec2{} && relabel == Relabel::none; }`

## Line 69

````cpp
/// The floor transform of a run of `movers` movers with `seed`.
````

Before: `FloorTransform floor(std::size_t movers, std::uint32_t seed) const;`

## Line 74

````cpp
/// A variant's JSON object split into its motion settings, everything but `transform`,
````

Before: `struct VariantParts {`

## Line 75

````cpp
/// `numerics` and `geometry`, its `transform` object, its `numerics` object and its `geometry`
````

Before: `struct VariantParts {`

## Line 76

````cpp
/// object, `{}` without one, all as JSON text. Text that is no JSON object is returned as the
````

Before: `struct VariantParts {`

## Line 77

````cpp
/// motion settings, for parse_motion_settings() to refuse.
````

Before: `struct VariantParts {`

## Line 82

````cpp
// namespace i4sim::test
````
