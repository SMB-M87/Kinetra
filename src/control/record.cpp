#include "kinetra/control/record.h"

#include <kinetra/simulation/exact_text.h>
#include <kinetra/simulation/log.h>

#include <cstddef>
#include <limits>
#include <optional>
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
    return !holds_control_character(text);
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
    out << magic << ' ' << (record.sparse ? run_record_format : 1) << ' ' << record.kind << ' '
        << record.version << '\n';
    out << "seed " << record.seed << '\n';
    for (const auto &setting : record.config) {
        check_word(setting.key, "config key");
        check_text(setting.value, "config value");
        out << "config " << setting.key << ' ' << setting.value << '\n';
    }
    if (record.sparse)
        out << "checks sparse\n";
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

class Order {
  public:
    Order(std::uint64_t start_tick, bool sparse) : tick_(start_tick), sparse_(sparse) {}

    std::optional<std::string> command(std::uint64_t frame) {
        if (auto refusal = place(frame, "command"))
            return refusal;
        pending_ = frame;
        if (sparse_)
            next_ = frame;
        return std::nullopt;
    }

    std::optional<std::string> frame(std::uint64_t frame, const RunFrame &state) {
        if (auto refusal = place(frame, "frame"))
            return refusal;
        if (frame == std::numeric_limits<std::uint64_t>::max())
            return "frame " + std::to_string(frame) + " leaves no frame after it";
        if (state.tick < tick_)
            return "tick goes back from " + std::to_string(tick_) + " to " + std::to_string(state.tick);
        tick_ = state.tick;
        next_ = frame + 1;
        pending_.reset();
        return std::nullopt;
    }

    std::optional<std::string> end(std::uint64_t frames) {
        if (auto refusal = place(frames, "end"))
            return "end of " + std::to_string(frames) + " frames does not follow its last frame";
        ended_ = true;
        return std::nullopt;
    }

    bool ended() const { return ended_; }

  private:
    std::optional<std::string> place(std::uint64_t frame, std::string_view what) const {
        if (ended_)
            return "has a line after its end";
        const bool exact = pending_ && !sparse_;
        if (frame < next_ || (exact && frame != *pending_))
            return std::string(what) + " at frame " + std::to_string(frame) + " is out of order, expected " +
                   std::to_string(exact ? *pending_ : next_) + (exact ? "" : " or later");
        return std::nullopt;
    }

    std::uint64_t next_{};
    std::uint64_t tick_{};
    std::optional<std::uint64_t> pending_{};
    bool sparse_{};
    bool ended_{};
};

