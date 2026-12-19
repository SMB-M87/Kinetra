# Comments of labs/evo/tests/mind_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/mind_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// The mind (#651, steps 1 to 3): a brain of continuous-time recurrent units with attention
````

Before: `#include "evo/archive.h"`

## Line 2

````cpp
// to the objects near and reward learning in its life, its exact conversion from a reflex
````

Before: `#include "evo/archive.h"`

## Line 3

````cpp
// brain, and the formats that keep it.
````

Before: `#include "evo/archive.h"`

## Line 43

````cpp
/// A mind that has evolved: random weights, recurrent weights, time constants from 1 to 11
````

Before: `evo::Brain grown_mind(std::uint32_t seed) {`

## Line 44

````cpp
/// (genes from 0 to 0.4) and attention weights.
````

Before: `evo::Brain grown_mind(std::uint32_t seed) {`

## Line 57

````cpp
/// The founders of the recorded meadow of world_tests.cpp, wanderers(seed).
````

Before: `std::vector<evo::Founder> wanderers(std::uint32_t seed) {`

## Line 63

````cpp
/// What a world does, without its genes: where each creature is and goes, what it holds,
````

Before: `std::uint64_t lived(const evo::World &world) {`

## Line 64

````cpp
/// sensed and decided, and the food.
````

Before: `std::uint64_t lived(const evo::World &world) {`

## Line 85

````cpp
/// lived(), the genes of every brain, every mind's state and the objects it saw.
````

Before: `std::uint64_t mind_fingerprint(const evo::World &world) {`

## Line 103

````cpp
/// mind_fingerprint() and what reward made of every mind: critic, traces, reward and surprise.
````

Before: `std::uint64_t rewarded_fingerprint(const evo::World &world) {`

## Line 118

````cpp
/// Where a brain's output weights start in its genome, and how many there are.
````

Before: `constexpr std::size_t output_start = (evo::senses::count + 1) * evo::hidden_count,`

## Line 122

````cpp
/// Objects with `filled` slots of random numbers and kinds, the rest empty.
````

Before: `evo::Objects random_objects(std::mt19937 &random, std::size_t filled) {`

## Line 133

````cpp
/// The slot with the most attention.
````

Before: `std::size_t most_attended(const evo::Brain::Thought &thought) {`

## Line 148

````cpp
// namespace
````

Before: `TEST_CASE("a brain's kind has a name, and a mind has the genes its layout says") {`

## Line 156

````cpp
// 12 x (32 + 1) sense weights and biases, 3 x 13 output weights, 12 x 4 temperament
````

Before: `CHECK(evo::gene_count_of(BrainKind::reflex) == 435);`

## Line 157

````cpp
// weights, 12 x 12 recurrent weights and 12 time constants; attention: 12 x 9 weights on
````

Before: `CHECK(evo::gene_count_of(BrainKind::reflex) == 435);`

## Line 158

````cpp
// the attended value, a query of 4 x (32 + 1) and keys of 4 x (9 + 1).
````

Before: `CHECK(evo::gene_count_of(BrainKind::reflex) == 435);`

## Line 181

````cpp
// Senses after senses, its state carried along: every action the same, bit for bit.
````

Before: `evo::MindState state;`

## Line 187

````cpp
// Objects near or none: a converted mind's attention weighs them, and adds nothing.
````

Before: `const auto objects = random_objects(random, static_cast<std::size_t>(decision % 5));`

## Line 199

````cpp
// The school teaches a mind at a = 1 with its recurrent weights zero, which is exactly
````

Before: `std::mt19937 random(9);`

## Line 200

````cpp
// what it teaches the reflex brain it came from: the school needs no mind of its own.
````

Before: `std::mt19937 random(9);`

## Line 216

````cpp
// One unit feels the attractor ahead through a weight of 1: y steps as
````

Before: `auto genes = evo::Brain{}.as(BrainKind::mind).genome();`

## Line 217

````cpp
// (1 - a) * y + a * input with a = 1 / 64, its gene 1.
````

Before: `auto genes = evo::Brain{}.as(BrainKind::mind).genome();`

## Line 226

````cpp
// 1 + 63 * min(g * g, 1): 1 at a gene of zero, as converted; 64 from |g| = 1 on, and the
````

Before: `CHECK(mind.time_constant(0) == 64);`

## Line 227

````cpp
// same for -g as for g.
````

Before: `CHECK(mind.time_constant(0) == 64);`

