# Comments of labs/evo/src/school/dotio_teacher.cpp

Raw material, not published: the comments removed from `labs/evo/src/school/dotio_teacher.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// Dotio's ticks between two lessons: a tenth of a second at its 60 ticks per second.
````

Before: `constexpr std::uint64_t window = dotio::Application::real_time_ups / 10;`

## Line 20

````cpp
/// Below this share of the top speed, before and after, an enemy stands and teaches nothing.
````

Before: `constexpr float idle_share = 0.02f;`

## Line 22

````cpp
/// A creature's hunger sense while it watches a teacher, who has none: halfway.
````

Before: `constexpr float school_hunger = 0.5f;`

## Line 25

````cpp
/// What an enemy sensed at the start of a lesson, kept until its end.
````

Before: `struct Pending {`

## Line 35

````cpp
/// Dotio's own name of `difficulty`.
````

Before: `dotio::Difficulty difficulty_of(DotioDifficulty difficulty) {`

## Line 48

````cpp
/// A wall cell as the shape sense() takes, mirrored into the lab's axes.
````

Before: `kinetra::ConvexShape wall_shape(int row, int column) {`

## Line 58

````cpp
/// What the enemy in `slot` senses, and the objects near it into `objects`: the other enemies
````

Before: `Senses senses_of(dotio::Simulation &game, std::size_t slot, kinetra::Vec2 facing, float top_speed,`

## Line 59

````cpp
/// are its kin, the player a stranger.
````

Before: `Senses senses_of(dotio::Simulation &game, std::size_t slot, kinetra::Vec2 facing, float top_speed,`

## Line 88

````cpp
// The wall cells whose square can lie within reach.
````

Before: `std::vector<kinetra::ConvexShape> obstacles;`

## Line 99

````cpp
// namespace
````

Before: `Lessons watch_dotio(const DotioCourse &course, SenseRange range) {`

## Line 129

````cpp
// A slot that was refilled holds another enemy: no lesson.
````

Before: `if (!enemy.is_active || enemy.frozen || enemy.generation() != start.generation)`

## Line 148

````cpp
// The largest velocity change of its state per update, and the speed that settles at.
````

Before: `const float limit = enemy.steering_limit(), top_speed = enemy.settling_speed(limit);`

## Line 165

````cpp
// namespace evo::school
````
