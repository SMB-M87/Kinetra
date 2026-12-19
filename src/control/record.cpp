#include "kinetra/control/record.h"

#include <kinetra/simulation/exact_text.h>
#include <kinetra/simulation/log.h>

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

namespace kinetra {

namespace {

constexpr std::string_view magic = "kinetra-run";

bool word_valid(std::string_view word) {
    if (word.empty())
        return false;
    for (const char c : word)
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.'))
            return false;
    return true;
}

bool text_valid(std::string_view text) {
    if (text.empty() || text.front() == ' ' || text.back() == ' ')
        return false;
    for (const char c : text)
        if (c == '\n' || c == '\r')
            return false;
    return true;
}

void check_word(std::string_view word, std::string_view what) {
    if (!word_valid(word))
        throw std::invalid_argument("Run record " + std::string(what) +
                                    " must be a word of a-z 0-9 _ - .: " + std::string(word));
}

void check_text(std::string_view text, std::string_view what) {
    if (!text_valid(text))
        throw std::invalid_argument("Run record " + std::string(what) +
                                    " must be one line of text without outer spaces: " + std::string(text));
}

void write_header(std::ostream &out, const RunRecord &record) {
    check_word(record.kind, "kind");
    out << magic << ' ' << run_record_format << ' ' << record.kind << ' ' << record.version << '\n';
    out << "seed " << record.seed << '\n';
    for (const auto &setting : record.config) {
        check_word(setting.key, "config key");
        check_text(setting.value, "config value");
        out << "config " << setting.key << ' ' << setting.value << '\n';
    }
    out << "start tick " << record.start.tick << " fingerprint " << hex_text(record.start.fingerprint)
        << '\n';
}

void write_command(std::ostream &out, std::uint64_t frame, std::string_view line) {
    check_text(line, "command");
    out << "command " << frame << ' ' << line << '\n';
}

void write_frame(std::ostream &out, std::uint64_t frame, const RunFrame &state) {
    out << "frame " << frame << " tick " << state.tick << " fingerprint " << hex_text(state.fingerprint)
        << '\n';
}

std::pair<std::string_view, std::string_view> first_word(std::string_view text) {
    const auto space = text.find(' ');
    if (space == std::string_view::npos)
        return {text, {}};
    return {text.substr(0, space), text.substr(space + 1)};
}

std::uint64_t whole(std::string_view word, std::string_view what) {
    return number_of<std::uint64_t>(word, what);
}

std::uint64_t fingerprint_of(std::string_view word) {
    if (word.size() != 16)
        throw std::runtime_error("Invalid run record fingerprint: '" + std::string(word) + "'");
    return number_of<std::uint64_t>(word, "run record fingerprint", 16);
}

RunFrame state_of(std::string_view rest, std::string_view line) {
    const auto [tick_word, after_tick] = first_word(rest);
    const auto [tick, after_number] = first_word(after_tick);
    const auto [print_word, print] = first_word(after_number);
    if (tick_word != "tick" || print_word != "fingerprint")
        throw std::runtime_error("Run record line is not 'tick N fingerprint HEX': " + std::string(line));
    return {whole(tick, "run record tick"), fingerprint_of(print)};
}

bool failed_answer(std::string_view answer) {
    return answer.starts_with("{\"ok\":false");
}

}

std::optional<std::string> RunRecord::setting(std::string_view key) const {
    for (const auto &each : config)
        if (each.key == key)
            return each.value;
    return std::nullopt;
}

void write_run_record(std::ostream &out, const RunRecord &record) {
    write_header(out, record);
    std::size_t command = 0;
    for (std::uint64_t frame = 0; frame <= record.frames.size(); ++frame) {
        for (; command < record.commands.size() && record.commands[command].frame == frame; ++command)
            write_command(out, frame, record.commands[command].line);
        if (frame < record.frames.size())
            write_frame(out, frame, record.frames[frame]);
    }
    if (command != record.commands.size())
        throw std::invalid_argument(
            "Run record commands must be in frame order, at most one frame past the last");
    if (record.ended)
        out << "end " << record.frames.size() << '\n';
}

RunRecord read_run_record(std::istream &in, std::string_view kind) {
    RunRecord record;
    std::string line;
    const auto next = [&in, &line] {
        if (!std::getline(in, line))
            return false;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        return true;
    };
    if (!next())
        throw std::runtime_error("Run record has no header line");
    {
        const auto [first, rest] = first_word(line);
        const auto [format, after_format] = first_word(rest);
        const auto [found_kind, version] = first_word(after_format);
        if (first != magic || version.empty() || version.find(' ') != std::string_view::npos)
            throw std::runtime_error("Not a run record header: " + line);
        const auto number = number_of<std::uint32_t>(format, "run record format");
        if (number != run_record_format)
            throw std::runtime_error("Run record format " + std::to_string(number) +
                                     " is not supported, only " + std::to_string(run_record_format));
        if (found_kind != kind)
            throw std::runtime_error("Run record of " + std::string(found_kind) + ", not of " +
                                     std::string(kind));
        record.kind = std::string(found_kind);
        record.version = number_of<std::uint32_t>(version, "run record version");
    }
    bool seeded = false;
    bool started = false;
    std::uint64_t last_tick = 0;
    while (next()) {
        if (record.ended)
            throw std::runtime_error("Run record has a line after its end: " + line);
        const auto [word, rest] = first_word(line);
        if (word == "seed") {
            if (seeded || started)
                throw std::runtime_error("Run record has its seed out of place: " + line);
            record.seed = whole(rest, "run record seed");
            seeded = true;
        } else if (word == "config") {
            if (!seeded || started)
                throw std::runtime_error("Run record has a config line out of place: " + line);
            const auto [key, value] = first_word(rest);
            if (!word_valid(key) || !text_valid(value))
                throw std::runtime_error("Run record config line is not 'config KEY VALUE': " + line);
            record.config.push_back({std::string(key), std::string(value)});
        } else if (word == "start") {
            if (!seeded || started)
                throw std::runtime_error("Run record has its start out of place: " + line);
            record.start = state_of(rest, line);
            last_tick = record.start.tick;
            started = true;
        } else if (word == "command" || word == "frame") {
            if (!started)
                throw std::runtime_error("Run record has a " + std::string(word) +
                                         " before its start: " + line);
            const auto [frame_word, after] = first_word(rest);
            const auto frame = whole(frame_word, "run record frame");
            if (frame != record.frames.size())
                throw std::runtime_error("Run record frame " + std::string(frame_word) +
                                         " is out of order, expected " +
                                         std::to_string(record.frames.size()) + ": " + line);
            if (word == "command") {
                if (!text_valid(after))
                    throw std::runtime_error("Run record command is empty: " + line);
                record.commands.push_back({frame, std::string(after)});
            } else {
                const auto state = state_of(after, line);
                if (state.tick < last_tick)
                    throw std::runtime_error("Run record tick goes back: " + line);
                last_tick = state.tick;
                record.frames.push_back(state);
            }
        } else if (word == "end") {
            if (!started)
                throw std::runtime_error("Run record ends before its start: " + line);
            if (whole(rest, "run record frame count") != record.frames.size())
                throw std::runtime_error("Run record end does not match its " +
                                         std::to_string(record.frames.size()) + " frames: " + line);
            record.ended = true;
        } else {
            throw std::runtime_error("Run record has an unknown line: " + line);
        }
    }
    if (!started)
        throw std::runtime_error("Run record has no start line");
    return record;
}

RunRecorder::RunRecorder(std::ostream &out, const RunRecord &header) : out_(&out), last_(header.start) {
    write_header(out, header);
    out.flush();
}

void RunRecorder::command(std::string_view line) {
    if (ended_)
        throw std::logic_error("Run record has ended");
    write_command(*out_, frames_, line);
    out_->flush();
    commanded_ = true;
}

void RunRecorder::frame(std::uint64_t tick, std::uint64_t fingerprint) {
    if (ended_)
        throw std::logic_error("Run record has ended");
    const RunFrame state{tick, fingerprint};
    if (!commanded_ && state == last_)
        return;
    if (tick < last_.tick)
        throw std::invalid_argument("Run record tick goes back from " + std::to_string(last_.tick) + " to " +
                                    std::to_string(tick));
    write_frame(*out_, frames_, state);
    out_->flush();
    last_ = state;
    ++frames_;
    commanded_ = false;
}

void RunRecorder::end() {
    if (ended_)
        return;
    *out_ << "end " << frames_ << '\n';
    out_->flush();
    ended_ = true;
}

ReplayResult replay(const RunRecord &record, const ReplayTarget &target, ReplayOptions options) {
    if (!target.frame || !target.tick || !target.fingerprint)
        throw std::invalid_argument("A replay needs a frame, a tick and a fingerprint");
    if (!record.commands.empty() && !target.interpreter)
        throw std::invalid_argument("A run record with commands needs an interpreter to replay");
    ReplayResult result;
    result.to_tick = options.to_tick;
    const auto now = [&target] { return RunFrame{target.tick(), target.fingerprint()}; };
    const auto diverged = [&](std::optional<std::uint64_t> frame, const RunFrame &expected,
                              const RunFrame &actual, std::string reason) {
        if (!result.divergence)
            result.divergence = RunDivergence{frame, expected, actual, std::move(reason)};
        return options.stop_at_divergence;
    };
    result.reached = now();
    if (result.reached != record.start &&
        diverged(std::nullopt, record.start, result.reached,
                 result.reached.tick != record.start.tick ? "tick" : "fingerprint"))
        return result;
    if (record.start.tick >= options.to_tick) {
        result.arrived = true;
        return result;
    }
    std::size_t command = 0;
    for (std::uint64_t frame = 0; frame < record.frames.size(); ++frame) {
        const auto &expected = record.frames[frame];
        std::string failure;
        if (target.interpreter) {
            for (; command < record.commands.size() && record.commands[command].frame == frame; ++command)
                target.interpreter->submit(record.commands[command].line);
            for (const auto &answer : target.interpreter->drain())
                if (failure.empty() && failed_answer(answer))
                    failure = "command failed: " + answer;
        }
        target.frame(expected.tick);
        result.reached = now();
        result.frames = frame + 1;
        if (!failure.empty()) {
            if (diverged(frame, expected, result.reached, std::move(failure)))
                return result;
        } else if (result.reached != expected &&
                   diverged(frame, expected, result.reached,
                            result.reached.tick != expected.tick ? "tick" : "fingerprint")) {
            return result;
        }
        if (expected.tick >= options.to_tick) {
            result.arrived = true;
            return result;
        }
    }
    result.arrived = options.to_tick == std::numeric_limits<std::uint64_t>::max();
    return result;
}

std::string to_json_line(const ReplayResult &result) {
    const auto state = [](std::string &out, const RunFrame &frame) {
        out += "{\"tick\":";
        detail::append_json_value(out, frame.tick);
        out += ",\"fingerprint\":";
        detail::append_json_string(out, hex_text(frame.fingerprint));
        out += '}';
    };
    std::string out = "{\"replay\":";
    detail::append_json_string(out, result.divergence ? "diverged" : result.arrived ? "passed" : "short");
    out += ",\"frames\":";
    detail::append_json_value(out, result.frames);
    out += ",\"reached\":";
    state(out, result.reached);
    if (result.to_tick != std::numeric_limits<std::uint64_t>::max()) {
        out += ",\"to\":";
        detail::append_json_value(out, result.to_tick);
    }
    if (result.divergence) {
        const auto &divergence = *result.divergence;
        out += ",\"divergence\":{\"frame\":";
        if (divergence.frame)
            detail::append_json_value(out, *divergence.frame);
        else
            out += "null";
        out += ",\"reason\":";
        detail::append_json_string(out, divergence.reason);
        out += ",\"expected\":";
        state(out, divergence.expected);
        out += ",\"actual\":";
        state(out, divergence.actual);
        out += '}';
    }
    out += '}';
    return out;
}

}
