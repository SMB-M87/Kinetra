# Comments of labs/demo/include/demo/world/population.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/population.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// The agents of a simulation and where they spawn: the seeded population around the player's
````

Before: `class Population {`

## Line 21

````cpp
/// start, the agents each newly active chunk adds once, and the agents of an authored or a
````

Before: `class Population {`

## Line 22

````cpp
/// hand-built layout. Each agent drives a moving body of a BodyStore other than the player.
````

Before: `class Population {`

## Line 23

````cpp
/// Distances are world units.
````

Before: `class Population {`

## Line 24

````cpp
///
````

Before: `class Population {`

## Line 25

````cpp
/// The population remembers which terrain chunks it populated, so a chunk spawns agents only
````

Before: `class Population {`

## Line 26

````cpp
/// on its first activation while it stays resident. Every agent names its body by its
````

Before: `class Population {`

## Line 27

````cpp
/// handle, which no other body's removal changes; evict() drops the agents whose body the
````

Before: `class Population {`

## Line 28

````cpp
/// store no longer holds. Chunks, the terrain and the spot reserved at the player's start are
````

Before: `class Population {`

## Line 29

````cpp
/// in world coordinates; bodies, homes, goals and areas in the simulation's, world
````

Before: `class Population {`

## Line 30

````cpp
/// coordinates minus `origin` where a function takes it (Simulation::origin()). A value
````

Before: `class Population {`

## Line 31

````cpp
/// type: a copy is an independent population.
````

Before: `class Population {`

## Line 34

````cpp
/// Largest population; populate_chunks() spawns no agent beyond it.
````

Before: `static constexpr std::size_t maximum_agents = 1200;`

## Line 37

````cpp
/// A population whose agents scale their own lengths by `length_scale` (Agent).
````

Before: `explicit Population(float length_scale = 1) : length_scale_(length_scale) {}`

## Line 40

````cpp
/// The agents, in the order they were added.
````

Before: `std::span<const Agent> agents() const { return agents_; }`

## Line 42

````cpp
/// The agents, to steer, command or replan them.
````

Before: `std::span<Agent> agents() { return agents_; }`

## Line 44

````cpp
/// The chunks that spawned agents while they stayed resident.
````

Before: `const std::set<Terrain::Coordinate> &populated() const { return populated_; }`

## Line 47

````cpp
/// Terrain's start: spawns `count` agents at points drawn from `seed` in the 72 by 48
````

Before: `void populate_initial(int count, std::uint32_t seed, BodyStore &bodies);`

## Line 48

````cpp
/// unit region around the player's start at (0, -18), clear of the seed's terrain, of
````

Before: `void populate_initial(int count, std::uint32_t seed, BodyStore &bodies);`

## Line 49

````cpp
/// the movers in `bodies` and of the spot reserved for the player and the props, and
````

Before: `void populate_initial(int count, std::uint32_t seed, BodyStore &bodies);`

## Line 50

````cpp
/// adds their bodies to `bodies` as movers. With any agent, the twelve chunks around the start
````

Before: `void populate_initial(int count, std::uint32_t seed, BodyStore &bodies);`

## Line 51

````cpp
/// count as populated. Throws std::runtime_error when an agent finds no free point in
````

Before: `void populate_initial(int count, std::uint32_t seed, BodyStore &bodies);`

## Line 52

````cpp
/// 1000 attempts.
````

Before: `void populate_initial(int count, std::uint32_t seed, BodyStore &bodies);`

## Line 54

````cpp
/// Spawns up to 12 agents in 160 attempts, drawn from the chunk's coordinate and
````

Before: `bool populate_chunks(kinetra::Aabb active_view, const Terrain &terrain, BodyStore &bodies,`

## Line 55

````cpp
/// `terrain`'s seed, in each chunk of `terrain` that overlaps `active_view` and was not
````

Before: `bool populate_chunks(kinetra::Aabb active_view, const Terrain &terrain, BodyStore &bodies,`

## Line 56

````cpp
/// populated, until the population reaches maximum_agents. New agents start dormant;
````

Before: `bool populate_chunks(kinetra::Aabb active_view, const Terrain &terrain, BodyStore &bodies,`

## Line 57

````cpp
/// their bodies join `bodies` as movers. Returns whether a chunk was populated. A spawn
````

Before: `bool populate_chunks(kinetra::Aabb active_view, const Terrain &terrain, BodyStore &bodies,`

## Line 58

````cpp
/// point is drawn and checked in world coordinates, and its agent placed at it minus
````

Before: `bool populate_chunks(kinetra::Aabb active_view, const Terrain &terrain, BodyStore &bodies,`

## Line 59

````cpp
/// `origin`, as `active_view` is.
````

Before: `bool populate_chunks(kinetra::Aabb active_view, const Terrain &terrain, BodyStore &bodies,`

## Line 62

````cpp
/// Forgets the populated chunks that no longer overlap `retained`, so a chunk that comes
````

Before: `void forget_chunks(kinetra::Aabb retained, kinetra::Vec2 origin = {});`

## Line 63

````cpp
/// back is populated afresh. `retained` is relative to `origin`.
````

