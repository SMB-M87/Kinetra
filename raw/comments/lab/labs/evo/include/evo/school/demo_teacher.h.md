# Comments of labs/evo/include/evo/school/demo_teacher.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/demo_teacher.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// One scenario of the Demo lab to watch.
````

Before: `struct DemoCourse {`

## Line 15

````cpp
/// The scenario by Demo's command-line name (demo::parse_scenario), such as "crossing".
````

Before: `std::string scenario{"crossing"};`

## Line 17

````cpp
/// Seed of Demo's simulation.
````

Before: `std::uint32_t seed{1};`

## Line 19

````cpp
/// Simulated seconds to watch, positive.
````

Before: `double seconds{30};`

## Line 21

````cpp
/// Factors of the agents' top speed, separation weight and avoidance horizon (Demo's
````

Before: `float speed{1}, separation{1}, horizon{1};`

## Line 22

````cpp
/// `tuning().motion`), positive; one keeps Demo's own.
````

Before: `float speed{1}, separation{1}, horizon{1};`

## Line 24

````cpp
/// Agents Demo scatters at the start (demo::Simulation's count), from 0 to 300. Only the
````

Before: `int agents{0};`

## Line 25

````cpp
/// terrain sandbox is populated this way; an authored scene keeps its own agents.
````

Before: `int agents{0};`

## Line 27

````cpp
/// Whether each lesson carries its encounter (Lesson::encounter): the neighbor the agent's
````

Before: `bool encounters{};`

## Line 28

````cpp
/// steering answered, as Demo's debug layer AIDS shows it (demo::MotionAids::encounter).
````

Before: `bool encounters{};`

## Line 32

````cpp
/// Every scenario of Demo with agents, by its command-line name (demo::parse_scenario): the
````

Before: `std::span<const std::string_view> demo_scenarios();`

## Line 33

````cpp
/// scenes in which agents head for goals past each other and past walls, the maze, the fleet
````

Before: `std::span<const std::string_view> demo_scenarios();`

## Line 34

````cpp
/// and the terrain sandbox among them. Gravity, a scene of falling shapes without agents, is
````

Before: `std::span<const std::string_view> demo_scenarios();`

## Line 35

````cpp
/// not one of them.
````

Before: `std::span<const std::string_view> demo_scenarios();`

## Line 38

````cpp
/// Watches the steering agents of a Demo scenario from outside and returns what they did as
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 39

````cpp
/// lessons: ten times per simulated second, for every awake agent, what a creature in its
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 40

````cpp
/// place would sense (evo::sense) and the acceleration the agent then made over the next
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 41

````cpp
/// tenth of a second, in its own frame, as a share of Demo's largest acceleration.
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 42

````cpp
///
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 43

````cpp
/// The agent's attractor is the next waypoint of its route, or its goal without a route; its
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 44

````cpp
/// neighbors are the other moving bodies, its obstacles the fixed ones. An agent that stands
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 45

````cpp
/// still before and after a lesson gives none.
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 46

````cpp
///
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 47

````cpp
/// Demo is only read: the function runs a simulation of its own through Demo's public
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 48

````cpp
/// headless interface, as a session without input does, and changes nothing of Demo. The
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 49

````cpp
/// lessons follow Demo's behavior, so they change when Demo's steering does.
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 50

````cpp
/// Throws std::invalid_argument for an unknown scenario or nonpositive seconds.
````

Before: `Lessons watch_demo(const DemoCourse &course, SenseRange range = {});`

## Line 53

````cpp
// namespace evo::school
````
