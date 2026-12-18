# Comments of labs/shared/tests/saved_settings_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/saved_settings_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The settings file of a run (kinetra_lab/saved_settings.h): the list of what is saved, a round
````

Before: `#include "kinetra_lab/saved_settings.h"`

## Line 2

````cpp
// trip through a store, missing values kept from the fallback, an earlier build's guides
````

Before: `#include "kinetra_lab/saved_settings.h"`

## Line 3

````cpp
// ignored, broken files set aside and a newer build's file kept. When the guide writes it is tested with
````

Before: `#include "kinetra_lab/saved_settings.h"`

## Line 4

````cpp
// the guide, in guide_tests.cpp; a restart through files, in the launcher's menu_tests.cpp.
````

Before: `#include "kinetra_lab/saved_settings.h"`

## Line 20

````cpp
/// Kinetra's defaults, as the run's settings pass them (kinetra_lab::RunSettings).
````

Before: `const Settings defaults{.calm = false, .sound_on = true, .volume = 0.3f};`

## Line 23

````cpp
/// `data` as a settings file of `version`.
````

Before: `std::string file_of(const std::string &data, int version = 1) {`

## Line 29

````cpp
// namespace
````

Before: `TEST_CASE("the list names the settings of decision O3 and Dotio's HUD places") {`

## Line 86

````cpp
// The next write keeps the format's version and leaves the guides out.
````

Before: `REQUIRE(kinetra_lab::save_settings(store, loaded.settings));`

## Line 105

````cpp
// The next write starts afresh.
````

Before: `CHECK(kinetra_lab::save_settings(store, Settings{.calm = true}));`

## Line 128

````cpp
// A file that holds every setting, as a build that saves them all wrote it.
````

Before: `kinetra_lab::MemoryStore store;`
