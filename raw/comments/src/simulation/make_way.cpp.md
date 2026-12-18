# Comments of src/simulation/make_way.cpp

Raw material, not published: the comments removed from `src/simulation/make_way.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 35

````cpp
// namespace
````

Before: `void MakeWay::finish(MakeWayWorld &world, Trip &trip, std::size_t blocker, MakeWayEnd outcome) {`

## Line 96

````cpp
// An expired or invalidated request cannot keep home reserved for the
````

Before: `const bool can_return = !protects || cancelled || trip.route_invalidated || now >= trip.deadline ||`

## Line 97

````cpp
// beneficiary forever. The route planner still checks its current footprint.
````

Before: `const bool can_return = !protects || cancelled || trip.route_invalidated || now >= trip.deadline ||`

## Line 187

````cpp
// namespace kinetra
````
