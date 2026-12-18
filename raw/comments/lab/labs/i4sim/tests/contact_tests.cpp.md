# Comments of labs/i4sim/tests/contact_tests.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/contact_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Long headless runs that check i4sim movers never touch: every bundled factory under the
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 2

````cpp
// fullest motion configuration (Reciprocal, plain A*, recovery and every traffic policy), and
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 3

````cpp
// every steering profile with its defaults. Each run lasts `long_run_ticks`, long enough for
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 4

````cpp
// the rare situations that short runs miss: on 2026-11-28 a sweep of 300,000 ticks per run
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 5

````cpp
// found contacts on 4320x2400 in nine of ten seeds and on test-environment in three, all
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 6

````cpp
// gone with SAFETY STOP. A run also checks that production goes on, that SAFETY STOP stays
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 7

````cpp
// an exception rather than the way movers stop, and that no mover stays stranded after
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 8

````cpp
// MAKE WAY. One case runs at 400 steps per second, where a yielding mover locked on its way
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 9

````cpp
// home.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 10

````cpp
//
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 11

````cpp
// Labelled soak: together they take about a minute in a Release build.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 29

````cpp
/// Reciprocal steering on plain A* routes, with recovery and every traffic policy: the
````

Before: `MotionSettings fullest_motion() {`

## Line 30

````cpp
/// configuration with the most coordination at once.
````

Before: `MotionSettings fullest_motion() {`

## Line 47

````cpp
/// What a run shows; the checks read it after the run.
````

Before: `struct Outcome {`

## Line 50

````cpp
/// Longest a mover stood still on its own under MAKE WAY after its trip ended, in ticks.
````

Before: `std::uint64_t longest_stranded{};`

## Line 52

````cpp
/// Longest a mover stayed under MAKE WAY after its trip ended, driving or standing, in ticks.
````

Before: `std::uint64_t longest_yielding{};`

## Line 63

````cpp
// Per mover under MAKE WAY whose trip ended: the tick it ended, and the tick since which
````

Before: `std::vector<std::optional<std::uint64_t>> ended(count), standing(count);`

## Line 64

````cpp
// the mover stands still on its own.
````

Before: `std::vector<std::optional<std::uint64_t>> ended(count), standing(count);`

## Line 99

````cpp
/// The longest a mover may stay under MAKE WAY after its trip ended, in ticks at the default
````

Before: `constexpr std::uint64_t longest_yielding_ticks = 2000;`

## Line 100

````cpp
/// step: 10 seconds, several times the drive home from a refuge, which lies within two cells.
````

Before: `constexpr std::uint64_t longest_yielding_ticks = 2000;`

## Line 103

````cpp
/// Checks one run of `long_run_ticks` at the default step: the whole run without a contact,
````

Before: `void check(const Outcome &outcome, std::uint64_t least_completed, std::uint64_t ticks_per_stop) {`

## Line 104

````cpp
/// products completing, SAFETY STOP used less than once per `ticks_per_stop` ticks, no mover left
````

Before: `void check(const Outcome &outcome, std::uint64_t least_completed, std::uint64_t ticks_per_stop) {`

## Line 105

````cpp
/// standing under MAKE WAY much longer than the 240 ticks after which it is given back, and none
````

Before: `void check(const Outcome &outcome, std::uint64_t least_completed, std::uint64_t ticks_per_stop) {`

## Line 106

````cpp
/// left under it for more than `longest_yielding_ticks` after its trip ended.
````

Before: `void check(const Outcome &outcome, std::uint64_t least_completed, std::uint64_t ticks_per_stop) {`

## Line 120

````cpp
// namespace
````

Before: `TEST_CASE("test-environment never touches under the fullest motion configuration") {`

## Line 122

````cpp
// The least completed products lie well below what the 2026-11-28 sweep measured over the
````

Before: `TEST_CASE("test-environment never touches under the fullest motion configuration") {`

## Line 123

````cpp
// first 100,000 ticks, and the SAFETY STOP ceilings well above the most it measured, so the
````

Before: `TEST_CASE("test-environment never touches under the fullest motion configuration") {`

## Line 124

````cpp
// checks catch a collapse rather than noise.
````

Before: `TEST_CASE("test-environment never touches under the fullest motion configuration") {`

## Line 134

````cpp
// Seed 5 locked head-on after 18 products by tick 100,000 before RIGHT OF WAY granted one
````

Before: `check(run("test-environment", 5, fullest_motion()), 28, 1000);`

## Line 135

````cpp
// of the pair the right of way and the other cleared its leg; on 2026-11-29 it completed
````

Before: `check(run("test-environment", 5, fullest_motion()), 28, 1000);`

## Line 136

````cpp
// 35 by then.
````

Before: `check(run("test-environment", 5, fullest_motion()), 28, 1000);`

## Line 141

````cpp
// Seed 92 at 400 steps per second: mover 9 made way at 335 s, its trip ended, and on its way
````

Before: `auto motion = fullest_motion();`

## Line 142

````cpp
// home it locked nose to nose with a mover bound for the place behind it. It kept driving
````

Before: `auto motion = fullest_motion();`

## Line 143

````cpp
// and so stayed under MAKE WAY for good, with the product whose turn it was: the factory
````

Before: `auto motion = fullest_motion();`

## Line 144

````cpp
// stopped after 26 products, at 381 s. Since 2026-11-30 a yielding mover that gets no
````

Before: `auto motion = fullest_motion();`

## Line 145

````cpp
// nearer goes back to the factory, and the run completes 36 products in its first 500 s.
````

Before: `auto motion = fullest_motion();`

## Line 155

````cpp
// As check() requires at the default step, at twice the steps per second.
````

Before: `CHECK(outcome.longest_yielding <= 2 * longest_yielding_ticks);`

## Line 185

````cpp
// Improved's defaults touched 16 times in 20,000 ticks on test-environment, seed 42,
````

Before: `for (const auto profile : {SteeringProfile::improved, SteeringProfile::original,`

## Line 186

````cpp
// before SAFETY STOP; RVO experiment 24 times in 10,000 on 1680x960+, seed 7.
````

Before: `for (const auto profile : {SteeringProfile::improved, SteeringProfile::original,`

## Line 205

````cpp
// With the default motion, both seeds stopped for good on 2026-11-27, after 44 products at
````

Before: `for (const std::uint32_t seed : {42u, 915839214u}) {`

## Line 206

````cpp
// tick 128,008 and 39 at tick 109,454: the mover heading Kuka's queue stood at an enclosed
````

Before: `for (const std::uint32_t seed : {42u, 915839214u}) {`

## Line 207

````cpp
// place of the parking block, shut in by the mover of the next product, which waited at its
````

Before: `for (const std::uint32_t seed : {42u, 915839214u}) {`

## Line 208

````cpp
// own parking place below it. With that fixed, seed 915839214 stopped at tick 184,466 while
````

Before: `for (const std::uint32_t seed : {42u, 915839214u}) {`

## Line 209

````cpp
// a queue head left its parking row on the plain grid route, into the corner of the
````

Before: `for (const std::uint32_t seed : {42u, 915839214u}) {`

## Line 210

````cpp
// neighbor beside it, where SAFETY STOP held it. Products must keep completing after both.
````

Before: `for (const std::uint32_t seed : {42u, 915839214u}) {`
