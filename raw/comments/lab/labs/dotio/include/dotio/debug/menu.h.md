# Comments of labs/dotio/include/dotio/debug/menu.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/debug/menu.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 10

````cpp
/// The rows of Dotio's debug menu for `application`, as Application::debug_entries() describes
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application);`

## Line 11

````cpp
/// them: the sections SIMULATION, LAYERS, ENEMIES, SPAWNING and SYSTEMS, then ZOOM, GHOST
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application);`

## Line 12

````cpp
/// CAMERA and RESET PARAMETERS. The rows refer to `application`, which must outlive them.
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application);`

## Line 14

````cpp
// namespace dotio
````