Before: `void forget_chunks(kinetra::Aabb retained, kinetra::Vec2 origin = {});`

## Line 66

````cpp
/// Adds an agent on the mover at index `mover` of `bodies`, with its home at `home` and
````

Before: `void add(std::size_t mover, kinetra::Vec2 home, std::uint32_t seed, const BodyStore &bodies) {`

## Line 67

````cpp
/// its random sequence from `seed`, for an authored layout that builds its bodies itself.
````

Before: `void add(std::size_t mover, kinetra::Vec2 home, std::uint32_t seed, const BodyStore &bodies) {`

## Line 68

````cpp
/// It starts dormant: wake() wakes it.
````

Before: `void add(std::size_t mover, kinetra::Vec2 home, std::uint32_t seed, const BodyStore &bodies) {`

## Line 72

````cpp
/// Replaces the agents with new awake ones on the movers `movers` of `bodies`, each with
````

Before: `void place(std::span<const kinetra::BodyHandle> movers, std::uint32_t seed, const BodyStore &bodies,`

## Line 73

````cpp
/// its home at its body's position and its random sequence from `seed`, ending the old
````

Before: `void place(std::span<const kinetra::BodyHandle> movers, std::uint32_t seed, const BodyStore &bodies,`

## Line 74

````cpp
/// agents' plans in `passing` first. Throws std::invalid_argument, before changing
````

Before: `void place(std::span<const kinetra::BodyHandle> movers, std::uint32_t seed, const BodyStore &bodies,`

## Line 75

````cpp
/// anything, when a handle names no mover, names the player or repeats.
````

Before: `void place(std::span<const kinetra::BodyHandle> movers, std::uint32_t seed, const BodyStore &bodies,`

## Line 78

````cpp
/// Removes the agents whose body `bodies` no longer holds, after BodyStore::evict(),
````

Before: `void evict(const BodyStore &bodies, Selection &selection);`

## Line 79

````cpp
/// forgetting the selection in `selection` when it holds one of them.
````

Before: `void evict(const BodyStore &bodies, Selection &selection);`

## Line 81

````cpp
/// Moves every agent to the new body at the mover index its body had: `movers` holds that
````

Before: `void rebind(std::span<const std::size_t> movers, const BodyStore &bodies);`

## Line 82

````cpp
/// index per agent, and `bodies` was arranged since (Simulation::arrange()).
````

Before: `void rebind(std::span<const std::size_t> movers, const BodyStore &bodies);`

## Line 85

````cpp
/// Commands agent `index` to `destination`. An awake agent first ends its plan in
````

Before: `void command(std::size_t index, kinetra::Vec2 destination, PassingAdapter &passing,`

## Line 86

````cpp
/// `passing`, and `showcase` leaves it to the command until it holds there; a dormant
````

Before: `void command(std::size_t index, kinetra::Vec2 destination, PassingAdapter &passing,`

## Line 87

````cpp
/// agent ignores the command. Throws std::out_of_range for an index beyond agents().
````

Before: `void command(std::size_t index, kinetra::Vec2 destination, PassingAdapter &passing,`

## Line 90

````cpp
/// Commands every agent to `destination`, as command() does.
````

Before: `void command_all(kinetra::Vec2 destination, PassingAdapter &passing, ShowcaseRunner &showcase);`

## Line 93

````cpp
/// Wakes the agents whose body in `bodies` lies in `area` and puts the others to sleep
````

Before: `void wake(kinetra::Aabb area, const BodyStore &bodies);`

## Line 94

````cpp
/// (Agent::update_visibility()).
````

Before: `void wake(kinetra::Aabb area, const BodyStore &bodies);`

## Line 96

````cpp
/// Makes every agent plan its route again, after the terrain or the navigation changed.
````

Before: `void invalidate_routes();`

## Line 98

````cpp
/// Moves every point the agents hold by `offset` (Agent::translate()), for a simulation
````

Before: `void translate(kinetra::Vec2 offset) {`

## Line 99

````cpp
/// whose origin moved.
````

Before: `void translate(kinetra::Vec2 offset) {`

## Line 110

````cpp
/// Spawns an agent at world point `position` with its random sequence from `seed`,
````

Before: `bool spawn(kinetra::Vec2 position, const Terrain::Chunks &chunks, BodyStore &bodies, std::uint32_t seed,`

## Line 111

````cpp
/// unless the point lies in the spot reserved for the player and the props, within 1.5
````

Before: `bool spawn(kinetra::Vec2 position, const Terrain::Chunks &chunks, BodyStore &bodies, std::uint32_t seed,`

## Line 112

````cpp
/// units of a body of `bodies`, or its body would overlap an obstacle of `chunks`; its
````

Before: `bool spawn(kinetra::Vec2 position, const Terrain::Chunks &chunks, BodyStore &bodies, std::uint32_t seed,`

## Line 113

````cpp
/// body and home lie at `position` minus `origin`. Returns whether it did.
````

Before: `bool spawn(kinetra::Vec2 position, const Terrain::Chunks &chunks, BodyStore &bodies, std::uint32_t seed,`

## Line 117

````cpp
// namespace demo
````
