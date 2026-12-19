# Comments of labs/evo/src/school/demo_teacher.cpp

Raw material, not published: the comments removed from `labs/evo/src/school/demo_teacher.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 23

````cpp
/// Lessons per simulated second, as a creature decides ten times a second.
````

Before: `constexpr std::uint64_t lessons_per_second = 10;`

## Line 25

````cpp
/// Below this share of the top speed, before and after, an agent stands and teaches nothing.
````

Before: `constexpr float idle_share = 0.02f;`

## Line 27

````cpp
/// A creature's hunger sense while it watches a teacher, who has none: halfway.
````

Before: `constexpr float school_hunger = 0.5f;`

## Line 30

````cpp
/// What an agent sensed at the start of a lesson, kept until its end.
````

Before: `struct Pending {`

## Line 39

````cpp
/// The camera of a new Demo session, which decides the area Demo keeps awake.
````

Before: `kinetra::Camera2D session_camera() {`

## Line 47

````cpp
/// What `agent` senses, and the objects near it into `objects`: its fellow agents are its kin.
````

Before: `Senses senses_of(const demo::Simulation &scene, const demo::Agent &agent, kinetra::Vec2 facing,`

## Line 48

````cpp
/// With `aids`, what its steering took into account in the last tick, the slot of the neighbor
````

Before: `Senses senses_of(const demo::Simulation &scene, const demo::Agent &agent, kinetra::Vec2 facing,`

## Line 49

````cpp
/// its avoidance answered into `encounter`: the moving neighbor that stood where the aid saw it.
````

Before: `Senses senses_of(const demo::Simulation &scene, const demo::Agent &agent, kinetra::Vec2 facing,`

## Line 83

````cpp
// The neighbor has moved for a tick since its aid saw it: the one now nearest that
````

Before: `const auto seen = aids->encounter->neighbor;`

## Line 84

````cpp
// place, if that place still lies within its body.
````

Before: `const auto seen = aids->encounter->neighbor;`

## Line 94

````cpp
// namespace
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range) {`

## Line 102

````cpp
// Large: a world, a population and their navigation.
````

Before: `const auto scenario = demo::parse_scenario(course.scenario);`

## Line 110

````cpp
// Recording changes no motion (demo::MotionAids).
````

Before: `if (course.encounters)`

## Line 126

````cpp
// A population that changed leaves no agent to finish a lesson with.
````

Before: `if (agents.size() != facings.size()) {`

## Line 159

````cpp
// A frame of a Demo session without input: the camera follows, the simulation streams
````

Before: `scene->follow(camera);`

## Line 160

````cpp
// around it and runs one tick.
````

Before: `scene->follow(camera);`

## Line 169

````cpp
// Gravity is left out: its falling shapes have no agent to watch.
````

Before: `static constexpr std::array<std::string_view, 11> scenarios{`

## Line 176

````cpp
// namespace evo::school
````
