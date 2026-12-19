# Comments of labs/i4sim/src/presentation/blueprint_screen.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/presentation/blueprint_screen.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````cpp
// LAUNCHER leaves i4sim, so the launcher is one click away.
````

Before: `menu_ = std::make_unique<LaunchMenu>(choices(), "I4SIM LOADSCREEN", LauncherButton::every_page);`

## Line 57

````cpp
// The cards of the page draw() shows.
````

Before: `const std::size_t first = menu_->page() * MenuLayout::page_size;`

## Line 79

````cpp
// The message sits at the bottom, as below the menu when blueprints load, and may use
````

Before: `hud::draw_error(runtime, message, 1, hud::lines_below(runtime.camera.viewport, top(2)));`

## Line 80

````cpp
// every line below the two above; it can hold a long path.
````

Before: `hud::draw_error(runtime, message, 1, hud::lines_below(runtime.camera.viewport, top(2)));`

## Line 84

````cpp
// namespace i4sim
````
