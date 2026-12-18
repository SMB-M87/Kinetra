#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

namespace kinetra {

template <class S, class Context>
concept TickSystem = requires(S &system, Context &context) { system.run(context); };

template <class H>
concept PipelineHook = requires(H &hook, std::size_t index) {
    hook.before(index);
    hook.after(index);
};

template <class Context, TickSystem<Context>... Systems> class Pipeline {
  public:
    static constexpr std::size_t size = sizeof...(Systems);

    Pipeline() = default;
    explicit Pipeline(Systems... systems)
        requires(size > 0)
        : systems_(std::move(systems)...) {}

    void run(Context &context) {
        NoHook hook;
        run(context, hook);
    }
    template <PipelineHook Hook> void run(Context &context, Hook &hook) {
        if constexpr (requires { hook.start(); })
            hook.start();
        run_all(context, hook, std::index_sequence_for<Systems...>{});
    }

    bool enabled(std::size_t index) const { return enabled_.at(index); }
    void enable(std::size_t index) { enabled_.at(index) = true; }
    void disable(std::size_t index) { enabled_.at(index) = false; }
    bool all_enabled() const {
        for (const bool on : enabled_)
            if (!on)
                return false;
        return true;
    }

    template <class Writer> void store_switches(Writer &out, std::string_view tag) const {
        out.line(tag);
        for (const bool on : enabled_)
            out << on;
    }
    template <class Reader> void restore_switches(Reader &in, std::string_view tag) {
        std::array<bool, size> read{};
        in.line(tag);
        for (auto &on : read)
            on = in.template value<bool>();
        in.end_line();
        enabled_ = read;
    }

    template <std::size_t Index>
        requires(Index < size)
    auto &system() {
        return std::get<Index>(systems_);
    }
    template <std::size_t Index>
        requires(Index < size)
    const auto &system() const {
        return std::get<Index>(systems_);
    }

  private:
    struct NoHook {
        void before(std::size_t) {}
        void after(std::size_t) {}
    };

    template <class Hook, std::size_t... Index>
    void run_all(Context &context, Hook &hook, std::index_sequence<Index...>) {
        (run_one<Index>(context, hook), ...);
    }

    template <std::size_t Index, class Hook> void run_one(Context &context, Hook &hook) {
        if (!enabled_[Index])
            return;
        hook.before(Index);
        std::get<Index>(systems_).run(context);
        hook.after(Index);
    }

    static constexpr std::array<bool, size> all_on() {
        std::array<bool, size> on{};
        on.fill(true);
        return on;
    }

    std::tuple<Systems...> systems_;
    std::array<bool, size> enabled_ = all_on();
};

template <int N, class System>
    requires(N > 0)
class Every {
  public:
    static constexpr int interval = N;

    Every() = default;
    explicit Every(System system) : system_(std::move(system)) {}

    template <class Context>
        requires TickSystem<System, Context>
    void run(Context &context) {
        ran_ = ++phase_ == N;
        if (!ran_)
            return;
        phase_ = 0;
        system_.run(context);
    }

    bool ran() const { return ran_; }
    int phase() const { return phase_; }
    template <class Writer> void store_state(Writer &out, std::string_view tag) const {
        out.line(tag) << phase_ << ran_;
    }
    template <class Reader> void restore_state(Reader &in, std::string_view tag) {
        int phase{};
        bool ran{};
        in.line(tag) >> phase >> ran;
        in.end_line();
        if (phase < 0 || phase >= N)
            throw std::runtime_error("Invalid state: " + std::string(tag) + " count outside the interval");
        phase_ = phase;
        ran_ = ran;
    }
    System &system() { return system_; }
    const System &system() const { return system_; }

  private:
    System system_{};
    int phase_{};
    bool ran_{};
};

template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {
  public:
    SystemTimes() = default;
    explicit SystemTimes(Clock clock) : clock_(std::move(clock)) {}

    void before(std::size_t index) {
        check(index);
        start_ = clock_.now();
    }
    void after(std::size_t index) {
        check(index);
        seconds_[index] += std::chrono::duration<double>(clock_.now() - start_).count();
    }

    double seconds(std::size_t index) const { return seconds_.at(index); }
    double total() const {
        double sum = 0;
        for (const double seconds : seconds_)
            sum += seconds;
        return sum;
    }
    void clear() { seconds_.fill(0); }

  private:
    static void check(std::size_t index) {
        if (index >= Count)
            throw std::out_of_range("System index out of range");
    }

    Clock clock_{};
    decltype(std::declval<Clock &>().now()) start_{};
    std::array<double, Count> seconds_{};
};

}
