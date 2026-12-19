# Comments of tools/capture/src/stills.cpp

Raw material, not published: the comments removed from `tools/capture/src/stills.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// Adds the cards of `entries` that start a configuration of `choice`, pages' cards included.
````

Before: `void add_cards(const kinetra::LaunchChoice &choice, const std::vector<kinetra::LaunchEntry> &entries,`

## Line 32

````cpp
/// How a lab's still is taken: the window is `zoom` times the middle region the still shows,
````

Before: `struct Framing {`

## Line 33

````cpp
/// which is twice the still's size, so the box filter keeps edges sharp. The middle region
````

Before: `struct Framing {`

## Line 34

````cpp
/// leaves out the lab's own UI, which sits at the window's edges.
````

Before: `struct Framing {`

## Line 36

````cpp
/// Window size over the middle region's; a multiple of 1/8, so the window has whole pixels.
````

Before: `float zoom;`

## Line 38

````cpp
/// What the camera's scale is multiplied by after the start: i4sim fits its floor to the
````

Before: `float scale;`

## Line 39

````cpp
/// whole window, and the still shows only the middle region.
````

Before: `float scale;`

## Line 41

````cpp
/// Seconds the session runs before the still.
````

Before: `double seconds;`

## Line 43

````cpp
/// Whether Space starts the session first: i4sim waits for RUN.
````

Before: `bool run{};`

## Line 63

````cpp
/// The middle region_width × region_height of the frame the stage's session draws now,
````

Before: `std::vector<std::uint8_t> grab(Stage &stage) {`

## Line 64

````cpp
/// scaled down by two with a box filter, as RGB.
````

Before: `std::vector<std::uint8_t> grab(Stage &stage) {`

## Line 90

````cpp
/// Starts `card` on `stage` and runs it to the moment its still shows.
````

Before: `void stage_card(Stage &stage, const StillCard &card, const Framing &look) {`

## Line 96

````cpp
// i4sim fits its floor to the window in the first frame it draws after loading it.
````

Before: `stage.render();`

## Line 100

````cpp
// namespace
````

Before: `std::vector<StillCard> still_cards() {`

## Line 122

````cpp
// One Runtime per still, as per scene in main.cpp; only one may exist at a time.
````

Before: `auto look = framing(card.variant);`

## Line 124

````cpp
// At 20 s on the capture seed LEGENDARY's player has just died and starts again where
````

Before: `if (card.name == "dotio-legendary")`

## Line 125

````cpp
// HARD's does, so the two stills were the same frame; at 14 s two enemies close in (#941).
````

Before: `if (card.name == "dotio-legendary")`

## Line 139

````cpp
// namespace capture
````
