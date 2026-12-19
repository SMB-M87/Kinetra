# Comments of labs/shared/src/saved_settings.cpp

Raw material, not published: the comments removed from `labs/shared/src/saved_settings.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
// namespace
````

Before: `const Document &settings_format() {`

## Line 62

````cpp
// Without room for the copy the entry stays where it is; save_settings then keeps it.
````

Before: `(void)Document::set_aside(store, settings_entry);`

## Line 69

````cpp
// A file that does not decode is set aside first; one the store had no room to set aside
````

Before: `if (load_settings(store, settings, which).status == Document::Read::unreadable &&`

## Line 70

````cpp
// is still there, and is never written over.
````

Before: `if (load_settings(store, settings, which).status == Document::Read::unreadable &&`

## Line 77

````cpp
// namespace kinetra_lab
````
