# Comments of labs/i4sim/include/i4sim/control/view_control.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/control/view_control.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the i4sim session shows and from where: the debug layers, the selection, the camera
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 3

````cpp
// with its fit, zoom row and lock, and the trails of the AIDS layer. Headless, so the rules
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 4

````cpp
// of the view are tested without a window.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 18

````cpp
/// The view's choices for one session: which layers are selected, which mover or producer
````

Before: `class ViewControl {`

## Line 19

````cpp
/// is inspected, where the camera looks and whether it follows the selected mover, and the
````

Before: `class ViewControl {`

## Line 20

````cpp
/// trails the AIDS layer draws.
````

Before: `class ViewControl {`

## Line 21

````cpp
///
````

Before: `class ViewControl {`

## Line 22

````cpp
/// It reads a simulation where a function takes one and never changes it; the controller
````

Before: `class ViewControl {`

## Line 23

````cpp
/// turns the operator's input into these choices (FactoryController). A selection is an index
````

Before: `class ViewControl {`

## Line 24

````cpp
/// into the simulation it was made in: forget_selection() whenever that simulation is
````

Before: `class ViewControl {`

## Line 25

````cpp
/// replaced. Positions are factory millimeters with Y down; the camera's world has Y up
````

Before: `class ViewControl {`

## Line 26

````cpp
/// (kinetra::flip_y). Not thread-safe. Not copyable or movable, because the ZOOM row refers
````

Before: `class ViewControl {`

## Line 27

````cpp
/// to it (zoom()).
````

Before: `class ViewControl {`

## Line 34

````cpp
/// Which debug layers are selected: every layer and part but the heatmap, the contact
````

Before: `const ViewLayers &layers() const { return layers_; }`

## Line 35

````cpp
/// shapes, AIDS and ALL BODIES at the start.
````

Before: `const ViewLayers &layers() const { return layers_; }`

## Line 37

````cpp
/// Turns `layer` on or off, as its key or its menu row does.
````

Before: `void toggle_layer(Layer layer) { layers_.toggle(layer); }`

## Line 40

````cpp
/// The mover that is inspected, by index into Simulation::fleet().movers.
````

Before: `std::optional<std::size_t> selected_mover() const { return selected_mover_; }`

## Line 42

````cpp
/// The producer that is inspected, by index into Simulation::production().producers().
````

Before: `std::optional<std::size_t> selected_producer() const { return selected_producer_; }`

## Line 44

````cpp
/// Inspects mover `index` and no producer.
````

Before: `void select_mover(std::size_t index) {`

## Line 49

````cpp
/// Inspects producer `index`; the mover selection stays, for the next Shift+click.
````

Before: `void select_producer(std::size_t index) { selected_producer_ = index; }`

## Line 51

````cpp
/// Closes the inspector and forgets the mover targeted by the next Shift+click.
````

Before: `void clear_selected_mover() { selected_mover_.reset(); }`

## Line 53

````cpp
/// Stops inspecting the producer.
````

Before: `void clear_selected_producer() { selected_producer_.reset(); }`

## Line 55

````cpp
/// Forgets both selections, for a simulation that replaced or closed the one they index.
````

Before: `void forget_selection() {`

## Line 61

````cpp
/// The inspector's check LOCKED: while it is on and a mover is selected, follow_selected()
````

Before: `bool camera_locked() const { return camera_locked_; }`

## Line 62

````cpp
/// centers the camera on where that mover is drawn. Panning by hand, F and FRAME SCENE
````

Before: `bool camera_locked() const { return camera_locked_; }`

## Line 63

````cpp
/// clear it.
````

Before: `bool camera_locked() const { return camera_locked_; }`

## Line 65

````cpp
/// Turns LOCKED over, as a click on the inspector's check does.
````

Before: `void toggle_camera_lock() { camera_locked_ = !camera_locked_; }`

## Line 68

````cpp
/// Asks for a camera fit at the next update_camera(), as a load does.
````

Before: `void fit_later() { fit_pending_ = true; }`

## Line 70