template <class Visit> void each_line(const RunRecord &record, Visit &&visit) {
    std::size_t command = 0;
    for (const auto &frame : record.frames) {
        for (; command < record.commands.size() && record.commands[command].frame <= frame.frame; ++command)
            visit(&record.commands[command], nullptr);
        visit(nullptr, &frame);
    }
    for (; command < record.commands.size(); ++command)
        visit(&record.commands[command], nullptr);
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
    check_word(record.kind, "kind");
    for (const auto &setting : record.config) {
        check_word(setting.key, "config key");
        check_text(setting.value, "config value");
    }
    Order order(record.start.tick, record.sparse);
    const auto refuse = [](const std::optional<std::string> &refusal) {
        if (refusal)
            throw std::invalid_argument("Run record " + *refusal);
    };
    each_line(record, [&](const RunCommand *command, const RecordedFrame *frame) {
        if (command) {
            check_text(command->line, "command");
            refuse(order.command(command->frame));
        } else {
            refuse(order.frame(frame->frame, frame->state));
        }
    });
    if (record.end)
        refuse(order.end(*record.end));
    write_header(out, record);
    each_line(record, [&](const RunCommand *command, const RecordedFrame *frame) {
        if (command)
            write_command(out, command->frame, command->line);
        else
            write_frame(out, frame->frame, frame->state);
    });
    if (record.end)
        out << "end " << *record.end << '\n';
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
    std::uint32_t format_number = 0;
    {
        const auto [first, rest] = first_word(line);
        const auto [format, after_format] = first_word(rest);
        const auto [found_kind, version] = first_word(after_format);
        if (first != magic || version.empty() || version.find(' ') != std::string_view::npos)
            throw std::runtime_error("Not a run record header: " + line);
        format_number = number_of<std::uint32_t>(format, "run record format");
        if (format_number < 1 || format_number > run_record_format)
            throw std::runtime_error("Run record format " + std::to_string(format_number) +
                                     " is not supported, only 1 to " + std::to_string(run_record_format));
        if (found_kind != kind)
            throw std::runtime_error("Run record of " + std::string(found_kind) + ", not of " +
                                     std::string(kind));
        record.kind = std::string(found_kind);
        record.version = number_of<std::uint32_t>(version, "run record version");
    }
    bool seeded = false;
    std::optional<Order> order;
    const auto refuse = [&line](const std::optional<std::string> &refusal) {
        if (refusal)
            throw std::runtime_error("Run record " + *refusal + ": " + line);
    };
    while (next()) {
        if (order && order->ended())
            throw std::runtime_error("Run record has a line after its end: " + line);
        const auto [word, rest] = first_word(line);
        if (word == "seed") {
            if (seeded || order)
                throw std::runtime_error("Run record has its seed out of place: " + line);
            record.seed = whole(rest, "run record seed");
            seeded = true;
        } else if (word == "config") {
            if (!seeded || order || record.sparse)
                throw std::runtime_error("Run record has a config line out of place: " + line);
            const auto [key, value] = first_word(rest);
            if (!word_valid(key) || !text_valid(value))
                throw std::runtime_error("Run record config line is not 'config KEY VALUE': " + line);
            record.config.push_back({std::string(key), std::string(value)});
        } else if (word == "checks") {
            if (format_number < 2 || !seeded || order || record.sparse || rest != "sparse")
                throw std::runtime_error("Run record has a checks line out of place: " + line);
            record.sparse = true;
        } else if (word == "start") {
            if (!seeded || order)
                throw std::runtime_error("Run record has its start out of place: " + line);
            record.start = state_of(rest, line);
            order.emplace(record.start.tick, record.sparse);
        } else if (word == "command" || word == "frame") {
            if (!order)
                throw std::runtime_error("Run record has a " + std::string(word) +
                                         " before its start: " + line);
            const auto [frame_word, after] = first_word(rest);
            const auto frame = whole(frame_word, "run record frame");
            if (word == "command") {
                if (!text_valid(after))
                    throw std::runtime_error("Run record command is not one line of text: " + line);
                refuse(order->command(frame));
                record.commands.push_back({frame, std::string(after)});
            } else {
                const auto state = state_of(after, line);
                refuse(order->frame(frame, state));
                record.frames.push_back({frame, state});
            }
        } else if (word == "end") {
            if (!order)
                throw std::runtime_error("Run record ends before its start: " + line);
            const auto frames = whole(rest, "run record frame count");
            refuse(order->end(frames));
            record.end = frames;
        } else {
            throw std::runtime_error("Run record has an unknown line: " + line);
        }
    }
    if (!order)
        throw std::runtime_error("Run record has no start line");
    return record;
}
RunRecorder::RunRecorder(std::ostream &out, const RunRecord &header, std::uint64_t checkpoint_ticks)
    : out_(&out), last_(header.start), checkpoint_ticks_(checkpoint_ticks) {
    if (header.sparse != (checkpoint_ticks > 0))
        throw std::invalid_argument("A sparse run record needs a checkpoint interval, and only it takes one");
    write_header(out, header);
    flush();
}

void RunRecorder::flush() {
    out_->flush();
    if (!*out_)
        throw std::runtime_error("Cannot write the run record");
}

void RunRecorder::write_held() {
    for (const auto &line : held_)
        write_command(*out_, frames_, line);
    held_.clear();
}

void RunRecorder::command(std::string_view line) {
    if (ended_)
        throw std::logic_error("Run record has ended");
    if (checkpoint_ticks_ > 0) {
        check_text(line, "command");
        held_.emplace_back(line);
        commanded_ = true;
        return;
    }
    write_command(*out_, frames_, line);
    flush();
    commanded_ = true;
}

void RunRecorder::frame(std::uint64_t tick, std::uint64_t fingerprint) {
    if (ended_)
        throw std::logic_error("Run record has ended");
    const std::uint64_t latest = unwritten_ ? unwritten_->state.tick : last_.tick;
    if (tick < latest)
        throw std::invalid_argument("Run record tick goes back from " + std::to_string(latest) + " to " +
                                    std::to_string(tick));
    const RunFrame state{tick, fingerprint};
    if (checkpoint_ticks_ > 0) {
        write_held();
        if (tick - last_.tick >= checkpoint_ticks_) {
            write_frame(*out_, frames_, state);
            flush();
            last_ = state;
            unwritten_.reset();
        } else {
            unwritten_ = RecordedFrame{frames_, state};
            flush();
        }
        commanded_ = false;
    } else if (commanded_ || state != last_) {
        write_frame(*out_, frames_, state);
        flush();
        last_ = state;
        commanded_ = false;
    }
    ++frames_;
}

