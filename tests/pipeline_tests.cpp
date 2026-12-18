// Contract tests for kinetra::Pipeline, kinetra::Every and kinetra::SystemTimes
// (include/kinetra/simulation/pipeline.h).
#include <kinetra/simulation/pipeline.h>

#include <doctest/doctest.h>

#include <chrono>
#include <stdexcept>
#include <string>
#include <vector>

using kinetra::Every;
using kinetra::Pipeline;
using kinetra::SystemTimes;

namespace {
/// The context of the test ticks: a log of what ran, in order, and what one system tells
/// the caller.
struct Tick {
    std::vector<std::string> log;
    bool decided{};
};

/// Writes its letter to the log, so a case can read the order.
template <char Letter> struct Mark {
    void run(Tick &tick) { tick.log.push_back(std::string(1, Letter)); }
};

/// Counts its own runs and writes the count: state that a system keeps between ticks.
struct Counter {
    int runs{};
    void run(Tick &tick) { tick.log.push_back("count " + std::to_string(++runs)); }
};

/// Writes to the context that it ran, as a lab's decision system does.
struct Decide {
    void run(Tick &tick) { tick.decided = true; }
};

/// Throws on every run.
struct Fails {
    void run(Tick &) { throw std::runtime_error("system failed"); }
};

/// A context that no test system accepts.
struct OtherContext {};

/// A hook that writes its calls to the same log the systems write to, so their order
/// against the systems is visible.
struct LogHook {
    Tick *tick;
    void before(std::size_t index) { tick->log.push_back("before " + std::to_string(index)); }
    void after(std::size_t index) { tick->log.push_back("after " + std::to_string(index)); }
};

/// A LogHook that also has start(), which writes "start" to the same log.
struct StartingHook {
    Tick *tick;
    void start() { tick->log.push_back("start"); }
    void before(std::size_t index) { tick->log.push_back("before " + std::to_string(index)); }
    void after(std::size_t index) { tick->log.push_back("after " + std::to_string(index)); }
};

/// A clock that a case steps by hand: now() returns the time it was set to.
struct HandClock {
    using duration = std::chrono::nanoseconds;
    using time_point = std::chrono::time_point<HandClock, duration>;
    const time_point *time;
    time_point now() const { return *time; }
};

/// A system that moves a HandClock on by its own cost while it runs, as real work takes
/// time on a real clock.
template <int Microseconds> struct Costs {
    HandClock::time_point *time;
    void run(Tick &) { *time += std::chrono::microseconds(Microseconds); }
};

template <int N>
concept EveryAccepts = requires { typename Every<N, Counter>; };

/// Ticks `count` times and returns, per tick, whether the wrapped system ran.
template <class Wrapped> std::vector<bool> runs_of(Wrapped &every, int count) {
    std::vector<bool> ran;
    Tick tick;
    for (int i = 0; i < count; ++i) {
        every.run(tick);
        ran.push_back(every.ran());
    }
    return ran;
}
} // namespace

static_assert(kinetra::TickSystem<Mark<'a'>, Tick>);
static_assert(!kinetra::TickSystem<Mark<'a'>, OtherContext>);
static_assert(kinetra::TickSystem<Every<3, Decide>, Tick>);
static_assert(!kinetra::TickSystem<Every<3, Decide>, OtherContext>);
static_assert(kinetra::PipelineHook<LogHook>);
static_assert(kinetra::PipelineHook<SystemTimes<2>>);
static_assert(EveryAccepts<1>);
static_assert(!EveryAccepts<0>);
static_assert(!EveryAccepts<-3>);
static_assert(Pipeline<Tick, Mark<'a'>, Mark<'b'>, Counter>::size == 3);

TEST_CASE("a pipeline runs its systems once each in the order they are listed") {
    Pipeline<Tick, Mark<'c'>, Mark<'a'>, Mark<'b'>> pipeline;
    Tick tick;
    pipeline.run(tick);
    CHECK(tick.log == std::vector<std::string>{"c", "a", "b"});
}

TEST_CASE("a system keeps its state from one tick to the next") {
    Pipeline<Tick, Counter> pipeline;
    Tick tick;
    pipeline.run(tick);
    pipeline.run(tick);
    CHECK(tick.log == std::vector<std::string>{"count 1", "count 2"});
    CHECK(pipeline.system<0>().runs == 2);
}

TEST_CASE("a pipeline made from systems starts from their state") {
    Pipeline<Tick, Mark<'a'>, Counter> pipeline{Mark<'a'>{}, Counter{4}};
    Tick tick;
    pipeline.run(tick);
    CHECK(tick.log == std::vector<std::string>{"a", "count 5"});
}

TEST_CASE("a copy of a pipeline runs on independently") {
    Pipeline<Tick, Counter> pipeline;
    Tick tick;
    pipeline.run(tick);
    auto copy = pipeline;
    copy.run(tick);
    copy.disable(0);
    CHECK(copy.system<0>().runs == 2);
    CHECK(pipeline.system<0>().runs == 1);
    CHECK(pipeline.enabled(0));
}

