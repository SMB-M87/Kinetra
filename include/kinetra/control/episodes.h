#pragma once

#include <kinetra/control/interpreter.h>
#include <kinetra/control/record.h>
#include <kinetra/control/value.h>

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {

class EpisodeRun {
  public:
    EpisodeRun() = default;
    EpisodeRun(const EpisodeRun &) = delete;
    EpisodeRun &operator=(const EpisodeRun &) = delete;
    virtual ~EpisodeRun() = default;

    virtual ControlTarget target() = 0;
    virtual void frame() = 0;
    virtual std::uint64_t fingerprint() const = 0;
    virtual RunRecord header() const = 0;
    virtual std::unique_ptr<EpisodeRun> branch(std::uint64_t dice) const;
};

class EpisodeChannel {
  public:
    virtual ~EpisodeChannel() = default;

    virtual std::string execute(std::string_view line) = 0;
    ControlValue ask(std::string_view line);
    virtual ControlValue query(std::string_view line) const = 0;

    virtual std::uint64_t seed() const = 0;
    virtual std::uint64_t tick() const = 0;
    virtual std::unique_ptr<EpisodeChannel> branch(std::uint64_t dice) const = 0;
};

using EpisodeFactory = std::function<std::unique_ptr<EpisodeRun>(std::uint64_t seed)>;
using EpisodePolicy = std::function<void(EpisodeChannel &channel)>;
using EpisodePolicyFactory = std::function<EpisodePolicy(std::uint64_t seed)>;

struct EpisodeSettings {
    std::vector<std::uint64_t> seeds{};
    std::uint64_t tick_cap{};
    std::uint64_t decision_ticks = 1;
    unsigned jobs = 1;
    bool record = true;
    std::uint64_t checkpoint_ticks = 60;
};

struct EpisodeResult {
    std::uint64_t seed{};
    ControlOutcome outcome{};
    bool capped{};
    std::uint64_t ticks{};
    std::uint64_t decisions{};
    std::uint64_t fingerprint{};
    std::string record{};
    friend bool operator==(const EpisodeResult &, const EpisodeResult &) = default;
};

EpisodeResult run_episode(const EpisodeFactory &factory, const EpisodePolicyFactory &policy,
                          std::uint64_t seed, const EpisodeSettings &settings);
std::vector<EpisodeResult> run_episodes(const EpisodeFactory &factory, const EpisodePolicyFactory &policy,
                                        const EpisodeSettings &settings);

}