void RunRecorder::end() {
    if (ended_)
        return;
    if (unwritten_)
        write_frame(*out_, unwritten_->frame, unwritten_->state);
    unwritten_.reset();
    write_held();
    *out_ << "end " << frames_ << '\n';
    ended_ = true;
    flush();
}

RunReplayer::RunReplayer(const RunRecord &record, ReplayTarget target, bool stop_at_divergence)
    : record_(&record), target_(std::move(target)), stop_at_divergence_(stop_at_divergence) {
    if (!target_.frame || !target_.tick || !target_.fingerprint)
        throw std::invalid_argument("A replay needs a frame, a tick and a fingerprint");
    frames_ = record.end ? *record.end : record.frames.empty() ? 0 : record.frames.back().frame + 1;
    if (!record.commands.empty() && record.commands.front().frame < frames_ && !target_.interpreter)
        throw std::invalid_argument("A run record with commands needs an interpreter to replay");
    position_.expected = record.start;
    result_.reached = now();
    tick_ = result_.reached.tick;
    if (result_.reached != record.start)
        diverge(std::nullopt, result_.reached.tick != record.start.tick ? "tick" : "fingerprint");
}

RunFrame RunReplayer::now() const {
    return {target_.tick(), target_.fingerprint()};
}

void RunReplayer::diverge(std::optional<std::uint64_t> frame, std::string reason) {
    if (!result_.divergence)
        result_.divergence = RunDivergence{frame, position_.expected, result_.reached, std::move(reason)};
}

bool RunReplayer::finished() const {
    return position_.frame >= frames_ || (stop_at_divergence_ && result_.divergence);
}

bool RunReplayer::next() {
    if (finished())
        return false;
    const auto &record = *record_;
    auto &at = position_;
    const std::uint64_t frame = at.frame;
    const bool written = at.line < record.frames.size() && record.frames[at.line].frame == frame;
    if (written)
        at.expected = record.frames[at.line].state;
    std::string failure;
    if (target_.interpreter) {
        for (; at.command < record.commands.size() && record.commands[at.command].frame == frame;
             ++at.command)
            target_.interpreter->submit(record.commands[at.command].line);
        for (const auto &answer : target_.interpreter->drain())
            if (failure.empty() && failed_answer(answer))
                failure = "command failed: " + answer;
    }
    target_.frame(at.expected.tick);
    result_.reached = now();
    result_.frames = frame + 1;
    if (written)
        ++at.line;
    ++at.frame;
    const bool checked = written || !record.sparse;
    tick_ = checked ? at.expected.tick : result_.reached.tick;
    if (!failure.empty())
        diverge(frame, std::move(failure));
    else if (checked && result_.reached != at.expected)
        diverge(frame, result_.reached.tick != at.expected.tick ? "tick" : "fingerprint");
    return true;
}

void RunReplayer::resume(const ReplayPosition &position) {
    const auto &frames = record_->frames;
    const auto &commands = record_->commands;
    const auto frame = position.frame;
    const bool lines_fit = position.line <= frames.size() &&
                           (position.line == frames.size() || frames[position.line].frame >= frame) &&
                           (position.line == 0 || frames[position.line - 1].frame < frame);
    const bool commands_fit =
        position.command <= commands.size() &&
        (position.command == commands.size() || commands[position.command].frame >= frame) &&
        (position.command == 0 || commands[position.command - 1].frame < frame);
    if (frame > frames_ || !lines_fit || !commands_fit)
        throw std::invalid_argument("A replay resumes only at a position of its record");
    position_ = position;
    result_.divergence.reset();
    result_.reached = now();
    result_.frames = position.frame;
    tick_ = result_.reached.tick;
}

ReplayResult replay(const RunRecord &record, const ReplayTarget &target, ReplayOptions options) {
    RunReplayer run(record, target, options.stop_at_divergence);
    const auto done = [&run, &options](bool arrived) {
        auto result = run.result();
        result.to_tick = options.to_tick;
        result.arrived = arrived;
        return result;
    };
    if (run.result().divergence && options.stop_at_divergence)
        return done(false);
    if (record.start.tick >= options.to_tick)
        return done(true);
    while (!run.finished()) {
        run.next();
        if (run.result().divergence && options.stop_at_divergence)
            return done(false);
        if (run.tick() >= options.to_tick)
            return done(true);
    }
    return done(options.to_tick == std::numeric_limits<std::uint64_t>::max());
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
