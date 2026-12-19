# Comments of tools/capture/src/scenes/launcher_cards.cpp

Raw material, not published: the comments removed from `tools/capture/src/scenes/launcher_cards.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The mockups of the launcher as cards (SMB-M87/Kinetra-Lab#937): three layouts, each as the
````

Before: `#include "capture/scenes/launcher_cards.h"`

## Line 2

````cpp
// first page (a card per lab) and Demo's page (a card per scenario), with the pointer over one
````

Before: `#include "capture/scenes/launcher_cards.h"`

## Line 3

````cpp
// card and its larger overlay. Every picture on a card is a frame the session itself drew at
````

Before: `#include "capture/scenes/launcher_cards.h"`

## Line 4

````cpp
// capture_seed; the cards, the overlay and the buttons are drawn with Kinetra's UI kit in the
````

Before: `#include "capture/scenes/launcher_cards.h"`

## Line 5

````cpp
// launcher's theme. Rendered only by name, for the user's choice.
````

Before: `#include "capture/scenes/launcher_cards.h"`

## Line 35

````cpp
/// Screen pixels per panel pixel: the kit at a 1080p window.
````

Before: `constexpr float s = 2.5f;`

## Line 39

````cpp
/// One card's content: its picture, its name, the lab's accent, and what the overlay says.
````

Before: `struct CardData {`

## Line 47

````cpp
/// The middle 1/`zoom` of the frame the stage's session draws now, scaled down by `factor` with
````

Before: `Image grab(Stage &stage, int factor, int zoom = 1) {`

## Line 48

````cpp
/// a box filter.
````

Before: `Image grab(Stage &stage, int factor, int zoom = 1) {`

## Line 74

````cpp
/// Demo's scenario `index` after `seconds`, scaled down by `factor`.
````

Before: `Image demo_still(Stage &stage, std::size_t index, double seconds, int factor) {`

## Line 78

````cpp
// Demo draws its arena in the middle of the window: the still shows the arena.
````

Before: `return grab(stage, factor, 2);`

## Line 84

````cpp
/// The four labs as cards: the launcher's registrations give the name, the text and the accent;
````

Before: `std::vector<CardData> lab_cards(Stage &stage) {`

## Line 85

````cpp
/// the pictures are the sessions' own frames (Evo's is a plain card: the launcher's still).
````

Before: `std::vector<CardData> lab_cards(Stage &stage) {`

## Line 96

````cpp
// Dotio, i4sim and Evo keep the launcher's stills; Demo's shows a scenario.
````

Before: `cards[0].still = demo_still(stage, circle, 4, 1);`

## Line 101

````cpp
/// Demo's twelve scenarios as cards, in the launcher's order.
````

Before: `std::vector<CardData> scenario_cards(Stage &stage) {`

## Line 127

````cpp
/// The height of a card `width` wide with a 16:9 picture and a name line (and a summary line).
````

Before: `float card_height(float width, bool summary) {`

## Line 133

````cpp
/// A card: the picture on top, the name under it in the lab's accent; `lit` under the pointer.
````

Before: `void card(kinetra::Runtime &runtime, const Theme &theme, Rect rect, const CardData &data, bool lit,`

## Line 161

````cpp
/// The text block of an overlay or a side panel: name, wrapped text and a START button.
````

Before: `float detail_text(kinetra::Runtime &runtime, const Theme &theme, Vec2 corner, float width,`

## Line 162

````cpp
/// Returns its height; draws nothing when `draw` is false.
````

Before: `float detail_text(kinetra::Runtime &runtime, const Theme &theme, Vec2 corner, float width,`

## Line 187

````cpp
/// The larger overlay over the card at `under`: a bigger picture (the scenario playing, in
````

Before: `void overlay(kinetra::Runtime &runtime, const Theme &theme, Rect under, const CardData &data, float width,`

## Line 188

````cpp
/// the build) and the text, centered on the card and kept on screen.
````

Before: `void overlay(kinetra::Runtime &runtime, const Theme &theme, Rect under, const CardData &data, float width,`

## Line 203

````cpp
// The overlay hides the cards under it: the kit's panels let the world through.
````

Before: `frame.shadow = {0, 0, 0, 0.7f};`

## Line 213

````cpp
/// The top bar: LAUNCHER at the left (or the launcher's name on its first page), the page's
````

Before: `void top_bar(kinetra::Runtime &runtime, const Theme &theme, Vec2 view, std::string_view title,`

## Line 214

````cpp
/// title in the middle and EXIT with its cross at the right.
````

Before: `void top_bar(kinetra::Runtime &runtime, const Theme &theme, Vec2 view, std::string_view title,`

## Line 234

````cpp
/// The page arrows and the page count under a shelf.
````

Before: `void pager(kinetra::Runtime &runtime, const Theme &theme, Rect shelf, int page, int pages) {`

## Line 251

````cpp
/// A grid of `cards` from `corner`, `columns` wide; `lit` is the card under the pointer.
````

Before: `Rect grid(kinetra::Runtime &runtime, const Theme &theme, const std::vector<CardData> &cards,`

## Line 252

````cpp
/// Returns the lit card's rectangle.
````

Before: `Rect grid(kinetra::Runtime &runtime, const Theme &theme, const std::vector<CardData> &cards,`

## Line 270

````cpp
/// A: all cards at once in a grid; the overlay grows over the card under the pointer.
````

Before: `void layout_a(Stage &stage, bool labs) {`

## Line 275

````cpp
// The launcher draws in Kinetra's default look, whatever session ran last.
````

Before: `const Theme theme = kinetra::ui::default_theme();`

## Line 294

````cpp
/// B: a shelf of four large cards with their summary, pages with < and >; the overlay grows
````

Before: `void layout_b(Stage &stage, bool labs) {`

## Line 295

````cpp
/// over the card under the pointer.
````

Before: `void layout_b(Stage &stage, bool labs) {`

## Line 300

````cpp
// The launcher draws in Kinetra's default look, whatever session ran last.
````

Before: `const Theme theme = kinetra::ui::default_theme();`

## Line 320

````cpp
/// C: smaller cards in a grid at the left and the overlay as a fixed panel at the right, where
````

Before: `void layout_c(Stage &stage, bool labs) {`

## Line 321

````cpp
/// the launcher's preview is today; the pointer or the focus picks what it shows.
````

Before: `void layout_c(Stage &stage, bool labs) {`

## Line 327

````cpp
// The launcher draws in Kinetra's default look, whatever session ran last.
````

Before: `const Theme theme = kinetra::ui::default_theme();`

## Line 372

````cpp
// namespace
````

Before: `std::vector<Scene> launcher_card_scenes() {`

## Line 382

````cpp
// namespace capture
````
