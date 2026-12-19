# Comments of labs/demo/include/demo/world/body_store.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/body_store.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// The bodies of a Demo simulation, in one kinetra::World, named by its stable
````

Before: `class BodyStore {`

## Line 12

````cpp
/// kinetra::BodyHandle: the movers (agents, the player and the props) and the loaded terrain.
````

Before: `class BodyStore {`

## Line 13

````cpp
///
````

Before: `class BodyStore {`

## Line 14

````cpp
/// The store keeps the movers' handles in mover order, the order they were added in, which
````

Before: `class BodyStore {`

## Line 15

````cpp
/// a removal keeps for the others: a mover's index in movers() is its **mover index**, which
````

Before: `class BodyStore {`

## Line 16

````cpp
/// the tick's snapshot, passing and avoidance number the movers by. A body's index in the
````

Before: `class BodyStore {`

## Line 17

````cpp
/// world is something else: add_mover() and insert_terrain() append, and every removal
````

Before: `class BodyStore {`

## Line 18

````cpp
/// (evict(), remove_terrain()) is the world's swap-remove, which moves the world's last body,
````

Before: `class BodyStore {`

## Line 19

````cpp
/// a mover or terrain, into the removed one's index. That order is the order physics visits
````

Before: `class BodyStore {`

## Line 20

````cpp
/// the bodies in, so it decides the results of later steps; it follows only from the order of
````

Before: `class BodyStore {`

## Line 21

````cpp
/// the calls. No handle changes but a removed body's, so no holder of a handle needs a remap.
````

Before: `class BodyStore {`

## Line 22

````cpp
/// Whether a body sleeps is the world's flag, which moves with the body; the tick sets it
````

Before: `class BodyStore {`

## Line 23

````cpp
/// from its agent's activity (NavigateAgents), and an added body is awake.
````

Before: `class BodyStore {`

## Line 24

````cpp
/// Distances are world units, times seconds. A value type: a copy is an independent store,
````

Before: `class BodyStore {`

## Line 25

````cpp
/// and the handles name the same bodies in both.
````

Before: `class BodyStore {`

## Line 28

````cpp
/// A store whose world has a broad-phase cell of 4 units and Kinetra's contact slop and
````

Before: `explicit BodyStore(float length_scale = 1);`

## Line 29

````cpp
/// bounce speed, each times `length_scale`, the simulation's, and contact rounding guards
````

Before: `explicit BodyStore(float length_scale = 1);`

## Line 30

````cpp
/// relative to each pair's magnitudes (kinetra::ToleranceMode::relative).
````

Before: `explicit BodyStore(float length_scale = 1);`

## Line 32

````cpp
/// The physics world: the movers and the loaded terrain, in the order physics visits them.
````

Before: `const kinetra::World &world() const { return world_; }`

## Line 34

````cpp
/// The movers' handles in mover order. Valid until the movers change.
````

Before: `std::span<const kinetra::BodyHandle> movers() const { return movers_; }`

## Line 36

````cpp
/// Number of movers.
````

Before: `std::size_t moving_count() const { return movers_.size(); }`

## Line 38

````cpp
/// Handle of the player, a mover.
````

Before: `kinetra::BodyHandle player() const { return player_; }`

## Line 40

````cpp
/// Whether `body` names a mover of this store.
````

Before: `bool moves(kinetra::BodyHandle body) const noexcept;`

## Line 42

````cpp
/// Index in movers() of mover `body`. Throws std::out_of_range for a handle that names
````

Before: `std::size_t mover_index(kinetra::BodyHandle body) const;`

## Line 43

````cpp
/// no mover: terrain, or no body. Valid until the movers change.
````

Before: `std::size_t mover_index(kinetra::BodyHandle body) const;`

## Line 46

````cpp
/// Body `body`, a mover or terrain. Throws std::out_of_range when it names no body. The
````

Before: `kinetra::Body &body(kinetra::BodyHandle body) { return world_.body(body); }`

## Line 47

````cpp
/// reference is valid until the store changes its bodies.
````

Before: `kinetra::Body &body(kinetra::BodyHandle body) { return world_.body(body); }`

## Line 49

````cpp
/// Read-only body `body`, a mover or terrain.
````

Before: `const kinetra::Body &body(kinetra::BodyHandle body) const { return world_.body(body); }`

## Line 51

````cpp
/// Mover `body`. Throws std::out_of_range for a handle that names no mover.
````

Before: `kinetra::Body &moving_body(kinetra::BodyHandle body);`

## Line 54

````cpp
/// Appends `body` to the world and to the movers; returns its handle.
````

Before: `kinetra::BodyHandle add_mover(const kinetra::Body &body);`

## Line 56

