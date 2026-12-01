// Contract tests for kinetra::LayerSet and kinetra::add_layer_rows
// (include/kinetra/view/layer_set.h).
#include <kinetra/view/layer_set.h>

#include <doctest/doctest.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

using kinetra::DebugEntry;
using kinetra::LayerRow;
using kinetra::LayerSet;

namespace {
/// The layers of the test application: two layers without parts, and PATHS and FORCES with
/// two parts each, in an order that mixes parts and layers as an application's enum does.
enum class Layer : std::uint8_t {
    grid,
    paths,
    forces,
    routes,
    targets,
    seek_force,
    result_force,
    shapes,
};
constexpr std::size_t layer_count = 8;

constexpr Layer parent_layer(Layer layer) {
    switch (layer) {
    case Layer::routes:
    case Layer::targets:
        return Layer::paths;
    case Layer::seek_force:
    case Layer::result_force:
        return Layer::forces;
    default:
        return layer;
    }
}

using Layers = LayerSet<Layer, layer_count, parent_layer>;
/// The same layers without a parent function: no layer has parts.
using FlatLayers = LayerSet<Layer, layer_count>;

constexpr std::array all_layers{Layer::grid,    Layer::paths,      Layer::forces,       Layer::routes,
                                Layer::targets, Layer::seek_force, Layer::result_force, Layer::shapes};

/// A value that is no layer of the set: one past the last.
constexpr Layer beyond = static_cast<Layer>(layer_count);

/// A tree with a part of a part: ROUTES belongs to PATHS, which belongs to GRID.
constexpr Layer nested_parent(Layer layer) {
    return layer == Layer::routes ? Layer::paths : layer == Layer::paths ? Layer::grid : layer;
}
/// A tree whose parent is outside the enum's values.
constexpr Layer outside_parent(Layer layer) {
    return layer == Layer::routes ? beyond : layer;
}

template <class L, std::size_t Count, L (*Parent)(L)>
concept LayerSetAccepts = requires { typename LayerSet<L, Count, Parent>; };
template <class L>
concept FlatLayerSetAccepts = requires { typename LayerSet<L, 2>; };

constexpr kinetra::Color blue{0.3f, 0.7f, 1}, green{0, 1, 0};

/// The menu table of the test application: every layer, each part below its layer. PATHS
/// and FORCES are drawn in the colors of their parts and have no swatch.
constexpr std::array<LayerRow<Layer>, layer_count> menu_rows{{
    {"GRID", Layer::grid, blue},
    {"PATHS", Layer::paths},
    {"ROUTES", Layer::routes, blue},
    {"TARGETS", Layer::targets, green},
    {"FORCES", Layer::forces},
    {"SEEK", Layer::seek_force, green},
    {"RESULT", Layer::result_force},
    {"SHAPES", Layer::shapes},
}};

/// The rows of `rows` over `layers`, as a section of a debug menu lists them.
template <class Set, class Rows> std::vector<DebugEntry> entries_of(Set &layers, const Rows &rows) {
    std::vector<DebugEntry> entries;
    kinetra::add_layer_rows(entries, layers, rows);
    return entries;
}

/// The label of every entry, in order and separated by a space, so a failure prints them.
std::string labels_of(const std::vector<DebugEntry> &entries) {
    std::string labels;
    for (const auto &entry : entries)
        labels += (labels.empty() ? "" : " ") + entry.label;
    return labels;
}

/// The entry labelled `label`; the case fails when there is none.
const DebugEntry &entry_named(const std::vector<DebugEntry> &entries, std::string_view label) {
    for (const auto &entry : entries)
        if (entry.label == label)
            return entry;
    FAIL("no row " << label);
    return entries.front();
}

/// The names of the layers of `layers` that are selected, in the enum's order and separated
/// by a space, so a failure prints them.
template <class Set> std::string selection_of(const Set &layers) {
    constexpr std::array<const char *, layer_count> names{"grid",    "paths",      "forces",       "routes",
                                                          "targets", "seek_force", "result_force", "shapes"};
    std::string selection;
    for (const Layer layer : all_layers)
        if (layers.selected(layer))
            selection += (selection.empty() ? "" : " ") + std::string(names[static_cast<std::size_t>(layer)]);
    return selection;
}
} // namespace

