# Comments of labs/evo/tests/school_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/school_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 29

````cpp
/// The lessons of watch_boids({3, 6}), recorded (a fingerprint of their numbers as bits).
````

Before: `constexpr std::uint64_t boids_fingerprint = 3165653013831824019ull;`

## Line 78

````cpp
// The one scenario left out has nothing to teach.
````

Before: `CHECK(std::ranges::find(evo::school::demo_scenarios(), "gravity") == evo::school::demo_scenarios().end());`

## Line 93

````cpp
// The agents head for their next waypoint; a creature's attractor is food.
````

Before: `const auto before = evo::forage(untaught, evo::Habitat::meadow, 1),`

## Line 124

````cpp
// Enemies that follow a route or see the player, and enemies that wander without either.
````

Before: `CHECK(drawn > 0);`

## Line 150

````cpp
// How much school removes depends on how wrong the random brain started: over seeds 1
````

Before: `CHECK(report.after < report.before * 0.7f);`

## Line 151

````cpp
// to 8 it kept between 29 and 60 % of the error. The pupils all end just below always
````

Before: `CHECK(report.after < report.before * 0.7f);`

## Line 152

````cpp
// predicting zero: an enemy that wanders gives its senses little to go by.
````

Before: `CHECK(report.after < report.before * 0.7f);`

## Line 163

````cpp
// The north mover's first goal is down the factory's screen and to the right of its
````

Before: `CHECK(lessons[1].senses[evo::senses::attractor_left] < -0.5f);`

## Line 164

````cpp
// initial east-facing body in Evo's coordinates.
````

Before: `CHECK(lessons[1].senses[evo::senses::attractor_left] < -0.5f);`

## Line 215

````cpp
// At cruising speed the velocity changes very little. Beating the random pupil alone
````

Before: `CHECK(evo::mean_error(pupil, lessons) < evo::mean_error(evo::Brain{}, lessons) * 0.9f);`

## Line 216

````cpp
// could therefore reward a pupil that simply predicts zero acceleration everywhere: on
````

Before: `CHECK(evo::mean_error(pupil, lessons) < evo::mean_error(evo::Brain{}, lessons) * 0.9f);`

## Line 217

````cpp
// the floors it was taught, it must do better than that. On the unseen hall it does about
````

Before: `CHECK(evo::mean_error(pupil, lessons) < evo::mean_error(evo::Brain{}, lessons) * 0.9f);`

## Line 218

````cpp
// as well as zero (measured over seeds 1 to 8: four better, four worse), so that is not
````

Before: `CHECK(evo::mean_error(pupil, lessons) < evo::mean_error(evo::Brain{}, lessons) * 0.9f);`

## Line 219

````cpp
// asserted.
````

Before: `CHECK(evo::mean_error(pupil, lessons) < evo::mean_error(evo::Brain{}, lessons) * 0.9f);`

## Line 245

````cpp
// Corridor recovery cannot drive back: without a restart its movers stand after the first
````

Before: `const auto once = evo::school::watch_i4sim({"showcase/corridor-recovery.json", 1, 20}),`

## Line 246

````cpp
// retreat and teach nothing more.
````

Before: `const auto once = evo::school::watch_i4sim({"showcase/corridor-recovery.json", 1, 20}),`

## Line 259

````cpp
// A harder game spawns more enemies sooner, and they move otherwise.
````

Before: `CHECK(easy.size() < medium.size());`

## Line 272

````cpp
/// Whether two lists of lessons are the same, bit for bit.
````

Before: `bool same_lessons(std::span<const evo::Lesson> first, std::span<const evo::Lesson> second) {`

## Line 279

````cpp
// namespace
````

Before: `TEST_CASE(`

## Line 284

````cpp
// By default a subject is the lab's own scene alone, watched for the whole time.
````

Before: `CHECK(default_cells == 1);`

## Line 291

````cpp
// The first cell is the lab's own scene on the run's seed; in a matrix each cell takes half
````

Before: `CHECK(cells[0].scenario == "terrain");`

## Line 292

````cpp
// the time.
````

Before: `CHECK(cells[0].scenario == "terrain");`

## Line 308

````cpp
// The same seed and place give the same cells; another seed or place others.
````

Before: `const auto seeds = [](const std::vector<DemoCourse> &drawn) {`

## Line 316

````cpp
// More cells draw the same first ones.
````

Before: `const auto more = seeds(demo_cells("terrain", 0, 7, 5));`

