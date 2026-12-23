#pragma once

#include <kinetra/control/value.h>
#include <kinetra/simulation/log.h>
#include <kinetra/view/debug_menu.h>
#include <kinetra/view/input.h>
#include <kinetra/view/inspector.h>
#include <kinetra/view/synthetic_input.h>
#include <kinetra/view/time_control.h>

#include <array>
#include <charconv>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <exception>
#include <functional>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace kinetra {

struct ControlCommand {
    std::string name{};
    std::function<void(std::span<const std::string_view> arguments)> run{};
    std::function<ControlValue(std::span<const std::string_view> arguments)> query{};
};

struct OutcomeNumber {
    std::string name{};
    double value{};
    friend bool operator==(const OutcomeNumber &, const OutcomeNumber &) = default;
};

struct ControlOutcome {
    bool ended{};
    std::string reason{};
    std::vector<OutcomeNumber> numbers{};

    std::optional<double> number(std::string_view name) const {
        for (const auto &each : numbers)
            if (each.name == name)
                return each.value;
        return std::nullopt;
    }
    friend bool operator==(const ControlOutcome &, const ControlOutcome &) = default;
};

struct ControlTarget {
    std::function<std::vector<DebugEntry>()> rows{};
    TimeControl *time{};
    std::function<std::uint64_t()> tick{};
    std::function<std::optional<InspectorSnapshot>(std::string_view)> inspect{};
    SyntheticInput *input{};
    Log *log{};
    std::function<void()> quit{};
    std::function<void(std::string_view)> executed{};
    std::vector<ControlCommand> commands{};
    std::function<ControlOutcome()> outcome{};
};

inline constexpr std::string_view control_category = "control";

inline bool holds_control_character(std::string_view text) {
    for (const char c : text)
        if ((static_cast<unsigned char>(c) < 0x20 && c != '\t') || c == 0x7f)
            return true;
    return false;
}

// clang-format off
// clang-format on
class ControlInterpreter {
  public:
    explicit ControlInterpreter(ControlTarget target) : target_(std::move(target)) {
        for (std::size_t i = 0; i < target_.commands.size(); ++i) {
            const auto &name = target_.commands[i].name;
            const auto &each = target_.commands[i];
            if (!command_word(name) || built_in(name) ||
                static_cast<bool>(each.run) == static_cast<bool>(each.query))
                throw std::invalid_argument(
                    "an application command needs a new name of a-z 0-9 - and one of run or query: " + name);
            for (std::size_t j = 0; j < i; ++j)
                if (target_.commands[j].name == name)
                    throw std::invalid_argument("an application command is named twice: " + name);
        }
    }

    static constexpr std::array<std::string_view, 13> built_in_commands{
        "do",    "get",  "input",  "inspect", "list", "log-level", "outcome",
        "pause", "quit", "resume", "run-to",  "set",  "step"};

    static bool built_in(std::string_view name) {
        for (const auto each : built_in_commands)
            if (each == name)
                return true;
        return false;
    }

    std::optional<std::string> execute(std::string_view line) {
        line = trim(line);
        if (line.empty() || line.front() == '#')
            return std::nullopt;
        const auto words = split(line);
        const std::string_view command = words.front();
        std::optional<std::string> answer;
        bool ok = true;
        try {
            if (holds_control_character(line))
                throw std::invalid_argument("a command holds no control characters but tabs");
            if (waiting_)
                throw std::runtime_error("a step or run-to is still running");
            answer = run(command, words, line);
        } catch (const std::exception &error) {
            answer = failure(command, error.what());
            ok = false;
        }
        if (target_.log)
            target_.log->info(control_category, "command", {{"line", std::string(line)}, {"ok", ok}});
        if (ok && target_.executed && changes_run(command) && !queries(command))
            target_.executed(line);
        return answer;
    }

    static bool changes_run(std::string_view command) {
        return command != "list" && command != "get" && command != "inspect" && command != "outcome" &&
               command != "quit";
    }

    bool queries(std::string_view command) const {
        const auto *own = application_command(command);
        return own && own->query;
    }

