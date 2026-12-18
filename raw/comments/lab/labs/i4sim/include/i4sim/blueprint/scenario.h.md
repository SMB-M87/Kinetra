# Comments of labs/i4sim/include/i4sim/blueprint/scenario.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/blueprint/scenario.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// A manual goal for one mover of a scenario.
````

Before: `struct ScenarioGoal {`

## Line 13

````cpp
/// The mover's `id` as written in the blueprint's `movers` array, without the model
````

Before: `std::string mover;`

## Line 14

````cpp
/// prefix that load_blueprint adds ("west", not "APM4220_west").
````

Before: `std::string mover;`

## Line 16

````cpp
/// Center of the destination in blueprint millimeters (the coordinates move_to takes).
````

Before: `Vec2 position;`

## Line 19

````cpp
/// How a scenario repeats once its movers have arrived.
````

Before: `enum class ScenarioRepeat {`

## Line 21

````cpp
/// Not at all: the movers stay at their goals.
````

Before: `none,`

## Line 23

````cpp
/// The goal movers drive back and forth between their start and their goal
````

Before: `shuttle,`

## Line 24

````cpp
/// (`Simulation::shuttle`); the simulation turns them.
````

Before: `shuttle,`

## Line 26

````cpp
/// The scene starts again from its blueprint once every mover has stood still for
````

Before: `restart,`

## Line 27

````cpp
/// `shuttle_pause_seconds`. The session rebuilds the simulation when `RestartTimer` says
````

Before: `restart,`

## Line 28

````cpp
/// so; for a scene that cannot drive back, such as movers that start inside a corridor.
````

Before: `restart,`

## Line 31

````cpp
/// Optional setup stored in a blueprint's `scenario` section: what a showcase scene needs
````

Before: `struct Scenario {`

## Line 32

````cpp
/// on top of the factory layout so it runs without manual setup.
````

Before: `struct Scenario {`

## Line 34

````cpp
/// One line shown while the scene runs; may be empty.
````

Before: `std::string description;`

## Line 36

````cpp
/// Steering profile and coordination features; unspecified fields keep their defaults.
````

Before: `MotionSettings motion;`

## Line 38

````cpp
/// Whether the automatic product workload runs.
````

Before: `bool workload{true};`

## Line 40

````cpp
/// Goals sent to movers in this order when the scenario is applied.
````

Before: `std::vector<ScenarioGoal> goals;`

## Line 42

````cpp
/// How the scene repeats once its movers have arrived.
````

Before: `ScenarioRepeat repeat{ScenarioRepeat::none};`

## Line 45

````cpp
/// Reads the `scenario` section of the blueprint at `path`; std::nullopt when there is none.
````

Before: `std::optional<Scenario> load_scenario(const std::filesystem::path &path);`

## Line 46

````cpp
/// Property names are case-insensitive like the rest of the blueprint, but unknown names
````

Before: `std::optional<Scenario> load_scenario(const std::filesystem::path &path);`

## Line 47

````cpp
/// inside the section are rejected, so a misspelled setting cannot be silently ignored.
````

Before: `std::optional<Scenario> load_scenario(const std::filesystem::path &path);`

## Line 48

````cpp
/// Throws std::runtime_error with the path and the problem.
````

Before: `std::optional<Scenario> load_scenario(const std::filesystem::path &path);`

## Line 50

````cpp
/// Reads a `motion` object as a scenario's `motion` section writes it, from JSON text: the
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 51

````cpp
/// profile (`improved`, `original`, `experimentalRvo`, `reciprocal`), the policies as true or
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 52

````cpp
/// false (`pathPlanning`, `heatmap`, `recovery`, `parkingTraffic`, `junctionTraffic`,
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 53

````cpp
/// `corridorTraffic`, `predictivePassing`, `makeWay`, `departureCheck`, `rightOfWay`,
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 54

````cpp
/// `safetyStop`), `speed` (mm/s), `force` (mm/s²) and `horizon` (seconds) as positive
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 55

````cpp
/// numbers, and `stepsPerSecond` as a whole number; names are case-insensitive and absent
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 56

````cpp
/// fields keep their defaults. The horizon may span at most `longest_horizon_steps` steps. Throws
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 57

````cpp
/// std::runtime_error naming `where` for text that is not a JSON object, an unknown name or a value out of
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 58

````cpp
/// range.
````

Before: `MotionSettings parse_motion_settings(std::string_view text, std::string_view where);`

## Line 60

````cpp
/// Configures `simulation` as `scenario` describes and sends the goals in order, as
````

Before: `void apply_scenario(const Scenario &scenario, Simulation &simulation);`

## Line 61

````cpp
/// shuttles when `scenario.repeat` is `ScenarioRepeat::shuttle`. Leaves
````

Before: `void apply_scenario(const Scenario &scenario, Simulation &simulation);`

## Line 62

````cpp
/// the run state unchanged. Throws std::runtime_error when a goal names no mover, names several,
````

Before: `void apply_scenario(const Scenario &scenario, Simulation &simulation);`

## Line 63

````cpp
/// or is rejected by Simulation::move_to or Simulation::shuttle; the simulation may then hold part of the
````

Before: `void apply_scenario(const Scenario &scenario, Simulation &simulation);`

## Line 64

````cpp
/// setup, so the caller discards it.
````

Before: `void apply_scenario(const Scenario &scenario, Simulation &simulation);`

## Line 66

````cpp
/// Decides when a `ScenarioRepeat::restart` scene starts again: once every mover of the
````

Before: `class RestartTimer {`

## Line 67

````cpp
/// simulation, not only those with a scenario goal, has stood idle for `shuttle_pause_seconds`,
````

Before: `class RestartTimer {`

## Line 68

````cpp
/// counted in steps of the current step. A scene whose movers keep working (the workload on) therefore never
````

Before: `class RestartTimer {`

## Line 69

````cpp
/// restarts. Use one timer per simulation.
````

Before: `class RestartTimer {`

## Line 72

````cpp
/// Observes `simulation` after it advanced; true when the scene is due to restart. The
````

Before: `bool due(const Simulation &simulation);`

## Line 73

````cpp
/// pause counts from the tick of the first call that saw every mover idle, and a call
````

Before: `bool due(const Simulation &simulation);`

## Line 74

````cpp
/// that sees a mover under way starts it over; calling it after every advance is enough.
````

Before: `bool due(const Simulation &simulation);`

## Line 75

````cpp
/// Called once per frame, the pause can last up to one frame of ticks longer.
````

Before: `bool due(const Simulation &simulation);`

## Line 79

````cpp
/// Tick at which every mover was first seen idle; empty while one is under way.
````

Before: `std::optional<std::uint64_t> settled_;`

## Line 82

````cpp
// namespace i4sim
````