static_assert(Layers::size == layer_count);
static_assert(LayerSetAccepts<Layer, layer_count, parent_layer>);
static_assert(!LayerSetAccepts<Layer, layer_count, nested_parent>);
static_assert(!LayerSetAccepts<Layer, layer_count, outside_parent>);
static_assert(FlatLayerSetAccepts<Layer>);
static_assert(!FlatLayerSetAccepts<int>);
// A starting set is a constant of the application.
static_assert(Layers{Layer::paths, Layer::routes}.shows(Layer::routes));
static_assert(!Layers::all_except({Layer::paths}).shows(Layer::routes));
static_assert(Layers::parent(Layer::seek_force) == Layer::forces);

TEST_CASE("a new layer set has no layer selected") {
    const Layers layers;
    CHECK(selection_of(layers) == "");
}

TEST_CASE("a layer set made from layers has those selected and no other") {
    const Layers layers{Layer::paths, Layer::targets, Layer::paths};
    CHECK(selection_of(layers) == "paths targets");
}

TEST_CASE("all selects every layer and every part") {
    CHECK(selection_of(Layers::all()) == "grid paths forces routes targets seek_force result_force shapes");
}

TEST_CASE("all except leaves out the named layers only") {
    const auto layers = Layers::all_except({Layer::forces, Layer::routes});
    CHECK(selection_of(layers) == "grid paths targets seek_force result_force shapes");
}

TEST_CASE("select and deselect change that layer and leave its parts and its parent") {
    Layers layers{Layer::routes};
    layers.select(Layer::paths);
    CHECK(selection_of(layers) == "paths routes");
    layers.select(Layer::paths);
    CHECK_MESSAGE(layers.selected(Layer::paths), "selecting a selected layer keeps it selected");
    layers.deselect(Layer::routes);
    CHECK(selection_of(layers) == "paths");
    layers.deselect(Layer::routes);
    CHECK_FALSE_MESSAGE(layers.selected(Layer::routes), "deselecting twice leaves it deselected");
}

TEST_CASE("toggle selects a layer that is off and deselects one that is on") {
    Layers layers{Layer::grid};
    layers.toggle(Layer::shapes);
    layers.toggle(Layer::grid);
    CHECK(selection_of(layers) == "shapes");
}

TEST_CASE("a part shows only while it and its parent are selected") {
    CHECK(Layers{Layer::paths, Layer::routes}.shows(Layer::routes));
    CHECK_FALSE_MESSAGE(Layers{Layer::routes}.shows(Layer::routes), "its parent is off");
    CHECK_FALSE_MESSAGE(Layers{Layer::paths}.shows(Layer::routes), "the part itself is off");
    CHECK_FALSE(Layers{}.shows(Layer::routes));
    CHECK_FALSE_MESSAGE((Layers{Layer::forces, Layer::routes}.shows(Layer::routes)),
                        "another layer with parts is no parent of this part");
}

TEST_CASE("a layer that is no part shows while it is selected, whatever its parts are") {
    CHECK(Layers{Layer::paths}.shows(Layer::paths));
    CHECK(Layers{Layer::grid}.shows(Layer::grid));
    CHECK_FALSE(Layers{Layer::routes, Layer::targets}.shows(Layer::paths));
}

TEST_CASE("switching a layer off hides its parts and keeps their selection") {
    Layers layers{Layer::forces, Layer::seek_force};
    layers.deselect(Layer::forces);
    CHECK_FALSE(layers.shows(Layer::seek_force));
    CHECK(layers.selected(Layer::seek_force));
    CHECK_FALSE(layers.selected(Layer::result_force));
    layers.select(Layer::forces);
    CHECK(layers.shows(Layer::seek_force));
    CHECK_FALSE_MESSAGE(layers.shows(Layer::result_force), "a part that was off stays off");
}

TEST_CASE("a part names its parent and a layer that is no part names itself") {
    CHECK(Layers::parent(Layer::targets) == Layer::paths);
    CHECK(Layers::parent(Layer::result_force) == Layer::forces);
    CHECK(Layers::parent(Layer::paths) == Layer::paths);
    CHECK(Layers::parent(Layer::shapes) == Layer::shapes);
    CHECK(Layers::is_part(Layer::targets));
    CHECK_FALSE(Layers::is_part(Layer::paths));
    CHECK_FALSE(Layers::is_part(Layer::shapes));
}

