#pragma once
// Steering a run through its debug menu: the rows that switch a tick pipeline's systems by
// name, and a wrapper that writes every change made through a row to the run log as a `swap`
// record at its tick. Headless, like the rows of kinetra/view/debug_menu.h.

#include <kinetra/simulation/log.h>
#include <kinetra/view/debug_menu.h>

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {

/// The heading of the debug-menu section whose rows switch the systems of an application's
/// tick pipeline (kinetra::Pipeline) off and on again: a debug function, never a setting.
inline constexpr std::string_view systems_section = "SYSTEMS";

/// One system of an application's tick pipeline, by name: a table of these, one per system in
/// tick order, names a Pipeline's systems for its SYSTEMS rows, its summaries and a program
/// that switches a system by name. A Pipeline holds its systems by type, so the names live in
/// the application's table, next to the pipeline's type.
struct SystemSwitch {
    /// The row text and the name in the `systems off` line, in capitals.
    std::string_view label;
    /// The system's index in the pipeline.
    std::size_t index{};
    /// Whether the SYSTEMS section has a row for it. False for a system a setting already
    /// switches: the setting stays its switch. Such a system is still named in the `systems off`
    /// line should anything switch it off.
    bool row{true};
    /// The system's name, the last part of its row's id; empty for debug_id_part(`label`).
    std::string_view name{};
};

/// The name of `system`: its `name`, or debug_id_part() of its label when that is empty.
inline std::string system_name(const SystemSwitch &system) {
    return system.name.empty() ? debug_id_part(system.label) : std::string(system.name);
}

/// The pipeline index of the system named `name` (system_name()) in `systems`, or std::nullopt
/// when none is.
inline std::optional<std::size_t> system_index(std::span<const SystemSwitch> systems, std::string_view name) {
    for (const auto &system : systems)
        if (system_name(system) == name)
            return system.index;
    return std::nullopt;
}

/// A kinetra::Pipeline, or anything with its run-time switches.
template <class P>
concept SwitchablePipeline = requires(P &pipeline, const P &read, std::size_t index) {
    { read.enabled(index) } -> std::convertible_to<bool>;
    pipeline.enable(index);
    pipeline.disable(index);
};

/// Appends a check row at depth 1 per entry of `systems` that has a row, in the given order
/// (the tick's): on while the system runs, and a click switches it off or on. With an
/// `id_prefix` (`<lab>.systems`), a row's id is the prefix, a dot and system_name(). The rows
/// borrow `pipeline`. A row for an index outside the pipeline throws std::out_of_range when it
/// is read or clicked, as kinetra::Pipeline does.
template <SwitchablePipeline Pipeline>
void add_system_rows(std::vector<DebugEntry> &entries, Pipeline &pipeline,
                     std::span<const SystemSwitch> systems, std::string_view id_prefix = {}) {
    for (const auto &system : systems) {
        if (!system.row)
            continue;
        entries.push_back(
            {.label = std::string(system.label),
             .action =
                 [&pipeline, index = system.index] {
                     if (pipeline.enabled(index))
                         pipeline.disable(index);
                     else
                         pipeline.enable(index);
                 },
             .kind = DebugEntryKind::check,
             .active = [&pipeline, index = system.index] { return pipeline.enabled(index); },
             .depth = 1,
             .id = id_prefix.empty() ? std::string() : std::string(id_prefix) + "." + system_name(system)});
    }
}

/// Switches the system named `name` in `systems` on or off in `pipeline`, as a program does
/// that steers by name; returns false, changing nothing, when no system has that name. Writes
/// no record: the overload with a Log (below log_swaps()) writes the swap.
template <SwitchablePipeline Pipeline>
bool switch_system(Pipeline &pipeline, std::span<const SystemSwitch> systems, std::string_view name,
                   bool on) {
    const auto index = system_index(systems, name);
    if (!index)
        return false;
    if (on)
        pipeline.enable(*index);
    else
        pipeline.disable(*index);
    return true;
}

/// The labels of the entries of `systems` whose system is off in `pipeline`, in the given
/// order; empty while every one runs.
template <SwitchablePipeline Pipeline>
std::vector<std::string_view> systems_off(const Pipeline &pipeline, std::span<const SystemSwitch> systems) {
    std::vector<std::string_view> off;
    for (const auto &system : systems)
        if (!pipeline.enabled(system.index))
            off.push_back(system.label);
    return off;
}

/// Switches every system of `systems` on again in `pipeline`, those without a row included:
/// what an application's reset does to the SYSTEMS rows, so a reset run names no system off.
template <SwitchablePipeline Pipeline>
void enable_systems(Pipeline &pipeline, std::span<const SystemSwitch> systems) {
    for (const auto &system : systems)
        pipeline.enable(system.index);
}

/// The line a run's summary carries while a system of its tick is off: `systems off: ` and
/// the labels, separated by `, `. Empty when `off` is, so an ordinary run's summary does not
/// change.
inline std::string systems_off_line(std::span<const std::string_view> off) {
    std::string line;
    for (const auto label : off)
        line += (line.empty() ? "systems off: " : ", ") + std::string(label);
    return line;
}

/// The category of the swap records log_swaps() writes unless told another.
inline constexpr std::string_view swap_category = "debug.swap";

/// What a row shows as its state, as a swap record's `old` and `new` field: its `value()` when
/// it has one, else `active()` for every kind but `button` (empty counts as false), else
/// std::nullopt for a button, which has no state.
inline std::optional<LogValue> debug_state(const std::function<std::string()> &value,
                                           const std::function<bool()> &active, DebugEntryKind kind) {
    if (value)
        return LogValue{value()};
    if (kind != DebugEntryKind::button)
        return LogValue{active ? active() : false};
    return std::nullopt;
}

/// Wraps the `action`, `set`, `increase` and `decrease` of every row of `rows` but section and
/// list headings (kind `group`, whose clicks only open and close the menu) so that each call
/// that returns writes one record to `log`: level info, `category`, message `swap`, at the
/// log's tick (Log::set_time()), with the fields, in this order:
///
/// - `id`: the row's id, empty when it has none;
/// - `label`: the row's text;
/// - `op`: `action`, `set`, `increase` or `decrease` (`switch` from switch_system());
/// - `input`: the typed number, for `set` only;
/// - `old` and `new`: the row's state before and after the call (debug_state()), text for a
///   row with a value and a truth value for a check; left out for a button. A choice row
///   (DebugFolds::choices()) logs the value of its list heading, the nearest row above it at a
///   lower depth, so a pick reads `EASY` → `HARD`; without such a heading with a value, its
///   truth value.
///
/// The wrapper copies the row's `id`, `label` and state functions when it wraps: set `id`
/// before calling log_swaps(). A call that throws writes nothing, and the exception passes on.
/// While the log would not write the record (Log::enabled()), the wrapped function is called
/// alone. The rows borrow `log`, which must outlive them; wrap rows again whenever they are
/// built anew.
inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {
    for (std::size_t at = 0; at < rows.size(); ++at) {
        auto &row = rows[at];
        if (row.kind == DebugEntryKind::group)
            continue;
        auto value = row.value;
        auto active = row.active;
        auto kind = row.kind;
        if (kind == DebugEntryKind::choice && !value)
            for (std::size_t above = at; above-- > 0;)
                if (rows[above].depth < row.depth) {
                    if (rows[above].kind == DebugEntryKind::group && rows[above].value) {
                        value = rows[above].value;
                        active = {};
                    }
                    break;
                }
        const auto wrap = [&log, &row, &value, &active, kind,
                           category = std::string(category)](auto &function, std::string_view op) {
            if (!function)
                return;
            using Function = std::remove_reference_t<decltype(function)>;
            const auto record = [&log, category, id = row.id, label = row.label, value, active, kind,
                                 op = std::string(op)](const std::optional<std::uint64_t> &input,
                                                       auto &&call) {
                if (!log.enabled(category, LogLevel::info)) {
                    call();
                    return;
                }
                auto before = debug_state(value, active, kind);
                call();
                auto after = debug_state(value, active, kind);
                std::vector<LogField> fields{{"id", id}, {"label", label}, {"op", op}};
                if (input)
                    fields.emplace_back("input", *input);
                if (before && after) {
                    fields.emplace_back("old", false).value = std::move(*before);
                    fields.emplace_back("new", false).value = std::move(*after);
                }
                log.info(category, "swap", std::move(fields));
            };
            if constexpr (std::same_as<Function, std::function<void(std::uint64_t)>>)
                function = [record, inner = std::move(function)](std::uint64_t typed) {
                    record(typed, [&] { inner(typed); });
                };
            else
                function = [record, inner = std::move(function)] { record(std::nullopt, [&] { inner(); }); };
        };
        wrap(row.action, "action");
        wrap(row.set, "set");
        wrap(row.increase, "increase");
        wrap(row.decrease, "decrease");
    }
}

/// switch_system(), and a swap record of it in `log` as log_swaps() writes one for a click on
/// the system's row: `id` is `id_prefix`, a dot and the name (empty without a prefix), `label`
/// the system's label, `op` `switch`, `old` and `new` whether the system ran before and after.
/// A name no system has changes nothing, writes nothing and returns false. A system without a
/// row (`row` false) gets the same id, though no row carries it.
template <SwitchablePipeline Pipeline>
bool switch_system(Pipeline &pipeline, std::span<const SystemSwitch> systems, std::string_view name, bool on,
                   Log &log, std::string_view id_prefix = {}, std::string_view category = swap_category) {
    for (const auto &system : systems) {
        if (system_name(system) != name)
            continue;
        const bool before = pipeline.enabled(system.index);
        if (on)
            pipeline.enable(system.index);
        else
            pipeline.disable(system.index);
        if (log.enabled(category, LogLevel::info))
            log.info(
                category, "swap",
                {{"id", id_prefix.empty() ? std::string() : std::string(id_prefix) + "." + std::string(name)},
                 {"label", system.label},
                 {"op", "switch"},
                 {"old", before},
                 {"new", static_cast<bool>(pipeline.enabled(system.index))}});
        return true;
    }
    return false;
}

} // namespace kinetra
