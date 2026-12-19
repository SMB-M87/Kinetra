# Comments of labs/dotio/src/entities/enemy.cpp

Raw material, not published: the comments removed from `labs/dotio/src/entities/enemy.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 43

````cpp
// A state pushes toward where it wants to go; at its force the enemy settles at one speed.
````

Before: `if (!steered_passing_)`

## Line 44

````cpp
// The aids of every enemy are recorded, as cheap as they are, so a view can show them for
````

Before: `if (!steered_passing_)`

## Line 45

````cpp
// any enemy it chooses later, also while the world stands still.
````

Before: `if (!steered_passing_)`

## Line 66

````cpp
// Friction takes a fifth of the speed every update, so a constant push settles at four
````

Before: `const float wanted = std::min(4 * force, kinetra::length(offset) / 5);`

## Line 67

````cpp
// times its size. Within that reach the wanted speed shrinks with the distance, a fifth
````

Before: `const float wanted = std::min(4 * force, kinetra::length(offset) / 5);`

## Line 68

````cpp
// of it per update, so the enemy comes to rest at the target instead of circling it.
````

Before: `const float wanted = std::min(4 * force, kinetra::length(offset) / 5);`

## Line 86

````cpp
// A decision may enter another state; the machine keeps the deciding one alive to its end.
````

Before: `states_.visit([&](auto &state) { state.decide(*this); });`

## Line 91

````cpp
// The dying ticks: a player whose round is over bumps into nothing.
````

Before: `if (!simulation_->round_over() &&`

## Line 113

````cpp
// All replacements go through timed offscreen spawning, including contact kills.
````

Before: `frozen = true;`

## Line 121

````cpp
// Friction, then the move of this update: the held body stands where it would end
````

Before: `const kinetra::Vec2 start = body.position;`

## Line 122

````cpp
// without its neighbors.
````

Before: `const kinetra::Vec2 start = body.position;`

## Line 132

````cpp
// Each push moves the enemy before it tests the next neighbor, in pool order.
````

Before: `for (const auto slot : neighbors.query(searched)) {`

## Line 140

````cpp
// Every neighbor meets the enemy at the velocity of its own move; what the pushes
````

Before: `body.velocity = moving;`

## Line 141

````cpp
// do to it is its displacement, which becomes its velocity below.
````

Before: `body.velocity = moving;`

## Line 220

````cpp
// namespace dotio
````