TEST_CASE("every system is on when a pipeline is made") {
    const Pipeline<Tick, Mark<'a'>, Mark<'b'>, Mark<'c'>> pipeline;
    CHECK(pipeline.enabled(0));
    CHECK(pipeline.enabled(1));
    CHECK(pipeline.enabled(2));
    CHECK(pipeline.all_enabled());
}

TEST_CASE("a system that is switched off is skipped and the others run in order") {
    Pipeline<Tick, Mark<'a'>, Counter, Mark<'c'>> pipeline;
    pipeline.disable(1);
    Tick tick;
    pipeline.run(tick);
    CHECK(tick.log == std::vector<std::string>{"a", "c"});
    CHECK(pipeline.system<1>().runs == 0);
    CHECK_FALSE(pipeline.enabled(1));
    CHECK(pipeline.enabled(0));
    CHECK(pipeline.enabled(2));
    CHECK_FALSE(pipeline.all_enabled());
}

TEST_CASE("a system switched on again runs from the state it was switched off in") {
    Pipeline<Tick, Counter> pipeline;
    Tick tick;
    pipeline.run(tick);
    pipeline.disable(0);
    pipeline.run(tick);
    pipeline.enable(0);
    pipeline.run(tick);
    CHECK(tick.log == std::vector<std::string>{"count 1", "count 2"});
    CHECK(pipeline.all_enabled());
}

TEST_CASE("a switch beyond the last system throws and changes nothing") {
    Pipeline<Tick, Mark<'a'>, Mark<'b'>> pipeline;
    CHECK_THROWS_AS((void)pipeline.enabled(2), std::out_of_range);
    CHECK_THROWS_AS(pipeline.enable(2), std::out_of_range);
    CHECK_THROWS_AS(pipeline.disable(2), std::out_of_range);
    CHECK(pipeline.all_enabled());
}

TEST_CASE("a hook is called around each system that runs, with its index") {
    Pipeline<Tick, Mark<'a'>, Mark<'b'>, Mark<'c'>> pipeline;
    pipeline.disable(1);
    Tick tick;
    LogHook hook{&tick};
    pipeline.run(tick, hook);
    CHECK(tick.log == std::vector<std::string>{"before 0", "a", "after 0", "before 2", "c", "after 2"});
}

TEST_CASE("a hook's start is called once per run, before the first system") {
    Pipeline<Tick, Mark<'a'>, Mark<'b'>> pipeline;
    Tick tick;
    StartingHook hook{&tick};
    pipeline.run(tick, hook);
    pipeline.run(tick, hook);
    CHECK(tick.log == std::vector<std::string>{"start", "before 0", "a", "after 0", "before 1", "b",
                                               "after 1", "start", "before 0", "a", "after 0", "before 1",
                                               "b", "after 1"});
}

TEST_CASE("a hook's start is called even when every system is off") {
    Pipeline<Tick, Mark<'a'>, Mark<'b'>> pipeline;
    pipeline.disable(0);
    pipeline.disable(1);
    Tick tick;
    StartingHook hook{&tick};
    pipeline.run(tick, hook);
    CHECK(tick.log == std::vector<std::string>{"start"});
}

TEST_CASE("a hook's start is called before a system that throws") {
    Pipeline<Tick, Fails> pipeline;
    Tick tick;
    StartingHook hook{&tick};
    CHECK_THROWS_AS(pipeline.run(tick, hook), std::runtime_error);
    CHECK(tick.log == std::vector<std::string>{"start", "before 0"});
}

TEST_CASE("a run with a hook gives the run without one") {
    Pipeline<Tick, Counter, Every<2, Decide>, Mark<'z'>> with_hook, without_hook;
    Tick hooked, plain;
    SystemTimes<3> times;
    for (int i = 0; i < 5; ++i) {
        hooked.decided = plain.decided = false;
        with_hook.run(hooked, times);
        without_hook.run(plain);
        CHECK(hooked.decided == plain.decided);
    }
    CHECK(hooked.log == plain.log);
    CHECK(with_hook.system<1>().phase() == without_hook.system<1>().phase());
}

TEST_CASE("a system that throws ends the tick before the systems after it") {
    Pipeline<Tick, Mark<'a'>, Fails, Mark<'c'>> pipeline;
    Tick tick;
    LogHook hook{&tick};
    CHECK_THROWS_AS(pipeline.run(tick, hook), std::runtime_error);
    CHECK(tick.log == std::vector<std::string>{"before 0", "a", "after 0", "before 1"});
}

TEST_CASE("every third tick runs the system on the third, sixth and ninth call") {
    Every<3, Counter> every;
    CHECK_FALSE(every.ran());
    const auto ran = runs_of(every, 9);
    CHECK(ran == std::vector<bool>{false, false, true, false, false, true, false, false, true});
    CHECK(every.system().runs == 3);
    CHECK(every.phase() == 0);
}

