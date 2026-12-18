#pragma once
// What a debug menu shows, as plain data. No drawing and no window: an application's logic
// layer builds these rows and tests them headless; DebugMenu (kinetra/runtime/debug_menu.h)
// draws them.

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
/// How a debug-menu row shows its state, and what its state means.
enum class DebugEntryKind {
    /// A command; it has no state.
    button,
    /// An on/off setting, drawn as a check box; `active` says whether it is on.
    check,
    /// One value of an open list, drawn as a radio mark; `active` says whether it is the
    /// current value.
    choice,
    /// A heading that opens and closes the rows below it; `active` says whether it is open.
    group,
};

/// One row of a debug menu, as data: DebugMenu in kinetra/runtime/debug_menu.h draws it and
/// runs its functions on a click.
///
/// The functions borrow whatever made the entry: call them only while that object is alive.
/// Build the rows anew after any of them ran, and for every update and every draw, because
/// open sections, open lists and current settings decide which rows exist.
struct DebugEntry {
    /// Row text without indentation or state mark.
    std::string label;
    /// Runs when the row is clicked outside its buttons. Empty on a row that only shows
    /// something, such as a number that changes with `decrease` and `increase`.
    std::function<void()> action{};
    /// How the row shows its state.
    DebugEntryKind kind{DebugEntryKind::button};
    /// Current state for every kind but `button`; empty counts as false.
    std::function<bool()> active{};
    /// Current value, shown right-aligned: a number or the name of a choice. May be empty.
    std::function<std::string()> value{};
    /// Run by the row's `[-]` and `[+]` buttons, which exist only when these are set. Either
    /// may be set alone.
    std::function<void()> decrease{}, increase{};
    /// Applies a whole number typed over the row: digits typed while the pointer is on the
    /// row replace its value on screen, and Enter passes them here (see DebugMenu). The
    /// function clamps or rejects a number outside its own limits. Empty on a row that takes
    /// no typed number.
    std::function<void(std::uint64_t)> set{};
    /// Nesting level: 0 for a section heading and for rows outside sections, 1 for the rows
    /// of a section, 2 for the values of an open list and the parts of a row.
    int depth{};
    /// Color of a small square at the right edge, as a legend for what the row draws.
    std::optional<Color> swatch{};
    /// Draws a line across the menu above this row, to set commands apart from sections.
    bool rule_above{};
    /// Id of the explain card of what the row shows or does (`<lab>.<kind>.<name>`, see
    /// kinetra/view/ui/explain.h); empty when it has none yet.
    std::string card{};
    /// Stable id of the row itself (`<lab>.<section>.<name>`, see debug_id_valid()), by which a
    /// program finds and sets it (find_debug_entry()) and a swap record names it
    /// (kinetra/view/debug_steer.h). Unique among the rows of a session; empty when the row has
    /// none yet. Not the explain card: several rows may share a `card`, never an `id`.
    std::string id{};
};

/// Whether `id` is a debug-row id: three or more nonempty parts joined by dots
/// (`<lab>.<section>.<name>`, such as `dotio.systems.move_enemies`), each of lowercase ASCII
/// letters, digits and `_`.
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

/// One part of a debug-row id made from a row's `label`: ASCII letters in lowercase, digits
/// kept, and every run of other characters one `_`, none at either end (`RESET PARAMETERS`
/// gives `reset_parameters`, `UPS (1/s)` gives `ups_1_s`). Empty when `label` has no letter or
/// digit.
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

/// The ids that more than one row of `rows` carries, each once, in sorted order; empty rows'
/// ids are not counted. Pass the rows of every page and section of a session together: a
/// session's ids are unique when this is empty.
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

/// The row of `rows`, a contiguous range of DebugEntry such as a vector or a span, whose id is
/// `id`, or nullptr when none is (also for an empty `id`): a `const DebugEntry *` for const
/// rows. The pointer is valid while `rows` is not changed; a temporary vector is refused, so the
/// pointer never outlives its rows.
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

/// A setting with a fixed set of values, of which one is in effect, as a list of a debug
/// menu (see DebugFolds::choices). `Value` is what the setting holds, usually an enum.
///
/// The functions borrow whatever made them, like a DebugEntry's.
template <typename Value> struct DebugChoices {
    /// Text of the heading row, and the list's name among the lists of its DebugFolds.
    std::string label;
    /// The values, in the order of their rows.
    std::vector<Value> values{};
    /// Row text of a value; the heading shows the text of the value in effect.
    std::function<std::string(Value)> name{};
    /// The value in effect.
    std::function<Value()> current{};
    /// Applies the value of a clicked row, also when it is the one in effect.
    std::function<void(Value)> choose{};
    /// Nesting level of the heading; the values sit one level deeper.
    int depth{1};
    /// Explain card of the setting, for its heading and its value rows; empty for none.
    std::string card{};
};

