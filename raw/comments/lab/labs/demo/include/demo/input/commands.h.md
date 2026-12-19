# Comments of labs/demo/include/demo/input/commands.h

Raw material, not published: the comments removed from `labs/demo/include/demo/input/commands.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Simulated seconds per tick: the simulation's physics step, the same at every UPS.
````

Before: `inline constexpr double tick_seconds = 1.0 / 120;`

## Line 11

````cpp
/// The UPS at which the simulation runs in real time.
````

Before: `inline constexpr std::uint64_t real_time_ups = 120;`

## Line 13

````cpp
/// Most ticks a frame runs when nothing else limits it: the backlog cap of the Demo's clock
````

Before: `inline constexpr std::uint64_t default_tick_limit = 16;`

## Line 14

````cpp
/// before its UPS could be set. The session replaces it with what its kinetra::TickBudget
````

Before: `inline constexpr std::uint64_t default_tick_limit = 16;`

## Line 15

````cpp
/// allows.
````

Before: `inline constexpr std::uint64_t default_tick_limit = 16;`

## Line 18

````cpp
/// What a click asks for.
````

Before: `enum class PointerAction {`

## Line 20

````cpp
/// Select the agent under the pointer, command the selected agent there, or
````

Before: `walk,`

## Line 21

````cpp
/// else walk the player there.
````

Before: `walk,`

## Line 23

````cpp
/// Walk the player there, also while an agent is selected; never selects (Shift with a
````

Before: `walk_player,`

## Line 24

````cpp
/// click).
````

Before: `walk_player,`

## Line 26

````cpp
/// Move the player there at once; only with the ghost camera.
````

Before: `teleport,`

## Line 28

````cpp
/// Command every awake agent there.
````

Before: `target_agents,`

## Line 30

````cpp
/// Forget the selected agent.
````

Before: `clear_selection,`

## Line 33

````cpp
/// One click of a frame.
````

Before: `struct PointerCommand {`

## Line 36

````cpp
/// Where the click was, in logical window pixels.
````

Before: `kinetra::Vec2 screen_position{};`

## Line 40

````cpp
/// One frame of intent. Toggles occur once per frame; held controls feed every fixed tick.
````

Before: `struct FrameCommands {`

## Line 41

````cpp
/// Pointer positions are logical pixels, resolved after camera changes in the same frame.
````

Before: `struct FrameCommands {`

## Line 43

````cpp
/// Held movement and rotation, applied on every tick of the frame.
````

Before: `PlayerControl player;`

## Line 45

````cpp
/// Direction the ghost camera moves in, in world axes; its length scales the speed.
````

Before: `kinetra::Vec2 camera_pan{};`

## Line 47

````cpp
/// Mouse-wheel notches, positive to zoom in.
````

Before: `float zoom_steps{};`

## Line 49

````cpp
/// Debug Mode is on, which also lets gravity act outside Gravity (Application::gravity);
````

Before: `bool debug{}, ghost{}, forces{};`

## Line 50

````cpp
/// the ghost camera is on (only in Debug Mode); steering forces show, so the simulation records
````

Before: `bool debug{}, ghost{}, forces{};`

## Line 51

````cpp
/// them.
````

Before: `bool debug{}, ghost{}, forces{};`

## Line 53

````cpp
/// For which bodies the simulation records the motion aids, and whether the trails of those
````

Before: `kinetra::AidedBodies aids{kinetra::AidedBodies::none};`

## Line 54

````cpp
/// bodies are kept (the AIDS layer and its parts).
````

Before: `kinetra::AidedBodies aids{kinetra::AidedBodies::none};`

## Line 57

````cpp
/// Turns the camera lock over: the inspector's check LOCKED was clicked.
````

Before: `bool toggle_lock{};`

## Line 59

````cpp
/// Agents use reciprocal avoidance rather than legacy steering.
````

Before: `bool reciprocal_avoidance{true};`

## Line 61

````cpp
/// Agents on commanded travel pass each other head-on in agreed side lanes.
````

Before: `bool passing{};`

## Line 63

````cpp
/// Ticks per elapsed second, at least one: real_time_ups is real time, half of it half
````

Before: `std::uint64_t ups{real_time_ups};`

## Line 64

````cpp
/// speed. The base rate that slow motion (Application::time()) is a factor on. The camera
````

Before: `std::uint64_t ups{real_time_ups};`

## Line 65

````cpp
/// is not slowed down.
````

Before: `std::uint64_t ups{real_time_ups};`

## Line 67

````cpp
/// The most ticks this frame may run; a longer backlog is dropped, so a UPS the processor
````

Before: `std::uint64_t tick_limit{default_tick_limit};`

## Line 68

````cpp
/// cannot reach slows the simulation down instead of the window.
````

Before: `std::uint64_t tick_limit{default_tick_limit};`

## Line 70

````cpp
/// The frame's click, if any.
````

Before: `std::optional<PointerCommand> pointer;`

## Line 74

````cpp
/// Outcome of the last pointer action, for the status text.
````

Before: `enum class ActionResult {`

## Line 76

````cpp
/// No pointer action yet.
````

Before: `none,`

## Line 78

````cpp
/// The player walks along a planned route.
````

Before: `walking,`

## Line 80

````cpp
/// No route reaches the clicked point.
````

Before: `no_route,`

## Line 83

````cpp
/// The teleport destination overlaps a body or lies outside the view.
````

Before: `teleport_blocked,`

## Line 85

````cpp
/// Every awake agent got the clicked point as its goal.
````

Before: `agent_goals_set,`

## Line 89

````cpp
// namespace demo
````
