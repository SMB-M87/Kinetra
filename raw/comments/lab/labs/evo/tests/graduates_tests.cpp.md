# Comments of labs/evo/tests/graduates_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/graduates_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
/// `brain` as a grazer's creature code holds it.
````

Before: `evo::Brain coded(const evo::Brain &brain) {`

## Line 27

````cpp
/// A short course in the maze: classes of a minute, duels of a quarter of one, foraging for ten
````

Before: `evo::Course short_course() {`

## Line 28

````cpp
/// seconds. A quarter of a minute is long enough for a walker to have children a sitter has not.
````

Before: `evo::Course short_course() {`

## Line 33

````cpp
/// A record of two graduates with random brains and exams made up for the test.
````

Before: `evo::SchoolRecord sample_record() {`

## Line 49

````cpp
/// `text` with its first `from` replaced by `to`.
````

Before: `std::string changed(std::string text, const std::string &from, const std::string &to) {`

## Line 82

````cpp
// namespace
````

Before: `TEST_CASE("the graduate of a class is its living grazer with the most children, as its code holds it") {`

## Line 85

````cpp
// Walkers among food: within a minute several have had children.
````

Before: `auto settings = evo::testing::bare(12, 0);`

## Line 101

````cpp
// The oldest of equals: the first in the world's order with that many children.
````

Before: `const auto first = std::ranges::find(world.creatures(), most->children, &evo::Creature::children);`

## Line 105

````cpp
// Not examined yet.
````

Before: `CHECK(graduate->won + graduate->level + graduate->lost == 0);`

## Line 127

````cpp
// The trials are the foraging trials of the exam's seeds, for each of the two.
````

Before: `std::uint64_t walked = 0, sat = 0;`

## Line 136

````cpp
// A graduate that sits loses every duel to a pupil that walks, and an exam taken again
````

Before: `evo::examine(walker, evo::testing::chaser(), course);`

## Line 137

````cpp
// counts from zero: nothing of the walker's is left in it.
````

Before: `evo::examine(walker, evo::testing::chaser(), course);`

## Line 151

````cpp
// Two lines: walkers as tribe 3 and sitters as tribe 5, which starve within the minute.
````

Before: `const std::vector<evo::Founder> founders{{evo::testing::chaser(), 3}, {evo::Brain(), 5}};`

## Line 159

````cpp
// Its pupil is the founder of tribe 3: the walker's trials, not the sitter's.
````

Before: `std::uint64_t pupil = 0;`

## Line 165

````cpp
// The same class again gives the same graduate.
````

Before: `const auto again = evo::hold_class(course, 4, founders);`

## Line 180

````cpp
// What was read writes the same text again.
````

Before: `std::istringstream second(text);`

## Line 183

````cpp
// A checkout on Windows may end its lines with a carriage return too.
````

Before: `std::string windows;`

## Line 189

````cpp
// A school without a graduate is a record too.
````

Before: `std::istringstream empty("evo-school 1\nhabitat maze\nclass-seconds 1\nduel-seconds 1\n"`

## Line 215

````cpp
// A hunter's code is a creature, and no graduate.
````

Before: `std::mt19937 random(8);`

## Line 236

````cpp
// A new habitat brings a school with it: one per habitat, in the habitats' order.
````

Before: `REQUIRE(schools.size() == evo::habitats.size());`

## Line 243

````cpp
// Held as the program holds a school unless told otherwise.
````

Before: `CHECK(school.course.class_seconds == evo::Course{}.class_seconds);`

## Line 255

````cpp
// What the release says of its schools: the graduates outlive the pupils they began as.
````

Before: `const auto totals = evo::exam_totals(school);`

## Line 260

````cpp
// The same schools every time they are asked for.
````

Before: `CHECK(&evo::stored_schools() == &schools);`

## Line 262

````cpp
// Held before bodies had genes (#650), each reads as held and is written as it was stored:
````

Before: `for (std::size_t place = 0; place < schools.size(); ++place) {`

## Line 263

````cpp
// its graduates' codes are still EVO1, of today's body.
````

Before: `for (std::size_t place = 0; place < schools.size(); ++place) {`

## Line 280

````cpp
// The first class of each school, then the second of the school that has one.
````

Before: `REQUIRE(founders.size() == 3);`

## Line 296

````cpp
// The release's schools found a world in which every school has as many creatures.
````

Before: `const auto release = evo::graduate_founders(evo::stored_schools());`

## Line 307

````cpp
/// Lines `text` takes in the launcher's text panel: 41 columns, wrapped at a space where one is,
````

Before: `std::size_t panel_lines(std::string_view text) {`

## Line 308

````cpp
/// a line break starting a new line, as kinetra's LaunchMenu wraps it.
````

Before: `std::size_t panel_lines(std::string_view text) {`

## Line 329

````cpp
// namespace
````

Before: `TEST_CASE("the schools' reports name the labs' schools, then the habitats', and fit the launcher's panel") {`
