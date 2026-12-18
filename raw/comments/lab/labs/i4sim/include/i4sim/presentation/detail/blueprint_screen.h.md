# Comments of labs/i4sim/include/i4sim/presentation/detail/blueprint_screen.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/presentation/detail/blueprint_screen.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The screen an i4sim session shows while no blueprint is loaded: the catalog as a menu.
````

Before: `#include "i4sim/blueprint/blueprint.h"`

## Line 15

````cpp
/// What the blueprint screen asks its session to do after a frame of input.
````

Before: `enum class ScreenAction {`

## Line 18

````cpp
/// LAUNCHER was clicked, or Escape or M pressed: leave i4sim for the launcher.
````

Before: `leave,`

## Line 20

````cpp
/// EXIT was clicked: end the program.
````

Before: `exit,`

## Line 22

````cpp
/// A blueprint was chosen; `ScreenEvent::blueprint` is its path.
````

Before: `load,`

## Line 24

````cpp
/// Enter was pressed while the catalog is unavailable: try refresh() again.
````

Before: `rediscover,`

## Line 26

````cpp
/// The close button of the error panel over the menu was clicked: clear the message.
````

Before: `dismiss,`

## Line 29

````cpp
/// Outcome of one frame on the blueprint screen.
````

Before: `struct ScreenEvent {`

## Line 32

````cpp
/// The chosen file; set only for ScreenAction::load.
````

Before: `std::filesystem::path blueprint;`

## Line 36

````cpp
/// The blueprint catalog as one page of cards (i4sim::catalog_cards()): the scenes of its
````

Before: `class BlueprintScreen {`

## Line 37

````cpp
/// `showcase/` subdirectory, then one card per JSON file in the catalog directory, as the
````

Before: `class BlueprintScreen {`

## Line 38

````cpp
/// launcher's page of i4sim shows them. Reuses kinetra::LaunchMenu for layout, paging and
````

Before: `class BlueprintScreen {`

## Line 39

````cpp
/// picking, with a LAUNCHER button (kinetra::LauncherButton::every_page) beside EXIT.
````

Before: `class BlueprintScreen {`

## Line 40

````cpp
///
````

Before: `class BlueprintScreen {`

## Line 41

````cpp
/// A new screen has no catalog until refresh() succeeds. Without one it draws a load-error
````

Before: `class BlueprintScreen {`

## Line 42

````cpp
/// screen and waits for Enter.
````

Before: `class BlueprintScreen {`

## Line 45

````cpp
/// `directory` is the catalog; it is read by refresh(), not here.
````

Before: `explicit BlueprintScreen(std::filesystem::path directory);`

## Line 48

````cpp
/// Reads the catalog again. Throws std::filesystem::filesystem_error when the directory
````

Before: `void refresh();`

## Line 49

````cpp
/// cannot be read and std::runtime_error when it holds no blueprint; the screen then
````

Before: `void refresh();`

## Line 50

````cpp
/// has no catalog.
````

Before: `void refresh();`

## Line 52

````cpp
/// Whether a catalog is listed.
````

Before: `bool available() const { return menu_ != nullptr; }`

## Line 54

````cpp
/// Applies one frame of input; `viewport` in logical window pixels. `message` is the
````

Before: `ScreenEvent update(const kinetra::Input &input, kinetra::Vec2 viewport, std::string_view message = {});`

## Line 55

````cpp
/// one draw() shows: over the menu its error panel takes the pointer first, and its close
````

Before: `ScreenEvent update(const kinetra::Input &input, kinetra::Vec2 viewport, std::string_view message = {});`

## Line 56

````cpp
/// button gives ScreenAction::dismiss.
````

Before: `ScreenEvent update(const kinetra::Input &input, kinetra::Vec2 viewport, std::string_view message = {});`

## Line 58

````cpp
/// Draws a whole frame: the menu with `message` in an error panel over it, which closes
````

Before: `void draw(kinetra::Runtime &runtime, std::string_view message) const;`

## Line 59

````cpp
/// with its X (kinetra::LaunchMenu::draw()), or without a catalog the load-error screen
````

Before: `void draw(kinetra::Runtime &runtime, std::string_view message) const;`

## Line 60

````cpp
/// with `message` on its bottom lines (kinetra::hud::draw_error()). Both show the message
````

Before: `void draw(kinetra::Runtime &runtime, std::string_view message) const;`

## Line 61

````cpp
/// in the HUD error style, wrapped to the window width.
````

Before: `void draw(kinetra::Runtime &runtime, std::string_view message) const;`

## Line 63

````cpp
/// Registers with `frame`, for explain mode, the cards of the page draw() shows and its
````

Before: `void explain(kinetra::ui::Frame &frame, kinetra::Vec2 viewport) const;`

## Line 64

````cpp
/// LAUNCHER and EXIT buttons (labs/i4sim/docs/cards.md, "The rest of the screen"); nothing
````

Before: `void explain(kinetra::ui::Frame &frame, kinetra::Vec2 viewport) const;`

## Line 65

````cpp
/// without a catalog.
````

Before: `void explain(kinetra::ui::Frame &frame, kinetra::Vec2 viewport) const;`

## Line 72

````cpp
/// The catalog's cards, showcase scenes first.
````

Before: `std::vector<CatalogCard> cards_;`

## Line 76

````cpp
// namespace i4sim
````
