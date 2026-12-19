# Comments of labs/evo/include/evo/senses.h

Raw material, not published: the comments removed from `labs/evo/include/evo/senses.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// A moving body near a sensing one: its center and radius in world units, whether it
````

Before: `struct Neighbor {`

## Line 15

````cpp
/// hunts, which the hunter senses tell apart, and how loud it calls (Action::call), zero or
````

Before: `struct Neighbor {`

## Line 16

````cpp
/// below for silent.
````

Before: `struct Neighbor {`

## Line 22

````cpp
/// The caller's identity when the sensing scene has creature IDs.
````

Before: `std::optional<std::uint32_t> id{};`

## Line 24

````cpp
/// Its velocity in world units per second, and whether it is of the sensor's own tribe:
````

Before: `kinetra::Vec2 velocity{};`

## Line 25

````cpp
/// what a mind's attention sees of it (evo::objects), not the senses.
````

Before: `kinetra::Vec2 velocity{};`

## Line 30

````cpp
/// The body that senses, in world units and seconds. A creature of this lab and an agent of
````

Before: `struct Sensor {`

## Line 31

````cpp
/// another lab are described alike, which is what lets one learn from the other.
````

Before: `struct Sensor {`

## Line 34

````cpp
/// Unit vector of the way it faces (facing()).
````

Before: `kinetra::Vec2 facing{1, 0};`

## Line 36

````cpp
/// Body radius, positive.
````

Before: `float radius{0.5f};`

## Line 38

````cpp
/// Top speed, positive: the speed sense is a share of it.
````

Before: `float max_speed{1};`

## Line 40

````cpp
/// 0 with a full store of energy, 1 with an empty one.
````

Before: `float hunger{};`

## Line 42

````cpp
/// The point it is drawn to: food for a creature, where it is heading for a teacher.
````

Before: `std::optional<kinetra::Vec2> attractor;`

## Line 46

````cpp
/// How far the senses reach: `radii` body radii beyond the sensor's own surface, and calls
````

Before: `struct SenseRange {`

## Line 47

````cpp
/// `hearing_radii`.
````

Before: `struct SenseRange {`

## Line 52

````cpp
/// Which way a body faces: along `velocity` while it moves faster than a twentieth of
````

Before: `kinetra::Vec2 facing(kinetra::Vec2 velocity, float max_speed, kinetra::Vec2 previous);`

## Line 53

````cpp
/// `max_speed`, otherwise `previous`. A creature turns with its travel and keeps its last
````

Before: `kinetra::Vec2 facing(kinetra::Vec2 velocity, float max_speed, kinetra::Vec2 previous);`

## Line 54

````cpp
/// direction while it stands.
````

Before: `kinetra::Vec2 facing(kinetra::Vec2 velocity, float max_speed, kinetra::Vec2 previous);`

## Line 57

````cpp
/// `world`, a direction or velocity in world axes, in the frame of a body that faces along the
````

Before: `kinetra::Vec2 to_body(kinetra::Vec2 world, kinetra::Vec2 facing);`

## Line 58

````cpp
/// unit vector `facing`: x forward, y to the left.
````

Before: `kinetra::Vec2 to_body(kinetra::Vec2 world, kinetra::Vec2 facing);`

## Line 60

````cpp
/// The inverse of to_body().
````

Before: `kinetra::Vec2 to_world(kinetra::Vec2 body, kinetra::Vec2 facing);`

## Line 63

````cpp
/// The sector of evo::senses that the body-frame direction `direction` lies in, 0 to 7;
````

Before: `std::size_t sector_of(kinetra::Vec2 direction);`

## Line 64

````cpp
/// sector 0 for a zero direction.
````

Before: `std::size_t sector_of(kinetra::Vec2 direction);`

## Line 67

````cpp
/// What `sensor` perceives among `neighbors`, which must not hold the sensor itself, and the
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 68

````cpp
/// fixed `obstacles`. A neighbor or obstacle counts in the sector its nearest point lies in,
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 69

````cpp
/// with the gap between the two surfaces; one that the sensor overlaps counts as touching,
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 70

````cpp
/// in the sector of its center. A hunter among the neighbors counts in the neighbor senses and
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 71

````cpp
/// in the hunter senses alike. Of the neighbors that call, the loudest as heard decides the
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 72

````cpp
/// hearing senses, also beyond sight. The first of equals wins. If `heard_from` is given,
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 73

````cpp
/// it receives that neighbor's ID, or no ID when there is no audible, identified caller.
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 74

````cpp
/// Obstacle distances are Kinetra's (kinetra::distance, GJK). Throws std::invalid_argument
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 75

````cpp
/// for an invalid obstacle shape.
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 76

````cpp
///
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 77

````cpp
/// If `objects` is given, it receives the objects a mind can attend to (evo::objects): the
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 78

````cpp
/// nearest objects::slots of the attractor, the neighbors and the burning `fires` (points)
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 79

````cpp
/// that lie within the sense range, nearest first, the first of equals first in that order;
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 80

````cpp
/// the slots beyond are empty. A neighbor's distance is the gap between the two surfaces, the
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 81

````cpp
/// attractor's and a fire's that from the sensor's center, as the attractor sense measures. A teacher's scene
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 82

````cpp
/// fills them as a creature's does.
````

Before: `Senses sense(const Sensor &sensor, std::span<const Neighbor> neighbors,`

## Line 88

````cpp
// namespace evo
````
