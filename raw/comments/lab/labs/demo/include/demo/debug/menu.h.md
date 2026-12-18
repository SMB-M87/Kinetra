# Comments of labs/demo/include/demo/debug/menu.h

Raw material, not published: the comments removed from `labs/demo/include/demo/debug/menu.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The Demo's debug menu without a window: its rows over the menu's choices
````

Before: `#include "demo/application.h"`

## Line 3

````cpp
// (demo/debug/choices.h) and the application, as Dotio's dotio/debug/menu.h. The session
````

Before: `#include "demo/application.h"`

## Line 4

````cpp
// (src/presentation/session.cpp) adds the menu widget, the settings panel and the drawing.
````

Before: `#include "demo/application.h"`

## Line 14

````cpp
/// Limits of the tuning rows, as {minimum, maximum, step, whether the step is a factor}.
````

Before: `namespace tuning_step {`

## Line 15

````cpp
/// They keep every value valid for demo::validate() and for the steering code.
````

Before: `namespace tuning_step {`

## Line 22

````cpp
// namespace tuning_step
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 24

````cpp
/// The rows of the Demo's debug menu in display order, over `choices` and `application`: the
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 25

````cpp
/// headings SIMULATION, LAYERS, MOTION, AGENTS and SYSTEMS, each followed by its rows while it
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 26

````cpp
/// is open (DebugChoices::folds), then, below a rule, RESET PARAMETERS. SIMULATION ends with
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 27

````cpp
/// ZOOM and GHOST CAMERA. At most one section is open; SIMULATION is at the start. SCENARIOS
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 28

````cpp
/// is the settings panel's, not a row here.
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 29

````cpp
///
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 30

````cpp
/// SIMULATION holds RUNNING, SINGLE TICK, UPS, FPS and GRAVITY (Application::gravity). LAYERS
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 31

````cpp
/// switches DebugChoices::layers; a layer lists its parts while it is on, and SEPARATION only
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 32

````cpp
/// under legacy steering. MOTION lists the rows of the chosen avoidance model only: HORIZON and
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 33

````cpp
/// PASSING BIAS for RECIPROCAL, LOOKAHEAD, SEPARATION and SEP WEIGHT for LEGACY. AGENTS lists
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 34

````cpp
/// WANDER REACH and WANDER JITTER only while agents wander by steering, and ends with CLICK
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 35

````cpp
/// SETS GOAL and PASSING. SYSTEMS has a check per system of tick_systems with a row, in tick
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 36

````cpp
/// order, which switches it off and on (Application::tick_pipeline()). RESET PARAMETERS
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 37

````cpp
/// restores the application's tuning and DebugChoices::reset_parameters(), and switches every
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 38

````cpp
/// system of tick_systems on again.
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 39

````cpp
///
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 40

````cpp
/// One frame is: debug_menu() for the menu's update, DebugChoices::apply() on the frame's
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 41

````cpp
/// commands, Application::advance(), DebugChoices::zoom's observe(), and debug_menu() again for
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 42

````cpp
/// drawing. The rows follow the contract of kinetra::DebugEntry: they refer to `application`
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 43

````cpp
/// and `choices`, which must both outlive them.
````

Before: `std::vector<kinetra::DebugEntry> debug_menu(Application &application, DebugChoices &choices);`

## Line 45

````cpp
// namespace demo
````
