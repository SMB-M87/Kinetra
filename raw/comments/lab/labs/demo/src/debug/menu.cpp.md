# Comments of labs/demo/src/debug/menu.cpp

Raw material, not published: the comments removed from `labs/demo/src/debug/menu.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 73

````cpp
/// The rows of LAYERS, one per layer in the order of Layer. FORCES and AIDS are drawn in the
````

Before: `constexpr kinetra::LayerRow<Layer> layer_rows[]{`

## Line 74

````cpp
/// colors of their parts and ALL BODIES in none, so their rows show no swatch.
````

Before: `constexpr kinetra::LayerRow<Layer> layer_rows[]{`

## Line 114

````cpp
// As in i4sim and Dotio, a layer lists its parts only while it is on. Only legacy steering
````

Before: `const auto first = entries.size();`

## Line 115

````cpp
// separates; reciprocal avoidance would draw nothing for SEPARATION, so its row is left out.
````

Before: `const auto first = entries.size();`

## Line 140

````cpp
// Each model reads its own values; the other model's rows would change nothing.
````

Before: `if (choices.reciprocal_avoidance) {`

## Line 179

````cpp
// namespace
````

Before: `std::vector<DebugEntry> debug_menu(Application &application, DebugChoices &choices) {`

## Line 208

````cpp
// namespace demo
````
