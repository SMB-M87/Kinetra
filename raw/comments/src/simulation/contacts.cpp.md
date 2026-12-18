# Comments of src/simulation/contacts.cpp

Raw material, not published: the comments removed from `src/simulation/contacts.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
// namespace
````

Before: `void ContactTracker::update(std::span<const ContactPair> touching) {`

## Line 21

````cpp
// The swap keeps both buffers' storage for the next tick.
````

Before: `std::swap(previous_, touching_);`

## Line 25

````cpp
// Callers that find their pairs in ascending order, as a sweep over sorted ids does, pass
````

Before: `if (!std::is_sorted(touching_.begin(), touching_.end()))`

## Line 26

````cpp
// them sorted already; the check costs one pass and spares them the sort.
````

Before: `if (!std::is_sorted(touching_.begin(), touching_.end()))`

## Line 47

````cpp
// namespace kinetra
````
