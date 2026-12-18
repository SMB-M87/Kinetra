# Comments of include/kinetra/simulation/pipeline.h

Raw material, not published: the comments removed from `include/kinetra/simulation/pipeline.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// A system of a tick: a type whose `run(Context&)` does one part of the tick on the
````

Before: `template <class S, class Context>`

## Line 13

````cpp
/// application's context. The context is the application's own type, typically references to
````

Before: `template <class S, class Context>`

## Line 14

````cpp
/// its simulation and the tick's input, plus what the systems tell each other or the caller
````

Before: `template <class S, class Context>`

## Line 15

````cpp
/// during that tick.
````

Before: `template <class S, class Context>`

## Line 19

````cpp
/// An observer that a Pipeline calls around each system it runs: `before(index)` just before
````

Before: `template <class H>`

## Line 20

````cpp
/// the system with that index runs and `after(index)` just after it returns. A timing hook
````

Before: `template <class H>`

## Line 21

````cpp
/// (SystemTimes) reads a clock in both. A hook may also have `start()`, which the pipeline
````

Before: `template <class H>`

## Line 22

````cpp
/// then calls once at the start of each run, before any system, even when every system is off
````

Before: `template <class H>`

## Line 23

````cpp
/// (FingerprintHook forgets the last run's values in it). A hook writes nothing that the
````

Before: `template <class H>`

## Line 24

````cpp
/// simulation reads, so a run with a hook gives the same result as one without.
````

Before: `template <class H>`

## Line 31

````cpp
/// Runs the systems of a tick in a fixed order, known at compile time, on one context, and
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 32

````cpp
/// lets each be switched off at run time.
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 33

````cpp
///
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 34

````cpp
/// `Systems` run in the order they are listed, each once per run(), and the pipeline holds
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 35

````cpp
/// them by value: a system keeps its state from one tick to the next, and a copy of the
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 36

````cpp
/// pipeline is a second one that runs on independently. Every system is on when the pipeline
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 37

````cpp
/// is made. A system that is switched off is not called at all, so its own state, such as
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 38

````cpp
/// the phase of an Every, stays as it was until it is switched on again.
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 39

````cpp
///
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 40

````cpp
/// Switching a system off is a debug function: a result recorded with a system off is not a
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 41

````cpp
/// result of the application. An application offers the switches in its debug menu only,
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 42

````cpp
/// says in its summaries when a run had one off (all_enabled()), and keeps a setting that
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 43

````cpp
/// already switches a behavior as that behavior's switch.
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 44

````cpp
///
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 45

````cpp
/// A system that throws ends the run: the exception propagates, and the systems after it do
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 46

````cpp
/// not run in that tick.
````

Before: `template <class Context, TickSystem<Context>... Systems> class Pipeline {`

## Line 49

````cpp
/// The number of systems.
````

Before: `static constexpr std::size_t size = sizeof...(Systems);`

## Line 52

````cpp
/// Every system default-constructed and on.
````

Before: `Pipeline() = default;`

## Line 54

````cpp
/// The given systems, in order, every one on.
````

Before: `explicit Pipeline(Systems... systems)`

## Line 59

````cpp
/// Runs every system that is on, in order, on `context`.
````

Before: `void run(Context &context) {`

## Line 64

````cpp
/// Runs every system that is on, in order, on `context`, and calls `hook.before(i)` and
````

Before: `template <PipelineHook Hook> void run(Context &context, Hook &hook) {`

## Line 65

````cpp
/// `hook.after(i)` around system `i`, after `hook.start()` when the hook has one. A system
````

Before: `template <PipelineHook Hook> void run(Context &context, Hook &hook) {`

## Line 66

````cpp
/// that is off is not reported to the hook.
````

Before: `template <PipelineHook Hook> void run(Context &context, Hook &hook) {`

## Line 73

````cpp
/// Whether system `index` runs. Throws std::out_of_range when `index >= size`.
````

Before: `bool enabled(std::size_t index) const { return enabled_.at(index); }`

## Line 75

````cpp
/// Switches system `index` on. Throws std::out_of_range when `index >= size`.
````

Before: `void enable(std::size_t index) { enabled_.at(index) = true; }`

## Line 77

````cpp
/// Switches system `index` off. Throws std::out_of_range when `index >= size`.
````

Before: `void disable(std::size_t index) { enabled_.at(index) = false; }`

## Line 79

````cpp
/// Whether every system is on, as it is unless the caller switched one off.
````

Before: `bool all_enabled() const {`

## Line 87

````cpp
/// System `Index`, to read or set its state between ticks.
````

Before: `template <std::size_t Index>`

## Line 93

````cpp
/// System `Index`, to read its state.
````

Before: `template <std::size_t Index>`

## Line 101

````cpp
/// The hook of a run without one; empty and inlined, so the plain run() costs nothing more
````

Before: `struct NoHook {`

## Line 102

````cpp
/// than calling the systems.
````

Before: `struct NoHook {`

## Line 131

````cpp
/// A system that runs `System` on every `N`-th tick: on the N-th call of run(), the 2N-th and
````

Before: `template <int N, class System>`

## Line 132

````cpp
/// so on, and on none in between. It counts its own calls, so a pipeline that switches it off
````

Before: `template <int N, class System>`

## Line 133

````cpp
/// stops its count too.
````

Before: `template <int N, class System>`

## Line 134

````cpp
///
````

Before: `template <int N, class System>`

## Line 135

````cpp
/// What `System` does on the ticks it runs, including that it ran, it writes to the context
````

Before: `template <int N, class System>`

## Line 136

````cpp
/// itself; ran() also says whether the last call ran it. `N` is at least one; `Every<1, S>`
````

Before: `template <int N, class System>`

## Line 137

````cpp
/// runs `S` on every tick.
````

Before: `template <int N, class System>`

## Line 142

````cpp
/// The ticks between two runs of the system.
````

Before: `static constexpr int interval = N;`

## Line 145

````cpp
/// A default-constructed system, which first runs on the N-th call.
````

Before: `Every() = default;`

## Line 147

````cpp
/// `system`, which first runs on the N-th call.
````

Before: `explicit Every(System system) : system_(std::move(system)) {}`

## Line 150

````cpp
/// Counts a tick, and runs the system on `context` when it is the N-th since the last run.
````

Before: `template <class Context>`

## Line 151

````cpp
/// When the system throws, the tick still counts as one in which it ran.
````

Before: `template <class Context>`

## Line 162

````cpp
/// Whether the last call of run() ran the system; false before the first call.
````

Before: `bool ran() const { return ran_; }`

## Line 164

````cpp
/// Calls of run() since the system last ran, or since the start, in [0, N).
````

Before: `int phase() const { return phase_; }`

## Line 166

````cpp
/// The wrapped system.
````

Before: `System &system() { return system_; }`

## Line 168

````cpp
/// The wrapped system.
````

Before: `const System &system() const { return system_; }`

## Line 177

````cpp
/// A timing hook for a Pipeline of `Count` systems: the seconds each system took, summed over
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 178

````cpp
/// the runs since the last clear().
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 179

````cpp
///
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 180

````cpp
/// It reads `Clock` (by default `std::chrono::steady_clock`) in before() and after() and
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 181

````cpp
/// writes only its own sums, so timing a run changes nothing in it. A caller that draws a
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 182

````cpp
/// time per system each frame clear()s it once per frame; a frame of several ticks then shows
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 183

````cpp
/// their sum. A system that is off, or that threw, adds nothing. `Clock` is any type with a
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 184

````cpp
/// `now()` that returns a `std::chrono::time_point`; it is held by value, so a test can pass
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 185

````cpp
/// a clock it steps by hand.
````

Before: `template <std::size_t Count, class Clock = std::chrono::steady_clock> class SystemTimes {`

## Line 188

````cpp
/// Times read from a default-constructed `Clock`.
````

Before: `SystemTimes() = default;`

## Line 190

````cpp
/// Times read from `clock`.
````

Before: `explicit SystemTimes(Clock clock) : clock_(std::move(clock)) {}`

## Line 193

````cpp
/// Reads the clock as system `index` starts. Throws std::out_of_range when
````

Before: `void before(std::size_t index) {`

## Line 194

````cpp
/// `index >= Count`, before reading it.
````

Before: `void before(std::size_t index) {`

## Line 199

````cpp
/// Reads the clock as system `index` ends and adds the seconds since before() to its sum.
````

Before: `void after(std::size_t index) {`

## Line 200

````cpp
/// Throws std::out_of_range when `index >= Count`, before changing anything.
````

Before: `void after(std::size_t index) {`

## Line 206

````cpp
/// The seconds system `index` took since the last clear(). Throws std::out_of_range when
````

Before: `double seconds(std::size_t index) const { return seconds_.at(index); }`

## Line 207

````cpp
/// `index >= Count`.
````

Before: `double seconds(std::size_t index) const { return seconds_.at(index); }`

## Line 209

````cpp
/// The seconds all systems together took since the last clear().
````

Before: `double total() const {`

## Line 216

````cpp
/// Sets every sum to zero.
````

Before: `void clear() { seconds_.fill(0); }`

## Line 230

````cpp
// namespace kinetra
````
