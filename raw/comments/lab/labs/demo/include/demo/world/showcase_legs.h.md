# Comments of labs/demo/include/demo/world/showcase_legs.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/showcase_legs.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// What every showcase script keeps of its agents alike: per agent, the seconds it has held
````

Before: `class ShowcaseLegs {`

## Line 12

````cpp
/// since its last command and whether a command of the user owns it, and the agents the
````

Before: `class ShowcaseLegs {`

## Line 13

````cpp
/// current update commanded. Agent i of the simulation is agent i here. A script starts an
````

Before: `class ShowcaseLegs {`

## Line 14

````cpp
/// agent's leg only through send(), which skips a dormant agent.
````

Before: `class ShowcaseLegs {`

## Line 15

````cpp
///
````

Before: `class ShowcaseLegs {`

## Line 16

````cpp
/// Times are simulated seconds. A value type: a copy is independent.
````

Before: `class ShowcaseLegs {`

## Line 19

````cpp
/// `count` agents, each owned by the script and having held for `held` seconds already.
````

Before: `ShowcaseLegs(std::size_t count, float held) : legs_(count, Leg{held, false}) {}`

## Line 22

````cpp
/// Number of agents.
````

Before: `std::size_t size() const { return legs_.size(); }`

## Line 24

````cpp
/// Seconds agent `index` has held since its last command, or since it last moved.
````

Before: `float held(std::size_t index) const { return legs_.at(index).held; }`

## Line 25

````cpp
/// Throws std::out_of_range for an index beyond size().
````

Before: `float held(std::size_t index) const { return legs_.at(index).held; }`

## Line 27

````cpp
/// Whether a command of the user owns agent `index` until it holds. Throws
````

Before: `bool released(std::size_t index) const { return legs_.at(index).released; }`

## Line 28

````cpp
/// std::out_of_range for an index beyond size().
````

Before: `bool released(std::size_t index) const { return legs_.at(index).released; }`

## Line 30

````cpp
/// The agents commanded since begin(), in the order they were sent.
````

Before: `std::span<const std::size_t> commanded() const { return commanded_; }`

## Line 33

````cpp
/// Starts an update of `dt` seconds: forgets the commanded agents; an agent of `agents`
````

Before: `void begin(float dt, std::span<const Agent> agents);`

## Line 34

````cpp
/// that holds is the script's again and has held `dt` seconds longer, any other has held
````

Before: `void begin(float dt, std::span<const Agent> agents);`

## Line 35

````cpp
/// for none. `agents` holds size() agents; the caller checks it.
````

Before: `void begin(float dt, std::span<const Agent> agents);`

## Line 37

````cpp
/// Leaves agent `index` to a command of the user until it holds. Throws
````

Before: `void release(std::size_t index) { legs_.at(index).released = true; }`

## Line 38

````cpp
/// std::out_of_range for an index beyond size().
````

Before: `void release(std::size_t index) { legs_.at(index).released = true; }`

## Line 40

````cpp
/// Starts the leg of agent `index`, `agent`, unless it is dormant: records it as
````

Before: `template <class Goal> void send(std::size_t index, Agent &agent, Goal &&goal) {`

## Line 41

````cpp
/// commanded, resets its time held, then retargets it to `goal()`. A dormant agent
````

Before: `template <class Goal> void send(std::size_t index, Agent &agent, Goal &&goal) {`

## Line 42

````cpp
/// ignores commands, so its leg begins once it is awake again and `goal` is not called.
````

Before: `template <class Goal> void send(std::size_t index, Agent &agent, Goal &&goal) {`

## Line 60

````cpp
// namespace demo
````
