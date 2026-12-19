# Comments of labs/demo/include/demo/debug/choices.h

Raw material, not published: the comments removed from `labs/demo/include/demo/debug/choices.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the Demo's debug menu has chosen, and the part of a frame's commands that follows from
````

Before: `#include "demo/debug/layers.h"`

## Line 3

````cpp
// it. The menu's rows (demo/debug/menu.h) change these choices; the session reads them.
````

Before: `#include "demo/debug/layers.h"`

## Line 15

````cpp
/// The one store of what the Demo's debug menu has chosen: its open section, the layers, the
````

Before: `struct DebugChoices {`

## Line 16

````cpp
/// ghost camera, CLICK SETS GOAL, the avoidance model, PASSING, the UPS, the FPS setting, the
````

Before: `struct DebugChoices {`

## Line 17

````cpp
/// ZOOM row, and a pause or single tick a row asked for. Gravity and the tuning are the
````

Before: `struct DebugChoices {`

## Line 18

````cpp
/// application's (Application::gravity, Application::tuning); the rows change them there.
````

Before: `struct DebugChoices {`

## Line 19

````cpp
///
````

Before: `struct DebugChoices {`

## Line 20

````cpp
/// A plain store without invariants between its members: the menu's rows bind to them and
````

Before: `struct DebugChoices {`

## Line 21

````cpp
/// keep each within its row's limits. Not copyable, because the rows refer to it, as they do
````

Before: `struct DebugChoices {`

## Line 22

````cpp
/// to the kinetra::DebugFolds and kinetra::ZoomControl it holds.
````

Before: `struct DebugChoices {`

## Line 24

````cpp
/// Which section of the menu is open, and which list of values; SIMULATION at the start.
````

Before: `kinetra::DebugFolds folds{"SIMULATION"};`

## Line 26

````cpp
/// The selected debug layers; drawn_layers() gives what a frame draws.
````

Before: `Layers layers{starting_layers};`

## Line 28

````cpp
/// GHOST CAMERA, which apply() switches off outside Debug Mode; CLICK SETS GOAL.
````

Before: `bool ghost{}, click_sets_goal{};`

## Line 30

````cpp
/// AVOIDANCE: the reciprocal model (the default) rather than legacy steering.
````

Before: `bool reciprocal_avoidance{true};`

## Line 32

````cpp
/// PASSING: agents on commanded travel pass each other in agreed lanes.
````

Before: `bool passing{};`

## Line 34

````cpp
/// Ticks per second, as the UPS row set it; at least one.
````

Before: `std::uint64_t ups{real_time_ups};`

## Line 36

````cpp
/// The FPS row's setting; the session applies it to the runtime once per drawn frame.
````

Before: `kinetra::FrameRateSetting frame_rate;`

## Line 38

````cpp
/// The ZOOM row: the camera's zoom it shows (observe() after the application advanced) and
````

Before: `kinetra::ZoomControl zoom;`

## Line 39

````cpp
/// the steps its buttons asked for, which apply() takes.
````

Before: `kinetra::ZoomControl zoom;`

## Line 41

````cpp
/// The layers to draw: the selected ones in `debug_mode`, none outside it.
````

Before: `Layers drawn_layers(bool debug_mode) const { return debug_mode ? layers : Layers{}; }`

## Line 44

````cpp
/// Completes `commands`, which hold the frame's keyboard and pointer intent, with what the
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 45

````cpp
/// choices decide: debug mode, what the simulation records for the layers, ghost camera,
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 46

````cpp
/// avoidance model, PASSING, the UPS, and the zoom steps of `wheel` and of the ZOOM row. The
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 47

````cpp
/// RUNNING and SINGLE TICK rows act on the application's time at once (Application::time()).
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 48

````cpp
///
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 49

````cpp
/// Outside `debug_mode` no layer shows, the ghost camera is switched off and the wheel
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 50

````cpp
/// does not zoom; the application then turns gravity off outside Gravity
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 51

````cpp
/// (Application::gravity). While `pointer_captured` (the pointer is on a panel) the wheel
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 52

````cpp
/// does not zoom either and the frame's pointer command is dropped. With CLICK SETS GOAL
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 53

````cpp
/// on, a walk click in debug mode becomes a goal for every awake agent.
````

Before: `void apply(FrameCommands &commands, bool debug_mode, bool pointer_captured, float wheel);`

## Line 56

````cpp
/// What RESET PARAMETERS restores of the choices: the reciprocal avoidance model, PASSING
````

Before: `void reset_parameters();`

## Line 57

````cpp
/// off and the real-time UPS. The layers, the ghost camera, CLICK SETS GOAL, the FPS
````

Before: `void reset_parameters();`

## Line 58

````cpp
/// setting, the zoom and the open section stay.
````

Before: `void reset_parameters();`

## Line 61

````cpp
// namespace demo
````
