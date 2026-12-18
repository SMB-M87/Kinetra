#pragma once

#include <kinetra/view/input.h>

#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <initializer_list>
#include <optional>
#include <ranges>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace kinetra {
enum class DebugEntryKind {
    button,
    check,
    choice,
    group,
};

struct DebugEntry {
    std::string label;
    std::function<void()> action{};
    DebugEntryKind kind{DebugEntryKind::button};
    std::function<bool()> active{};
    std::function<std::string()> value{};
    std::function<void()> decrease{}, increase{};
    std::function<void(std::uint64_t)> set{};
    int depth{};
    std::optional<Color> swatch{};
    bool rule_above{};
    std::string card{};
    std::string id{};
};

inline bool debug_id_valid(std::string_view id) {
    std::size_t parts = 1, length = 0;
    for (const char c : id) {
        if (c == '.') {
            if (length == 0)
                return false;
            ++parts;
            length = 0;
        } else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_') {
            ++length;
        } else {
            return false;
        }
    }
    return length > 0 && parts >= 3;
}

inline std::string debug_id_part(std::string_view label) {
    std::string part;
    bool gap = false;
    for (const char c : label) {
        const bool lower = c >= 'a' && c <= 'z', upper = c >= 'A' && c <= 'Z', digit = c >= '0' && c <= '9';
        if (!lower && !upper && !digit) {
            gap = true;
            continue;
        }
        if (gap && !part.empty())
            part += '_';
        gap = false;
        part += upper ? static_cast<char>(c - 'A' + 'a') : c;
    }
    return part;
}

inline std::vector<std::string> duplicate_debug_ids(std::span<const DebugEntry> rows) {
    std::vector<std::string> ids;
    for (const auto &row : rows)
        if (!row.id.empty())
            ids.push_back(row.id);
    std::sort(ids.begin(), ids.end());
    std::vector<std::string> duplicates;
    for (std::size_t i = 1; i < ids.size(); ++i)
        if (ids[i] == ids[i - 1] && (duplicates.empty() || duplicates.back() != ids[i]))
            duplicates.push_back(ids[i]);
    return duplicates;
}

template <std::ranges::contiguous_range Rows>
    requires std::same_as<std::ranges::range_value_t<Rows>, DebugEntry> &&
             (std::is_lvalue_reference_v<Rows> || std::ranges::borrowed_range<Rows>)
auto find_debug_entry(Rows &&rows, std::string_view id) -> decltype(std::ranges::data(rows)) {
    if (id.empty())
        return nullptr;
    for (auto &row : rows)
        if (row.id == id)
            return &row;
    return nullptr;
}

template <typename Value> struct DebugChoices {
    std::string label;
    std::vector<Value> values{};
    std::function<std::string(Value)> name{};
    std::function<Value()> current{};
    std::function<void(Value)> choose{};
    int depth{1};
    std::string card{};
};

struct DebugSection {
    std::string label{};
    std::function<void(std::vector<DebugEntry> &)> add{};
    std::string card{};
};

class DebugFolds {
  public:
    explicit DebugFolds(std::string open_section = {}) : section_(std::move(open_section)) {}
    DebugFolds(const DebugFolds &) = delete;
    DebugFolds &operator=(const DebugFolds &) = delete;

    DebugEntry section(std::string label, std::string card = {}) {
        return {.label = label,
                .action =
                    [this, label] {
                        section_ = section_ == label ? std::string() : label;
                        list_.clear();
                    },
                .kind = DebugEntryKind::group,
                .active = [this, label] { return section_ == label; },
                .card = std::move(card)};
    }
    bool section_open(std::string_view label) const { return section_ == label; }
    DebugEntry list(std::string label, std::function<std::string()> value, int depth = 1,
                    std::string card = {}) {
        return {.label = label,
                .action = [this, label] { list_ = list_ == label ? std::string() : label; },
                .kind = DebugEntryKind::group,
                .active = [this, label] { return list_ == label; },
                .value = std::move(value),
                .depth = depth,
                .card = std::move(card)};
    }
    bool list_open(std::string_view label) const { return list_ == label; }
    void close_list() { list_.clear(); }
    template <typename Value> void choices(std::vector<DebugEntry> &entries, DebugChoices<Value> setting) {
        if (!setting.name || !setting.current || !setting.choose)
            throw std::invalid_argument("Invalid debug choices");
        entries.push_back(list(
            setting.label, [name = setting.name, current = setting.current] { return name(current()); },
            setting.depth, setting.card));
        if (!list_open(setting.label))
            return;
        for (const Value value : setting.values)
            entries.push_back({.label = setting.name(value),
                               .action =
                                   [this, choose = setting.choose, value] {
                                       choose(value);
                                       close_list();
                                   },
                               .kind = DebugEntryKind::choice,
                               .active = [current = setting.current, value] { return current() == value; },
                               .depth = setting.depth + 1,
                               .card = setting.card});
    }
    void sections(std::vector<DebugEntry> &entries, std::initializer_list<DebugSection> sections) {
        for (const auto &each : sections)
            if (!each.add)
                throw std::invalid_argument("Invalid debug section");
        for (const auto &each : sections) {
            entries.push_back(section(each.label, each.card));
            if (section_open(each.label))
                each.add(entries);
        }
    }

