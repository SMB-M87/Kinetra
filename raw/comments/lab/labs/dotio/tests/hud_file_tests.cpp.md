# Comments of labs/dotio/tests/hud_file_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/hud_file_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Dotio's saved HUD places (dotio/presentation/hud_file.h, SMB-M87/Kinetra-Lab#943): every field
````

Before: `#include "dotio/presentation/hud_file.h"`

## Line 2

````cpp
// round-trips through a memory and a folder store, no file gives the automatic places, a broken
````

Before: `#include "dotio/presentation/hud_file.h"`

## Line 3

````cpp
// file is set aside, a newer build's is kept, and nothing is read or written when the run's
````

Before: `#include "dotio/presentation/hud_file.h"`

## Line 4

````cpp
// saved settings leave the places out.
````

Before: `#include "dotio/presentation/hud_file.h"`

## Line 25

````cpp
/// Places with every field away from its default.
````

Before: `dotio::HudPlaces moved() {`

## Line 34

````cpp
/// A folder of its own for one test, removed at the end.
````

Before: `struct Folder {`

## Line 49

````cpp
// namespace
````

Before: `TEST_CASE("Dotio's HUD places survive a write and a read in a memory and a folder store") {`

## Line 58

````cpp
// The automatic places need no file.
````

Before: `CHECK_FALSE(dotio::save_hud(*store, {}));`

## Line 66

````cpp
// Each field on its own.
````

Before: `auto places = moved();`

## Line 81

````cpp
// RESET's automatic places are written over moved ones.
````

Before: `CHECK(dotio::save_hud(*store, {}));`

## Line 127

````cpp
// Fields it does not hold keep their defaults.
````

Before: `kinetra_lab::MemoryStore partial;`

## Line 142

````cpp
// Tester's cases (SMB-M87/Kinetra-Lab#982): the file format a player's saved places are kept in.
````

Before: `TEST_CASE("a dotio.hud version 1 file written as hud_format() describes it is read back") {`

## Line 145

````cpp
// A file as the documented format says, by hand: each anchor by its name, offsets in panel
````

Before: `constexpr std::array<std::string_view, kinetra::ui::anchor_count> names{`

## Line 146

````cpp
// pixels. A renamed anchor or field would lose every player's saved places.
````

Before: `constexpr std::array<std::string_view, kinetra::ui::anchor_count> names{`
