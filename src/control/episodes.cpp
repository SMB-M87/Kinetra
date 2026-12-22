#include <kinetra/control/episodes.h>
#include <kinetra/experiment/runner.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kinetra {

std::unique_ptr<EpisodeRun> EpisodeRun::branch(std::uint64_t) const {
    throw std::runtime_error("this episode's run makes no branches");
}

ControlValue EpisodeChannel::ask(std::string_view line) {
    auto answer = parse_json(execute(line));
    if (!answer.at("ok").boolean())
        throw std::runtime_error(answer.at("error").text());
    return answer;
}

namespace {

void check(const ControlTarget &target) {
    if (!target.time || !target.tick || !target.outcome)
        throw std::invalid_argument("an episode needs a time control, a tick and an outcome");
}

std::unique_ptr<EpisodeChannel> branch_channel(const EpisodeRun &run, std::uint64_t seed, std::uint64_t dice);

class Channel final : public EpisodeChannel {
  public:
    Channel(EpisodeRun &run, const ControlTarget &target, ControlInterpreter &interpreter,
            RunRecorder *recorder, std::uint64_t seed)
        : run_(run), target_(target), interpreter_(interpreter), recorder_(recorder), seed_(seed) {}

    std::string execute(std::string_view line) override {
        auto answer = interpreter_.execute(line);
        while (interpreter_.waiting()) {
            const auto before = tick();
            const auto pending = target_.time->steps_pending();
            run_.frame();
            const auto after = tick();
            if (recorder_)
                recorder_->frame(after, run_.fingerprint());
            if (after == before && target_.time->steps_pending() == pending)
                throw std::runtime_error("a frame of the episode ran no tick");
            if (interpreter_.waiting() && target_.outcome().ended)
                target_.time->request_steps(0);
            for (auto &each : interpreter_.drain())
                answer = std::move(each);
        }
        return answer.value_or(std::string{});
    }
    ControlValue query(std::string_view line) const override { return interpreter_.query(line); }

    std::uint64_t seed() const override { return seed_; }
    std::uint64_t tick() const override { return target_.tick(); }
    std::unique_ptr<EpisodeChannel> branch(std::uint64_t dice) const override {
        return branch_channel(run_, seed_, dice);
    }

  private:
    EpisodeRun &run_;
    const ControlTarget &target_;
    ControlInterpreter &interpreter_;
    RunRecorder *recorder_;
    std::uint64_t seed_;
};

class BranchChannel final : public EpisodeChannel {
  public:
    BranchChannel(std::unique_ptr<EpisodeRun> run, std::uint64_t seed)
        : run_(std::move(run)), target_(run_->target()), interpreter_(target_),
          channel_(*run_, target_, interpreter_, nullptr, seed) {
        check(target_);
        target_.time->set_paused(true);
    }
    BranchChannel(const BranchChannel &) = delete;
    BranchChannel &operator=(const BranchChannel &) = delete;

    std::string execute(std::string_view line) override { return channel_.execute(line); }
    ControlValue query(std::string_view line) const override { return channel_.query(line); }
    std::uint64_t seed() const override { return channel_.seed(); }
    std::uint64_t tick() const override { return channel_.tick(); }
    std::unique_ptr<EpisodeChannel> branch(std::uint64_t dice) const override {
        return channel_.branch(dice);
    }

  private:
    std::unique_ptr<EpisodeRun> run_;
    ControlTarget target_;
    ControlInterpreter interpreter_;
    Channel channel_;
};

std::unique_ptr<EpisodeChannel> branch_channel(const EpisodeRun &run, std::uint64_t seed,
                                               std::uint64_t dice) {
    auto branch = run.branch(dice);
    if (!branch)
        throw std::runtime_error("this episode's run made no branch");
    return std::make_unique<BranchChannel>(std::move(branch), seed);
}

void check(const EpisodeSettings &settings) {
    if (settings.tick_cap == 0)
        throw std::invalid_argument("an episode needs a tick cap");
    if (settings.decision_ticks == 0)
        throw std::invalid_argument("a decision runs one tick or more");
    if (settings.record && settings.checkpoint_ticks == 0)
        throw std::invalid_argument("a recorded episode needs a checkpoint interval");
    if (settings.jobs == 0)
        throw std::invalid_argument("episodes run on at least one thread");
}

}

EpisodeResult run_episode(const EpisodeFactory &factory, const EpisodePolicyFactory &policy,
                          std::uint64_t seed, const EpisodeSettings &settings) {
    check(settings);
    const auto run = factory(seed);
    if (!run)
        throw std::invalid_argument("the episode factory made no run");
    auto target = run->target();
    check(target);
    auto decide = policy(seed);
    if (!decide)
        throw std::invalid_argument("the policy factory made no policy");

    std::ostringstream text;
    std::optional<RunRecorder> recorder;
    if (settings.record) {
        auto header = run->header();
        header.seed = seed;
        header.sparse = true;
        header.start = {target.tick(), run->fingerprint()};
        recorder.emplace(text, header, settings.checkpoint_ticks);
        auto earlier = std::move(target.executed);
        target.executed = [&recorder, earlier = std::move(earlier)](std::string_view line) {
            recorder->command(line);
            if (earlier)
                earlier(line);
        };
    }
    target.time->set_paused(true);
    ControlInterpreter interpreter(target);
    Channel channel(*run, target, interpreter, recorder ? &*recorder : nullptr, seed);

    EpisodeResult result{.seed = seed};
    while (true) {
        result.outcome = target.outcome();
        if (result.outcome.ended)
            break;
        if (target.tick() >= settings.tick_cap) {
            result.capped = true;
            break;
        }
        const auto before = target.tick();
        decide(channel);
        ++result.decisions;
        const auto now = target.tick();
        if (now == before && !target.outcome().ended)
            channel.ask("step " + std::to_string(std::min(settings.decision_ticks, settings.tick_cap - now)));
        if (target.tick() == before && !target.outcome().ended)
            throw std::runtime_error("a decision of the episode ran no tick");
    }
    result.ticks = target.tick();
    result.fingerprint = run->fingerprint();
    if (recorder) {
        recorder->end();
        result.record = text.str();
    }
    return result;
}

std::vector<EpisodeResult> run_episodes(const EpisodeFactory &factory, const EpisodePolicyFactory &policy,
                                        const EpisodeSettings &settings) {
    check(settings);
    std::vector<EpisodeResult> results(settings.seeds.size());
    run_parallel(settings.seeds.size(), settings.jobs, [&](std::size_t i) {
        results[i] = run_episode(factory, policy, settings.seeds[i], settings);
    });
    return results;
}

}
