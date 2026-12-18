# Comments of labs/i4sim/src/control/controller_menu.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/control/controller_menu.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Factor of one SPEED or FORCE step.
````

Before: `constexpr double parameter_step = 1.25;`

## Line 15

````cpp
/// Bounds of the STEP row, in steps per second: halving or doubling from the default 200
````

Before: `constexpr unsigned coarsest_menu_step = 25, finest_menu_step = 3200;`

## Line 16

````cpp
/// reaches them. The simulation accepts a wider range.
````

Before: `constexpr unsigned coarsest_menu_step = 25, finest_menu_step = 3200;`

## Line 19

````cpp
/// The choices of the PLANNER list, in menu order: two settings of MotionSettings shown as
````

Before: `enum class Planner { heat_astar, astar, off };`

## Line 20

````cpp
/// one list, because the heatmap only matters while routes are planned.
````

Before: `enum class Planner { heat_astar, astar, off };`

## Line 40

````cpp
/// Sets `motion` to `choice`. OFF keeps the heatmap setting, so choosing a planner again
````

Before: `void choose_planner(MotionSettings &motion, Planner choice) {`

## Line 41

````cpp
/// later restores the costs it had.
````

Before: `void choose_planner(MotionSettings &motion, Planner choice) {`

## Line 48

````cpp
/// A motion parameter for a menu row: three significant digits, and a whole number from 100
````

Before: `std::string number_text(double value) {`

## Line 49

````cpp
/// on, so 24000 reads as such rather than 2.4e+04; up to 1e9 it ends before the row's [-]
````

Before: `std::string number_text(double value) {`

## Line 50

````cpp
/// button, and larger values fall back to the exponent.
````

Before: `std::string number_text(double value) {`

## Line 59

````cpp
/// `motion` with its horizon moved by `delta` steps, within 1 and `longest_horizon_steps`.
````

Before: `void step_horizon(MotionSettings &motion, int delta) {`

## Line 66

````cpp
/// The debug layers in menu order with their row labels, each layer followed by its parts.
````

Before: `constexpr std::pair<std::string_view, Layer> layer_rows[]{{"GRID", Layer::grid},`

## Line 92

````cpp
/// The explain card of each row (labs/i4sim/docs/cards.md, "The debug menu"), per section.
````

Before: `using kinetra_lab::RowCard;`

## Line 142

````cpp
// namespace
````

Before: `ControllerMenu::ControllerMenu(BlueprintSession &blueprint, ViewControl &view)`

## Line 150

````cpp
// The rows act on the run's time, as the time keys and the toolbar's buttons do; the
````

Before: `kinetra_lab::add_run_rows(entries, blueprint_.time());`

## Line 151

````cpp
// simulation follows it at the frame's ticks.
````

Before: `kinetra_lab::add_run_rows(entries, blueprint_.time());`

## Line 173

````cpp
// As in Dotio, a layer lists its parts only while it is on.
````

Before: `if (parent != layer && !view_.layers().selected(parent))`

## Line 192

````cpp
// Configuring motion replans every route, so choosing the value in effect only closes
````

Before: `folds_.choices<SteeringProfile>(`

## Line 193

````cpp
// the list.
````

Before: `folds_.choices<SteeringProfile>(`

## Line 230

````cpp
// The step halves or doubles, and UPS with it; its own row, since the setter keeps UPS.
````

Before: `entries.push_back({.label = "STEP",`

## Line 255

````cpp
// Every motion system the SYSTEMS rows switched off runs again.
````

Before: `kinetra::enable_systems(switches_, detail::motion_systems);`

## Line 269

````cpp
// The legacy profiles keep the setting but ignore it; say so instead of hiding the row.
````

Before: `if (!supports_predictive_passing(blueprint_.simulation().motion_settings().profile))`

## Line 270

````cpp
// Entries are built anew after every change, so the value can be decided here.
````

Before: `if (!supports_predictive_passing(blueprint_.simulation().motion_settings().profile))`

## Line 302

````cpp
// namespace i4sim
````
