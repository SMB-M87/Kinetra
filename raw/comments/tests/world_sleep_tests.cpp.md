# Comments of tests/world_sleep_tests.cpp

Raw material, not published: the comments removed from `tests/world_sleep_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the sleeping bodies of kinetra::World (physics.h): a sleeping body keeps
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 2

````cpp
// every field through step() and takes part as a fixed body with zero velocity, bit for bit as
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// an application that fixed and restored its sleeping bodies by hand; a woken body goes on from
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 4

````cpp
// its state; sleep moves with its body through swap-remove, a new body is awake, clear()
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 5

````cpp
// forgets sleep and a copy keeps it; handles that name no body throw and change nothing.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 21

````cpp
/// Whether two floats have the same bits: -0 and +0 differ, as the contract is every bit.
````

Before: `bool same_bits(float a, float b) {`

## Line 29

````cpp
/// Whether two bodies have the same motion and the same bits in every field step() reads or
````

Before: `bool same_body(const Body &a, const Body &b) {`

## Line 30

````cpp
/// writes.
````

Before: `bool same_body(const Body &a, const Body &b) {`

## Line 37

````cpp
/// Whether two worlds hold the same bodies bit for bit, in the same order, and reported the
````

Before: `bool same_world(const World &a, const World &b) {`

## Line 38

````cpp
/// same statistics for their last step.
````

Before: `bool same_world(const World &a, const World &b) {`

## Line 49

````cpp
/// A fixed axis-aligned box centered at `center`.
````

Before: `Body fixed_box(Vec2 center, Vec2 half_extents) {`

## Line 59

````cpp
/// Where a scene stands: every position is `offset + scale * p`, every length and speed is
````

Before: `struct Frame {`

## Line 60

````cpp
/// multiplied by `scale`.
````

Before: `struct Frame {`

## Line 67

````cpp
/// A bin of fixed walls with circles, boxes and polygons inside, dynamic and controlled bodies
````

Before: `std::vector<BodyHandle> crowded_bin(World &world, Frame frame) {`

## Line 68

````cpp
/// interleaved with fixed ones by index, under gravity; the controlled ones accelerate toward
````

Before: `std::vector<BodyHandle> crowded_bin(World &world, Frame frame) {`

## Line 69

````cpp
/// the middle, and the dynamic ones spin. Returns the handles in insertion order.
````

Before: `std::vector<BodyHandle> crowded_bin(World &world, Frame frame) {`

## Line 104

````cpp
/// One step of `world` with the bodies in `sleeping` (indices) kept by hand, as an application
````

Before: `void step_with_manual_sleep(World &world, const std::vector<std::size_t> &sleeping, float dt) {`

## Line 105

````cpp
/// did before the world knew sleep: each is made a fixed body with zero velocity for the step
````

Before: `void step_with_manual_sleep(World &world, const std::vector<std::size_t> &sleeping, float dt) {`

## Line 106

````cpp
/// and gets its whole body back afterwards.
````

Before: `void step_with_manual_sleep(World &world, const std::vector<std::size_t> &sleeping, float dt) {`

## Line 121

````cpp
/// Runs the crowded bin twice in `frame`, once with World's sleep and once with sleep kept by
````

Before: `void check_sleep_matches_manual_sleep(Frame frame) {`

## Line 122

````cpp
/// hand, sending a seeded script of the same sleeps, wakes, a removal and an insertion to
````

Before: `void check_sleep_matches_manual_sleep(Frame frame) {`

## Line 123

````cpp
/// both, and checks after every step that both hold the same bits.
````

Before: `void check_sleep_matches_manual_sleep(Frame frame) {`

## Line 133

````cpp
// Swap-remove moves the last body, asleep or not, into the removed one's index.
````

Before: `slept.remove(handles[5]);`

## Line 161

````cpp
// namespace
````

Before: `TEST_CASE("a sleeping body keeps every field through steps, and a woken one goes on from it") {`

## Line 183

````cpp
// A world that never slept, holding the same body, takes the same step.
````

Before: `World fresh;`

## Line 216

````cpp
// Kept, not used, while it sleeps.
````

Before: `const auto shelf_handle = world.insert(shelf);`

## Line 228

````cpp
// Resting within the contact slop, a thousandth of a unit, and a little more.
````

Before: `CHECK(std::abs(rest.position.y - top) < 0.01f * frame.scale + 0.002f);`

## Line 232

````cpp
// Woken, the shelf falls with the ball on it, starting from the velocity it kept.
````

Before: `world.wake(shelf_handle);`

## Line 240

````cpp
// A contact adds zero times a fixed body's inverse mass to its position, velocity and
````

Before: `for (const bool shelf_first : {true, false}) {`

## Line 241

````cpp
// angular velocity, which can turn -0 into +0: for the first body of a pair, where the zero
````

Before: `for (const bool shelf_first : {true, false}) {`

## Line 242

````cpp
// is subtracted, when it is -0, and for the second, where it is added, when it is +0. The
````

Before: `for (const bool shelf_first : {true, false}) {`

## Line 243

````cpp
// sleeper comes first in one world and second in the other.
````

Before: `for (const bool shelf_first : {true, false}) {`

## Line 280

````cpp
// The fixed index now holds the shelf at the origin.
````

Before: `world.body(shelf_handle).position = {6, 0};`

## Line 299

````cpp
// Body 3 moves into index 0 and stays asleep; body 1 keeps its index and sleep.
````

Before: `world.remove(handles[0]);`

## Line 306

````cpp
// The removed body's slot goes to the next body, which is awake.
````

Before: `const auto reused = world.insert(Body{});`

## Line 312

````cpp
// A removed sleeping body's slot also gives an awake body.
````

Before: `world.remove(handles[1]);`

## Line 325

````cpp
// The copy is its own world.
````

Before: `}`

## Line 380

````cpp
// Invalid: step() rejects it before any change.
````

Before: `CHECK_THROWS_AS(world.step(1.f / 60), std::invalid_argument);`

## Line 386

````cpp
// An invalid sleeping body throws as an awake one does.
````

Before: `world.body(other).mass = 1;`
