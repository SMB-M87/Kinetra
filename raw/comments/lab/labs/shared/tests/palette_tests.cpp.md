# Comments of labs/shared/tests/palette_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/palette_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Every set of colors that carries meaning in a lab passes Kinetra's color-vision check:
````

Before: `#include "demo/presentation/renderer.h"`

## Line 2

````cpp
// each pair at least kinetra::distinct_distance apart under normal, protan, deutan and
````

Before: `#include "demo/presentation/renderer.h"`

## Line 3

````cpp
// tritan vision (SMB-M87/Kinetra-Lab#501).
````

Before: `#include "demo/presentation/renderer.h"`

## Line 19

````cpp
/// Fails naming the pair and the vision when two of `colors` clash.
````

Before: `void check_palette(std::span<const kinetra::Color> colors) {`

## Line 28

````cpp
// namespace
````

Before: `TEST_CASE("Dotio's enemy states are told apart under every color vision") {`

## Line 50

````cpp
// Every layer drawn from or around one mover, as they can be on together.
````

Before: `std::vector<kinetra::Color> drawn(i4sim::force_color::all.begin(), i4sim::force_color::all.end());`

## Line 54

````cpp
// the body the arrows start in
````

Before: `check_palette(drawn);`

## Line 101

````cpp
// At a size of 0 both are a dark 15% of their color; from a tenth up they pass.
````

Before: `for (const float size : {0.1f, 0.25f, 0.5f, 0.75f, 1.f}) {`
