# Comments of launcher/tests/web_scenes_check.cpp

Raw material, not published: the comments removed from `launcher/tests/web_scenes_check.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The page of the web scenes check (tools/web/web_store.mjs, #919): a scene file that MY DATA's
````

Before: `#include "dotio/application.h"`

## Line 2

````cpp
// IMPORT took into the browser is listed under Demo's MY SCENES after a reload of the page, and
````

Before: `#include "dotio/application.h"`

## Line 3

````cpp
// runs. Opened with `?arg=import` it waits until the page sets `globalThis.kinetraLabChoose`
````

Before: `#include "dotio/application.h"`

## Line 4

````cpp
// (after a click, so the browser opens the picker), presses MY DATA's IMPORT and lets its wait
````

Before: `#include "dotio/application.h"`

## Line 5

````cpp
// (ImportWait) take the chosen file into the run's store. Opened again with `?arg=list`, as a new
````

Before: `#include "dotio/application.h"`

## Line 6

````cpp
// load of the page, it builds the launcher's registrations with a person's scenes
````

Before: `#include "dotio/application.h"`

## Line 7

````cpp
// (Options::scene_files) over the same storage, finds the scene under MY SCENES, starts it and
````

Before: `#include "dotio/application.h"`

## Line 8

````cpp
// advances it, then removes what the import and the run wrote. Each step prints `scenes check: …` lines; its
````

Before: `#include "dotio/application.h"`

## Line 9

````cpp
// last line is `scenes check: ok` or `scenes check: FAIL …`.
````

Before: `#include "dotio/application.h"`

## Line 10

````cpp
//
````

Before: `#include "dotio/application.h"`

## Line 11

````cpp
// The record check (#476, T12) shares the page: `?arg=record` plays a Dotio round to its end
````

Before: `#include "dotio/application.h"`

## Line 12

````cpp
// screen over the run's store, which must show NEW RECORD and save the book; `?arg=best`, as a
````

Before: `#include "dotio/application.h"`

## Line 13

````cpp
// new load, plays a shorter round, whose card must compare it with the saved record, and then
````

Before: `#include "dotio/application.h"`

## Line 14

````cpp
// removes what both wrote.
````

Before: `#include "dotio/application.h"`

## Line 25

````cpp
// Only a web build has the page's files and main loop.
````

Before: `#ifdef __EMSCRIPTEN__`

## Line 43

````cpp
/// The scene's name in the file the check imports (tools/web/web_store.mjs), and its configuration
````

Before: `constexpr const char *scene_name = "Web Import";`

## Line 44

````cpp
/// name in the launcher.
````

Before: `constexpr const char *scene_name = "Web Import";`

## Line 53

````cpp
/// The configuration of Demo's card under MY SCENES named `configuration_name` in `demo`.
````

Before: `std::optional<std::size_t> listed(const kinetra::LaunchChoice &demo) {`

## Line 65

````cpp
/// Demo's MY SCENES over `store` lists the imported scene, without SAVE AS FILE, and the scene
````

Before: `int list(const std::shared_ptr<kinetra_lab::Store> &store, std::shared_ptr<kinetra_lab::PageFiles> files) {`

## Line 66

````cpp
/// runs; then the store loses it again.
````

Before: `int list(const std::shared_ptr<kinetra_lab::Store> &store, std::shared_ptr<kinetra_lab::PageFiles> files) {`

## Line 89

````cpp
// The page's storage holds only what this check wrote: the scene, and any setting the run
````

Before: `for (const auto &entry : store->entries())`

## Line 90

````cpp
// saved.
````

Before: `for (const auto &entry : store->entries())`

## Line 96

````cpp
/// Plays a Dotio round of `frames` frames at MEDIUM over `store` as a person's run does, dies to
````

Before: `std::optional<kinetra::ui::EndScreen> dotio_round(const std::shared_ptr<kinetra_lab::Store> &store,`

## Line 97

````cpp
/// an arrow and returns its end screen, or nothing when none showed.
````

Before: `std::optional<kinetra::ui::EndScreen> dotio_round(const std::shared_ptr<kinetra_lab::Store> &store,`

## Line 115

````cpp
/// The first round on an empty book is a new record, saved in the run's store.
````

Before: `int record(const std::shared_ptr<kinetra_lab::Store> &store) {`

## Line 128

````cpp
/// After a reload, a shorter round is compared with the saved record, which stays.
````

Before: `int best(const std::shared_ptr<kinetra_lab::Store> &store) {`

## Line 149

````cpp
/// Where IMPORT keeps the scene.
````

Before: `constexpr const char *scene_entry = "demo/scenes/web-import.json";`

## Line 158

````cpp
/// The import step's state between frames of the page's main loop.
````

Before: `struct Import {`

## Line 174

````cpp
/// One frame of the import step: press IMPORT once the page allows it, then let its wait take
````

Before: `void import_frame(void *state) {`

## Line 175

````cpp
/// the file.
````

Before: `void import_frame(void *state) {`

## Line 200

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 211

````cpp
// Lives as long as the page: the main loop's frames use it after main returns.
````

Before: `static Import import{store, files};`
