# Comments of labs/i4sim/src/simulation/contact_resolver.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/simulation/contact_resolver.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Whether two unrotated boxes lie apart or only touch, so that collide() finds no
````

Before: `bool apart(const Body &a, const Body &b) {`

## Line 10

````cpp
/// penetration. For such boxes collide() computes each axis's overlap as below, and its
````

Before: `bool apart(const Body &a, const Body &b) {`

## Line 11

````cpp
/// penetration is the smaller one, so it can be positive only when both are; this skips it,
````

Before: `bool apart(const Body &a, const Body &b) {`

## Line 12

````cpp
/// with its validation of both bodies, for the near borders and the neighbors that do not
````

Before: `bool apart(const Body &a, const Body &b) {`

## Line 13

````cpp
/// overlap, as kinetra::priority_steer() does. Any other pair is left to collide().
````

Before: `bool apart(const Body &a, const Body &b) {`

## Line 21

````cpp
// namespace
````

Before: `void ContactResolver::list_borders(const FloorPlan &floor, std::size_t mover, NearBorders &near) {`

## Line 26

````cpp
// The index returns the borders in ascending order, as a loop over every border would.
````

Before: `borders_[mover].query(floor.border_index(), near.area(), border_slack_mm * floor.length_scale(), ids_);`

## Line 42

````cpp
// Count contacts before correction and resolve each unordered pair once.
````

Before: `auto &touching = touching_;`

## Line 43

````cpp
// Pairs are found in ascending order, every mover pair (i, j > i) before i's borders
````

Before: `auto &touching = touching_;`

## Line 44

````cpp
// (i, movers + j), so the tracker takes them sorted, without sorting.
````

Before: `auto &touching = touching_;`

## Line 47

````cpp
// Pairs are found on the bodies as integrated, so resolving one pair never changes which
````

Before: `const std::size_t count = movers.size();`

## Line 48

````cpp
// pairs follow. Until a contact is resolved every mover's body is exactly that, and most
````

Before: `const std::size_t count = movers.size();`

## Line 49

````cpp
// ticks resolve none, so the bodies are copied only before the first contact moves one.
````

Before: `const std::size_t count = movers.size();`

## Line 80

````cpp
// The thin collision proxy extends 0.001 mm into free space;
````

Before: `c->penetration -= motion.scaled(0.001f);`

## Line 81

````cpp
// touching that artificial skin is not a physical wall contact. The skin, and the
````

Before: `c->penetration -= motion.scaled(0.001f);`

## Line 82

````cpp
// 0.0001 mm beyond it that counts, are model thresholds of the wall, sized with
````

Before: `c->penetration -= motion.scaled(0.001f);`

## Line 83

````cpp
// SAFETY STOP's border gap: they stay in millimeters, though the rounding guards are
````

Before: `c->penetration -= motion.scaled(0.001f);`

## Line 84

````cpp
// relative, as the gap does (safety_stop.cpp).
````

Before: `c->penetration -= motion.scaled(0.001f);`

## Line 89

````cpp
// resolve_contact() takes both bodies to change; the floor's wall stays as it is.
````

Before: `Body wall = walls[j];`

## Line 92

````cpp
// The contact set the position: what its moves left over belongs to the old one.
````

Before: `goals.fleet.progress[i].carry = {};`

## Line 112

````cpp
// Held and parked movers are immovable: only the moving one is pushed out.
````

Before: `if (movers[i].operator_held || !movers[i].moving())`

## Line 122

````cpp
// A border reaches collide() when it is not apart() from the mover, its box overlaps
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 123

````cpp
// the mover's area and its segment lies within reach. The borders are the floor's and
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 124

````cpp
// never change, so a mover that stands still, as parked and processing ones do, has
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 125

````cpp
// those that pass the last two tests listed in its second tick at a place and skips
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 126

````cpp
// the search from then on. For a mover that moved, listing them costs more than the
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 127

````cpp
// contact tests: apart() first rejects nearly every candidate of its wider square,
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 128

````cpp
// and the other two tests then decide as the list would, so the same borders follow,
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 129

````cpp
// in the same ascending order.
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 130

````cpp
// By value: body(i) is movers[i].body until a contact of this tick moves it.
````

Before: `const Vec2 position = body(i).position, half_extents = body(i).half_extents;`

## Line 143

````cpp
// The margin covers the rounding of the distance to a segment.
````

Before: `near.half_extents = half_extents;`

## Line 152

````cpp
// covers() is asked here first, inline: for a mover that moved it nearly always holds,
````

Before: `auto &known = borders_[i];`

## Line 153

````cpp
// and the call of candidates() costs more than the walk over the few borders it finds.
````

Before: `auto &known = borders_[i];`

## Line 164

````cpp
// A pair that did not touch in the last tick starts a contact. The tracker reports those
````

Before: `tracker_.update(touching);`

## Line 165

````cpp
// in ascending order, which is the order they were found in, so their events follow each
````

Before: `tracker_.update(touching);`

## Line 166

````cpp
// other in the log as the pairs do. Resolving a contact moves bodies only: what an event
````

Before: `tracker_.update(touching);`

## Line 167

````cpp
// says is the same after the last pair as when its own was found.
````

Before: `tracker_.update(touching);`

## Line 180

````cpp
// namespace i4sim::detail
````
