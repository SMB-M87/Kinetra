# Comments of labs/dotio/src/presentation/record_file.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/record_file.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 38

````cpp
// namespace
````

Before: `const kinetra_lab::Document &record_format() {`

## Line 85

````cpp
// Without room for the copy the entry stays where it is; save_records then keeps it.
````

Before: `(void)kinetra_lab::Document::set_aside(store, record_entry);`

## Line 92

````cpp
// A book that does not decode is set aside first; one the store had no room to set aside
````

Before: `if (load_records(store).status == kinetra_lab::Document::Read::unreadable && store.read(record_entry))`

## Line 93

````cpp
// is still there, and is never written over.
````

Before: `if (load_records(store).status == kinetra_lab::Document::Read::unreadable && store.read(record_entry))`

## Line 99

````cpp
// namespace dotio
````
