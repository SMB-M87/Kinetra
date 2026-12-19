# Comments of labs/i4sim/include/i4sim/simulation/detail/contact_resolver.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/detail/contact_resolver.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Contacts, the last system of a motion tick: finds the movers that touch another mover or
````

Before: `class ContactResolver {`

## Line 17

````cpp
/// a border once every mover has moved, counts the contacts and pushes the bodies apart.
````

Before: `class ContactResolver {`

## Line 18

````cpp
///
````

Before: `class ContactResolver {`

## Line 19

````cpp
/// Contacts are counted before they are resolved, and pairs are found on the bodies as the
````

Before: `class ContactResolver {`

## Line 20

````cpp
/// movers left them, so resolving one pair never changes which pairs follow. A mover pair or
````

Before: `class ContactResolver {`

## Line 21

````cpp
/// mover-border pair that keeps touching counts as one contact for as long as it lasts, and
````

Before: `class ContactResolver {`

## Line 22

````cpp
/// a contact that starts is a `contact` event in the log: Kinetra's `ContactTracker` tells
````

Before: `class ContactResolver {`

## Line 23

````cpp
/// which pairs started touching. It keeps the tracker, the counters and its search buffers
````

Before: `class ContactResolver {`

## Line 24

````cpp
/// from tick to tick.
````

Before: `class ContactResolver {`

## Line 27

````cpp
/// Counts and resolves the contacts of this tick: sets each mover's `contacting`, adds
````

Before: `void run(MotionTick &tick);`

## Line 28

````cpp
/// its `collision_ticks`, and clears the leftover move (`RouteProgress::carry`) of a mover
````

Before: `void run(MotionTick &tick);`

## Line 29

````cpp
/// a contact moved.
````

Before: `void run(MotionTick &tick);`

## Line 32

````cpp
/// Contacts that started, over the whole run: a mover pair or mover-border pair that keeps
````

Before: `std::uint64_t collisions() const { return collisions_; }`

## Line 33

````cpp
/// touching counts once.
````

Before: `std::uint64_t collisions() const { return collisions_; }`

## Line 35

````cpp
/// Ticks summed over all touching mover and mover-border pairs.
````

Before: `std::uint64_t contact_ticks() const { return contact_ticks_; }`

## Line 37

````cpp
/// Of contact_ticks(), those of mover-border pairs.
````

Before: `std::uint64_t border_contact_ticks() const { return border_contact_ticks_; }`

## Line 40

````cpp
/// What changes while it runs, as lines of state text (kinetra/simulation/state_text.h), and
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 41

````cpp
/// back into one built from the same blueprint and settings (Simulation::store()).
````

Before: `void store_state(kinetra::StateWriter &out) const;`

## Line 46

````cpp
/// Which pairs touch, from tick to tick, by id: a mover's index, or `movers + border
````

Before: `kinetra::ContactTracker tracker_;`

## Line 47

````cpp
/// index` for a border. It tells which contacts started in a tick.
````

Before: `kinetra::ContactTracker tracker_;`

## Line 50

````cpp
/// Storage that run() refills every tick, so a tick allocates no bounds or contact list:
````

Before: `std::vector<kinetra::Body> integrated_;`

## Line 51

````cpp
/// the movers' bounds and touching pairs after they moved, and the bodies as they moved
````

Before: `std::vector<kinetra::Body> integrated_;`

## Line 52

````cpp
/// once the tick resolves a contact.
````

Before: `std::vector<kinetra::Body> integrated_;`

## Line 56

````cpp
/// The movers' bounds after they moved, by mover index.
````

Before: `kinetra::BoundsCache boxes_of_;`

## Line 58

````cpp
/// The pairs of movers whose bounds overlap; it keeps their order by left edge from tick
````

Before: `kinetra::OverlapSweep sweep_;`

## Line 59

````cpp
/// to tick.
````

Before: `kinetra::OverlapSweep sweep_;`

## Line 61

````cpp
/// Per mover, the candidates of the borders it may touch: the floor's border index asked
````

Before: `std::vector<kinetra::WideQuery> borders_;`

## Line 62

````cpp
/// over a square `border_slack_mm` wider than the mover's area.
````

Before: `std::vector<kinetra::WideQuery> borders_;`

## Line 64

````cpp
/// The buffer of the border queries: one mover's list replaces the last one's.
````

Before: `std::vector<std::size_t> ids_;`

## Line 66

````cpp
/// Where contact resolution last saw a mover, as its body was before the tick's contacts,
````

Before: `struct NearBorders {`

## Line 67

````cpp
/// and what follows from it: how near a border's segment must be to touch the body
````

Before: `struct NearBorders {`

## Line 68

````cpp
/// (`reach`, in millimeters) and how far around the body the border index is asked for
````

Before: `struct NearBorders {`

## Line 69

````cpp
/// such borders (`limit`), both from `half_extents`. Once the mover stood there for a
````

Before: `struct NearBorders {`

## Line 70

````cpp
/// second tick (`listed`), `borders` are the borders of its area whose segment lies
````

Before: `struct NearBorders {`

## Line 71

````cpp
/// within reach, ascending.
````

Before: `struct NearBorders {`

## Line 77

````cpp
/// The square in which a border within `reach` has its bounding box.
````

Before: `kinetra::Aabb area() const {`

## Line 83

````cpp
/// Fills `near.borders` for mover `mover`, which stands at `near.position`.
````

Before: `void list_borders(const FloorPlan &floor, std::size_t mover, NearBorders &near);`

## Line 86

````cpp
// namespace i4sim::detail
````
