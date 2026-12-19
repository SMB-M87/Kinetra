# Comments of labs/dotio/tests/settings_file_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/settings_file_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Dotio's saved difficulty (dotio/presentation/settings_file.h): the difficulty last started
````

Before: `#include "dotio/difficulty.h"`

## Line 2

````cpp
// round-trips through a store, is written only when it changes, a session started at a
````

Before: `#include "dotio/difficulty.h"`

## Line 3

````cpp
// difficulty saves it, and a broken or newer file is set aside or kept.
````

Before: `#include "dotio/difficulty.h"`

## Line 25

````cpp
// LEGENDARY, the fourth (#941), is saved and read back by its name.
````

Before: `CHECK(dotio::save_difficulty(store, 3));`

## Line 39

````cpp
// A memory without run settings, as a test's own, saves nothing.
````

Before: `const auto own = std::make_shared<kinetra_lab::GuideMemory>();`

## Line 44

````cpp
// A run whose settings leave the difficulty out saves nothing either.
````

Before: `const auto other = std::make_shared<kinetra_lab::MemoryStore>();`