    ControlValue query(std::string_view line) const {
        line = trim(line);
        if (holds_control_character(line))
            throw std::invalid_argument("a command holds no control characters but tabs");
        const auto words = split(line);
        const auto *own = words.empty() ? nullptr : application_command(words.front());
        if (!own || !own->query)
            throw std::invalid_argument("not a query of the application: " + std::string(line));
        if (waiting_)
            throw std::runtime_error("a step or run-to is still running");
        return own->query(std::span(words).subspan(1));
    }

    bool waiting() const { return waiting_; }

    void submit(std::string line) { queue_.push_back(std::move(line)); }

    void forget() {
        queue_.clear();
        silent_ = waiting_;
    }

    std::vector<std::string> drain() {
        std::vector<std::string> answers;
        if (waiting_ && !(target_.time && target_.time->step_pending())) {
            waiting_ = false;
            if (!silent_)
                answers.push_back(begin(waiting_command_, true) + waiting_keys_ + '}');
            silent_ = false;
        }
        while (!waiting_ && !queue_.empty()) {
            auto line = std::move(queue_.front());
            queue_.pop_front();
            if (auto answer = execute(line))
                answers.push_back(std::move(*answer));
        }
        return answers;
    }

    static constexpr std::array<std::string_view, static_cast<std::size_t>(Key::count)> key_names{
        "w",        "a",        "s",         "d",   "q",       "e",         "up",        "down",  "left",
        "right",    "space",    "r",         "g",   "tab",     "f",         "p",         "t",     "c",
        "escape",   "h",        "enter",     "m",   "shift",   "v",         "backquote", "one",   "two",
        "three",    "four",     "five",      "six", "control", "backspace", "pad_a",     "pad_b", "pad_up",
        "pad_down", "pad_left", "pad_right", "b",   "u",       "f9",        "z",         "y",     "del"};

  private:
    using Words = std::vector<std::string_view>;

    static bool command_word(std::string_view name) {
        if (name.empty())
            return false;
        for (const char c : name)
            if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'))
                return false;
        return true;
    }
    const ControlCommand *application_command(std::string_view name) const {
        for (const auto &each : target_.commands)
            if (each.name == name)
                return &each;
        return nullptr;
    }

    static std::string_view trim(std::string_view text) {
        const auto first = text.find_first_not_of(" \t\r\n");
        if (first == std::string_view::npos)
            return {};
        return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
    }
    static Words split(std::string_view line) {
        Words words;
        while (!(line = trim(line)).empty()) {
            const auto end = line.find_first_of(" \t");
            words.push_back(line.substr(0, end));
            line = end == std::string_view::npos ? std::string_view{} : line.substr(end);
        }
        return words;
    }
    static std::string_view rest(std::string_view line, std::size_t skip) {
        for (std::size_t i = 0; i < skip; ++i) {
            line = trim(line);
            const auto end = line.find_first_of(" \t");
            line = end == std::string_view::npos ? std::string_view{} : line.substr(end);
        }
        return trim(line);
    }
    static void arguments(const Words &words, std::size_t count, std::string_view usage) {
        if (words.size() != count + 1)
            throw std::invalid_argument("usage: " + std::string(usage));
    }
    template <std::integral Number> static Number number(std::string_view text) {
        Number value{};
        const auto *end = text.data() + text.size();
        const auto [ptr, error] = std::from_chars(text.data(), end, value);
        if (error != std::errc{} || ptr != end)
            throw std::invalid_argument("not a number: " + std::string(text));
        return value;
    }

    static float coordinate(std::string_view text) {
        const std::string copy(text);
        char *end = nullptr;
        const auto value = std::strtof(copy.c_str(), &end);
        if (copy.empty() || end != copy.c_str() + copy.size() || !std::isfinite(value))
            throw std::invalid_argument("not a number: " + copy);
        return value;
    }

