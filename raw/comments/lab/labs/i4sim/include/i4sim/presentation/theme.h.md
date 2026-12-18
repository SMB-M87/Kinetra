# Comments of labs/i4sim/include/i4sim/presentation/theme.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/presentation/theme.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// i4sim's look (SMB-M87/Kinetra-Lab#482): Kinetra's Calm theme with what makes it i4sim's. The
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
/// i4sim's theme, tight and industrial: a soft amber accent, square corners, no shadow, shorter rows and less
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 11

````cpp
/// padding. The band under the pointer is the panel's surface 22% of the way to the accent, so a lit row is
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 12

````cpp
/// the lab's color, not Calm's blue. The session hands it to the Runtime every frame
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 13

````cpp
/// (kinetra_lab::apply_accessibility()), so Kinetra's overlays and i4sim's own panels draw in it
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 14

````cpp
/// wherever i4sim starts; the launcher's registration also passes it, for i4sim's row.
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 28

````cpp
// namespace i4sim
````
