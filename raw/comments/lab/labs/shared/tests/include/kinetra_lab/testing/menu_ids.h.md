# Comments of labs/shared/tests/include/kinetra_lab/testing/menu_ids.h

Raw material, not published: the comments removed from `labs/shared/tests/include/kinetra_lab/testing/menu_ids.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// A test's walk through every section and list of a lab's debug menu, to check the rows' ids
````

Before: `namespace kinetra_lab::testing {`

## Line 12

````cpp
/// (kinetra::DebugEntry::id, kinetra_lab::name_rows()) over all of them.
````

Before: `namespace kinetra_lab::testing {`

## Line 15

````cpp
/// What menu_ids() found: every id with its row's label, and each problem in words.
````

Before: `struct MenuIds {`

## Line 21

````cpp
/// Opens every section and list of the debug menu that `build` returns as it stands, and
````

Before: `template <class Build> MenuIds menu_ids(Build build, std::size_t builds = 2000) {`

## Line 22

````cpp
/// clicks every check and choice row once, so rows that a setting shows appear too; buttons,
````

Before: `template <class Build> MenuIds menu_ids(Build build, std::size_t builds = 2000) {`

## Line 23

````cpp
/// such as RESET PARAMETERS or RESTART, are never clicked. Over every set of rows it saw, it
````

Before: `template <class Build> MenuIds menu_ids(Build build, std::size_t builds = 2000) {`

## Line 24

````cpp
/// reports as a problem a row without an id, an id that kinetra::debug_id_valid() refuses, an id
````

Before: `template <class Build> MenuIds menu_ids(Build build, std::size_t builds = 2000) {`

## Line 25

````cpp
/// on two rows of one menu (kinetra::duplicate_debug_ids()), and an id whose label differs
````

Before: `template <class Build> MenuIds menu_ids(Build build, std::size_t builds = 2000) {`

## Line 26

````cpp
/// between two menus, which two different rows sharing it would show. At most `builds` builds.
````

Before: `template <class Build> MenuIds menu_ids(Build build, std::size_t builds = 2000) {`

## Line 46

````cpp
// A check or a choice not clicked yet, in the order of the rows.
````

Before: `kinetra::DebugEntry *next = nullptr;`

## Line 59

````cpp
// Nothing new under the open sections and lists: on to the first closed one left.
````

Before: `for (auto &row : rows)`

## Line 71

````cpp
// Exhausted once it stands open with nothing new under it; a list a choice closed opens again.
````

Before: `next->action();`

## Line 78

````cpp
// namespace kinetra_lab::testing
````
