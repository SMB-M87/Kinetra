# Comments of labs/demo/include/demo/world/selection.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/selection.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The agent the user selected, kept by its home, which also names it on the command line
````

Before: `class Selection {`

## Line 15

````cpp
/// (the inspector's selector). Distances are world units. A value type.
````

Before: `class Selection {`

## Line 18

````cpp
/// Home of the selected agent, if one is selected.
````

Before: `std::optional<kinetra::Vec2> home() const { return home_; }`

## Line 21

````cpp
/// Selects the first awake agent of `agents` whose body in `bodies` lies within one unit
````

Before: `bool pick(std::span<const Agent> agents, const BodyStore &bodies, kinetra::Vec2 point);`

## Line 22

````cpp
/// of `point`, as a click does. Returns false, changing nothing, when there is none.
````

Before: `bool pick(std::span<const Agent> agents, const BodyStore &bodies, kinetra::Vec2 point);`

## Line 24

````cpp
/// Forgets the selected agent.
````

Before: `void clear() { home_.reset(); }`

## Line 26

````cpp
/// Moves the selected home by `offset`, as Agent::translate() moves the agents' homes, so
````

Before: `void translate(kinetra::Vec2 offset) {`

## Line 27

````cpp
/// that it names the same agent after the simulation's origin moved.
````

Before: `void translate(kinetra::Vec2 offset) {`

## Line 34

````cpp
/// Whether `agent`'s home is exactly the selected one, as eviction compares it.
````

Before: `bool holds(const Agent &agent) const { return home_ && agent.home() == *home_; }`

## Line 36

````cpp
/// Index into `agents` of the selected agent: the first whose home lies within 0.001
````

Before: `std::optional<std::size_t> index(std::span<const Agent> agents) const;`

## Line 37

````cpp
/// units of the selected one. None when nothing is selected or the agent is gone.
````

Before: `std::optional<std::size_t> index(std::span<const Agent> agents) const;`

## Line 43

````cpp
// namespace demo
````
