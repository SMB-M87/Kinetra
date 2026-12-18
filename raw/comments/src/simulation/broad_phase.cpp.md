# Comments of src/simulation/broad_phase.cpp

Raw material, not published: the comments removed from `src/simulation/broad_phase.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
// Moves per box that the insertion sort of OverlapSweep may make before the order is sorted
````

Before: `constexpr std::size_t insertion_moves_per_box = 8;`

## Line 11

````cpp
// from scratch. Boxes that moved little since the last call need about none; boxes in a new
````

Before: `constexpr std::size_t insertion_moves_per_box = 8;`

## Line 12

````cpp
// arrangement would need a number that grows with the square of their count.
````

Before: `constexpr std::size_t insertion_moves_per_box = 8;`

## Line 14

````cpp
// namespace
````

Before: `Aabb BoundsCache::of(std::size_t id, const Body &body) {`

## Line 19

````cpp
// An unrotated box's axes are exactly (1, 0) and (-0, 1), so bounds() projects its half
````

Before: `if (body.angle == 0)`

## Line 20

````cpp
// extents onto X and Y unchanged: the box is its position plus and minus them, bit for
````

Before: `if (body.angle == 0)`

## Line 21

````cpp
// bit, and that costs less than finding it in the cache.
````

Before: `if (body.angle == 0)`

## Line 27

````cpp
// Compared by value, so a NaN never matches and is computed anew, as bounds() would. An
````

Before: `if (known.position != body.position || known.half_extents != body.half_extents ||`

## Line 28

````cpp
// entry that holds no box yet has angle zero, which no box that comes this far has, so
````

Before: `if (known.position != body.position || known.half_extents != body.half_extents ||`

## Line 29

````cpp
// it never matches either.
````

Before: `if (known.position != body.position || known.half_extents != body.half_extents ||`

## Line 41

````cpp
// The sweep needs the boxes in the order of their left edges. Every float but a NaN has
````

Before: `const bool ordered =`

## Line 42

````cpp
// its place in that order, so only a NaN left edge breaks it; every pair is tested then.
````

Before: `const bool ordered =`

## Line 43

````cpp
// Any other odd box is safe: the sweep tests a box against each later one that starts no
````

Before: `const bool ordered =`

## Line 44

````cpp
// later than the box's right edge, and Aabb::overlaps() demands exactly that of a pair,
````

Before: `const bool ordered =`

## Line 45

````cpp
// so no pair it accepts is skipped, whatever the other edges hold.
````

Before: `const bool ordered =`

## Line 60

````cpp
// Last call's order is nearly right when the boxes moved little, and an insertion sort
````

Before: `const std::size_t budget = insertion_moves_per_box * count;`

## Line 61

````cpp
// then costs about one comparison per box. When it is far off, as on the first call or
````

Before: `const std::size_t budget = insertion_moves_per_box * count;`

## Line 62

````cpp
// after the boxes were rearranged, the insertion sort would take a number of moves that
````

Before: `const std::size_t budget = insertion_moves_per_box * count;`

## Line 63

````cpp
// grows with the square of the count: past a budget, a full sort finishes the job. Which
````

Before: `const std::size_t budget = insertion_moves_per_box * count;`

## Line 64

````cpp
// of two boxes with the same left edge comes first changes no result, since the pairs
````

Before: `const std::size_t budget = insertion_moves_per_box * count;`

## Line 65

````cpp
// are sorted below.
````

Before: `const std::size_t budget = insertion_moves_per_box * count;`

## Line 82

````cpp
// Two boxes overlap on X exactly when the later one starts no later than the earlier one's
````

Before: `for (std::size_t a = 0; a < count; ++a) {`

## Line 83

````cpp
// right edge and ends no earlier than its left edge; the walk stops at the first box that
````

Before: `for (std::size_t a = 0; a < count; ++a) {`

## Line 84

````cpp
// starts too late, as every box after it does too, and overlaps() decides the rest.
````

Before: `for (std::size_t a = 0; a < count; ++a) {`

## Line 101

````cpp
// covers() accepts an inverted area that lies inside the kept one, and the slack can turn
````

Before: `if (area.min.x > area.max.x || area.min.y > area.max.y)`

## Line 102

````cpp
// an inverted area into a valid wider one, so neither would reach the index's own check.
````

Before: `if (area.min.x > area.max.x || area.min.y > area.max.y)`

## Line 103

````cpp
// An area with a NaN passes here, is never covered and is rejected by the index below.
````

Before: `if (area.min.x > area.max.x || area.min.y > area.max.y)`

## Line 112

````cpp
// The wider area may be one the index rejects only for its size: the exact query then
````

Before: `index.query(area, exact);`

## Line 113

````cpp
// decides, and throws for an area the index rejects too. A query that throws leaves
````

Before: `index.query(area, exact);`

## Line 114

````cpp
// its result alone, so until this one succeeds the kept area and its ids still match.
````

Before: `index.query(area, exact);`

## Line 119

````cpp
// A failed allocation may have left part of another area's ids behind.
````

Before: `valid_ = false;`

## Line 132

````cpp
// The index returns exactly the boxes that overlap a query, ascending. A box that overlaps
````

Before: `const auto boxes = index.bounds();`

## Line 133

````cpp
// `area` overlaps the wider area around it, so the wider area's ids whose boxes overlap
````

Before: `const auto boxes = index.bounds();`

## Line 134

````cpp
// `area` are the ids a query of `area` returns, in the same order.
````

Before: `const auto boxes = index.bounds();`

## Line 151

````cpp
// namespace kinetra
````