## Line 234

````cpp
// A step of the brain's mutation strength from zero already makes a unit about twice as slow.
````

Before: `genes[evo::mind::times + 5] = 0.12f;`

## Line 244

````cpp
// What is gone fades: the input is zero, the unit keeps 63 parts in 64.
````

Before: `senses[evo::senses::attractor_forward] = 0;`

## Line 255

````cpp
// Unit 0 feels boldness, unit 1 feels unit 0's state of the decision before.
````

Before: `genes[evo::mind::temperament + 0] = 2;`

## Line 270

````cpp
// squash(1) = 0.5
````

Before: `CHECK(state.units[1] == 0.5f);`

## Line 286

````cpp
// Time constants, recurrent weights and attention are not learned in a life.
````

Before: `for (std::size_t gene = evo::mind::recurrent; gene < evo::mind::count; ++gene)`

## Line 305

````cpp
// A chaser (test_worlds.h) turns toward food on its left while it smells it. Then the
````

Before: `const auto reflex = evo::testing::chaser();`

## Line 306

````cpp
// food passes out of sight: its senses fall to zero.
````

Before: `const auto reflex = evo::testing::chaser();`

## Line 309

````cpp
// The mind's unit for the left keeps what it sensed for about ten decisions.
````

Before: `genes[evo::mind::times + 1] = 0.375f;`

## Line 327

````cpp
// A second and more at a decision every tenth of a second.
````

Before: `CHECK(mind_turning >= 10);`

## Line 332

````cpp
// Imitation and experience on, so that learning in a life with a mind's state is covered.
````

Before: `auto settings = evo::testing::bare(24, 0);`

## Line 361

````cpp
// The reflex world of world_tests.cpp holds 104 here: a child's mind draws more genes,
````

Before: `CHECK(world.creatures().size() == 108);`

## Line 362

````cpp
// and its units grow slower, and with attention (#651 step 2) it decides with nine more
````

Before: `CHECK(world.creatures().size() == 108);`

## Line 363

````cpp
// inputs.
````

Before: `CHECK(world.creatures().size() == 108);`

## Line 387

````cpp
// A world keeps its shape; the rules it lives under, such as imitation, are the caller's.
````

Before: `auto again = restored(text, settings);`

## Line 406

````cpp
// The first creature's line ends with its mind: keep only its first unit.
````

Before: `const auto line = text.find("\nc ");`

## Line 415

````cpp
// A state longer than today's is no mind's: today's holds 102 numbers (12 units, 36 for the
````

Before: `auto longer = stored(world);`

## Line 416

````cpp
// objects seen, 13 for the critic, 39 traces, the reward and the surprise), this one 103.
````

Before: `auto longer = stored(world);`

## Line 443

````cpp
// Without the rule it stays as it was.
````

Before: `CHECK(stored(restored(text, settings)) == text);`

## Line 475

````cpp
// Each group within half a step of its own scale: a time constant keeps its precision
````

Before: `const auto &genes = mind.genome();`

## Line 476

````cpp
// although the weights are smaller.
````

Before: `const auto &genes = mind.genome();`

## Line 484

````cpp
// With its genes beside the brain.
````

Before: `evo::Body body;`

## Line 490

````cpp
// A changed character is caught.
````

Before: `auto changed = code;`

## Line 495

````cpp
// A reflex brain keeps its code.
````

Before: `CHECK(evo::encode(evo::testing::chaser(), evo::Role::grazer).starts_with("EVO1-"));`

## Line 505

````cpp
// Reach: 12 radii, 6 units. A kin to the left, a stranger beyond reach, a hunter behind
````

Before: `const std::vector<evo::Neighbor> neighbors{`

## Line 506

````cpp
// that comes closer, a stranger right of it.
````

Before: `const std::vector<evo::Neighbor> neighbors{`

## Line 516

````cpp
// The senses are as without objects.
````

Before: `CHECK(felt == evo::sense(sensor, neighbors, {}));`

## Line 518

````cpp
// Gaps: the kin 1, the hunter 1.5, the stranger 3, the food 3, the fire 4.5: the fire is
````

Before: `CHECK(objects[0][evo::objects::kin] == 1);`

## Line 519

````cpp
// the fifth and left out; of the stranger and the food, the food came first.
````

Before: `CHECK(objects[0][evo::objects::kin] == 1);`

## Line 526

````cpp
// It runs at 3 toward the sensor, which runs away at 1: the gap closes at 2, one top speed.
````