    std::string begin(std::string_view command, bool ok) const {
        std::string out = ok ? "{\"ok\":true,\"tick\":" : "{\"ok\":false,\"tick\":";
        detail::append_json_value(out, target_.tick ? target_.tick() : std::uint64_t{});
        out += ",\"command\":";
        detail::append_json_string(out, command);
        return out;
    }
    std::string failure(std::string_view command, std::string_view error) const {
        auto out = begin(command, false);
        key(out, "error");
        detail::append_json_string(out, error);
        out += '}';
        return out;
    }
    static void key(std::string &out, std::string_view name) {
        out += ',';
        detail::append_json_string(out, name);
        out += ':';
    }
    static std::string_view kind_name(DebugEntryKind kind) {
        switch (kind) {
        case DebugEntryKind::button:
            return "button";
        case DebugEntryKind::check:
            return "check";
        case DebugEntryKind::choice:
            return "choice";
        case DebugEntryKind::group:
            return "group";
        }
        return "button";
    }
    static void row_keys(std::string &out, const DebugEntry &row) {
        key(out, "id");
        detail::append_json_string(out, row.id);
        key(out, "label");
        detail::append_json_string(out, row.label);
        key(out, "kind");
        detail::append_json_string(out, kind_name(row.kind));
        if (row.kind != DebugEntryKind::button) {
            key(out, "active");
            out += row.active && row.active() ? "true" : "false";
        }
        if (row.value) {
            key(out, "value");
            detail::append_json_string(out, row.value());
        }
        key(out, "ops");
        out += '[';
        bool first = true;
        for (const auto &[op, has] :
             {std::pair{"do", static_cast<bool>(row.action)},
              std::pair{"set", row.set || (row.kind == DebugEntryKind::check && row.action)}})
            if (has) {
                if (!first)
                    out += ',';
                first = false;
                detail::append_json_string(out, op);
            }
        out += ']';
    }
    static std::string row_object(const DebugEntry &row) {
        std::string out;
        row_keys(out, row);
        out[0] = '{';
        out += '}';
        return out;
    }
    static void append_typed(std::string &out, const InspectorValue &value) {
        std::visit(
            [&out](const auto &v) {
                using V = std::decay_t<decltype(v)>;
                if constexpr (std::is_same_v<V, std::monostate>) {
                    out += "null";
                } else if constexpr (std::is_same_v<V, Vec2>) {
                    out += '[';
                    detail::append_json_value(out, static_cast<double>(v.x));
                    out += ',';
                    detail::append_json_value(out, static_cast<double>(v.y));
                    out += ']';
                } else {
                    detail::append_json_value(out, LogValue{v});
                }
            },
            value);
    }

    std::vector<DebugEntry> rows() const {
        if (!target_.rows)
            throw std::runtime_error("this run has no rows");
        return target_.rows();
    }
    static const DebugEntry &row(const std::vector<DebugEntry> &rows, std::string_view id) {
        const auto *found = find_debug_entry(rows, id);
        if (!found)
            throw std::invalid_argument("no row " + std::string(id));
        return *found;
    }
    TimeControl &time() const {
        if (!target_.time)
            throw std::runtime_error("this run has no time control");
        return *target_.time;
    }