````cpp
/// The FRAME SCENE entry: a fit at the next update_camera(), and LOCKED off.
````

Before: `void frame_scene() {`

## Line 75

````cpp
/// The F key: fits `camera` to a floor of `floor` millimeters now, and LOCKED off.
````

Before: `void frame_scene_now(kinetra::Camera2D &camera, Vec2 floor);`

## Line 77

````cpp
/// Fits `camera` to a floor of `floor` millimeters when a fit is pending: the floor fills
````

Before: `void update_camera(kinetra::Camera2D &camera, Vec2 floor);`

## Line 78

````cpp
/// 90% of the viewport below the 120 pixels kept for the toolbar and the HUD, centered,
````

Before: `void update_camera(kinetra::Camera2D &camera, Vec2 floor);`

## Line 79

````cpp
/// and never below the zoom limits' minimum.
````

Before: `void update_camera(kinetra::Camera2D &camera, Vec2 floor);`

## Line 81

````cpp
/// Zooms `camera` by `wheel_steps` and by the steps the ZOOM row collected, within the
````

Before: `void move_camera(kinetra::Camera2D &camera, float wheel_steps, Vec2 pan, double elapsed);`

## Line 82

````cpp
/// zoom limits (zero steps still clamp), then pans it in direction `pan` at 400 screen
````

Before: `void move_camera(kinetra::Camera2D &camera, float wheel_steps, Vec2 pan, double elapsed);`

## Line 83

````cpp
/// pixels per second for `elapsed` seconds, capped at 0.1 s. A pan clears LOCKED.
````

Before: `void move_camera(kinetra::Camera2D &camera, float wheel_steps, Vec2 pan, double elapsed);`

## Line 85

````cpp
/// While LOCKED and a mover of `simulation` is selected, centers `camera` on where that
````

Before: `void follow_selected(kinetra::Camera2D &camera, const Simulation &simulation) const;`

## Line 86

````cpp
/// mover is drawn between its last two ticks.
````

Before: `void follow_selected(kinetra::Camera2D &camera, const Simulation &simulation) const;`

## Line 88

````cpp
/// The ZOOM row's state: the zoom it shows and the steps its buttons asked for.
````

Before: `kinetra::ZoomControl &zoom() { return zoom_; }`

## Line 91

````cpp
/// Which movers the AIDS layer shows in `debug_mode`: none outside debug mode or without
````

Before: `kinetra::AidedBodies aided_movers(bool debug_mode) const;`

## Line 92

````cpp
/// AIDS, every mover with ALL BODIES, and otherwise the selected one.
````

Before: `kinetra::AidedBodies aided_movers(bool debug_mode) const;`

## Line 94

````cpp
/// How long a trail of the AIDS layer is, in simulated seconds.
````

Before: `static constexpr double trail_seconds = 3;`

## Line 96

````cpp
/// Where mover `index` was drawn in the last trail_seconds of simulated time, while the
````

Before: `const kinetra::Trail *trail(std::size_t index) const {`

## Line 97

````cpp
/// AIDS layer keeps its trail in debug mode: the selected mover's, or with ALL BODIES every
````

Before: `const kinetra::Trail *trail(std::size_t index) const {`

## Line 98

````cpp
/// mover's. Null for another mover. Valid until the next update_trails().
````

Before: `const kinetra::Trail *trail(std::size_t index) const {`

## Line 102

````cpp
/// Adds where the movers of `simulation` whose aids show in `debug_mode` are drawn now to
````

Before: `void update_trails(const Simulation &simulation, bool debug_mode);`

## Line 103

````cpp
/// their trails, and forgets the others; with TRAIL off, forgets every trail.
````

Before: `void update_trails(const Simulation &simulation, bool debug_mode);`

## Line 111

````cpp
/// The menu's ZOOM row and the steps its buttons asked for.
````

Before: `kinetra::ZoomControl zoom_;`

## Line 113

````cpp
/// Per mover, its trail while the AIDS layer keeps one (trail()).
````

Before: `std::vector<std::optional<kinetra::Trail>> trails_;`

## Line 116

````cpp
// namespace i4sim
````
