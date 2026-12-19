# Comments of labs/evo/include/evo/presentation/theme.h

Raw material, not published: the comments removed from `labs/evo/include/evo/presentation/theme.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Evo's look (SMB-M87/Kinetra-Lab#482): Kinetra's Calm theme with what makes it Evo's. The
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
/// Evo's theme, a mint accent. The band under the pointer is the panel's surface 22% of the way to the
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 11

````cpp
/// accent, so a lit row is the lab's color, not Calm's blue. The session hands it to the Runtime every frame
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 12

````cpp
/// (kinetra_lab::apply_accessibility()), so Kinetra's overlays and Evo's own panels draw in it
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 13

````cpp
/// wherever Evo starts; the launcher's registration also passes it, for Evo's row.
````

Before: `constexpr kinetra::ui::Theme theme() {`

## Line 21

````cpp
// namespace evo
````
