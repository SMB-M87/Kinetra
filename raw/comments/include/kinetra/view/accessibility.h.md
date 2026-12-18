# Comments of include/kinetra/view/accessibility.h

Raw material, not published: the comments removed from `include/kinetra/view/accessibility.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The player's accessibility settings (SMB-M87/Kinetra-Lab#501): one value that an application
````

Before: `namespace kinetra {`

## Line 3

````cpp
// keeps for the whole run, shows as rows of the settings panel (calm_mode_row() in
````

Before: `namespace kinetra {`

## Line 4

````cpp
// runtime/settings_view.h) and turns into a look with ui::theme_for() (view/ui/theme.h).
````

Before: `namespace kinetra {`

## Line 8

````cpp
/// The settings an application keeps for the whole run, across its sessions. A plain value:
````

Before: `struct Accessibility {`

## Line 9

````cpp
/// the application owns it, and the settings rows borrow its flags.
````

Before: `struct Accessibility {`

## Line 11

````cpp
/// Calm mode: no screen shake, no flashes and no fast transitions (ui::Motion). Movement,
````

Before: `bool calm{false};`

## Line 12

````cpp
/// trails and the simulation's speed stay as they are, because they carry the content.
````

Before: `bool calm{false};`

## Line 16

````cpp
/// A brightness or size change that repeats more than this many times a second counts as a
````

Before: `inline constexpr float calm_flashes_per_second = 3;`

## Line 17

````cpp
/// flash (WCAG 2.2, success criterion 2.3.1, "Three Flashes or Below Threshold"), as does every
````

Before: `inline constexpr float calm_flashes_per_second = 3;`

## Line 18

````cpp
/// full-screen flash. Under calm mode (ui::Motion::flashes false) these are switched off, along
````

Before: `inline constexpr float calm_flashes_per_second = 3;`

## Line 19

````cpp
/// with every hit, pickup or surprise flash.
````

Before: `inline constexpr float calm_flashes_per_second = 3;`

## Line 22

````cpp
// namespace kinetra
````