TEST_CASE("a layer set without a parent function has no parts") {
    const FlatLayers layers{Layer::routes};
    for (const Layer layer : all_layers) {
        CAPTURE(static_cast<int>(layer));
        CHECK(FlatLayers::parent(layer) == layer);
        CHECK_FALSE(FlatLayers::is_part(layer));
    }
    CHECK_MESSAGE(layers.shows(Layer::routes), "PATHS is off, and is no parent here");
}

TEST_CASE("layer sets are equal when the same layers are selected") {
    Layers one{Layer::paths, Layer::routes};
    const Layers other{Layer::routes, Layer::paths};
    CHECK((one == other));
    one.toggle(Layer::grid);
    CHECK((one != other));
    CHECK_FALSE((one == other));
    CHECK_MESSAGE((Layers{Layer::routes} != Layers{Layer::paths, Layer::routes}),
                  "a hidden part still differs from a shown one");
}

TEST_CASE("a copy of a layer set changes on its own") {
    Layers layers{Layer::grid};
    Layers copy = layers;
    copy.toggle(Layer::grid);
    CHECK(layers.selected(Layer::grid));
    CHECK_FALSE(copy.selected(Layer::grid));
}

TEST_CASE("a value outside the enum's layers throws and changes nothing") {
    Layers layers{Layer::paths, Layer::shapes};
    const auto before = selection_of(layers);
    CHECK_THROWS_AS((void)layers.selected(beyond), std::out_of_range);
    CHECK_THROWS_AS((void)layers.shows(beyond), std::out_of_range);
    CHECK_THROWS_AS(layers.select(beyond), std::out_of_range);
    CHECK_THROWS_AS(layers.deselect(beyond), std::out_of_range);
    CHECK_THROWS_AS(layers.toggle(beyond), std::out_of_range);
    CHECK_THROWS_AS((void)Layers::parent(beyond), std::out_of_range);
    CHECK_THROWS_AS((void)Layers::is_part(beyond), std::out_of_range);
    CHECK_THROWS_AS((void)(Layers{Layer::grid, beyond}), std::out_of_range);
    CHECK_THROWS_AS((void)Layers::all_except({beyond}), std::out_of_range);
    CHECK_THROWS_AS((void)layers.selected(static_cast<Layer>(255)), std::out_of_range);
    CHECK(selection_of(layers) == before);
}

TEST_CASE("layer rows list a check row per layer in the table's order") {
    Layers layers;
    const auto entries = entries_of(layers, menu_rows);
    CHECK(labels_of(entries) == "GRID PATHS FORCES SHAPES");
    for (const auto &entry : entries) {
        CAPTURE(entry.label);
        CHECK(entry.kind == kinetra::DebugEntryKind::check);
        CHECK(entry.depth == 1);
        CHECK_FALSE(entry.active());
        CHECK_FALSE(entry.value);
        CHECK_FALSE(entry.decrease);
        CHECK_FALSE(entry.increase);
        CHECK_FALSE(entry.rule_above);
    }
}

TEST_CASE("a layer lists its parts one level deeper while it is selected") {
    Layers layers{Layer::forces};
    const auto entries = entries_of(layers, menu_rows);
    CHECK(labels_of(entries) == "GRID PATHS FORCES SEEK RESULT SHAPES");
    CHECK(entry_named(entries, "FORCES").depth == 1);
    CHECK(entry_named(entries, "SEEK").depth == 2);
    CHECK(entry_named(entries, "RESULT").depth == 2);
    CHECK(entry_named(entries, "SHAPES").depth == 1);
}

TEST_CASE("the parts of a layer that is off are not listed, selected or not") {
    Layers layers{Layer::routes, Layer::seek_force, Layer::forces};
    CHECK(labels_of(entries_of(layers, menu_rows)) == "GRID PATHS FORCES SEEK RESULT SHAPES");
}

TEST_CASE("a part row that returns shows the selection it had") {
    Layers layers{Layer::paths, Layer::targets};
    entry_named(entries_of(layers, menu_rows), "PATHS").action();
    CHECK(labels_of(entries_of(layers, menu_rows)) == "GRID PATHS FORCES SHAPES");
    entry_named(entries_of(layers, menu_rows), "PATHS").action();
    const auto entries = entries_of(layers, menu_rows);
    CHECK(entry_named(entries, "TARGETS").active());
    CHECK_FALSE(entry_named(entries, "ROUTES").active());
}

