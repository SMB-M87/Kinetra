# Comments of launcher/src/stills.cpp

Raw material, not published: the comments removed from `launcher/src/stills.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
// namespace
````

Before: `std::string still_name(std::string_view lab, std::string_view label) {`

## Line 37

````cpp
// The first '+' or '-' among the signs that end the label is a word: i4sim's
````

Before: `const auto rest = part.substr(at);`

## Line 38

````cpp
// "1680x960+" and "1680x960-" differ.
````

Before: `const auto rest = part.substr(at);`

## Line 59

````cpp
// The web build and a test may ask from more than one thread.
````

Before: `static std::mutex mutex;`

## Line 78

````cpp
// namespace launcher
````
