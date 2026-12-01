#pragma once
// Which debug layers an application has on, as one value over the application's own enum,
// and the rows of a debug menu for them. No drawing and no window: an application's logic
// layer holds the set and builds its rows headless; its drawing code reads the set.

#include <kinetra/view/debug_menu.h>
#include <kinetra/view/input.h>

#include <array>
#include <cstddef>
#include <initializer_list>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace kinetra {
namespace detail {
/// The parent function of a LayerSet without parts: every layer is its own parent.
template <class Layer> constexpr Layer own_layer(Layer layer) {
    return layer;
}

/// Whether `Parent` describes a layer tree that a LayerSet of `Count` layers can hold: every
/// parent is one of the layers, and no parent is a part itself.
template <class Layer, std::size_t Count, Layer (*Parent)(Layer)> constexpr bool valid_layer_tree() {
    for (std::size_t index = 0; index < Count; ++index) {
        const Layer parent = Parent(static_cast<Layer>(index));
        if (static_cast<std::size_t>(parent) >= Count || Parent(parent) != parent)
            return false;
    }
    return true;
}
} // namespace detail

/// Which of an application's debug layers are selected: a set of the values of its enum
/// `Layer`, some of which may be parts of another.
///
/// `Layer` is the application's enum of `Count` layers, with the values 0 to `Count` - 1 as
/// an enum without explicit values has them. Which layers exist, what they are called and
/// which start selected is the application's; the set only keeps the selection.
///
/// `Parent` gives the layer a part belongs to, and the layer itself for a layer that is no
/// part: a `constexpr` function that accepts every value of the enum. A part is a layer of
/// its own with its own selection; it is shown only while it and its parent are selected
/// (shows()), so switching a layer off hides its parts and keeps their selection. Parts have
/// no parts: a set with a deeper tree, or with a parent outside the enum's `Count` values,
/// does not satisfy the class's constraint. Without `Parent` no layer has parts.
///
/// A plain value: copyable, comparable and usable in constant expressions, so an
/// application names its starting set as a constant. A new set has no layer selected, which
/// is what an application draws outside its debug mode. An application keeps one set, which
/// its debug menu changes (add_layer_rows) and its drawing code reads.
///
/// Every function that takes a layer throws std::out_of_range for a value outside the
/// enum's `Count` values, and changes nothing then.
template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>
    requires std::is_enum_v<Layer> && (detail::valid_layer_tree<Layer, Count, Parent>())
class LayerSet {
  public:
    /// The number of layers.
    static constexpr std::size_t size = Count;

    /// No layer selected.
    constexpr LayerSet() = default;
    /// The layers of `selected` selected and no other; naming a layer twice selects it once.
    constexpr LayerSet(std::initializer_list<Layer> selected) {
        for (const Layer layer : selected)
            select(layer);
    }
    /// Every layer and part selected.
    static constexpr LayerSet all() {
        LayerSet layers;
        layers.selected_.fill(true);
        return layers;
    }
    /// Every layer and part selected except those of `excluded`.
    static constexpr LayerSet all_except(std::initializer_list<Layer> excluded) {
        LayerSet layers = all();
        for (const Layer layer : excluded)
            layers.deselect(layer);
        return layers;
    }

    /// The layer that `layer` is a part of, or `layer` itself when it is no part.
    static constexpr Layer parent(Layer layer) {
        check(layer);
        return Parent(layer);
    }
    /// Whether `layer` is a part of another layer.
    static constexpr bool is_part(Layer layer) { return parent(layer) != layer; }

    /// Whether `layer` is selected, whatever its parent is.
    constexpr bool selected(Layer layer) const { return selected_[check(layer)]; }
    /// Whether the application shows `layer`: it is selected, and when it is a part, so is
    /// its parent.
    constexpr bool shows(Layer layer) const { return selected(layer) && selected(parent(layer)); }

    /// Selects `layer`; its parts and its parent keep their selection.
    constexpr void select(Layer layer) { selected_[check(layer)] = true; }
    /// Deselects `layer`; its parts and its parent keep their selection.
    constexpr void deselect(Layer layer) { selected_[check(layer)] = false; }
    /// Selects `layer` when it is not selected, and deselects it when it is.
    constexpr void toggle(Layer layer) {
        const std::size_t index = check(layer);
        selected_[index] = !selected_[index];
    }

    /// Whether both sets have the same layers selected.
    friend constexpr bool operator==(const LayerSet &, const LayerSet &) = default;

  private:
    /// The position of `layer` in the set. Throws std::out_of_range for a value outside the
    /// enum's `Count` values.
    static constexpr std::size_t check(Layer layer) {
        const auto index = static_cast<std::size_t>(layer);
        if (index >= Count)
            throw std::out_of_range("Layer outside its set");
        return index;
    }

    std::array<bool, Count> selected_{};
};

/// One row of a debug menu's layers: the application's label for a layer and, when the
/// layer is drawn in one color, that color for the row's swatch.
template <class Layer> struct LayerRow {
    /// Row text, as DebugEntry::label.
    std::string_view label;
    /// The layer the row selects.
    Layer layer;
    /// The color the layer is drawn in; empty for a layer drawn as a tint or in the colors
    /// of its parts.
    std::optional<Color> swatch{};
};

/// Appends to `entries` the check rows of `rows`, in their order, over `layers`: a click on
/// a row toggles its layer, and the row is checked while the layer is selected.
///
/// A row of a layer that is no part is at `depth`. A row of a part is one level deeper and
/// is listed only while its parent is selected, so a layer lists its parts while it is on;
/// the parts keep their selection while they are not listed. `rows` is the application's
/// table and need not hold every layer: leave out a layer that has no row, or a part that
/// does not apply at the moment.
///
/// The rows borrow `layers`, which must outlive them, by the contract of DebugEntry; `rows`
/// is read only during the call. Throws std::out_of_range for a row whose layer is outside
/// the enum's values, before it appends anything.
template <class Layer, std::size_t Count, Layer (*Parent)(Layer)>
void add_layer_rows(std::vector<DebugEntry> &entries, LayerSet<Layer, Count, Parent> &layers,
                    std::span<const std::type_identity_t<LayerRow<Layer>>> rows, int depth = 1) {
    using Layers = LayerSet<Layer, Count, Parent>;
    for (const auto &row : rows)
        (void)Layers::parent(row.layer);
    for (const auto &row : rows) {
        const bool part = Layers::is_part(row.layer);
        if (part && !layers.selected(Layers::parent(row.layer)))
            continue;
        entries.push_back({.label = std::string(row.label),
                           .action = [&layers, layer = row.layer] { layers.toggle(layer); },
                           .kind = DebugEntryKind::check,
                           .active = [&layers, layer = row.layer] { return layers.selected(layer); },
                           .depth = part ? depth + 1 : depth,
                           .swatch = row.swatch});
    }
}
} // namespace kinetra
