# Comments of labs/i4sim/include/i4sim/presentation/session.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/presentation/session.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Camera zoom before a blueprint is loaded and fitted, in pixels per millimeter.
````

Before: `inline constexpr float initial_zoom = 25;`

## Line 11

````cpp
/// Creates the graphical i4sim session: the blueprint screen for the catalog in `directory`,
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 12

````cpp
/// and after a choice the factory with its HUD, debug menu and settings panel.
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 13

````cpp
///
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 14

````cpp
/// Without `initial_blueprint` it opens on the blueprint screen, where Escape or M ask for
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 15

````cpp
/// the menu; with one it loads that file, and stays on the blueprint screen with the error
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 16

````cpp
/// when loading fails. `seed` seeds every simulation of the session, `running` starts a
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 17

````cpp
/// loaded blueprint unpaused, and `updates_per_second` is its initial tick rate. `guide` is
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 18

````cpp
/// what the launcher keeps for the run (kinetra_lab::GuideMemory: CALM MODE, SOUND and the
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 19

````cpp
/// store); a fresh one when null.
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 20

````cpp
/// Throws std::invalid_argument for an update rate outside 1..10000.
````

Before: `std::unique_ptr<kinetra_lab::Session> create_session(`

## Line 25

````cpp
// namespace i4sim
````
