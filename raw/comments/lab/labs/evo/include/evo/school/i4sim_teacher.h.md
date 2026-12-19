# Comments of labs/evo/include/evo/school/i4sim_teacher.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/i4sim_teacher.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Tribe inherited by the descendants of graduates from i4sim.
````

Before: `inline constexpr std::uint8_t i4sim_tribe = 2;`

## Line 16

````cpp
/// A lesson source in the bundled i4sim catalog.
````

Before: `enum class I4simShowcase { junction_crossing, corridor_passing, predictive_passing, h_crossing };`

## Line 19

````cpp
/// One blueprint of the i4sim lab to watch.
````

Before: `struct I4simCourse {`

## Line 21

````cpp
/// The blueprint, relative to i4sim's bundled catalog (i4sim::default_blueprint_directory()),
````

Before: `std::string blueprint{"showcase/junction-crossing.json"};`

## Line 22

````cpp
/// such as "showcase/junction-crossing.json" or "3840x2400.json".
````

Before: `std::string blueprint{"showcase/junction-crossing.json"};`

## Line 24

````cpp
/// Seed of i4sim's simulation, which seeds its workload.
````

Before: `std::uint32_t seed{1};`

## Line 26

````cpp
/// Simulated seconds to watch, positive; a run that reaches its blueprint's time cap ends
````

Before: `double seconds{20};`

## Line 27

````cpp
/// sooner.
````

Before: `double seconds{20};`

## Line 29

````cpp
/// Factor of the movers' top speed (i4sim's MotionSettings::speed), positive; one keeps
````

Before: `double speed{1};`

## Line 30

````cpp
/// the blueprint's own.
````

Before: `double speed{1};`

## Line 32

````cpp
/// Whether each lesson carries its encounter (Lesson::encounter): the mover its steering
````

Before: `bool encounters{};`

## Line 33

````cpp
/// answered, as i4sim's debug layer AIDS shows it (i4sim::MoverAids::encounter).
````

Before: `bool encounters{};`

## Line 37

````cpp
/// Watches the movers of an i4sim blueprint from outside and returns what they did as
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 38

````cpp
/// lessons, as watch_demo() does for Demo's agents: every tenth of a second, rounded to whole
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 39

````cpp
/// factory ticks, for every mover under way, what a creature in its place would sense and the
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 40

````cpp
/// velocity change it then made, in its own frame, as a share of i4sim's largest. A mover's
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 41

````cpp
/// attractor is the next waypoint of its route, or its destination; its neighbors are the
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 42

````cpp
/// other movers, its obstacles the floor's border walls.
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 43

````cpp
///
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 44

````cpp
/// The blueprint runs as a session of it does: a showcase with its scenario applied (a
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 45

````cpp
/// shuttle turns its movers; a restarting scene is built again once all its movers stand, as
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 46

````cpp
/// its session does), a factory floor with its workload. i4sim is only read through its
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 47

````cpp
/// public headless interface. Throws std::invalid_argument for nonpositive seconds, and
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 48

````cpp
/// std::runtime_error if the blueprint or its scenario cannot be loaded or applied.
````

Before: `Lessons watch_i4sim(const I4simCourse &course, SenseRange range = {});`

## Line 51

````cpp
/// The showcase scenes of i4sim's catalog, as I4simCourse::blueprint names them.
````

Before: `std::span<const std::string_view> i4sim_showcases();`

## Line 53

````cpp
/// The factory floors of i4sim's catalog, as I4simCourse::blueprint names them.
````

Before: `std::span<const std::string_view> i4sim_floors();`

## Line 56

````cpp
/// Watches one headless shuttle showcase for `seconds` simulated seconds or until its time
````

Before: `Lessons watch_i4sim(I4simShowcase showcase, std::uint32_t seed, unsigned seconds, SenseRange range = {});`

## Line 57

````cpp
/// cap. Returns complete decision windows for movers with a goal at the start of the window.
````

Before: `Lessons watch_i4sim(I4simShowcase showcase, std::uint32_t seed, unsigned seconds, SenseRange range = {});`

## Line 58

````cpp
/// Throws std::invalid_argument for zero seconds or an unknown showcase, and std::runtime_error
````

Before: `Lessons watch_i4sim(I4simShowcase showcase, std::uint32_t seed, unsigned seconds, SenseRange range = {});`

## Line 59

````cpp
/// if its bundled blueprint or scenario cannot be loaded or applied.
````

Before: `Lessons watch_i4sim(I4simShowcase showcase, std::uint32_t seed, unsigned seconds, SenseRange range = {});`

## Line 62

````cpp
// namespace evo::school
````