    std::optional<std::string> run(std::string_view command, const Words &words, std::string_view line) {
        auto out = begin(command, true);
        if (command == "list") {
            arguments(words, 0, "list");
            key(out, "rows");
            out += '[';
            bool first = true;
            for (const auto &each : rows())
                if (!each.id.empty()) {
                    if (!first)
                        out += ',';
                    first = false;
                    out += row_object(each);
                }
            out += ']';
        } else if (command == "get") {
            arguments(words, 1, "get <id>");
            const auto all = rows();
            row_keys(out, row(all, words[1]));
        } else if (command == "set") {
            arguments(words, 2, "set <id> <value>");
            set(out, words[1], words[2]);
        } else if (command == "do") {
            arguments(words, 1, "do <id>");
            const auto all = rows();
            const auto &found = row(all, words[1]);
            if (!found.action)
                throw std::invalid_argument("row " + found.id + " has no action");
            found.action();
            key(out, "id");
            detail::append_json_string(out, found.id);
        } else if (command == "pause" || command == "resume") {
            arguments(words, 0, command);
            time().set_paused(command == "pause");
            key(out, "paused");
            out += time().paused() ? "true" : "false";
        } else if (command == "step") {
            arguments(words, 1, "step <n>");
            const auto count = number<std::uint64_t>(words[1]);
            if (count == 0)
                throw std::invalid_argument("step takes one tick or more");
            time().request_steps(count);
            std::string keys;
            key(keys, "ticks");
            detail::append_json_value(keys, count);
            return wait(command, std::move(keys));
        } else if (command == "run-to") {
            arguments(words, 1, "run-to <tick>");
            const auto target = number<std::uint64_t>(words[1]);
            const auto now = target_.tick ? target_.tick() : std::uint64_t{};
            if (target < now)
                throw std::invalid_argument("tick " + std::string(words[1]) + " has passed");
            time().run_to(now, target);
            return wait(command, {});
        } else if (command == "inspect") {
            if (words.size() < 2)
                throw std::invalid_argument("usage: inspect <object>");
            inspect(out, rest(line, 1));
        } else if (command == "input") {
            if (words.size() < 2)
                throw std::invalid_argument("usage: input <event>");
            input(words, line);
            key(out, "event");
            detail::append_json_string(out, rest(line, 1));
        } else if (command == "log-level") {
            if (words.size() != 2 && words.size() != 3)
                throw std::invalid_argument("usage: log-level [<category>] <level>");
            if (!target_.log)
                throw std::runtime_error("this run has no log");
            const auto level = parse_log_level(words.back());
            if (!level)
                throw std::invalid_argument("no level " + std::string(words.back()));
            if (words.size() == 3)
                target_.log->set_level(words[1], *level);
            else
                target_.log->set_level(*level);
            key(out, "level");
            detail::append_json_string(out, to_string(*level));
        } else if (command == "quit") {
            arguments(words, 0, "quit");
            if (!target_.quit)
                throw std::runtime_error("this run cannot quit");
            target_.quit();
        } else if (command == "outcome") {
            arguments(words, 0, "outcome");
            outcome(out);
        } else if (const auto *own = application_command(command)) {
            const auto given = std::span<const std::string_view>(words).subspan(1);
            if (own->query) {
                auto data = own->query(given);
                key(out, "data");
                append_json(out, data);
            } else {
                own->run(given);
            }
        } else {
            throw std::invalid_argument("no command " + std::string(command));
        }
        out += '}';
        return out;
    }

    std::optional<std::string> wait(std::string_view command, std::string keys) {
        if (!time().step_pending())
            return begin(command, true) + keys + '}';
        waiting_ = true;
        waiting_command_ = std::string(command);
        waiting_keys_ = std::move(keys);
        return std::nullopt;
    }

    void set(std::string &out, std::string_view id, std::string_view text) {
        const auto before = rows();
        const auto &found = row(before, id);
        key(out, "old");
        out += row_object(found);
        if (found.set) {
            found.set(number<std::uint64_t>(text));
        } else if (found.kind == DebugEntryKind::check && found.action) {
            if (text != "on" && text != "off")
                throw std::invalid_argument("a check row takes on or off");
            if ((found.active && found.active()) != (text == "on"))
                found.action();
        } else {
            throw std::invalid_argument("row " + found.id + " takes no value");
        }
        const auto after = rows();
        if (const auto *changed = find_debug_entry(after, id))
            row_keys(out, *changed);
    }

