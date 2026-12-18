# Comments of tests/world_handles_tests.cpp

Raw material, not published: the comments removed from `tests/world_handles_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the handles of kinetra::World (physics.h): a handle names its body across
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 2

````cpp
// removals, swap-remove moves only the last body, a freed slot is reused with its next
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// generation so that old handles name no body, clear(), copies, invalid input, and steps after
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 4

````cpp
// removals: the broad phase still finds fixed bodies that moved, and a world after removals
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 5

````cpp
// steps bit for bit as one built in its order.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 19

````cpp
/// A circle whose x position tags it, so a test can tell bodies apart after they move index.
````

Before: `Body tagged(float tag) {`

## Line 26

````cpp
/// The tags of the world's bodies, in index order.
````

Before: `std::vector<float> tags(const World &world) {`

## Line 34

````cpp
/// A fixed axis-aligned box centered at `center`.
````

Before: `Body fixed_box(Vec2 center, Vec2 half_extents) {`

## Line 44

````cpp
/// Whether two worlds hold bitwise equal bodies in the same order: every field step() changes.
````

Before: `bool same_state(const World &a, const World &b) {`

## Line 51

````cpp
// Exact equality on purpose: the claim is bit for bit (no NaN arises in these scenes).
````

Before: `if (x.position != y.position || x.velocity != y.velocity || x.angle != y.angle ||`

## Line 59

````cpp
/// A container of fixed walls and boxes with dynamic circles and boxes falling into it under
````

Before: `World mixed_scene(std::vector<BodyHandle> &handles) {`

## Line 60

````cpp
/// gravity, fixed and moving bodies interleaved by index, so that removals move fixed bodies
````

Before: `World mixed_scene(std::vector<BodyHandle> &handles) {`

## Line 61

````cpp
/// into moving bodies' indices and back.
````

Before: `World mixed_scene(std::vector<BodyHandle> &handles) {`

## Line 91

````cpp
// namespace
````

Before: `TEST_CASE("add and insert append alike, and the handle of add's index names the body") {`

## Line 148

````cpp
// Remove at random positions, inserting now and then, and check every handle each time.
````

Before: `for (int round = 0; round < 200 && !live.empty(); ++round) {`

## Line 198

````cpp
// A free slot links to the next free slot through its index: slot 1 links to slot 0, and
````

Before: `world.remove(handles[0]);`

## Line 199

````cpp
// index 0 holds a body, of slot 3. A forged handle with slot 1's next generation still
````

Before: `world.remove(handles[0]);`

## Line 200

````cpp
// names no body.
````

Before: `world.remove(handles[0]);`

## Line 239

````cpp
// Slot 1 is free before the clear.
````

Before: `world.clear();`

## Line 244

````cpp
// Cleared in descending index order: index 0 (slot 0), then index 1 (slot 2), then the slot
````

Before: `CHECK(world.insert(tagged(3)) == BodyHandle{0, 2});`

## Line 245

````cpp
// freed before.
````

Before: `CHECK(world.insert(tagged(3)) == BodyHandle{0, 2});`

## Line 273

````cpp
// index 0: the floor
````

Before: `Body resting;`

## Line 276

````cpp
// index 1: rests on the platform
````

Before: `Body other;`

## Line 279

````cpp
// index 2: rests on the floor
````

Before: `const float rest = world.body(rider).position.y;`

## Line 280

````cpp
// index 3
````

Before: `const float rest = world.body(rider).position.y;`

## Line 281

````cpp
// Builds the fixed bodies' index at indices 0 and 3.
````

Before: `const float rest = world.body(rider).position.y;`

## Line 285

````cpp
// The platform moves from index 3 to index 2.
````

Before: `REQUIRE(world.index(platform) == 2u);`

## Line 287

````cpp
// A body far away takes index 3, so an index that kept the old indices would test it in
````

Before: `Body far;`

## Line 288

````cpp
// the platform's place.
````

Before: `Body far;`

## Line 297

````cpp
// The platform's bottom was at y = -1; the rider falls past it toward the floor.
````

Before: `CHECK_MESSAGE(world.body(rider).position.y < -5.f, "the removed platform still holds the rider");`

## Line 304

````cpp
// Bodies collide and the fixed bodies' index is built before the removals.
````

Before: `for (std::size_t k : {std::size_t{2}, std::size_t{5}, std::size_t{0}, std::size_t{11}, std::size_t{25}})`

## Line 305

````cpp
// Movers and fixed bodies, so that fixed bodies move into movers' indices and back; then
````

Before: `for (std::size_t k : {std::size_t{2}, std::size_t{5}, std::size_t{0}, std::size_t{11}, std::size_t{25}})`

## Line 306

````cpp
// a body is added into a reused slot.
````

Before: `for (std::size_t k : {std::size_t{2}, std::size_t{5}, std::size_t{0}, std::size_t{11}, std::size_t{25}})`

## Line 326

````cpp
// Two worlds driven by the same seeded script of inserts, removals and steps.
````

Before: `auto scripted = [] {`