/// One section of a debug menu: the label of its heading, and what appends its rows.
struct DebugSection {
    std::string label{};
    /// Appends the section's rows; called only while the section is open.
    std::function<void(std::vector<DebugEntry> &)> add{};
    /// Explain card of the section's heading row; empty for none.
    std::string card{};
};

/// Remembers which section and which list of a debug menu are open, and makes their heading
/// rows.
///
/// At most one section is open: opening one closes the other, and a click on the open one
/// closes it. A list belongs to the section it was opened in and closes with it. Sections
/// and lists are known by their labels, which must be unique among their kind. Not copyable,
/// because the rows it makes refer to it.
class DebugFolds {
  public:
    /// Starts with the section `open_section` open; empty for none.
    explicit DebugFolds(std::string open_section = {}) : section_(std::move(open_section)) {}
    DebugFolds(const DebugFolds &) = delete;
    DebugFolds &operator=(const DebugFolds &) = delete;

    /// The heading row of section `label`, at depth 0, explained by card `card`.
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
    /// Whether section `label` is open, so its rows belong in the menu.
    bool section_open(std::string_view label) const { return section_ == label; }
    /// The heading row of the list `label` at `depth`, showing `value`, the name of the
    /// current choice, explained by card `card`. A click opens the list or closes it.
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
    /// Whether the list `label` is open, so its choices belong in the menu.
    bool list_open(std::string_view label) const { return list_ == label; }
    /// Closes the open list; a choice row calls this after it applied its value.
    void close_list() { list_.clear(); }
    /// Appends the rows of the list `setting` to `entries`: its heading (see list()) and,
    /// while the list is open, one choice row per value, active for the value in effect. A
    /// click on a value passes it to `setting.choose` and then closes the list. Throws
    /// std::invalid_argument for a missing function, before it appends anything.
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
    /// Appends to `entries` the heading of every section of `sections`, in order, and below
    /// the heading of the one that is open its rows. Throws std::invalid_argument for a
    /// section without a function, before it appends anything.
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

/// `value` for a menu row: three significant digits, and a whole number from 1000 on, so
/// it stays short enough to end before the row's buttons.
inline std::string debug_number_text(float value) {
    char text[32];
    if (std::abs(value) >= 1000)
        std::snprintf(text, sizeof text, "%.0f", static_cast<double>(value));
    else
        std::snprintf(text, sizeof text, "%.3g", static_cast<double>(value));
    return text;
}

/// A check row over `flag`, which the row borrows: a click flips it.
inline DebugEntry debug_check(std::string label, bool &flag, int depth = 1) {
    return {.label = std::move(label),
            .action = [&flag] { flag = !flag; },
            .kind = DebugEntryKind::check,
            .active = [&flag] { return flag; },
            .depth = depth};
}

/// A check row for a debug layer over `flag`, which the row borrows, with a swatch of
/// `color`, the color the layer is drawn in.
inline DebugEntry debug_layer(std::string label, bool &flag, Color color, int depth = 1) {
    auto row = debug_check(std::move(label), flag, depth);
    row.swatch = color;
    return row;
}

/// How the buttons of a number row change its value.
struct DebugStep {
    /// Inclusive limits; a step never leaves them.
    float minimum, maximum;
    /// Size of one step: a factor above 1 when `geometric`, otherwise an amount above 0.
    float amount;
    /// Whether a step multiplies or divides by `amount` instead of adding or subtracting it.
    bool geometric{};
};

/// A number row over `value`, which the row borrows: it shows the value and its `[-]` and
/// `[+]` buttons step it within the limits of `step`. Throws std::invalid_argument for
/// limits that are not finite and ordered, or a step that would not change the value.
inline DebugEntry debug_number(std::string label, float &value, DebugStep step, int depth = 1) {
    if (!std::isfinite(step.minimum) || !std::isfinite(step.maximum) || step.minimum > step.maximum ||
        !std::isfinite(step.amount) || (step.geometric ? step.amount <= 1 : step.amount <= 0))
        throw std::invalid_argument("Invalid debug number step");
    const auto stepped = [step](float current, bool up) {
        const float next = step.geometric ? (up ? current * step.amount : current / step.amount)
                                          : (up ? current + step.amount : current - step.amount);
        // Rounded to four decimals, so a step up and a step down return to the same value
        // instead of leaving the last bits of a float product behind.
        return std::clamp(std::round(next * 10000) / 10000, step.minimum, step.maximum);
    };
    return {.label = std::move(label),
            .value = [&value] { return debug_number_text(value); },
            .decrease = [&value, stepped] { value = stepped(value, false); },
            .increase = [&value, stepped] { value = stepped(value, true); },
            .depth = depth};
}

/// A number row over the whole number `value`, which the row borrows: its buttons add or
/// subtract one within [`minimum`, `maximum`]. Throws std::invalid_argument when the limits
/// are not ordered.
inline DebugEntry debug_count(std::string label, int &value, int minimum, int maximum, int depth = 1) {
    if (minimum > maximum)
        throw std::invalid_argument("Invalid debug count limits");
    return {.label = std::move(label),
            .value = [&value] { return std::to_string(value); },
            .decrease = [&value, minimum, maximum] { value = std::clamp(value - 1, minimum, maximum); },
            .increase = [&value, minimum, maximum] { value = std::clamp(value + 1, minimum, maximum); },
            .depth = depth};
}
/// A number row over a whole-number rate, such as ticks or frames per second: it shows
/// `get()`, its `[-]` and `[+]` buttons halve and double the rate, and a number typed over it
/// (see DebugMenu) sets it. Every new value is clamped to [`minimum`, `maximum`] before `set`
/// receives it, so the buttons halve and double from a typed value and stop at the limits.
/// The functions are borrowed like a DebugEntry's. Throws std::invalid_argument for a zero
/// minimum, limits that are not ordered, or a missing function.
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
            // Doubling above the maximum stops at it, without overflowing first.
            .increase = [get, apply, maximum] { apply(get() > maximum / 2 ? maximum : get() * 2); },
            .set = apply,
            .depth = depth};
}

