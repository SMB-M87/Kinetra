#pragma once

#include <kinetra/simulation/state_text.h>

#include <array>
#include <chrono>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

namespace kinetra {

/// A system of a tick: a type whose `run(Context&)` does one part of the tick on the
/// application's context. The context is the application's own type, typically references to
/// its simulation and the tick's input, plus what the systems tell each other or the caller
/// during that tick.
template <class S, class Context>
concept TickSystem = requires(S &system, Context &context) { system.run(context); };

/// An observer that a Pipeline calls around each system it runs: `before(index)` just before
/// the system with that index runs and `after(index)` just after it returns. A timing hook
/// (SystemTimes) reads a clock in both. A hook may also have `start()`, which the pipeline
/// then calls once at the start of each run, before any system, even when every system is off
/// (FingerprintHook forgets the last run's values in it). A hook writes nothing that the
/// simulation reads, so a run with a hook gives the same result as one without.
template <class H>
concept PipelineHook = requires(H &hook, std::size_t index) {
    hook.before(index);
    hook.after(index);
};

/// Runs the systems of a tick in a fixed order, known at compile time, on one context, and
/// lets each be switched off at run time.
///
/// `Systems` run in the order they are listed, each once per run(), and the pipeline holds
/// them by value: a system keeps its state from one tick to the next, and a copy of the
/// pipeline is a second one that runs on independently. Every system is on when the pipeline
/// is made. A system that is switched off is not called at all, so its own state, such as
/// the phase of an Every, stays as it was until it is switched on again.
///
/// Switching a system off is a debug function: a result recorded with a system off is not a
/// result of the application. An application offers the switches in its debug menu only,
/// says in its summaries when a run had one off (all_enabled()), and keeps a setting that
/// already switches a behavior as that behavior's switch.
///
/// A system that throws ends the run: the exception propagates, and the systems after it do
/// not run in that tick.
template <class Context, TickSystem<Context>... Systems> class Pipeline {
  public:
    /// The number of systems.
    static constexpr std::size_t size = sizeof...(Systems);

    /// Every system default-constructed and on.
    Pipeline() = default;
    /// The given systems, in order, every one on.
    explicit Pipeline(Systems... systems)
        requires(size > 0)
        : systems_(std::move(systems)...) {}

    /// Runs every system that is on, in order, on `context`.
    void run(Context &context) {
        NoHook hook;
        run(context, hook);
    }
    /// Runs every system that is on, in order, on `context`, and calls `hook.before(i)` and
    /// `hook.after(i)` around system `i`, after `hook.start()` when the hook has one. A system
    /// that is off is not reported to the hook.
    template <PipelineHook Hook> void run(Context &context, Hook &hook) {
        if constexpr (requires { hook.start(); })
            hook.start();
        run_all(context, hook, std::index_sequence_for<Systems...>{});
    }

    /// Whether system `index` runs. Throws std::out_of_range when `index >= size`.
    bool enabled(std::size_t index) const { return enabled_.at(index); }
    /// Switches system `index` on. Throws std::out_of_range when `index >= size`.
    void enable(std::size_t index) { enabled_.at(index) = true; }
    /// Switches system `index` off. Throws std::out_of_range when `index >= size`.
    void disable(std::size_t index) { enabled_.at(index) = false; }
    /// Whether every system is on, as it is unless the caller switched one off.
    bool all_enabled() const {
        for (const bool on : enabled_)
            if (!on)
                return false;
        return true;
    }

    /// Writes which systems are on to `out` (state_text.h), as one line under `tag`; the
    /// systems' own state is theirs to store.
    void store_switches(StateWriter &out, std::string_view tag) const {
        out.line(tag);
        for (const bool on : enabled_)
            out << on;
    }
    /// Reads the line store_switches() wrote under `tag` and switches each system on or off as
    /// it says. Throws std::runtime_error, changing nothing, for text it did not write.
    void restore_switches(StateReader &in, std::string_view tag) {
        std::array<bool, size> read{};
        in.line(tag);
        for (auto &on : read)
            on = in.value<bool>();
        in.end_line();
        enabled_ = read;
    }

    /// System `Index`, to read or set its state between ticks.
    template <std::size_t Index>
        requires(Index < size)
    auto &system() {
        return std::get<Index>(systems_);
    }
    /// System `Index`, to read its state.
    template <std::size_t Index>
        requires(Index < size)
    const auto &system() const {
        return std::get<Index>(systems_);
    }

  private:
    /// The hook of a run without one; empty and inlined, so the plain run() costs nothing more
    /// than calling the systems.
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

/// A system that runs `System` on every `N`-th tick: on the N-th call of run(), the 2N-th and
/// so on, and on none in between. It counts its own calls, so a pipeline that switches it off
/// stops its count too.
///
/// What `System` does on the ticks it runs, including that it ran, it writes to the context
/// itself; ran() also says whether the last call ran it. `N` is at least one; `Every<1, S>`
/// runs `S` on every tick.
template <int N, class System>
    requires(N > 0)
class Every {
  public:
    /// The ticks between two runs of the system.
    static constexpr int interval = N;

    /// A default-constructed system, which first runs on the N-th call.
    Every() = default;
    /// `system`, which first runs on the N-th call.
    explicit Every(System system) : system_(std::move(system)) {}

    /// Counts a tick, and runs the system on `context` when it is the N-th since the last run.
    /// When the system throws, the tick still counts as one in which it ran.
    template <class Context>
        requires TickSystem<System, Context>
    void run(Context &context) {
        ran_ = ++phase_ == N;
        if (!ran_)
            return;
        phase_ = 0;
        system_.run(context);
    }

    /// Whether the last call of run() ran the system; false before the first call.
    bool ran() const { return ran_; }
    /// Calls of run() since the system last ran, or since the start, in [0, N).
    int phase() const { return phase_; }
    /// Writes the count of calls and whether the last one ran the system to `out`
    /// (state_text.h), as one line under `tag`; the wrapped system's own state is its owner's
    /// to store.
    void store_state(StateWriter &out, std::string_view tag) const { out.line(tag) << phase_ << ran_; }
    /// Reads the line store_state() wrote under `tag`. Throws std::runtime_error, changing
    /// nothing, for text it did not write or a count outside [0, N).
    void restore_state(StateReader &in, std::string_view tag) {
        int phase{};
        bool ran{};
        in.line(tag) >> phase >> ran;
        in.end_line();
        if (phase < 0 || phase >= N)
            throw std::runtime_error("Invalid state: " + std::string(tag) + " count outside the interval");
        phase_ = phase;
        ran_ = ran;
    }
    /// The wrapped system.
    System &system() { return system_; }
    /// The wrapped system.
    const System &system() const { return system_; }

  private:
    System system_{};
    int phase_{};
    bool ran_{};
};

/// A timing hook for a Pipeline of `Count` systems: the seconds each system took, summed over
/// the runs since the last clear().
///
/// It reads `Clock` (by default `std::chrono::steady_clock`) in before() and after() and
/// writes only its own sums, so timing a run changes nothing in it. A caller that draws a
/// time per system each frame clear()s it once per frame; a frame of several ticks then shows
/// their sum. A system that is off, or that threw, adds nothing. `Clock` is any type with a
/// `now()` that returns a `std::chrono::time_point`; it is held by value, so a test can pass
/// a clock it steps by hand.
template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {
  public:
    /// Times read from a default-constructed `Clock`.
    SystemTimes() = default;
    /// Times read from `clock`.
    explicit SystemTimes(Clock clock) : clock_(std::move(clock)) {}

    /// Reads the clock as system `index` starts. Throws std::out_of_range when
    /// `index >= Count`, before reading it.
    void before(std::size_t index) {
        check(index);
        start_ = clock_.now();
    }
    /// Reads the clock as system `index` ends and adds the seconds since before() to its sum.
    /// Throws std::out_of_range when `index >= Count`, before changing anything.
    void after(std::size_t index) {
        check(index);
        seconds_[index] += std::chrono::duration<double>(clock_.now() - start_).count();
    }

    /// The seconds system `index` took since the last clear(). Throws std::out_of_range when
    /// `index >= Count`.
    double seconds(std::size_t index) const { return seconds_.at(index); }
    /// The seconds all systems together took since the last clear().
    double total() const {
        double sum = 0;
        for (const double seconds : seconds_)
            sum += seconds;
        return sum;
    }
    /// Sets every sum to zero.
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

} // namespace kinetra
