# Comments of tests/layer_set_tests.cpp

Raw material, not published: the comments removed from `tests/layer_set_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::LayerSet and kinetra::add_layer_rows
````

Before: `#include <kinetra/view/layer_set.h>`

## Line 2

````cpp
// (include/kinetra/view/layer_set.h).
````

Before: `#include <kinetra/view/layer_set.h>`

## Line 21

````cpp
/// The layers of the test application: two layers without parts, and PATHS and FORCES with
````

Before: `enum class Layer : std::uint8_t {`

## Line 22

````cpp
/// two parts each, in an order that mixes parts and layers as an application's enum does.
````

Before: `enum class Layer : std::uint8_t {`

## Line 49

````cpp
/// The same layers without a parent function: no layer has parts.
````

Before: `using FlatLayers = LayerSet<Layer, layer_count>;`

## Line 55

````cpp
/// A value that is no layer of the set: one past the last.
````

Before: `constexpr Layer beyond = static_cast<Layer>(layer_count);`

## Line 58

````cpp
/// A tree with a part of a part: ROUTES belongs to PATHS, which belongs to GRID.
````

Before: `constexpr Layer nested_parent(Layer layer) {`

## Line 62

````cpp
/// A tree whose parent is outside the enum's values.
````

Before: `constexpr Layer outside_parent(Layer layer) {`

## Line 74

````cpp
/// The menu table of the test application: every layer, each part below its layer. PATHS
````

Before: `constexpr std::array<LayerRow<Layer>, layer_count> menu_rows{{`

## Line 75

````cpp
/// and FORCES are drawn in the colors of their parts and have no swatch.
````

Before: `constexpr std::array<LayerRow<Layer>, layer_count> menu_rows{{`

## Line 87

````cpp
/// The rows of `rows` over `layers`, as a section of a debug menu lists them.
````

Before: `template <class Set, class Rows> std::vector<DebugEntry> entries_of(Set &layers, const Rows &rows) {`

## Line 94

````cpp
/// The label of every entry, in order and separated by a space, so a failure prints them.
````

Before: `std::string labels_of(const std::vector<DebugEntry> &entries) {`

## Line 102

````cpp
/// The entry labelled `label`; the case fails when there is none.
````

Before: `const DebugEntry &entry_named(const std::vector<DebugEntry> &entries, std::string_view label) {`

## Line 111

````cpp
/// The names of the layers of `layers` that are selected, in the enum's order and separated
````

Before: `template <class Set> std::string selection_of(const Set &layers) {`

## Line 112

````cpp
/// by a space, so a failure prints them.
````

Before: `template <class Set> std::string selection_of(const Set &layers) {`

## Line 122

````cpp
// namespace
````

Before: `static_assert(Layers::size == layer_count);`

## Line 130

````cpp
// A starting set is a constant of the application.
````

Before: `static_assert(Layers{Layer::paths, Layer::routes}.shows(Layer::routes));`

## Line 344

````cpp
// An application leaves out a part that does not apply at the moment, and orders its
````

Before: `const std::vector<LayerRow<Layer>> rows{`

## Line 345

````cpp
// rows apart from its enum.
````

Before: `const std::vector<LayerRow<Layer>> rows{`