/// Rows of a debug menu over a settings value that its owner hands out as a copy through
/// `get` and takes back whole through `set`, such as settings a simulation validates before
/// it applies them, where debug_check() and debug_number() would need a reference into it.
/// A row reads the value through `get` whenever it is drawn or asked, and a click reads it,
/// changes the copy and passes the copy to `set`, which may reject it: what `set` does with a
/// value it rejects, such as keeping the old one and showing a message, is the owner's, and an
/// exception from `set` reaches the caller of the row's function.
///
/// The rows hold copies of `get` and `set`, not this object, so a setter made for one menu
/// build may go out of scope before its rows; whatever `get` and `set` refer to is borrowed
/// like a DebugEntry's functions.
template <typename Settings> struct DebugSetter {
    /// The value in effect, as a copy.
    std::function<Settings()> get{};
    /// Applies a whole new value.
    std::function<void(Settings)> set{};

    /// Reads the value, applies `edit` to the copy and passes the copy to `set`. Throws
    /// std::invalid_argument for a missing function, before it reads or writes.
    void change(const std::function<void(Settings &)> &edit) const {
        if (!edit)
            throw std::invalid_argument("A debug setting change requires an edit");
        apply(require(get, set), edit);
    }
    /// A check row over the member `flag` of the value: it is active while `flag` is set, and
    /// a click passes the value with `flag` flipped to `set`. Throws std::invalid_argument for
    /// a missing function or a null member.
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
    /// A number row: it shows `text` of the value, and its `[-]` and `[+]` buttons pass the
    /// value changed by `decrease` or `increase` to `set`. The edits keep their own limits
    /// and steps, so a setting with a rule of its own, such as one that moves in whole steps
    /// of another, keeps it. Throws std::invalid_argument for a missing function.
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

/// A row of a debug menu as a tool sees it: its text and its nesting level.
struct DebugRowLabel {
    std::string label;
    int depth{};
};

/// The label and depth of every entry of `entries`, in order, for a tool or a test that
/// finds a row by its label instead of its number.
inline std::vector<DebugRowLabel> debug_row_labels(std::span<const DebugEntry> entries) {
    std::vector<DebugRowLabel> rows;
    rows.reserve(entries.size());
    for (const auto &entry : entries)
        rows.push_back({entry.label, entry.depth});
    return rows;
}
} // namespace kinetra