````cpp
/// Makes mover `body` the player. Throws std::invalid_argument for a handle that names
````

Before: `void set_player(kinetra::BodyHandle body);`

## Line 57

````cpp
/// no mover.
````

Before: `void set_player(kinetra::BodyHandle body);`

## Line 59

````cpp
/// Removes the movers `evicted`, never the player, from the world one by one in the
````

Before: `void evict(std::span<const kinetra::BodyHandle> evicted);`

## Line 60

````cpp
/// given order, and from movers(), which keeps the order of the others. Throws
````

Before: `void evict(std::span<const kinetra::BodyHandle> evicted);`

## Line 61

````cpp
/// std::invalid_argument, before changing anything, for a handle that names no mover,
````

Before: `void evict(std::span<const kinetra::BodyHandle> evicted);`

## Line 62

````cpp
/// names the player or repeats.
````

Before: `void evict(std::span<const kinetra::BodyHandle> evicted);`

## Line 64

````cpp
/// Appends terrain `body` to the world; returns its handle.
````

Before: `kinetra::BodyHandle insert_terrain(const kinetra::Body &body) { return world_.insert(body); }`

## Line 66

````cpp
/// Removes terrain `body` from the world. Throws std::invalid_argument for a mover and
````

Before: `void remove_terrain(kinetra::BodyHandle body);`

## Line 67

````cpp
/// std::out_of_range when it names no body, before changing anything.
````

Before: `void remove_terrain(kinetra::BodyHandle body);`

## Line 69

````cpp
/// Replaces every body: `movers` become the movers in this order, the one at index
````

Before: `void arrange(std::span<const kinetra::Body> movers, std::size_t player);`

## Line 70

````cpp
/// `player` the player; the world holds nothing else. Every earlier handle names no body
````

Before: `void arrange(std::span<const kinetra::Body> movers, std::size_t player);`

## Line 71

````cpp
/// from then on. Throws std::invalid_argument, before changing anything, when `player`
````

Before: `void arrange(std::span<const kinetra::Body> movers, std::size_t player);`

## Line 72

````cpp
/// is not an index into `movers`.
````

Before: `void arrange(std::span<const kinetra::Body> movers, std::size_t player);`

## Line 75

````cpp
/// Puts body `body` to sleep in the world (kinetra::World::sleep): step() takes it as a
````

Before: `void sleep(kinetra::BodyHandle body) { world_.sleep(body); }`

## Line 76

````cpp
/// fixed body and leaves every field of it as it was. Throws std::out_of_range when it
````

Before: `void sleep(kinetra::BodyHandle body) { world_.sleep(body); }`

## Line 77

````cpp
/// names no body.
````

Before: `void sleep(kinetra::BodyHandle body) { world_.sleep(body); }`

## Line 79

````cpp
/// Wakes body `body` (kinetra::World::wake): step() moves it again from its stored state.
````

Before: `void wake(kinetra::BodyHandle body) { world_.wake(body); }`

## Line 80

````cpp
/// Throws std::out_of_range when it names no body.
````

Before: `void wake(kinetra::BodyHandle body) { world_.wake(body); }`

## Line 83

````cpp
/// Moves every mover by `offset`, for a simulation whose origin moved; the terrain is its
````

Before: `void translate_movers(kinetra::Vec2 offset);`

## Line 84

````cpp
/// streamer's to move (TerrainStreamer::rebase()). A zero component of `offset` changes
````

Before: `void translate_movers(kinetra::Vec2 offset);`

## Line 85

````cpp
/// nothing on its axis.
````

Before: `void translate_movers(kinetra::Vec2 offset);`

## Line 87

````cpp
/// Sets the world's gravity in world units per second squared.
````

Before: `void set_gravity(kinetra::Vec2 gravity) { world_.gravity = gravity; }`

## Line 89

````cpp
/// Sets whether the world sweeps turning boxes and polygons (kinetra::World::rotational_sweep).
````

Before: `void set_rotational_sweep(kinetra::RotationalSweep sweep) { world_.rotational_sweep = sweep; }`

## Line 91

````cpp
/// Advances the physics by `dt` seconds.
````

Before: `void step(float dt) { world_.step(dt); }`

## Line 97

````cpp
/// Per handle slot: the mover index of the mover in that slot; stale for a slot that
````

Before: `std::vector<std::size_t> mover_of_slot_;`

## Line 98

````cpp
/// holds no mover, which moves() tells by comparing the handle in movers_.
````

Before: `std::vector<std::size_t> mover_of_slot_;`

## Line 102

````cpp
/// Sets mover_of_slot_ for the movers from index `first` on.
````

Before: `void index_movers(std::size_t first);`

## Line 105

````cpp
// namespace demo
````