TEST_CASE("the phase counts the calls since the system last ran") {
    Every<3, Counter> every;
    Tick tick;
    CHECK(every.phase() == 0);
    every.run(tick);
    CHECK(every.phase() == 1);
    every.run(tick);
    CHECK(every.phase() == 2);
    every.run(tick);
    CHECK(every.phase() == 0);
}

TEST_CASE("every first tick runs the system on every call") {
    Every<1, Counter> every;
    CHECK(runs_of(every, 4) == std::vector<bool>{true, true, true, true});
    CHECK(every.system().runs == 4);
}

TEST_CASE("the wrapped system writes that it ran to the context, on its ticks only") {
    Pipeline<Tick, Every<3, Decide>> pipeline;
    std::vector<bool> decided;
    for (int i = 0; i < 6; ++i) {
        Tick tick;
        pipeline.run(tick);
        decided.push_back(tick.decided);
    }
    CHECK(decided == std::vector<bool>{false, false, true, false, false, true});
}

TEST_CASE("an every made from a system starts from its state") {
    Every<2, Counter> every{Counter{10}};
    runs_of(every, 2);
    CHECK(every.system().runs == 11);
}

TEST_CASE("an every that is switched off keeps its phase until it is switched on") {
    Pipeline<Tick, Every<3, Counter>> pipeline;
    Tick tick;
    pipeline.run(tick);
    pipeline.run(tick);
    pipeline.disable(0);
    pipeline.run(tick);
    pipeline.run(tick);
    CHECK(pipeline.system<0>().phase() == 2);
    CHECK(pipeline.system<0>().system().runs == 0);
    pipeline.enable(0);
    pipeline.run(tick);
    CHECK(pipeline.system<0>().ran());
    CHECK(pipeline.system<0>().system().runs == 1);
}

TEST_CASE("system times sum the seconds of each system over the runs") {
    HandClock::time_point time{};
    Pipeline<Tick, Costs<250>, Costs<1000>> pipeline{Costs<250>{&time}, Costs<1000>{&time}};
    SystemTimes<2, HandClock> times{HandClock{&time}};
    Tick tick;
    pipeline.run(tick, times);
    pipeline.run(tick, times);
    CHECK(times.seconds(0) == doctest::Approx(0.0005));
    CHECK(times.seconds(1) == doctest::Approx(0.002));
    CHECK(times.total() == doctest::Approx(0.0025));
}

TEST_CASE("system times add nothing for a system that is switched off") {
    HandClock::time_point time{};
    Pipeline<Tick, Costs<250>, Costs<1000>> pipeline{Costs<250>{&time}, Costs<1000>{&time}};
    SystemTimes<2, HandClock> times{HandClock{&time}};
    pipeline.disable(1);
    Tick tick;
    pipeline.run(tick, times);
    CHECK(times.seconds(0) == doctest::Approx(0.00025));
    CHECK(times.seconds(1) == 0);
}

TEST_CASE("system times start again from zero after a clear") {
    HandClock::time_point time{};
    Pipeline<Tick, Costs<250>> pipeline{Costs<250>{&time}};
    SystemTimes<1, HandClock> times{HandClock{&time}};
    Tick tick;
    pipeline.run(tick, times);
    times.clear();
    CHECK(times.seconds(0) == 0);
    CHECK(times.total() == 0);
    pipeline.run(tick, times);
    CHECK(times.seconds(0) == doctest::Approx(0.00025));
}

TEST_CASE("system times measure only between before and after") {
    HandClock::time_point time{};
    SystemTimes<1, HandClock> times{HandClock{&time}};
    time += std::chrono::seconds(5);
    times.before(0);
    time += std::chrono::milliseconds(3);
    times.after(0);
    time += std::chrono::seconds(7);
    CHECK(times.seconds(0) == doctest::Approx(0.003));
}

TEST_CASE("system times for fewer systems than the pipeline throw and change nothing") {
    HandClock::time_point time{};
    Pipeline<Tick, Costs<250>, Costs<1000>> pipeline{Costs<250>{&time}, Costs<1000>{&time}};
    SystemTimes<1, HandClock> times{HandClock{&time}};
    Tick tick;
    CHECK_THROWS_AS(pipeline.run(tick, times), std::out_of_range);
    CHECK(times.seconds(0) == doctest::Approx(0.00025));
    CHECK_THROWS_AS(times.before(1), std::out_of_range);
    CHECK_THROWS_AS(times.after(1), std::out_of_range);
    CHECK_THROWS_AS((void)times.seconds(1), std::out_of_range);
    CHECK(times.total() == doctest::Approx(0.00025));
}

TEST_CASE("system times read the steady clock by default") {
    Pipeline<Tick, Mark<'a'>> pipeline;
    SystemTimes<1> times;
    Tick tick;
    pipeline.run(tick, times);
    CHECK(times.seconds(0) >= 0);
}