    void outcome(std::string &out) const {
        if (!target_.outcome)
            throw std::runtime_error("this run has no outcome");
        const auto now = target_.outcome();
        for (std::size_t i = 0; i < now.numbers.size(); ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (now.numbers[j].name == now.numbers[i].name)
                    throw std::runtime_error("an outcome names a number twice: " + now.numbers[i].name);
        key(out, "ended");
        out += now.ended ? "true" : "false";
        key(out, "reason");
        detail::append_json_string(out, now.reason);
        key(out, "numbers");
        out += '{';
        for (std::size_t i = 0; i < now.numbers.size(); ++i) {
            if (i > 0)
                out += ',';
            detail::append_json_string(out, now.numbers[i].name);
            out += ':';
            detail::append_json_value(out, now.numbers[i].value);
        }
        out += '}';
    }

    void inspect(std::string &out, std::string_view object) const {
        if (!target_.inspect)
            throw std::runtime_error("this run has no inspector");
        const auto snapshot = target_.inspect(object);
        if (!snapshot)
            throw std::invalid_argument("no object " + std::string(object));
        key(out, "object");
        detail::append_json_string(out, object);
        key(out, "title");
        detail::append_json_string(out, snapshot->title);
        key(out, "groups");
        out += '[';
        for (std::size_t g = 0; g < snapshot->groups.size(); ++g) {
            const auto &group = snapshot->groups[g];
            out += g == 0 ? "{\"heading\":" : ",{\"heading\":";
            detail::append_json_string(out, group.heading);
            out += ",\"rows\":[";
            for (std::size_t r = 0; r < group.rows.size(); ++r) {
                const auto &each = group.rows[r];
                out += r == 0 ? "{\"label\":" : ",{\"label\":";
                detail::append_json_string(out, each.label);
                out += ",\"text\":";
                detail::append_json_string(out, each.value);
                out += ",\"value\":";
                append_typed(out, each.typed);
                out += '}';
            }
            out += "]}";
        }
        out += ']';
    }

    static Key key_named(std::string_view name) {
        for (std::size_t k = 0; k < key_names.size(); ++k)
            if (key_names[k] == name)
                return static_cast<Key>(k);
        throw std::invalid_argument("no key " + std::string(name));
    }
    static MouseButton button_named(std::string_view name) {
        if (name == "left")
            return MouseButton::left;
        if (name == "right")
            return MouseButton::right;
        throw std::invalid_argument("no button " + std::string(name));
    }
    void input(const Words &words, std::string_view line) {
        if (!target_.input)
            throw std::runtime_error("this run takes no input");
        auto &device = *target_.input;
        const auto event = words[1];
        if (event == "type") {
            const auto text = rest(line, 2);
            if (text.empty())
                throw std::invalid_argument("usage: input type <text>");
            device.type(text);
        } else if (event == "drop") {
            const auto path = rest(line, 2);
            if (path.empty())
                throw std::invalid_argument("usage: input drop <path>");
            device.drop(path);
        } else if (event == "choose-file") {
            const auto path = rest(line, 2);
            if (path.empty())
                throw std::invalid_argument("usage: input choose-file <path>");
            device.choose_file(path);
        } else if (event == "cancel-file") {
            arguments(words, 1, "input cancel-file");
            device.cancel_file();
        } else if (event == "fail-file") {
            const auto reason = rest(line, 2);
            if (reason.empty())
                throw std::invalid_argument("usage: input fail-file <reason>");
            device.fail_file(reason);
        } else if (event == "lose-focus") {
            arguments(words, 1, "input lose-focus");
            device.lose_focus();
        } else if (event == "move") {
            arguments(words, 3, "input move <x> <y>");
            device.move_to({coordinate(words[2]), coordinate(words[3])});
        } else if (event == "scroll") {
            arguments(words, 2, "input scroll <notches>");
            device.scroll(coordinate(words[2]));
        } else if (event == "press" || event == "release" || event == "tap") {
            arguments(words, 2, "input press|release|tap <key>");
            const auto named = key_named(words[2]);
            if (event == "press")
                device.press(named);
            else if (event == "release")
                device.release(named);
            else
                device.tap(named);
        } else if (event == "button-down" || event == "button-up" || event == "click") {
            arguments(words, 2, "input button-down|button-up|click left|right");
            const auto button = button_named(words[2]);
            if (event == "button-down")
                device.press_button(button);
            else if (event == "button-up")
                device.release_button(button);
            else
                device.click(button);
        } else {
            throw std::invalid_argument("no input event " + std::string(event));
        }
    }

    ControlTarget target_;
    std::deque<std::string> queue_{};
    std::string waiting_command_{}, waiting_keys_{};
    bool waiting_{}, silent_{};
};

}
