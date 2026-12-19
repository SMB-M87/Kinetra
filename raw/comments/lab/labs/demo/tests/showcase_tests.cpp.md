# Comments of labs/demo/tests/showcase_tests.cpp

Raw material, not published: the comments removed from `labs/demo/tests/showcase_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Demo showcases: the scripts and their shared legs on their own, agents that hold on arrival
````

Before: `#include "demo/application.h"`

## Line 2

````cpp
// and the scripts that send them from stop to stop in a hand-built arena, and every showcase
````

Before: `#include "demo/application.h"`

## Line 3

````cpp
// scenario run for a while.
````

Before: `#include "demo/application.h"`

## Line 4

````cpp
//
````

Before: `#include "demo/application.h"`

## Line 5

````cpp
// The cases assert outcomes (who turns when, who arrives where, no deep overlaps), not
````

Before: `#include "demo/application.h"`

## Line 6

````cpp
// recorded lines, so they hold on every toolchain.
````

Before: `#include "demo/application.h"`

## Line 38

````cpp
/// Distance within which an agent counts as at a stop: the agent's own arrival threshold
````

Before: `constexpr float at_stop = 0.7f;`

## Line 39

````cpp
/// and the little that steering and neighbors move a holding agent.
````

Before: `constexpr float at_stop = 0.7f;`

## Line 41

````cpp
// namespace
````

Before: `TEST_CASE("an agent that holds on arrival stays at its goal until it is commanded again") {`

## Line 54

````cpp
// The pause is long: the agent stays where it arrived instead of wandering home.
````

Before: `for (int t = 0; t < 120 * 5; ++t)`

## Line 66

````cpp
// A wall closes the arena's right half, so the goal cannot be reached.
````

Before: `auto scene = arena({{-10, 0}});`

## Line 82

````cpp
// The first agent's leg is half as long as the second's.
````

Before: `auto scene = arena({{-5, 4}, {-10, -4}});`

## Line 94

````cpp
// The first agent left: the second must leave in the same tick.
````

Before: `CHECK_FALSE(agents[1].holding());`

## Line 102

````cpp
// Two seconds after the last one arrived, within the tick in which the pause ends.
````

Before: `CHECK(std::abs(float(turned - second_held) * tick - 2) <= 2 * tick);`

## Line 124

````cpp
// The short leg turns back before the long one has even arrived.
````

Before: `CHECK(left[0] < held[1]);`

## Line 137

````cpp
// Sent back across the field, the third agent is still travelling when the others turn.
````

Before: `scene.command_agent(2, {-18, -12});`

## Line 152

````cpp
// Back in the script, it joins the next turn and heads for the same end as its group.
````

Before: `for (int t = 0; t < 120 * 20 && agents[2].goal() == Vec2{-18, -12}; ++t)`

## Line 167

````cpp
// Every agent follows the click; none is sent to a stop while it travels.
````

Before: `for (int t = 0; t < 120 * 3; ++t) {`

## Line 173

````cpp
// Both back in the script, they head for the same end of their legs.
````

Before: `for (int t = 0; t < 120 * 40 && (agents[0].goal() == Vec2{0, -10} || agents[1].goal() == Vec2{0, -10});`

## Line 246

````cpp
// In 16 seconds the lure has travelled 32 units around the square.
````

Before: `CHECK(kinetra::length(scene.showcase().showcase()->lure_position(0) - Vec2{4, 6}) < 0.05f);`

## Line 264

````cpp
// Two lures run back and forth along one line, half a lap apart. Each agent starts at
````

Before: `const std::vector<Vec2> line{{-12, 0}, {12, 0}};`

## Line 265

````cpp
// one end and its slot lies ten units beyond its lure, past the other agent, so the two
````

Before: `const std::vector<Vec2> line{{-12, 0}, {12, 0}};`

## Line 266

````cpp
// meet head-on on commanded travel and agree on lanes; every quarter second both get a
````

Before: `const std::vector<Vec2> line{{-12, 0}, {12, 0}};`

## Line 267

````cpp
// new goal.
````

Before: `const std::vector<Vec2> line{{-12, 0}, {12, 0}};`

## Line 285

````cpp
// A plan that survives a new goal must have been agreed after it, in this tick.
````

Before: `stale += commanded && !scene.passing().plans().empty() && !formed_now;`

## Line 298

````cpp
// The agent never saw the view, so it is dormant.
````

Before: `agents.front().hold_on_arrival();`

## Line 328

````cpp
/// Awake agents that hold at `homes`, as a showcase's agents do between legs.
````

Before: `std::vector<Agent> holding_agents(const std::vector<Vec2> &homes) {`

## Line 346

````cpp
// Agent 1 holds, so the user's goal is reached and the script owns it again.
````

Before: `CHECK_FALSE(legs.released(1));`

## Line 355

````cpp
// A new update forgets the commanded agents; one on its way has held for no time.
````

Before: `CHECK(legs.commanded().empty());`

## Line 382

````cpp
// Agent 1 is the user's: the group turns without it.
````

Before: `legs.begin(0, agents);`

## Line 396

