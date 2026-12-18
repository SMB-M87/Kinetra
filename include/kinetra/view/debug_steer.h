#pragma once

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

inline constexpr std::string_view systems_section = "SYSTEMS";

struct SystemSwitch {
    std::string_view label;
    std::size_t index{};
    bool row{true};
    std::string_view name{};
};

inline std::string system_name(const SystemSwitch &system) {
    return system.name.empty() ? debug_id_part(system.label) : std::string(system.name);
}

inline std::optional<std::size_t> system_index(std::span<const SystemSwitch> systems, std::string_view name) {
    for (const auto &system : systems)
        if (system_name(system) == name)
            return system.index;
    return std::nullopt;
}

template <class P>
concept SwitchablePipeline = requires(P &pipeline, const P &read, std::size_t index) {
    { read.enabled(index) } -> std::convertible_to<bool>;
    pipeline.enable(index);
    pipeline.disable(index);
};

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

template <SwitchablePipeline Pipeline>
std::vector<std::string_view> systems_off(const Pipeline &pipeline, std::span<const SystemSwitch> systems) {
    std::vector<std::string_view> off;
    for (const auto &system : systems)
        if (!pipeline.enabled(system.index))
            off.push_back(system.label);
    return off;
}

template <SwitchablePipeline Pipeline>
void enable_systems(Pipeline &pipeline, std::span<const SystemSwitch> systems) {
    for (const auto &system : systems)
        pipeline.enable(system.index);
}

inline std::string systems_off_line(std::span<const std::string_view> off) {
    std::string line;
    for (const auto label : off)
        line += (line.empty() ? "systems off: " : ", ") + std::string(label);
    return line;
}

inline constexpr std::string_view swap_category = "debug.swap";

inline std::optional<LogValue> debug_state(const std::function<std::string()> &value,
                                           const std::function<bool()> &active, DebugEntryKind kind) {
    if (value)
        return LogValue{value()};
    if (kind != DebugEntryKind::button)
        return LogValue{active ? active() : false};
    return std::nullopt;
}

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

}