Before: `CHECK(objects[1][evo::objects::closing] == 1);`

## Line 530

````cpp
// Running toward it at half its top speed.
````

Before: `CHECK(objects[2][evo::objects::closing] == 0.5f);`

## Line 536

````cpp
// Fewer objects than slots: the rest are empty; the fire alone is one.
````

Before: `evo::Sensor alone;`

## Line 547

````cpp
// A teacher passes sense() its scene's bodies (evo/school); a world its creatures. Both
````

Before: `auto settings = evo::testing::bare(16, 3);`

## Line 548

````cpp
// must give the same slots, and a decision through the index of places the same as
````

Before: `auto settings = evo::testing::bare(16, 3);`

## Line 549

````cpp
// senses_of() among all creatures.
````

Before: `auto settings = evo::testing::bare(16, 3);`

## Line 552

````cpp
// Every tick decides, so that each is taken just before a decision.
````

Before: `settings.decision_ticks = 1;`

## Line 561

````cpp
// By ID: the tick's births and deaths reorder the creatures.
````

Before: `std::map<std::uint32_t, evo::Objects> expected;`

## Line 566

````cpp
// The same scene as a teacher describes it.
````

Before: `evo::Sensor sensor;`

## Line 624

````cpp
// No division 0 / 0: the attended value is zero, and so are the weights.
````

Before: `CHECK(sum == 0);`

## Line 631

````cpp
// The attended value is the weighted sum of the objects.
````

Before: `for (std::size_t number = 0; number < evo::objects::count; ++number) {`

## Line 640

````cpp
// A converted mind attends to every object alike.
````

Before: `const auto converted = evo::testing::chaser().as(BrainKind::mind);`

## Line 650

````cpp
// A school's pupil starts with its query and keys drawn: from zero they would not move.
````

Before: `CHECK(mind.genome()[evo::mind::query] != 0);`

## Line 665

````cpp
// Each attention gene moved by rate / 2 times the slope of the squared error, as a
````

Before: `const auto error_with = [&](std::size_t gene, float value) {`

## Line 666

````cpp
// difference of errors measures it.
````

Before: `const auto error_with = [&](std::size_t gene, float value) {`

## Line 674

````cpp
// Genes on an object's direction, nearness and closing, which every object has.
````

Before: `for (const std::size_t gene : {evo::mind::attended + 3, evo::mind::attended + 38, evo::mind::query + 2,`

## Line 686

````cpp
// Taught over a school's lessons, the error falls.
````

Before: `evo::Lessons lessons;`

## Line 690

````cpp
// The wanted turn is the left of the hunter, wherever it lies among the objects.
````

Before: `float left = 0;`

## Line 716

````cpp
// Every gene but the query's and the keys' moves as without the target, bit for bit.
````

Before: `for (std::size_t gene = 0; gene < evo::mind::query; ++gene)`

## Line 719

````cpp
// A weight of zero is no target at all; a life, a reflex brain and an empty slot take none.
````

Before: `auto weightless = mind;`

## Line 737

````cpp
// The query and the keys move by rate / 2 times the slope of the action's squared error
````

Before: `const auto error_with = [&](std::size_t gene, float value) {`

## Line 738

````cpp
// plus the weight times that of the attended value's distance to the target object.
````

Before: `const auto error_with = [&](std::size_t gene, float value) {`

## Line 762

````cpp
// Taught over lessons whose target is the hunter, a pupil attends to the hunter more.
````

Before: `evo::Lessons lessons;`

## Line 784

````cpp
// Without a weight, lessons with a target teach as lessons without one, bit for bit.
````

Before: `auto bare = lessons;`

## Line 796

````cpp
// A creature runs toward food ahead; a hunter comes up behind it, faster. Its mind's query
````

Before: `auto genes = evo::testing::chaser().as(BrainKind::mind).genome();`

## Line 797

````cpp
// and keys meet on the hunter flag, so while the hunter is out of sense range its food has
````

Before: `auto genes = evo::testing::chaser().as(BrainKind::mind).genome();`

## Line 798

````cpp
// all its attention, and once the hunter is near, the hunter has the most.
````

Before: `auto genes = evo::testing::chaser().as(BrainKind::mind).genome();`

## Line 802

````cpp
// The attended direction turns the creature: it runs from what it attends to.
````

Before: `genes[evo::mind::attended + 1 * evo::objects::count + evo::objects::left] = -4;`

