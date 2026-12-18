# Comments of labs/shared/tests/web_store_check.cpp

Raw material, not published: the comments removed from `labs/shared/tests/web_store_check.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The page of the web storage check (tools/web/web_store.mjs): a web build's run store keeps
````

Before: `#include "kinetra_lab/storage.h"`

## Line 2

````cpp
// an entry in the browser across a reload. Opened with `?arg=write` it writes a document; opened
````

Before: `#include "kinetra_lab/storage.h"`

## Line 3

````cpp
// again with `?arg=read` it reads the document back, measures how much room the storage has
````

Before: `#include "kinetra_lab/storage.h"`

## Line 4

````cpp
// left, and removes what it wrote. Each step prints `store check: …` lines; its last line is
````

Before: `#include "kinetra_lab/storage.h"`

## Line 5

````cpp
// `store check: ok` or `store check: FAIL …`. Opened with `?arg=export` it writes both entries and
````

Before: `#include "kinetra_lab/storage.h"`

## Line 6

````cpp
// downloads them as one export bundle; with `?arg=import` it waits until the page sets
````

Before: `#include "kinetra_lab/storage.h"`

## Line 7

````cpp
// `globalThis.kinetraLabChoose` (after a click, so the browser opens the picker), takes the bundle
````

Before: `#include "kinetra_lab/storage.h"`

## Line 8

````cpp
// through the file picker, checks both entries came back, and removes them.
````

Before: `#include "kinetra_lab/storage.h"`

## Line 11

````cpp
// Only a web build has the page's files and main loop; a native build (clang-tidy) reads the
````

Before: `#ifdef __EMSCRIPTEN__`

## Line 12

````cpp
// steps that need neither.
````

Before: `#ifdef __EMSCRIPTEN__`

## Line 33

````cpp
/// The check's format, with text outside ASCII so UTF-8 crosses to the browser and back.
````

Before: `const Document &check_format() {`

## Line 39

````cpp
/// Raw text with a NUL and characters of two, three and four bytes, which must come back byte
````

Before: `const std::string &check_text() {`

## Line 40

````cpp
/// for byte.
````

Before: `const std::string &check_text() {`

## Line 64

````cpp
/// Whether both entries hold what write() wrote.
````

Before: `bool written(kinetra_lab::Store &store) {`

## Line 90

````cpp
/// The import step's state between frames of the page's main loop.
````

Before: `struct Import {`

## Line 103

````cpp
/// One frame of the import step: ask once the page allows it, then wait for the file.
````

Before: `void import_frame(void *state) {`

## Line 130

````cpp
/// Fills the storage with entries of `chunk` bytes until a write is refused, and returns how
````

Before: `std::size_t room(kinetra_lab::Store &store) {`

## Line 131

````cpp
/// many bytes went in; removes them again.
````

Before: `std::size_t room(kinetra_lab::Store &store) {`

## Line 155

````cpp
// A full storage refuses a write without throwing, and the entry keeps its text.
````

Before: `const auto bytes = room(store);`

## Line 170

````cpp
// namespace
````

Before: `int main(int argc, char **argv) {`

## Line 187

````cpp
// Lives as long as the page: the main loop's frames use it after main returns.
````

Before: `static Import import{store};`
