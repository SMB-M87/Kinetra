# Comments of labs/demo/tests/debug_menu_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/debug_menu_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the Demo's debug menu (demo/debug/menu.h, demo/debug/choices.h):
````

Before: `#include "../src/cards.h"`

## Line 2

````cpp
// which rows it lists, what they change in the application's tuning and in the choices, and
````

Before: `#include "../src/cards.h"`

## Line 3

````cpp
// which commands a frame gets from them.
````

Before: `#include "../src/cards.h"`

## Line 25

````cpp
/// An application with a few agents, the debug menu's choices and a camera at the Demo's zoom.
````

Before: `struct Fixture {`

## Line 35

````cpp
/// One frame as the session runs it, in debug mode, with `commands` as the frame's input.
````

Before: `void advance(FrameCommands commands = {}, double elapsed = 0) {`

## Line 47

````cpp
/// The row `label` of the menu as it stands.
````

Before: `kinetra::DebugEntry row(std::string_view label) {`

## Line 55

````cpp
/// Opens the section `label`, unless it is open already.
````

Before: `void open(std::string_view label) {`

## Line 64

````cpp
/// The commands the choices make of a frame without input.
````

Before: `FrameCommands applied(demo::DebugChoices &choices, bool debug_mode = true, bool pointer_captured = false,`

## Line 71

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 102

````cpp
// A scenario opens with VELOCITY and PATHS only.
````

Before: `for (const char *label : {"VELOCITY", "PATHS", "COLLISION SHAPES", "ACTIVE AGENTS"}) {`

## Line 111

````cpp
// FORCES is drawn in the colors of its parts, so its own row has none.
````

Before: `CHECK((f.row("FORCES").depth == 1 && !f.row("FORCES").active() && !f.row("FORCES").swatch));`

## Line 133

````cpp
// Label, depth and whether the row shows a swatch, in the menu's order.
````

Before: `struct Expected {`

## Line 166

````cpp
// A click on a row switches that row's layer alone; a second click switches it back.
````

Before: `const auto checks = [&] {`

## Line 174

````cpp
// The parents are left out: switching one off hides its parts.
````

Before: `for (std::size_t i = 0; i < rows.size(); ++i) {`

## Line 210

````cpp
// Terrain: the row starts off; on in debug mode, off outside it.
````

Before: `Fixture f;`

## Line 224

````cpp
// Gravity: the row starts on, and its choice holds also outside debug mode.
````

Before: `Application application(0, 42, demo::Scenario::gravity);`

## Line 258

````cpp
// Reciprocal avoidance, the default, has no separation to show.
````

Before: `CHECK(f.labels() == std::vector<std::string>{"SIMULATION", "LAYERS", "VELOCITY", "FORCES", "SEEK",`

## Line 263

````cpp
// RESULT, the acceleration that is applied, is a part like the others and starts on.
````

Before: `for (const auto &[label, color] : {std::pair{"SEEK", demo::layer_color::seek_force},`

## Line 277

````cpp
// Outside Debug Mode nothing is drawn, so nothing is recorded.
````

Before: `f.choices.apply(commands, false, false, 0);`

## Line 288

````cpp
// A part's row switches that part alone.
````

Before: `CHECK(f.choices.drawn_layers(true).shows(Layer::result));`

## Line 365

````cpp
// However often a row is clicked, the tuning stays valid and the scene keeps running.
````

Before: `const auto exhaust = [&](std::initializer_list<const char *> labels) {`

## Line 452

````cpp
// A single tick pauses a running scene and moves it by one tick, whatever time passes.
````

Before: `FrameCommands walk;`

## Line 506

````cpp
// Leaving debug mode: no layers, no gravity, and the camera returns to the player.
````

Before: `FrameCommands commands;`

## Line 517

````cpp
// Back in debug mode the layers and gravity return; the ghost camera stays off.
````

Before: `f.advance();`

## Line 578

````cpp
// The four aids start on with their colors; ALL BODIES starts off and has none.
````

Before: `for (const auto &[label, color] :`

## Line 598

````cpp
// Outside Debug Mode nothing is drawn, so nothing is recorded or kept.
````

Before: `commands = applied(f.choices, false);`

## Line 648

````cpp
// tick_systems names every system of the tick pipeline once, at its index.
````

Before: `static_assert(demo::tick_systems.size() == demo::Simulation::TickPipeline::size);`

## Line 674

````cpp
// The largest acceleration of an awake agent after the last tick.
````

Before: `const auto steered = [&scene] {`

## Line 710

````cpp
// PASSING ADAPTER has no row; a reset switches it on as well.
````

Before: `f.application.tick_pipeline().disable(3);`

## Line 728

````cpp
// Every section, every list of choices, every layer, and the rows of both avoidance
````

Before: `for (const bool reciprocal : {true, false})`

## Line 729

````cpp
// models and both wander modes.
````

Before: `for (const bool reciprocal : {true, false})`
