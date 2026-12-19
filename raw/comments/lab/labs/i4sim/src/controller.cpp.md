# Comments of labs/i4sim/src/controller.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/controller.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Size of the RUN button in screen pixels, and the margin it keeps from the viewport's sides.
````

Before: `constexpr Vec2 start_button_size{200, 40};`

## Line 20

````cpp
// namespace
````

Before: `const kinetra::Bindings<FactoryAction> &bindings() {`

## Line 80

````cpp
// A close leaves nothing for the selection to index.
````

Before: `if (!blueprint_.begin_frame(elapsed)) {`

## Line 97

````cpp
// The fit reads the floor; a call without a blueprint, which the contract excludes,
````

Before: `if (loaded())`

## Line 98

````cpp
// leaves the camera alone.
````

Before: `if (loaded())`

## Line 137

````cpp
// A producer is picked within its drawn symbol: half the larger cell side.
````

Before: `const auto cell = simulation.blueprint().cell_size;`

## Line 152

````cpp
// The left click or a tap at the pointer; the right click at the mouse.
````

Before: `const bool clicked = actions.point.started;`

## Line 171

````cpp
// Shift+right-click inspects in Dotio, so here it selects without holding or blocking.
````

Before: `pick(point, right_clicked && !shift);`

## Line 178

````cpp
// The overload below rejects the same values, but only after the time keys were applied.
````

Before: `if (!std::isfinite(elapsed) || elapsed < 0)`

## Line 187

````cpp
// Simulation::advance rejects the same values, but only after the input was applied.
````

Before: `if (!std::isfinite(elapsed) || elapsed < 0)`

## Line 194

````cpp
// The ZOOM row's steps are taken even outside debug mode, so none is left over for the
````

Before: `const bool wheel_zooms = panels.debug_mode && !panels.pointer_captured;`

## Line 195

````cpp
// frame that switches it on.
````

Before: `const bool wheel_zooms = panels.debug_mode && !panels.pointer_captured;`

## Line 200

````cpp
// The forces are drawn in debug mode and listed by the inspector of a selected mover. The
````

Before: `blueprint_.simulation().keep_steering(true);`

## Line 201

````cpp
// kept steering shows another choice at once, also while paused.
````

Before: `blueprint_.simulation().keep_steering(true);`

## Line 205

````cpp
// A replay of a restarting scene is a new simulation; one that failed closed the
````

Before: `if (blueprint_.advance(elapsed)) {`

## Line 206

````cpp
// blueprint, so the frame ends with nothing of it left to read.
````

Before: `if (blueprint_.advance(elapsed)) {`

## Line 219

````cpp
// namespace i4sim
````
