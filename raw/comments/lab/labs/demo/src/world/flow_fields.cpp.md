# Comments of labs/demo/src/world/flow_fields.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/flow_fields.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 41

````cpp
// A kept field keeps its group: every traveller without a field whose goal lies within the
````

Before: `std::vector<Field> kept;`

## Line 42

````cpp
// radius of its anchor, so a field lasts while its crowd arrives and is not built again at
````

Before: `std::vector<Field> kept;`

## Line 43

````cpp
// each arrival. It goes when no traveller is left in its group.
````

Before: `std::vector<Field> kept;`

## Line 56

````cpp
// New groups form around anchors (settled with the coordinator on 2026-12-05): the first
````

Before: `std::size_t built = 0;`

## Line 57

````cpp
// traveller, in the agents' order, without a field anchors one, which takes every later
````

Before: `std::size_t built = 0;`

## Line 58

````cpp
// traveller without a field whose goal lies within the radius of the anchor's goal; a group
````

Before: `std::size_t built = 0;`

## Line 59

````cpp
// of at least `agents` gets a field.
````

Before: `std::size_t built = 0;`

## Line 74

````cpp
// One cell around each grid point of the navigation, covering its area; a cell is
````

Before: `origin_ = grid.origin;`

## Line 75

````cpp
// blocked where the clearance envelope covers its point.
````

Before: `origin_ = grid.origin;`

## Line 85

````cpp
// The field ends at the edge of the group: the radius beyond its farthest goal.
````

Before: `float reach = radius;`

## Line 92

````cpp
// The field marches from every goal of the group (kinetra::DistanceField of several
````

Before: `std::vector<kinetra::Vec2> local;`

## Line 93

````cpp
// goals), which measured better than from the anchor alone (#247, step 11).
````

Before: `std::vector<kinetra::Vec2> local;`

## Line 112

````cpp
// namespace demo
````
