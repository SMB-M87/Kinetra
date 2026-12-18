# Comments of labs/dotio/include/dotio/presentation/theme.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/theme.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Dotio's look (SMB-M87/Kinetra-Lab#482): Kinetra's Calm theme with what makes it Dotio's. The
````

Before: `#include <kinetra/view/ui/theme.h>`

## Line 3

````cpp
// user picked the accents (set B, soft) and the extras from the mockups on 2026-12-11; the four
````

Before: `#include <kinetra/view/ui/theme.h>`

## Line 4

````cpp
// accents stay apart for every color vision (view/color_vision.h, tested with the launcher's registrations).
````

Before: `#include <kinetra/view/ui/theme.h>`

## Line 10

````cpp
/// Dotio's theme, playful: a rose accent, and the 5x7 pixel font for all its text, to go with its pixel art.
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 11

````cpp
/// The band under the pointer is the panel's surface 22% of the way to the accent, so a lit row is the lab's
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 12

````cpp
/// color, not Calm's blue. The session hands it to the Runtime every frame
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 13

````cpp
/// (kinetra_lab::apply_accessibility()), so Kinetra's overlays and Dotio's own panels draw in it
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 14

````cpp
/// wherever Dotio starts; the launcher's registration also passes it, for Dotio's row.
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 23

````cpp
// namespace dotio
````
