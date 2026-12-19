# Comments of labs/evo/src/school/i4sim_teacher.cpp

Raw material, not published: the comments removed from `labs/evo/src/school/i4sim_teacher.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 27

````cpp
/// Factory movers have no hunger. The same midpoint is used for Demo and Dotio.
````

Before: `constexpr float school_hunger = 0.5f;`

## Line 44

````cpp
/// A simulation of the blueprint at `path` as a session of it starts: its scenario applied
````

Before: `std::unique_ptr<i4sim::Simulation> start(const std::filesystem::path &path,`

## Line 45

````cpp
/// when it has one, running.
````

Before: `std::unique_ptr<i4sim::Simulation> start(const std::filesystem::path &path,`

## Line 49

````cpp
// Large: a factory floor, its movers and their planner.
````

Before: `auto simulation = std::make_unique<i4sim::Simulation>(i4sim::load_blueprint(path), seed);`

## Line 63

````cpp
// i4sim stores velocity in millimeters per tick, with Y down.
````

Before: `return kinetra::flip_y(mover.body.velocity) * tick_rate;`

## Line 67

````cpp
/// What mover `index` senses, and the objects near it into `objects`: the other movers are
````

Before: `Senses senses_of(const i4sim::Simulation &simulation, std::size_t index, const Sensor &sensor,`

## Line 68

````cpp
/// its kin.
````

Before: `Senses senses_of(const i4sim::Simulation &simulation, std::size_t index, const Sensor &sensor,`

## Line 90

````cpp
// The floor exposes axis-aligned wall boxes. Mirror their centers into Evo's Y-up frame.
````

Before: `auto wall = floor.border_walls()[border];`

## Line 106

````cpp
/// Observes every mover under way into `observations`; with `encounters` the slot of the
````

Before: `void observe(const i4sim::Simulation &simulation, float tick_rate, SenseRange range, bool encounters,`

## Line 107

````cpp
/// mover its steering answered in the last tick, as i4sim's debug layer AIDS shows it.
````

Before: `void observe(const i4sim::Simulation &simulation, float tick_rate, SenseRange range, bool encounters,`

## Line 141

````cpp
// namespace
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range) {`

## Line 151

````cpp
// Recording only observes: a run is the same tick for tick (i4sim::MoverAids).
````

Before: `if (course.encounters)`

## Line 159

````cpp
// A decision covers a tenth of a second, rounded to the nearest whole factory tick.
````

Before: `const auto window = std::max(1u, (motion.steps_per_second + lessons_per_second / 2) / lessons_per_second);`

## Line 177

````cpp
// Movers with a route can be stopped by traffic. Their zero actions carry information.
````

Before: `const auto &movers = simulation->fleet().movers;`

## Line 187

````cpp
// A scene that cannot drive back starts again once its movers stand, as its session does.
````

Before: `if (restarts && restart.due(*simulation)) {`

## Line 223

````cpp
// namespace evo::school
````
