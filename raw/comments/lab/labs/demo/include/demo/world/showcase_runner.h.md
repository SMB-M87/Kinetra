# Comments of labs/demo/include/demo/world/showcase_runner.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/showcase_runner.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The showcase of an authored scenario: the script that moves its agents without input. The
````

Before: `class ShowcaseRunner {`

## Line 15

````cpp
/// first system of the simulation's tick pipeline, which keeps the script from one tick to the
````

Before: `class ShowcaseRunner {`

## Line 16

````cpp
/// next. None in a new runner, in Terrain and in Gravity.
````

Before: `class ShowcaseRunner {`

## Line 17

````cpp
///
````

Before: `class ShowcaseRunner {`

## Line 18

````cpp
/// A new goal ends the passing plan agreed for the old one, as a user's command does, so
````

Before: `class ShowcaseRunner {`

## Line 19

````cpp
/// every agent the script commands cancels its plan in the tick's PassingAdapter. A value
````

Before: `class ShowcaseRunner {`

## Line 20

````cpp
/// type: a copy runs on independently.
````

Before: `class ShowcaseRunner {`

## Line 23

````cpp
/// The script, if one runs.
````

Before: `const std::optional<Showcase> &showcase() const { return showcase_; }`

## Line 26

````cpp
/// Lets `showcase` move `agents` from the next tick on: every agent then holds on
````

Before: `void start(Showcase showcase, std::span<Agent> agents, PassingAdapter &passing);`

## Line 27

````cpp
/// arrival, and the first legs start at once, ending the passing plans in `passing` of
````

Before: `void start(Showcase showcase, std::span<Agent> agents, PassingAdapter &passing);`

## Line 28

````cpp
/// the agents they command. Throws std::invalid_argument, before changing anything, when
````

Before: `void start(Showcase showcase, std::span<Agent> agents, PassingAdapter &passing);`

## Line 29

````cpp
/// the showcase expects another number of agents.
````

Before: `void start(Showcase showcase, std::span<Agent> agents, PassingAdapter &passing);`

## Line 31

````cpp
/// Removes the script; the agents keep their goals.
````

Before: `void stop() { showcase_.reset(); }`

## Line 33

````cpp
/// Leaves agent `index` to a command of the user until it holds at that goal, when a
````

Before: `void release(std::size_t index);`

## Line 34

````cpp
/// script runs (Showcase::release()); nothing without one. The caller releases only an
````

Before: `void release(std::size_t index);`

## Line 35

````cpp
/// awake agent, since a dormant one ignores the command. Throws std::out_of_range for an
````

Before: `void release(std::size_t index);`

## Line 36

````cpp
/// index beyond the script's agents.
````

Before: `void release(std::size_t index);`

## Line 39

````cpp
/// The tick's first step: clears the passing events of the last tick, then advances the
````

Before: `void run(TickContext &tick);`

## Line 40

````cpp
/// script by `tick.dt` and ends the passing plans of the agents it commanded, so the
````

Before: `void run(TickContext &tick);`

## Line 41

````cpp
/// agents' navigation in this tick plans their new routes. Records no passing event.
````

Before: `void run(TickContext &tick);`

## Line 42

````cpp
/// With the tuning's slot assignment (#247, step 12), the script assigns its slots from
````

Before: `void run(TickContext &tick);`

## Line 43

````cpp
/// where the agents stand, and with reciprocal avoidance fills `tick.slot_velocities` for
````

Before: `void run(TickContext &tick);`

## Line 44

````cpp
/// the agents that track their slots, each of which then holds at its slot
````

Before: `void run(TickContext &tick);`

## Line 45

````cpp
/// (Agent::hold_at()). Throws what Showcase::update() throws.
````

Before: `void run(TickContext &tick);`

## Line 51

````cpp
/// Advances the script by `dt` seconds, keeping its slots as `keeping` says, and ends the
````

Before: `void advance(float dt, std::span<Agent> agents, PassingAdapter &passing, const SlotKeeping &keeping = {});`

## Line 52

````cpp
/// passing plans of the agents it commanded.
````

Before: `void advance(float dt, std::span<Agent> agents, PassingAdapter &passing, const SlotKeeping &keeping = {});`

## Line 55

````cpp
// namespace demo
````
