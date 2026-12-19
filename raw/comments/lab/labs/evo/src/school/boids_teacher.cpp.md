# Comments of labs/evo/src/school/boids_teacher.cpp

Raw material, not published: the comments removed from `labs/evo/src/school/boids_teacher.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Ticks per simulated second, and ticks between two lessons: ten lessons a second.
````

Before: `constexpr int ticks_per_second = 60, window = ticks_per_second / 10;`

## Line 19

````cpp
/// The arena: a square of this side, its walls this thick beyond it.
````

Before: `constexpr float arena_side = 60, wall_thickness = 1;`

## Line 21

````cpp
/// A boid's body and motion, in the lab's units: as large as a creature, about as quick.
````

Before: `constexpr float boid_radius = 0.5f, top_speed = 4, top_acceleration = 8;`

## Line 23

````cpp
/// Reynolds' rules: how far a boid sees its flockmates, and how near it keeps from them.
````

Before: `constexpr float flock_radius = 5, separation_radius = 1.5f;`

## Line 25

````cpp
/// How far inside the walls a boid starts to turn back.
````

Before: `constexpr float wall_margin = 4;`

## Line 27

````cpp
/// How far from its flock's place a boid starts, and the share of the top speed it starts at.
````

Before: `constexpr float start_spread = 3, start_speed_share = 0.5f;`

## Line 29

````cpp
/// Below this share of the top speed, before and after, a boid stands and teaches nothing.
````

Before: `constexpr float idle_share = 0.02f;`

## Line 31

````cpp
/// A creature's hunger sense while it watches a teacher, who has none: halfway.
````

Before: `constexpr float school_hunger = 0.5f;`

## Line 38

````cpp
/// What a boid sensed at the start of a lesson, kept until its end.
````

Before: `struct Pending {`

## Line 45

````cpp
/// A unit vector drawn from `random`: a point drawn in the square around zero, again until it
````

Before: `kinetra::Vec2 unit_drawn(std::mt19937 &random) {`

## Line 46

````cpp
/// lies inside the unit circle and away from its center, made unit.
````

Before: `kinetra::Vec2 unit_drawn(std::mt19937 &random) {`

## Line 56

````cpp
/// The arena's four walls, as the senses take obstacles.
````

Before: `std::array<kinetra::ConvexShape, 4> walls() {`

## Line 67

````cpp
/// The flocks at the start: each bunched up around a place drawn inside the margin, heading
````

Before: `std::vector<Boid> scattered(const BoidsCourse &course) {`

## Line 68

````cpp
/// a way drawn for it.
````

Before: `std::vector<Boid> scattered(const BoidsCourse &course) {`

## Line 78

````cpp
// Two draws in their own statements: the order of a product's operands is unspecified,
````

Before: `const auto direction = unit_drawn(random);`

## Line 79

````cpp
// and compilers differ.
````

Before: `const auto direction = unit_drawn(random);`

## Line 88

````cpp
/// One tick of every boid: the accelerations from the state before it, then the motion.
````

Before: `void tick(std::vector<Boid> &boids, std::vector<kinetra::FlockMate> &mates, float dt) {`

## Line 101

````cpp
// The boid itself is among the mates; flock_forces() skips a mate where it stands.
````

Before: `const auto flocking = kinetra::flock_forces(boid.position, boid.velocity, mates, settings);`

## Line 114

````cpp
/// What boid `index` senses, and the objects near it into `objects`: the other boids are its
````

Before: `Senses senses_of(const std::vector<Boid> &boids, std::size_t index,`

## Line 115

````cpp
/// kin, the walls its obstacles; it heads for no point.
````

Before: `Senses senses_of(const std::vector<Boid> &boids, std::size_t index,`

## Line 134

````cpp
// namespace
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range) {`

## Line 178

````cpp
// namespace evo::school
````
