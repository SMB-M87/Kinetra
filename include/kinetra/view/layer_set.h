#pragma once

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
template <class Layer> constexpr Layer own_layer(Layer layer) {
    return layer;
}

template <class Layer, std::size_t Count, Layer (*Parent)(Layer)> constexpr bool valid_layer_tree() {
    for (std::size_t index = 0; index < Count; ++index) {
        const Layer parent = Parent(static_cast<Layer>(index));
        if (static_cast<std::size_t>(parent) >= Count || Parent(parent) != parent)
            return false;
    }
    return true;
}
}

template <class Layer, std::size_t Count, Layer (*Parent)(Layer) = detail::own_layer<Layer>>
    requires std::is_enum_v<Layer> && (detail::valid_layer_tree<Layer, Count, Parent>())
class LayerSet {
  public:
    static constexpr std::size_t size = Count;

    constexpr LayerSet() = default;
    constexpr LayerSet(std::initializer_list<Layer> selected) {
        for (const Layer layer : selected)
            select(layer);
    }
    static constexpr LayerSet all() {
        LayerSet layers;
        layers.selected_.fill(true);
        return layers;
    }
    static constexpr LayerSet all_except(std::initializer_list<Layer> excluded) {
        LayerSet layers = all();
        for (const Layer layer : excluded)
            layers.deselect(layer);
        return layers;
    }

    static constexpr Layer parent(Layer layer) {
        check(layer);
        return Parent(layer);
    }
    static constexpr bool is_part(Layer layer) { return parent(layer) != layer; }

    constexpr bool selected(Layer layer) const { return selected_[check(layer)]; }
    constexpr bool shows(Layer layer) const { return selected(layer) && selected(parent(layer)); }

    constexpr void select(Layer layer) { selected_[check(layer)] = true; }
    constexpr void deselect(Layer layer) { selected_[check(layer)] = false; }
    constexpr void toggle(Layer layer) {
        const std::size_t index = check(layer);
        selected_[index] = !selected_[index];
    }

    friend constexpr bool operator==(const LayerSet &, const LayerSet &) = default;

  private:
    static constexpr std::size_t check(Layer layer) {
        const auto index = static_cast<std::size_t>(layer);
        if (index >= Count)
            throw std::out_of_range("Layer outside its set");
        return index;
    }

    std::array<bool, Count> selected_{};
};

template <class Layer> struct LayerRow {
    std::string_view label;
    Layer layer;
    std::optional<Color> swatch{};
};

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
}