## Line 321

````cpp
// An authored scene keeps its own agents, whatever was drawn.
````

Before: `for (const auto &cell : demo_cells("crossing", 5, 7, 3))`

## Line 347

````cpp
// Before the matrix a subject was the lab's own scene, watched longer: alone it is that,
````

Before: `const auto before = watch_demo({"crossing", 3, demo_seconds});`

## Line 348

````cpp
// and as the first cell of a matrix the start of it, lesson for lesson.
````

Before: `const auto before = watch_demo({"crossing", 3, demo_seconds});`

## Line 382

````cpp
// The sandbox starts with the agents it is given, beside those it spawns around the camera.
````

Before: `DemoCourse terrain{"terrain", 1, 1};`

## Line 409

````cpp
/// `count` lessons of one action, with senses that differ per lesson.
````

Before: `evo::Lessons uniform_lessons(std::size_t count, float forward) {`

## Line 418

````cpp
// namespace
````

Before: `namespace {`

## Line 421

````cpp
/// Whether `on` are the lessons of `off` with only encounters added, each one the slot of a
````

Before: `std::size_t only_encounters_added(const evo::Lessons &off, const evo::Lessons &on) {`

## Line 422

````cpp
/// moving object; and how many carry one.
````

Before: `std::size_t only_encounters_added(const evo::Lessons &off, const evo::Lessons &on) {`

## Line 442

````cpp
// namespace
````

Before: `TEST_CASE("the debug layers give a lesson the slot of the neighbor its teacher steered around, and "`

## Line 476

````cpp
// Beyond the sense range, a place where nothing stands, and the attractor are none.
````

Before: `CHECK_FALSE(evo::school::encounter_slot(objects, sensor, {}, neighbors[3].position, 0.5f));`

## Line 484

````cpp
// Three flocks of 16, ten lessons a second each, less the boids that stood.
````

Before: `REQUIRE(lessons.size() > 4000);`

## Line 492

````cpp
// A boid heads for nothing of its own.
````

Before: `CHECK(lesson.senses[evo::senses::attractor_forward] == 0);`

## Line 512

````cpp
// A fingerprint of the lessons' numbers, as bits: only + - * / and square roots move the
````

Before: `std::uint64_t fingerprint = 14695981039346656037ull;`

## Line 513

````cpp
// flocks, so every compiler records the same.
````

Before: `std::uint64_t fingerprint = 14695981039346656037ull;`

## Line 546

````cpp
// A subject of weight zero is never drawn, however many lessons it has.
````

Before: `const auto alone = taught({ahead}), beside = taught({ahead, back});`

## Line 550

````cpp
// Of equal weight, the ten lessons count as much as the thousand: the pupil splits the
````

Before: `auto even = back;`

## Line 551

````cpp
// difference rather than following the larger subject.
````

Before: `auto even = back;`

## Line 558

````cpp
// The error of a curriculum weighs its subjects' errors.
````

Before: `std::mt19937 random(9);`

## Line 568

````cpp
// Nothing to draw: the brain stays as it was.
````

Before: `auto untouched = brain;`

## Line 605

````cpp
// The hunter's brain comes from a stream of its own.
````

Before: `CHECK(hunted[1].brain.genome() != grazers[0].brain.genome());`

## Line 614

````cpp
// i4sim's school is the shortest of the three; the other two differ only in what they watch.
````

Before: `const std::uint32_t seed = 4;`

## Line 630

````cpp
// The recipe: a random brain from the seed's stream, taught the school's curriculum, which
````

Before: `evo::Curriculum curriculum;`

## Line 631

````cpp
// without the matrix is a subject per showcase and floor, each watched as itself.
````

Before: `evo::Curriculum curriculum;`

## Line 642

````cpp
// One cell a subject is the default, to the byte of the founder's code.
````

Before: `const auto one_cell = evo::school::grazer_founders(seed, Schools::i4sim, {}, evo::BrainKind::reflex, {1});`

## Line 648

````cpp
// The debug layers teach only a mind's attention: a reflex founder is the default to the byte.
````

Before: `const auto layered =`

## Line 667

````cpp
// Founders without school and a short course, so the case does not wait for the labs.
````

Before: `const evo::Course course{evo::Habitat::maze, 30, 10, 10};`

## Line 688

````cpp
// A class is the class evo::hold_class holds from the founders of its own seed.
````

Before: `const auto founders = evo::school::grazer_founders(7, evo::school::Schools::none);`
