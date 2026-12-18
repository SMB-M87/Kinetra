# Comments of labs/evo/src/presentation/recording.cpp

Raw material, not published: the comments removed from `labs/evo/src/presentation/recording.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// The living creature with the most children, the oldest among equals; none in an empty meadow.
````

Before: `const Creature *most_children(const World &world) {`

## Line 22

````cpp
// namespace
````

Before: `std::size_t record(kinetra::Runtime &runtime, Session &session, const Recording &recording,`

## Line 31

````cpp
// Every frame runs all of its ticks, however long they take: the film, not the clock, counts.
````

Before: `session.run_every_due_tick();`

## Line 47

````cpp
// The first frame shows the meadow as it starts.
````

Before: `session.advance(frame == 0 ? 0 : frame_seconds, input.next_frame(), runtime.camera);`

## Line 63

````cpp
// namespace evo
````
