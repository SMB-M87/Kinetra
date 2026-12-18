# Comments of include/kinetra/view/layer_set.h

Raw material, not published: the comments removed from `include/kinetra/view/layer_set.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Which debug layers an application has on, as one value over the application's own enum,
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 3

````cpp
// and the rows of a debug menu for them. No drawing and no window: an application's logic
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 4

````cpp
// layer holds the set and builds its rows headless; its drawing code reads the set.
````

Before: `#include <kinetra/view/debug_menu.h>`

## Line 22

````cpp
/// The parent function of a LayerSet without parts: every layer is its own parent.
````

Before: `template <class Layer> constexpr Layer own_layer(Layer layer) {`

## Line 27

````cpp
/// Whether `Parent` describes a layer tree that a LayerSet of `Count` layers can hold: every
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)> constexpr bool valid_layer_tree() {`

## Line 28

````cpp
/// parent is one of the layers, and no parent is a part itself.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)> constexpr bool valid_layer_tree() {`

## Line 37

````cpp
// namespace detail
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 39

````cpp
/// Which of an application's debug layers are selected: a set of the values of its enum
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 40

````cpp
/// `Layer`, some of which may be parts of another.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 41

````cpp
///
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 42

````cpp
/// `Layer` is the application's enum of `Count` layers, with the values 0 to `Count` - 1 as
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 43

````cpp
/// an enum without explicit values has them. Which layers exist, what they are called and
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 44

````cpp
/// which start selected is the application's; the set only keeps the selection.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 45

````cpp
///
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 46

````cpp
/// `Parent` gives the layer a part belongs to, and the layer itself for a layer that is no
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 47

````cpp
/// part: a `constexpr` function that accepts every value of the enum. A part is a layer of
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 48

````cpp
/// its own with its own selection; it is shown only while it and its parent are selected
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 49

````cpp
/// (shows()), so switching a layer off hides its parts and keeps their selection. Parts have
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 50

````cpp
/// no parts: a set with a deeper tree, or with a parent outside the enum's `Count` values,
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 51

````cpp
/// does not satisfy the class's constraint. Without `Parent` no layer has parts.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 52

````cpp
///
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 53

````cpp
/// A plain value: copyable, comparable and usable in constant expressions, so an
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 54

````cpp
/// application names its starting set as a constant. A new set has no layer selected, which
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 55

````cpp
/// is what an application draws outside its debug mode. An application keeps one set, which
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 56

````cpp
/// its debug menu changes (add_layer_rows) and its drawing code reads.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 57

````cpp
///
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 58

````cpp
/// Every function that takes a layer throws std::out_of_range for a value outside the
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 59

````cpp
/// enum's `Count` values, and changes nothing then.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>`

## Line 64

````cpp
/// The number of layers.
````

Before: `static constexpr std::size_t size = Count;`

## Line 67

````cpp
/// No layer selected.
````

Before: `constexpr LayerSet() = default;`

## Line 69

````cpp
/// The layers of `selected` selected and no other; naming a layer twice selects it once.
````

Before: `constexpr LayerSet(std::initializer_list<Layer> selected) {`

## Line 74

````cpp
/// Every layer and part selected.
````

Before: `static constexpr LayerSet all() {`

## Line 80

````cpp
/// Every layer and part selected except those of `excluded`.
````

Before: `static constexpr LayerSet all_except(std::initializer_list<Layer> excluded) {`

## Line 88

````cpp
/// The layer that `layer` is a part of, or `layer` itself when it is no part.
````

Before: `static constexpr Layer parent(Layer layer) {`

## Line 93

````cpp
/// Whether `layer` is a part of another layer.
````

Before: `static constexpr bool is_part(Layer layer) { return parent(layer) != layer; }`

## Line 96

````cpp
/// Whether `layer` is selected, whatever its parent is.
````

Before: `constexpr bool selected(Layer layer) const { return selected_[check(layer)]; }`

## Line 98

````cpp
/// Whether the application shows `layer`: it is selected, and when it is a part, so is
````

Before: `constexpr bool shows(Layer layer) const { return selected(layer) && selected(parent(layer)); }`

## Line 99

````cpp
/// its parent.
````

Before: `constexpr bool shows(Layer layer) const { return selected(layer) && selected(parent(layer)); }`

## Line 102

````cpp
/// Selects `layer`; its parts and its parent keep their selection.
````

Before: `constexpr void select(Layer layer) { selected_[check(layer)] = true; }`

## Line 104

````cpp
/// Deselects `layer`; its parts and its parent keep their selection.
````

Before: `constexpr void deselect(Layer layer) { selected_[check(layer)] = false; }`

## Line 106

````cpp
/// Selects `layer` when it is not selected, and deselects it when it is.
````

Before: `constexpr void toggle(Layer layer) {`

## Line 112

````cpp
/// Whether both sets have the same layers selected.
````

Before: `friend constexpr bool operator==(const LayerSet &, const LayerSet &) = default;`

## Line 116

````cpp
/// The position of `layer` in the set. Throws std::out_of_range for a value outside the
````

Before: `static constexpr std::size_t check(Layer layer) {`

## Line 117

````cpp
/// enum's `Count` values.
````

Before: `static constexpr std::size_t check(Layer layer) {`

## Line 128

````cpp
/// One row of a debug menu's layers: the application's label for a layer and, when the
````

Before: `template <class Layer> struct LayerRow {`

## Line 129

````cpp
/// layer is drawn in one color, that color for the row's swatch.
````

Before: `template <class Layer> struct LayerRow {`

## Line 131

````cpp
/// Row text, as DebugEntry::label.
````

Before: `std::string_view label;`

## Line 133

````cpp
/// The layer the row selects.
````

Before: `Layer layer;`

## Line 135

````cpp
/// The color the layer is drawn in; empty for a layer drawn as a tint or in the colors
````

Before: `std::optional<Color> swatch{};`

## Line 136

````cpp
/// of its parts.
````

Before: `std::optional<Color> swatch{};`

## Line 140

````cpp
/// Appends to `entries` the check rows of `rows`, in their order, over `layers`: a click on
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 141

````cpp
/// a row toggles its layer, and the row is checked while the layer is selected.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 142

````cpp
///
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 143

````cpp
/// A row of a layer that is no part is at `depth`. A row of a part is one level deeper and
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 144

````cpp
/// is listed only while its parent is selected, so a layer lists its parts while it is on;
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 145

````cpp
/// the parts keep their selection while they are not listed. `rows` is the application's
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 146

````cpp
/// table and need not hold every layer: leave out a layer that has no row, or a part that
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 147

````cpp
/// does not apply at the moment.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 148

````cpp
///
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 149

````cpp
/// The rows borrow `layers`, which must outlive them, by the contract of DebugEntry; `rows`
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 150

````cpp
/// is read only during the call. Throws std::out_of_range for a row whose layer is outside
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 151

````cpp
/// the enum's values, before it appends anything.
````

Before: `template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>`

## Line 170

````cpp
// namespace kinetra
````
