#pragma once

#include <kinetra/control/interpreter.h>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <istream>
#include <limits>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {

inline constexpr std::uint32_t run_record_format = 2;

struct RunFrame {
    std::uint64_t tick{};
    std::uint64_t fingerprint{};
    friend bool operator==(const RunFrame &, const RunFrame &) = default;
};

struct RecordedFrame {
    std::uint64_t frame{};
    RunFrame state{};
    friend bool operator==(const RecordedFrame &, const RecordedFrame &) = default;
};

struct RunCommand {
    std::uint64_t frame{};
    std::string line{};
    friend bool operator==(const RunCommand &, const RunCommand &) = default;
};

struct RunSetting {
    std::string key{};
    std::string value{};
    friend bool operator==(const RunSetting &, const RunSetting &) = default;
};

struct RunRecord {
    std::string kind{};
    std::uint32_t version{};
    std::uint64_t seed{};
    std::vector<RunSetting> config{};
    bool sparse{};
    RunFrame start{};
    std::vector<RunCommand> commands{};
    std::vector<RecordedFrame> frames{};
    std::optional<std::uint64_t> end{};

    std::optional<std::string> setting(std::string_view key) const;
    friend bool operator==(const RunRecord &, const RunRecord &) = default;
};

void write_run_record(std::ostream &out, const RunRecord &record);
RunRecord read_run_record(std::istream &in, std::string_view kind);

class RunRecorder {
  public:
    RunRecorder(std::ostream &out, const RunRecord &header, std::uint64_t checkpoint_ticks = 0);
    RunRecorder(const RunRecorder &) = delete;
    RunRecorder &operator=(const RunRecorder &) = delete;

    void command(std::string_view line);
    void frame(std::uint64_t tick, std::uint64_t fingerprint);
    void end();

    std::uint64_t frames() const { return frames_; }
    bool ended() const { return ended_; }

  private:
    void flush();
    void write_held();

    std::ostream *out_;
    RunFrame last_{};
    std::uint64_t checkpoint_ticks_{};
    std::optional<RecordedFrame> unwritten_{};
    std::vector<std::string> held_{};
    std::uint64_t frames_{};
    bool commanded_{};
    bool ended_{};
};

struct ReplayTarget {
    ControlInterpreter *interpreter{};
    std::function<void(std::uint64_t recorded_tick)> frame{};
    std::function<std::uint64_t()> tick{};
    std::function<std::uint64_t()> fingerprint{};
};

struct ReplayOptions {
    std::uint64_t to_tick = std::numeric_limits<std::uint64_t>::max();
    bool stop_at_divergence = true;
};

struct RunDivergence {
    std::optional<std::uint64_t> frame{};
    RunFrame expected{};
    RunFrame actual{};
    std::string reason{};
    friend bool operator==(const RunDivergence &, const RunDivergence &) = default;
};

struct ReplayResult {
    std::uint64_t frames{};
    RunFrame reached{};
    std::uint64_t to_tick{};
    bool arrived{};
    std::optional<RunDivergence> divergence{};

    bool passed() const { return arrived && !divergence; }
};

struct ReplayPosition {
    std::uint64_t frame{};
    std::size_t command{};
    std::size_t line{};
    RunFrame expected{};
    friend bool operator==(const ReplayPosition &, const ReplayPosition &) = default;
};

class RunReplayer {
  public:
    RunReplayer(const RunRecord &record, ReplayTarget target, bool stop_at_divergence = true);
    RunReplayer(RunRecord &&, ReplayTarget, bool = true) = delete;

    bool next();
    bool finished() const;
    void resume(const ReplayPosition &position);

    std::uint64_t frames() const { return frames_; }
    std::uint64_t tick() const { return tick_; }
    const ReplayPosition &position() const { return position_; }
    const ReplayResult &result() const { return result_; }

  private:
    RunFrame now() const;
    void diverge(std::optional<std::uint64_t> frame, std::string reason);

    const RunRecord *record_;
    ReplayTarget target_;
    bool stop_at_divergence_{};
    std::uint64_t frames_{};
    std::uint64_t tick_{};
    ReplayPosition position_{};
    ReplayResult result_{};
};

ReplayResult replay(const RunRecord &record, const ReplayTarget &target, ReplayOptions options = {});
std::string to_json_line(const ReplayResult &result);

}
