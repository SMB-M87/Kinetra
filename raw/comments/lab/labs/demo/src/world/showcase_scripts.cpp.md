# Comments of labs/demo/src/world/showcase_scripts.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/showcase_scripts.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// Sends every agent that holds and has held for `pause` seconds; `send(index, agent)`
````

Before: `template <class Send>`

## Line 21

````cpp
/// starts its leg.
````

Before: `template <class Send>`

## Line 28

````cpp
// namespace
````

Before: `ShuttleScript::ShuttleScript(std::vector<std::vector<Vec2>> stops, Turn turn, float pause)`

## Line 42

````cpp
// Together, every agent of a turn heads for the group's stop, so one that missed a
````

Before: `const std::size_t count = stops_[index].size();`

## Line 43

````cpp
// turn rejoins in step with its group; alone, each goes on to its own next stop.
````

Before: `const std::size_t count = stops_[index].size();`

## Line 56

````cpp
// An agent a user sent away misses the turn: the group waits only for the agents the
````

Before: `bool owned = false, awake = false, all_held = true;`

## Line 57

````cpp
// script owns, and turns only when it owns one. After CLICK SETS GOAL, which releases
````

Before: `bool owned = false, awake = false, all_held = true;`

## Line 58

````cpp
// them all, the first agents back turn; the others join a later turn. A turn needs an
````

Before: `bool owned = false, awake = false, all_held = true;`

## Line 59

````cpp
// awake agent to send, so the count of turns stays the group's.
````

Before: `bool owned = false, awake = false, all_held = true;`

## Line 128

````cpp
// The next corner by a comparison, not a remainder: along() runs for every slot each tick.
````

Before: `for (std::size_t i = 0;;) {`

## Line 163

````cpp
// Over a quarter second rather than one tick, centered on now: a lure's loop is a polyline,
````

Before: `const float half = 0.5f * follow_interval * lures_[slots_[slot].lure].speed;`

## Line 164

````cpp
// and a rotated slot jumps where its lure turns a corner; averaged, the jump becomes the
````

Before: `const float half = 0.5f * follow_interval * lures_[slots_[slot].lure].speed;`

## Line 165

````cpp
// formation's turn.
````

Before: `const float half = 0.5f * follow_interval * lures_[slots_[slot].lure].speed;`

## Line 176

````cpp
// The lure's agents and its slots, each in index order.
````

Before: `std::vector<std::size_t> agents, slots;`

## Line 207

````cpp
// The remainder stays: the next command is due a whole interval after this one was due,
````

Before: `command_due_ -= dt;`

## Line 208

````cpp
// not after the tick that gives it.
````

Before: `command_due_ -= dt;`

## Line 224

````cpp
// A tracking agent holds and steers by its slot's velocity, which the tick reads.
````

Before: `if (keeping.track)`

## Line 232

````cpp
// namespace demo
````
