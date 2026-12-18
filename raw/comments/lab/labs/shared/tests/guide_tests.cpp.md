# Comments of labs/shared/tests/guide_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/guide_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests of the shared guide (kinetra_lab/guide.h): which input the world gets under
````

Before: `#include "kinetra_lab/guide.h"`

## Line 2

````cpp
// the `?` button, what the launcher's memory keeps across a run's sessions, the kit's frame
````

Before: `#include "kinetra_lab/guide.h"`

## Line 3

````cpp
// order, and which device acted last. Demo's explain tests cover the guide inside a lab.
````

Before: `#include "kinetra_lab/guide.h"`

## Line 28

````cpp
/// A catalog with a card for every id the tests register.
````

Before: `ui::CardCatalog test_cards() {`

## Line 37

````cpp
/// A guide over the test catalog.
````

Before: `struct Fixture {`

## Line 45

````cpp
/// One frame over `input` whose screen registers one widget with card t.world.
````

Before: `void frame(const kinetra::Input &input, bool panel = false, double elapsed = 1.0 / 60) {`

## Line 58

````cpp
/// A frame whose left button goes down at `point`: pressed and held. With `right`, the right
````

Before: `kinetra::Input click_at(kinetra::Vec2 point, bool right = false, float notches = 0) {`

## Line 59

````cpp
/// button too; `notches` turns the wheel.
````

Before: `kinetra::Input click_at(kinetra::Vec2 point, bool right = false, float notches = 0) {`

## Line 69

````cpp
// namespace
````

Before: `TEST_CASE("a press on the '?' button is the guide's, elsewhere the world's") {`

## Line 75

````cpp
// The wheel passes even over the button.
````

Before: `const auto wheel = click_at(Guide::help_rect().center(), false, 1);`

## Line 108

````cpp
// A first start: a memory that never saw this lab.
````

Before: `for (int i = 0; i < 3; ++i)`

## Line 114

````cpp
// Where the hint strip was, at the bottom left, the world gets the press.
````

Before: `CHECK(fixture.guide.world_input(click_at({60, fixture.camera.viewport.y - 45})).clicked);`

## Line 122

````cpp
// A click where the button was does nothing: the panel holds that place.
````

Before: `fixture.frame(click_at(Guide::help_rect().center()), true);`

## Line 125

````cpp
// Nor does the guide keep that place from the panel: the press passes on.
````

Before: `CHECK(fixture.guide.world_input(click_at(Guide::help_rect().center()), true).clicked);`

## Line 127

````cpp
// Closed again, the button is back.
````

Before: `fixture.frame({});`

## Line 181

````cpp
// Without it, the catalog's card again.
````

Before: `fixture.frame(input.next_frame());`

## Line 265

````cpp
// Never null: without a store, a memory keeps one of its own.
````

Before: `const auto without = kinetra_lab::guide_memory(nullptr, "demo");`

## Line 288

````cpp
// Without a file: Kinetra's defaults.
````

Before: `const kinetra_lab::RunSettings fresh(std::make_shared<kinetra_lab::MemoryStore>());`

## Line 297

````cpp
// The settings file holds SOUND's on and volume only; SoundSettings::ui has no row and is
````

Before: `const kinetra_lab::RunSettings fresh(std::make_shared<kinetra_lab::MemoryStore>());`

## Line 298

````cpp
// Kinetra's default (on since SMB-M87/Kinetra-Lab#946), so no run of the labs silences the
````

Before: `const kinetra_lab::RunSettings fresh(std::make_shared<kinetra_lab::MemoryStore>());`

## Line 299

````cpp
// UI's clicks by reading its settings.
````

Before: `const kinetra_lab::RunSettings fresh(std::make_shared<kinetra_lab::MemoryStore>());`

## Line 337

````cpp
// An unchanged frame writes nothing.
````

Before: `fixture.frame(input.next_frame());`

## Line 422

````cpp
/// Whether `a` and `b` are the same effect, tone by tone and field by field.
````

Before: `bool same_effect(const kinetra::SoundEffect &a, const kinetra::SoundEffect &b) {`

## Line 437

````cpp
// namespace
````

Before: `TEST_CASE("a lab's interface click is the UI kit's felt click, not the palette's chiptune click") {`

## Line 440

````cpp
// SMB-M87/Kinetra-Lab#946: the set the user chose by ear (sounds::ui) is what a lab plays.
````

Before: `const auto settings =`

## Line 452

````cpp
// The settings file keeps SOUND and its volume but no UI switch: a run that reads a file still
````

Before: `for (const bool sound_on : {false, true}) {`

## Line 453

````cpp
// gets the default, on (SMB-M87/Kinetra-Lab#946), and its labs click.
````

Before: `for (const bool sound_on : {false, true}) {`

## Line 468

````cpp
// A memory without run settings and a fresh run hold the default too.
````

Before: `CHECK(GuideMemory{}.sound->ui);`

## Line 483

````cpp
// Game cues still queue, and the interface clicks again once UI sounds are back on.
````

Before: `evo.play(kinetra::sounds::hit());`
