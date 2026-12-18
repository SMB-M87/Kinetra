# Comments of labs/i4sim/include/i4sim/control/controller_menu.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/control/controller_menu.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The rows of the i4sim session's debug menu, built over the loaded blueprint and the view.
````

Before: `#include "i4sim/control/blueprint_session.h"`

## Line 3

````cpp
// Headless, so every row is tested without a window.
````

Before: `#include "i4sim/control/blueprint_session.h"`

## Line 16

````cpp
/// Gives the color a debug layer is drawn in, for the swatch of its menu row; empty for a
````

Before: `using LayerColors = std::function<std::optional<kinetra::Color>(Layer)>;`

## Line 17

````cpp
/// layer without one color. The drawing code owns the colors (layer_color in world_view.h).
````

Before: `using LayerColors = std::function<std::optional<kinetra::Color>(Layer)>;`

## Line 20

````cpp
/// The debug menu: its rows over a BlueprintSession and a ViewControl, which section and
````

Before: `class ControllerMenu {`

## Line 21

````cpp
/// which list are open, and the FPS row's setting.
````

Before: `class ControllerMenu {`

## Line 22

````cpp
///
````

Before: `class ControllerMenu {`

## Line 23

````cpp
/// The rows read and command the blueprint's simulation, so entries() requires a loaded
````

Before: `class ControllerMenu {`

## Line 24

````cpp
/// blueprint. The menu refers to the session and the view it was built with, which must
````

Before: `class ControllerMenu {`

## Line 25

````cpp
/// outlive it. Not thread-safe. Not copyable or movable, because the entries refer to it.
````

Before: `class ControllerMenu {`

## Line 26

````cpp
/// The entries follow the contract of kinetra::DebugEntry: call their functions only while
````

Before: `class ControllerMenu {`

## Line 27

````cpp
/// the menu, the session and the view are alive, and ask for new entries after any of them
````

Before: `class ControllerMenu {`

## Line 28

````cpp
/// ran.
````

Before: `class ControllerMenu {`

## Line 35

````cpp
/// The rows of the debug menu, in display order: the headings SIMULATION, LAYERS, MOTION,
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 36

````cpp
/// TRAFFIC and SYSTEMS, each followed by its rows while it is open; SIMULATION ends with ZOOM
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 37

````cpp
/// and FRAME SCENE. SYSTEMS holds a check per motion system with a row in
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 38

````cpp
/// `detail::motion_systems`, in tick order, on while it runs, a debug function. At most one
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 39

````cpp
/// section is open; SIMULATION is open at the start. A click on a heading opens that section
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 40

````cpp
/// and closes the other, or closes it when it was open (kinetra::DebugFolds). PROFILE and
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 41

````cpp
/// PLANNER open a list of their values below them; choosing a value closes the list. RESET
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 42

````cpp
/// PARAMETERS also switches every motion system on again. A layer row gets the swatch `colors`
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 43

````cpp
/// gives for its layer; without `colors` no row has one.
````

Before: `std::vector<kinetra::DebugEntry> entries(const LayerColors &colors = {});`

## Line 45

````cpp
/// The FPS row's setting, in the SIMULATION section after UPS; the session applies it to
````

Before: `kinetra::FrameRateSetting &frame_rate() { return frame_rate_; }`

## Line 46

````cpp
/// the runtime once per drawn frame. It outlives every loaded blueprint.
````

Before: `kinetra::FrameRateSetting &frame_rate() { return frame_rate_; }`

## Line 56

````cpp
/// The switches of the motion tick as kinetra::add_system_rows reads and clicks them.
````

Before: `struct MotionSwitches {`

## Line 57

````cpp
/// It asks the session for its simulation at every read and click, so the rows follow a
````

Before: `struct MotionSwitches {`

## Line 58

````cpp
/// restart or a replay that replaced the simulation.
````

Before: `struct MotionSwitches {`

## Line 70

````cpp
/// Which section and which list of the debug menu are open.
````

Before: `kinetra::DebugFolds folds_{"SIMULATION"};`

## Line 73

````cpp
// namespace i4sim
````
