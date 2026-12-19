# Comments of tools/capture/include/capture/scenes/busy_stretch.h

Raw material, not published: the comments removed from `tools/capture/include/capture/scenes/busy_stretch.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Where the busiest stretch of the captured i4sim floor begins, measured headless, so the
````

Before: `#include "capture/scenes/scenes.h"`

## Line 3

````cpp
// i4sim captures show its movers driving whatever the simulation's timing is.
````

Before: `#include "capture/scenes/scenes.h"`

## Line 16

````cpp
/// Speed above which a mover counts as driving, in millimeters per step; movers drive at 2 at
````

Before: `inline constexpr float driving_speed = 0.3f;`

## Line 17

````cpp
/// the default step.
````

Before: `inline constexpr float driving_speed = 0.3f;`

## Line 20

````cpp
/// Runs the actions of the rows labelled `labels` on the debug menu of `controller`, each on
````

Before: `void apply_menu_clicks(i4sim::FactoryController &controller, std::span<const std::string_view> labels);`

## Line 21

````cpp
/// the menu as the click finds it, which is what the session does for a click on that row.
````

Before: `void apply_menu_clicks(i4sim::FactoryController &controller, std::span<const std::string_view> labels);`

## Line 22

````cpp
///
````

Before: `void apply_menu_clicks(i4sim::FactoryController &controller, std::span<const std::string_view> labels);`

## Line 23

````cpp
/// Throws std::runtime_error that names the label when no row has it or the row has no
````

Before: `void apply_menu_clicks(i4sim::FactoryController &controller, std::span<const std::string_view> labels);`

## Line 24

````cpp
/// action: the menu changed, and the clicks in scenes.h must follow. `controller` must have
````

Before: `void apply_menu_clicks(i4sim::FactoryController &controller, std::span<const std::string_view> labels);`

## Line 25

````cpp
/// a blueprint loaded.
````

Before: `void apply_menu_clicks(i4sim::FactoryController &controller, std::span<const std::string_view> labels);`

## Line 28

````cpp
/// The number of movers driving after each of the first `steps` steps of Stage::step_seconds
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 29

````cpp
/// of the i4sim floor `blueprint`, counted from the step after the one that starts it with
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 30

````cpp
/// Space.
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 31

````cpp
///
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 32

````cpp
/// Runs the floor in a FactoryController, the headless half of the i4sim session, with the
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 33

````cpp
/// stage's seed, update rate and step length and with i4sim_motion_clicks applied first, so
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 34

````cpp
/// it is the run the captured session makes. Throws std::runtime_error when the blueprint
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 35

````cpp
/// cannot be loaded or a click does not find its row, std::invalid_argument for a negative
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 36

````cpp
/// `steps`.
````

Before: `std::vector<int> driving_movers(const std::filesystem::path &blueprint, int steps);`

## Line 39

````cpp
/// Index at which the `window` consecutive entries of `activity` with the largest sum begin,
````

Before: `int busiest_window_start(std::span<const int> activity, int window, int stride);`

## Line 40

````cpp
/// among the indices that are multiples of `stride`; the earliest when several are equal.
````

Before: `int busiest_window_start(std::span<const int> activity, int window, int stride);`

## Line 41

````cpp
/// Throws std::invalid_argument when `window` or `stride` is not positive or `activity` has
````

Before: `int busiest_window_start(std::span<const int> activity, int window, int stride);`

## Line 42

````cpp
/// fewer than `window` entries.
````

Before: `int busiest_window_start(std::span<const int> activity, int window, int stride);`

## Line 44

````cpp
// namespace capture
````