  private:
    std::string section_, list_;
};

inline std::string debug_number_text(float value) {
    char text[32];
    if (std::abs(value) >= 1000)
        std::snprintf(text, sizeof text, "%.0f", static_cast<double>(value));
    else
        std::snprintf(text, sizeof text, "%.3g", static_cast<double>(value));
    return text;
}

inline DebugEntry debug_check(std::string label, bool &flag, int depth = 1) {
    return {.label = std::move(label),
            .action = [&flag] { flag = !flag; },
            .kind = DebugEntryKind::check,
            .active = [&flag] { return flag; },
            .depth = depth};
}

inline DebugEntry debug_layer(std::string label, bool &flag, Color color, int depth = 1) {
    auto row = debug_check(std::move(label), flag, depth);
    row.swatch = color;
    return row;
}

struct DebugStep {
    float minimum, maximum;
    float amount;
    bool geometric{};
};

inline DebugEntry debug_number(std::string label, float &value, DebugStep step, int depth = 1) {
    if (!std::isfinite(step.minimum) || !std::isfinite(step.maximum) || step.minimum > step.maximum ||
        !std::isfinite(step.amount) || (step.geometric ? step.amount <= 1 : step.amount <= 0))
        throw std::invalid_argument("Invalid debug number step");
    const auto stepped = [step](float current, bool up) {
        const float next = step.geometric ? (up ? current * step.amount : current / step.amount)
                                          : (up ? current + step.amount : current - step.amount);
        return std::clamp(std::round(next * 10000) / 10000, step.minimum, step.maximum);
    };
    return {.label = std::move(label),
            .value = [&value] { return debug_number_text(value); },
            .decrease = [&value, stepped] { value = stepped(value, false); },
            .increase = [&value, stepped] { value = stepped(value, true); },
            .depth = depth};
}

inline DebugEntry debug_count(std::string label, int &value, int minimum, int maximum, int depth = 1) {
    if (minimum > maximum)
        throw std::invalid_argument("Invalid debug count limits");
    return {.label = std::move(label),
            .value = [&value] { return std::to_string(value); },
            .decrease = [&value, minimum, maximum] { value = std::clamp(value - 1, minimum, maximum); },
            .increase = [&value, minimum, maximum] { value = std::clamp(value + 1, minimum, maximum); },
            .depth = depth};
}
inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,
                             std::function<void(std::uint64_t)> set, std::uint64_t minimum,
                             std::uint64_t maximum, int depth = 1) {
    if (minimum == 0 || minimum > maximum || !get || !set)
        throw std::invalid_argument("Invalid debug rate");
    const auto apply = [set, minimum, maximum](std::uint64_t value) {
        set(std::clamp(value, minimum, maximum));
    };
    return {.label = std::move(label),
            .value = [get] { return std::to_string(get()); },
            .decrease = [get, apply] { apply(get() / 2); },
            .increase = [get, apply, maximum] { apply(get() > maximum / 2 ? maximum : get() * 2); },
            .set = apply,
            .depth = depth};
}

template <typename Settings> struct DebugSetter {
    std::function<Settings()> get{};
    std::function<void(Settings)> set{};

    void change(const std::function<void(Settings &)> &edit) const {
        if (!edit)
            throw std::invalid_argument("A debug setting change requires an edit");
        apply(require(get, set), edit);
    }
    DebugEntry check(std::string label, bool Settings::*flag, int depth = 1) const {
        if (!flag)
            throw std::invalid_argument("A debug setting check requires a member");
        const auto functions = require(get, set);
        return {
            .label = std::move(label),
            .action = [functions, flag] { apply(functions, [flag](Settings &s) { s.*flag = !(s.*flag); }); },
            .kind = DebugEntryKind::check,
            .active = [read = functions.first, flag] { return read().*flag; },
            .depth = depth};
    }
    DebugEntry number(std::string label, std::function<std::string(const Settings &)> text,
                      std::function<void(Settings &)> decrease, std::function<void(Settings &)> increase,
                      int depth = 1) const {
        if (!text || !decrease || !increase)
            throw std::invalid_argument("A debug setting number requires a text and both edits");
        const auto functions = require(get, set);
        return {.label = std::move(label),
                .value = [read = functions.first, text = std::move(text)] { return text(read()); },
                .decrease = [functions, decrease = std::move(decrease)] { apply(functions, decrease); },
                .increase = [functions, increase = std::move(increase)] { apply(functions, increase); },
                .depth = depth};
    }

  private:
    using Functions = std::pair<std::function<Settings()>, std::function<void(Settings)>>;
    static Functions require(const std::function<Settings()> &read,
                             const std::function<void(Settings)> &write) {
        if (!read || !write)
            throw std::invalid_argument("A debug setter requires both get and set");
        return {read, write};
    }
    static void apply(const Functions &functions, const std::function<void(Settings &)> &edit) {
        Settings value = functions.first();
        edit(value);
        functions.second(std::move(value));
    }
};

struct DebugRowLabel {
    std::string label;
    int depth{};
};

inline std::vector<DebugRowLabel> debug_row_labels(std::span<const DebugEntry> entries) {
    std::vector<DebugRowLabel> rows;
    rows.reserve(entries.size());
    for (const auto &entry : entries)
        rows.push_back({entry.label, entry.depth});
    return rows;
}
}