## Line 814

````cpp
// The hunter starts 12 units behind and gains a unit per decision, a little to the left.
````

Before: `const kinetra::Vec2 hunter{-12.f + static_cast<float>(decision), 0.5f};`

## Line 826

````cpp
// First the food alone, at the end the hunter, and once it turned, it stayed there.
````

Before: `CHECK(most.front() == 0);`

## Line 830

````cpp
// (1 + squash(9))^2 = 3.61 against 1 for the food: about 0.78.
````

Before: `CHECK(hunter_weight > 0.75f);`

## Line 835

````cpp
// A code, a generation and a world of step 1's minds hold 639 genes and no slots.
````

Before: `auto first = grown_mind(16).genome();`

## Line 841

````cpp
// A world: its layout says no slots, its minds' genes and states are shorter.
````

Before: `auto settings = evo::testing::bare(3, 0);`

## Line 850

````cpp
// Every brain's genes are written as one word of 8 characters each: cut the attention.
````

Before: `const std::size_t full_word = evo::mind::count * 8, first_word = evo::mind::first_count * 8;`

## Line 861

````cpp
// And each creature's state down to its units, as step 1 wrote it.
````

Before: `std::size_t states = 0;`

## Line 879

````cpp
// A generation.
````

Before: `std::ostringstream out;`

## Line 894

````cpp
// Three slots are no layout this program knows.
````

Before: `auto three = stored(world);`

## Line 901

````cpp
// A converted chaser at rest with a zero critic, rewarded once: delta is the reward itself,
````

Before: `auto mind = evo::testing::chaser().as(BrainKind::mind);`

## Line 902

````cpp
// the critic's bias takes rate * delta, its weights nothing (the earlier units were at
````

Before: `auto mind = evo::testing::chaser().as(BrainKind::mind);`

## Line 903

````cpp
// rest), and no output weight moves, since every trace was zero.
````

Before: `auto mind = evo::testing::chaser().as(BrainKind::mind);`

## Line 921

````cpp
// Each trace is its output times its unit's hidden value, or the output for a bias.
````

Before: `const auto hidden = evo::hidden_values(state);`

## Line 926

````cpp
// The next decision, unrewarded: delta = 0.9 * V - V_prev, and every output weight moves
````

Before: `const auto earlier = state;`

## Line 927

````cpp
// by rate * delta times its trace, the rest of the genome not at all.
````

Before: `const auto earlier = state;`

## Line 946

````cpp
// A trace decays by 0.8 and adds what was done.
````

Before: `CHECK(state.traces[evo::hidden_count] ==`

## Line 949

````cpp
// A reflex brain is left as it is.
````

Before: `auto reflex = evo::testing::chaser();`

## Line 960

````cpp
// A converted chaser at a patch straight ahead hardly turns. At each meal it turned left
````

Before: `evo::Senses patch{};`

## Line 961

````cpp
// (as an exploring creature might) and is rewarded at its next decision; between meals it
````

Before: `evo::Senses patch{};`

## Line 962

````cpp
// wanders away from the patch. Its learned brain turns left at the patch after a few meals;
````

Before: `evo::Senses patch{};`

## Line 963

````cpp
// the same mind without reward stays as it was.
````

Before: `evo::Senses patch{};`

## Line 995

````cpp
// Every meal turns it further left, and after six it clearly turns.
````

Before: `for (std::size_t meal = 1; meal < rewarded.size(); ++meal)`

## Line 1004

````cpp
// A grown mind rewarded with large and random rewards for 20,000 decisions at rate 1.
````

Before: `auto mind = grown_mind(3);`

## Line 1056

````cpp
// A child starts at rest with its born brain, and that brain is its parent's born
````

Before: `CHECK(child.learned.genome() == child.brain.genome());`

## Line 1057

````cpp
// brain mutated, not what its parent learned.
````

Before: `CHECK(child.learned.genome() == child.brain.genome());`

## Line 1079

````cpp
// Every founder still alive kept its born brain; what it learned differs only in its
````

Before: `int changed = 0;`

## Line 1080

````cpp
// output weights.
````

Before: `int changed = 0;`

## Line 1124

````cpp
// The first creature's mind is its line's last word: 48 numbers, as step 2 wrote them.
````

Before: `const auto line = text.find("\nc ");`

## Line 1140

````cpp
// The world without reward holds 108 here.
````

Before: `CHECK(world.creatures().size() == 107);`
