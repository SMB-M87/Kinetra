# Comments of labs/demo/src/frame/snapshots.cpp

Raw material, not published: the comments removed from `labs/demo/src/frame/snapshots.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 31

````cpp
// A removal since the tick moved this body to another index, or the snapshots lack it.
````

Before: `if (index >= after_.size() || index >= before_.size() || after_[index].body != body ||`

## Line 35

````cpp
// Anything but the last tick moved this body.
````

Before: `const auto &after = after_[index].pose;`

## Line 44

````cpp
// namespace demo
````