````cpp
// Agent 0 has held for the pause; agent 1 travels again, so it is not sent on.
````

Before: `own.send(1, agents[1], [] { return Vec2{5, -4}; });`

## Line 438

````cpp
// Half a second ahead of the lure, at 2 units per second.
````

Before: `CHECK(script.slot_target(0) == Vec2{2, 1});`

## Line 462

````cpp
// A lure along x at 2 units per second, one slot above it and one below.
````

Before: `const std::vector<Vec2> line{{0, 0}, {10, 0}};`

## Line 472

````cpp
// Each agent stands at the other's slot: the first command swaps them, and tracking
````

Before: `update(0, true);`

## Line 473

````cpp
// agents get no leg.
````

Before: `update(0, true);`

## Line 480

````cpp
// On a straight leg the slot moves with its lure; an agent in its slot keeps that velocity.
````

Before: `CHECK(script.tracking_velocity(0, {1, -1}, 5) == Vec2{2, 0});`

## Line 482

````cpp
// Behind its slot it closes the offset at the tracking gain, capped at the top speed.
````

Before: `CHECK(script.tracking_velocity(0, {0.5f, -1}, 5) ==`

## Line 486

````cpp
// Swapping back would lower the total cost by less than a tenth (2.0808 to 1.9208): kept.
````

Before: `positions = {{1.5f, 0.02f}, {1.5f, -0.02f}};`

## Line 490

````cpp
// By far more: swapped.
````

Before: `positions = {{1.5f, 0.5f}, {1.5f, -0.5f}};`

## Line 495

````cpp
// Without tracking, each agent is sent to its assigned slot, half a second ahead.
````

Before: `positions = {{2, -1}, {2, 1}};`

## Line 502

````cpp
// Assignment needs a finite position for every agent.
````

Before: `positions = {{2, -1}};`

## Line 510

````cpp
// Two lures, the second 20 units above the first.
````

Before: `const std::vector<Vec2> line{{0, 0}, {10, 0}};`

## Line 515

````cpp
// The first two stand at the other lure's slots, the last two at each other's.
````

Before: `const std::vector<Vec2> positions{{1, 21}, {1, 19}, {1, 19}, {1, 21}};`

## Line 532

````cpp
// Before an update that tracks, no agent has one.
````

Before: `CHECK_FALSE(showcase.tracking_velocity(0, agents[0], positions[0], 5));`

## Line 538

````cpp
// Released to a command of the user, and travelling: none.
````

Before: `CHECK_FALSE(showcase.tracking_velocity(1, agents[1], positions[1], 5));`

## Line 542

````cpp
// Legacy steering keeps the legs: none.
````

Before: `showcase.update(0.25f, agents, {.assign = true, .track = false, .positions = positions});`

## Line 562

````cpp
// The mean distance of Swarm's agents to their slots now, from the fifth second to the
````

Before: `const auto slot_error = [](bool assign) {`

## Line 563

````cpp
// fifteenth, with slot assignment off or on.
````

Before: `const auto slot_error = [](bool assign) {`

## Line 582

````cpp
// Every agent holds and steers by its slot, which it reports as its goal.
````

Before: `for (std::size_t i = 0; i < scene.population().agents().size(); ++i) {`

## Line 595

````cpp
// The ticks of a minute at which the script commands its agent, from its first update.
````

Before: `const auto command_ticks = [&](int ticks_per_second) {`

## Line 602

````cpp
// The first update, as ShowcaseRunner::start() gives it: no time.
````

Before: `legs.begin(0, agents);`

## Line 614

````cpp
// At 120 ticks per second every 30th tick.
````

Before: `const auto reference = command_ticks(120);`

## Line 618

````cpp
// The remainder stays, so the interval does not round up to whole ticks.
````

Before: `for (const auto rate : {60, 240, 480}) {`

## Line 666

````cpp
/// Legs (holds after the start) every agent completes within the run.
````

Before: `int legs;`

## Line 668

````cpp
/// For following agents: the largest mean distance to their slots after the first
````

Before: `float slot_distance{};`

## Line 669

````cpp
/// five seconds, in world units; zero for the other scripts.
````

Before: `float slot_distance{};`

## Line 672

````cpp
// Shuttles that turn together complete a leg in 6 to 14 seconds, Maze's agents in up
````

Before: `for (const auto [scenario, agents, legs, slot_distance] :`

## Line 673

````cpp
// to 18, roaming agents in about 5; following agents hold whenever they catch up, and
````

Before: `for (const auto [scenario, agents, legs, slot_distance] :`

## Line 674

````cpp
// keep near their slots even where pillars split a formation or a swarm: Fleet's mean
````

Before: `for (const auto [scenario, agents, legs, slot_distance] :`

## Line 675

````cpp
// distance is about 1.3 units, Swarm's, packed more densely, about 2.
````

Before: `for (const auto [scenario, agents, legs, slot_distance] :`

## Line 698

````cpp
// A shuttle's leg ends at its stop, not where its time ran out.
````

Before: `if (const auto stop = scene.showcase().showcase()->stop(i))`
