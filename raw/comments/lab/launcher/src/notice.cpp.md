# Comments of launcher/src/notice.cpp

Raw material, not published: the comments removed from `launcher/src/notice.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The panel's widest, in panel pixels: room for a data folder's path on a line or two.
````

Before: `constexpr float panel_width = 420;`

## Line 16

````cpp
// namespace
````

Before: `Notice::Notice(std::string title, std::string text, std::string window)`

## Line 24

````cpp
// The gamepad's A and B too: a press of a settings row with A can open a notice (MY DATA).
````

Before: `if (input.hit(Key::enter) || input.hit(Key::space) || input.hit(Key::escape) || input.hit(Key::pad_a) ||`

## Line 38

````cpp
// As wide as the window leaves, at most panel_width; the text wraps inside the padding.
````

Before: `const float width = std::min(panel_width * scale, std::max(viewport.x - 2 * padding, 4 * padding));`

## Line 63

````cpp
// namespace launcher
````
