# Comments of labs/dotio/tests/end_screen_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/end_screen_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The end of a Dotio round, without a window (#476): the card that end_screen_of() fills from a
````

Before: `#include "dotio/application.h"`

## Line 2

````cpp
// RoundEnd (dotio/presentation/end_screen.h), the slow-down and the card's state it starts, and
````

Before: `#include "dotio/application.h"`

## Line 3

````cpp
// Application::run_factor, the factor on the time the world runs for that the slow-down feeds.
````

Before: `#include "dotio/application.h"`

## Line 4

````cpp
// Written by a tester from the contract, not from the code.
````

Before: `#include "dotio/application.h"`

## Line 31

````cpp
/// A round that counts: an arrow from the left at MEDIUM, after 75 s, 12 kills.
````

Before: `dotio::RoundEnd counted_round() {`

## Line 45

````cpp
/// The notes section of `screen`, or null without one.
````

Before: `const kinetra::ui::EndNotes *notes_of(const kinetra::ui::EndScreen &screen) {`

## Line 53

````cpp
/// Ticks an application runs over `frames` frames of 1/60 s with its run_factor at `factor`.
````

Before: `std::uint64_t ticks_at(double factor, int frames = 120) {`

## Line 56

````cpp
// No death ends the count.
````

Before: `kinetra::Camera2D camera;`

## Line 69

````cpp
// namespace
````

Before: `TEST_CASE("the hit's side on Dotio's end screen goes by the larger component, with +Y down") {`

## Line 108

````cpp
// Each condition alone gives its own line only.
````

Before: `const auto alone = [](dotio::RoundEnd round, dotio::RoundTime time) {`

## Line 182

````cpp
/// The figures of `screen`; fails the test without them.
````

Before: `const std::vector<kinetra::ui::EndFigure> &figures_of(const kinetra::ui::EndScreen &screen) {`

## Line 192

````cpp
/// A record of 4:21 with 61 kills and a bolt of 9.5, played on 2026-12-01.
````

Before: `dotio::Record long_record() {`

## Line 196

````cpp
// namespace
````

Before: `TEST_CASE("Dotio's card compares a round that falls short with the record as it was (#476)") {`

## Line 233

````cpp
// The first record of a difficulty: the badge, nothing to compare with.
````

Before: `const auto first = dotio::end_screen_of(end, {}, {.before = {}, .new_record = true});`

## Line 279

````cpp
// 2 s of frames at 60 FPS and 60 UPS: 120 ticks at full time.
````

Before: `const auto full = ticks_at(1);`

## Line 282

````cpp
// Half the time is half the ticks, although no frame is worth a whole tick on its own.
````

Before: `const auto half = ticks_at(0.5);`

## Line 318

````cpp
// More kills at the same whole second beats the record (RecordBook::offer): the time ties.
````

Before: `auto kills = counted_round();`

## Line 329

````cpp
// A gain of a minute or more reads as m:ss, as the shortfall does.
````

Before: `auto longer = counted_round();`

## Line 360

````cpp
// After the figures and the health, before any note.
````

Before: `const auto seed = [&screen, &index] {`

## Line 377

````cpp
// A card without a seed is left as it is.
````

Before: `auto plain = dotio::end_screen_of(counted_round(), {});`

## Line 384

````cpp
// Written by a tester from the contract of end_screen.h (#477), not from the code.
````

Before: `TEST_CASE("Dotio's card shows seed zero and the largest seed as they are typed (#477)") {`

## Line 393

````cpp
// What the card shows reads back as that seed.
````

Before: `const auto read = dotio::parse_seed_entry(shown.value);`

## Line 408

````cpp
// Eleven characters that are digits but one: still refused, spaces or not.
````

Before: `CHECK(dotio::parse_seed_entry(" 42949672950 ").kind == Kind::refused);`

## Line 426

````cpp
// The row lies in the section, below its top (the label), and holds the field and NEW.
````

Before: `CHECK(layout->row.left() >= section.left());`

## Line 438

````cpp
// Room for the longest seed in the field on a card of this size.
````

Before: `CHECK(layout->field.size.x >= kinetra::ui::text_width(theme, kinetra::ui::TextRole::body, "4294967295"));`

## Line 441

````cpp
// On any window, a row it gives stays within its section.
````

Before: `for (const kinetra::Vec2 size :`

## Line 465

````cpp
// Desktop, phones upright and on their side, a small window, as the session scales them.
````

Before: `for (const kinetra::Vec2 size :`

## Line 488

````cpp
// Cases written by a tester from the contract (#1056): LAUNCHER on the fullest card, where the
````

Before: `TEST_CASE("LAUNCHER on Dotio's fullest card stays in the window and the card and overlaps neither "`

## Line 489

````cpp
// seed's row, the notes and the badge take the room, on the windows where room is scarcest.
````

Before: `TEST_CASE("LAUNCHER on Dotio's fullest card stays in the window and the card and overlaps neither "`

## Line 516

````cpp
// A way back on every phone: a button the label fits on, inside the window and the card.
````

Before: `CHECK(launcher.size.x >=`
