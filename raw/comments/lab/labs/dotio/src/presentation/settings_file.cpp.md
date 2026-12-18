# Comments of labs/dotio/src/presentation/settings_file.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/settings_file.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// The saved difficulty, and whether the file did not decode.
````

Before: `struct Loaded {`

## Line 39

````cpp
// Without room for the copy the entry stays where it is; save_difficulty then keeps it.
````

Before: `(void)kinetra_lab::Document::set_aside(store, settings_entry);`

## Line 45

````cpp
// namespace
````

Before: `const kinetra_lab::Document &settings_format() {`

## Line 66

````cpp
// A file that does not decode is set aside first; one the store had no room to set aside
````

Before: `if (loaded.unreadable && store.read(settings_entry))`

## Line 67

````cpp
// is still there, and is never written over. Document::write keeps a newer build's file.
````

Before: `if (loaded.unreadable && store.read(settings_entry))`

## Line 73

````cpp
// namespace dotio
````