TEST_CASE("a click on a layer row toggles its layer and no other") {
    Layers layers{Layer::paths, Layer::routes};
    const auto entries = entries_of(layers, menu_rows);
    entry_named(entries, "SHAPES").action();
    entry_named(entries, "ROUTES").action();
    CHECK(selection_of(layers) == "paths shapes");
    entry_named(entries, "SHAPES").action();
    CHECK(selection_of(layers) == "paths");
}

TEST_CASE("a layer row is checked while its layer is selected in the set it borrows") {
    Layers layers;
    const auto entries = entries_of(layers, menu_rows);
    const auto &grid = entry_named(entries, "GRID");
    CHECK_FALSE(grid.active());
    layers.select(Layer::grid);
    CHECK_MESSAGE(grid.active(), "the row reads the set, not a copy of it");
    CHECK_FALSE(entry_named(entries, "SHAPES").active());
}

TEST_CASE("a layer row shows the swatch of its table row, or none") {
    Layers layers{Layer::paths};
    const auto entries = entries_of(layers, menu_rows);
    const auto &routes = entry_named(entries, "ROUTES");
    REQUIRE(routes.swatch);
    CHECK(routes.swatch->r == blue.r);
    CHECK(routes.swatch->g == blue.g);
    CHECK(routes.swatch->b == blue.b);
    const auto &targets = entry_named(entries, "TARGETS");
    REQUIRE(targets.swatch);
    CHECK(targets.swatch->g == green.g);
    CHECK(targets.swatch->r == green.r);
    CHECK_FALSE(entry_named(entries, "PATHS").swatch);
}

TEST_CASE("layer rows start at the given depth, with parts one level below it") {
    Layers layers{Layer::paths};
    std::vector<DebugEntry> entries;
    kinetra::add_layer_rows(entries, layers, menu_rows, 0);
    CHECK(entry_named(entries, "PATHS").depth == 0);
    CHECK(entry_named(entries, "ROUTES").depth == 1);
    entries.clear();
    kinetra::add_layer_rows(entries, layers, menu_rows, 3);
    CHECK(entry_named(entries, "GRID").depth == 3);
    CHECK(entry_named(entries, "TARGETS").depth == 4);
}

TEST_CASE("a table lists only the rows it holds, in its own order") {
    Layers layers = Layers::all();
    // An application leaves out a part that does not apply at the moment, and orders its
    // rows apart from its enum.
    const std::vector<LayerRow<Layer>> rows{
        {"SHAPES", Layer::shapes}, {"RESULT", Layer::result_force}, {"FORCES", Layer::forces}};
    const auto entries = entries_of(layers, rows);
    CHECK(labels_of(entries) == "SHAPES RESULT FORCES");
    CHECK(entry_named(entries, "RESULT").depth == 2);
}

TEST_CASE("layer rows are appended below the rows that are there") {
    Layers layers;
    bool running = true;
    std::vector<DebugEntry> entries{kinetra::debug_check("RUNNING", running)};
    const LayerRow<Layer> rows[]{{"GRID", Layer::grid}};
    kinetra::add_layer_rows(entries, layers, rows);
    CHECK(labels_of(entries) == "RUNNING GRID");
    CHECK(entries.front().active());
}

TEST_CASE("a set without parts lists every row at one depth, whatever is selected") {
    FlatLayers layers;
    const auto entries = entries_of(layers, menu_rows);
    CHECK(entries.size() == layer_count);
    for (const auto &entry : entries) {
        CAPTURE(entry.label);
        CHECK(entry.depth == 1);
    }
}

TEST_CASE("a row of a value outside the enum throws before any row is appended") {
    Layers layers{Layer::grid};
    std::vector<DebugEntry> entries;
    const std::vector<LayerRow<Layer>> rows{{"GRID", Layer::grid}, {"NONE", beyond}};
    CHECK_THROWS_AS(kinetra::add_layer_rows(entries, layers, rows), std::out_of_range);
    CHECK(entries.empty());
    CHECK(selection_of(layers) == "grid");
}
