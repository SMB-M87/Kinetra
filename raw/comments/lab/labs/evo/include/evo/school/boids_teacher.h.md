# Comments of labs/evo/include/evo/school/boids_teacher.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/boids_teacher.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// A scene of flocks to watch: Reynolds' boids (#633) in a walled square arena.
````

Before: `struct BoidsCourse {`

## Line 12

````cpp
/// Seed of the scene: where each flock starts and which way it heads.
````

Before: `std::uint32_t seed{1};`

## Line 14

````cpp
/// Simulated seconds to watch, positive.
````

Before: `double seconds{30};`

## Line 16

````cpp
/// Flocks, and boids in each, at least one of each and at most boids_limit boids together.
````

Before: `int flocks{3}, boids{16};`

## Line 20

````cpp
/// The most boids of a BoidsCourse.
````

Before: `inline constexpr int boids_limit = 256;`

## Line 23

````cpp
/// Watches the boids of a scene of flocks and returns what they did as lessons, as
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 24

````cpp
/// watch_demo() does for Demo's agents: ten times per simulated second, for every boid, what a
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 25

````cpp
/// creature in its place would sense and the velocity change it then made over the next tenth
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 26

````cpp
/// of a second, in its own frame, as a share of its largest acceleration.
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 27

````cpp
///
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 28

````cpp
/// Each flock starts bunched up in a place of its own, all its boids heading one way, both
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 29

````cpp
/// drawn from the course's seed. Every tick a boid steers by Kinetra's flocking rules
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 30

````cpp
/// (kinetra::flock_forces(): separation, alignment and cohesion over the boids within its
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 31

````cpp
/// flock radius, of any flock) and by kinetra::contain() within the arena, at sixty ticks a
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 32

````cpp
/// second. A boid heads for no point of its own: it has no attractor; its neighbors are the
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 33

````cpp
/// other boids, all its kin, and its obstacles the arena's walls. Only + - * / and square
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 34

````cpp
/// roots move the scene, so the same course gives the same lessons on every platform. Throws
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 35

````cpp
/// std::invalid_argument for nonpositive seconds or a count of flocks or boids out of range.
````

Before: `Lessons watch_boids(const BoidsCourse &course, SenseRange range = {});`

## Line 38

````cpp
// namespace evo::school
````
