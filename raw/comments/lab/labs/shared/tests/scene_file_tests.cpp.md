# Comments of labs/shared/tests/scene_file_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/scene_file_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for scene files (kinetra_lab/scene_file.h): the envelope with its versions,
````

Before: `#include "kinetra_lab/scene_file.h"`

## Line 2

````cpp
// migrations and broken files, which are reported and never moved; the strict field readers that
````

Before: `#include "kinetra_lab/scene_file.h"`

## Line 3

````cpp
// list every problem with its JSON pointer; the slug and entry names; and a person's scenes in a
````

Before: `#include "kinetra_lab/scene_file.h"`

## Line 4

````cpp
// store.
````

Before: `#include "kinetra_lab/scene_file.h"`

## Line 25

````cpp
/// A list of one migration, built with `emplace_back`. An initializer list would copy the
````

Before: `std::vector<Document::Migration> only(auto migration) {`

## Line 26

````cpp
/// `std::function` out of a temporary, and GCC 16.2 at -O3 then warns that a stateless lambda's
````

Before: `std::vector<Document::Migration> only(auto migration) {`

## Line 27

````cpp
/// storage "may be used uninitialized" (SMB-M87/Kinetra-Lab#906).
````

Before: `std::vector<Document::Migration> only(auto migration) {`

## Line 34

````cpp
/// One migration: version 1 kept speeds as `pace`, version 2 calls it `speed`.
````

Before: `const std::vector<Document::Migration> renamed = only([](nlohmann::json data) {`

## Line 41

````cpp
/// The problems of reading `data` with a small reader of every kind of field.
````

Before: `std::vector<SceneProblem> problems_of(const nlohmann::json &data) {`

## Line 61

````cpp
// namespace
````

Before: `TEST_CASE("A valid scene file decodes to its name, summary and data") {`

## Line 186

````cpp
// decode_scene takes text, not a store; user_scenes reads one and leaves broken entries be.
````

Before: `MemoryStore store;`
