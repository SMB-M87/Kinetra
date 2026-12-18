# Comments of labs/evo/include/evo/graduates.h

Raw material, not published: the comments removed from `labs/evo/include/evo/graduates.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// A habitat as a school. A class is a run of the habitat on one seed, founded as every
````

Before: `#include "evo/brain.h"`

## Line 3

````cpp
// habitat is, and its graduate is the grazer that had the most children there. The exam sets
````

Before: `#include "evo/brain.h"`

## Line 4

````cpp
// a graduate against the pupil its line began as, and a school's record keeps the graduates
````

Before: `#include "evo/brain.h"`

## Line 5

````cpp
// with their exams as a text file, so a release carries them and a report can name them.
````

Before: `#include "evo/brain.h"`

## Line 19

````cpp
/// How a habitat's school is held. The defaults are the lab's own schools.
````

Before: `struct Course {`

## Line 21

````cpp
/// The habitat a class lives in, with the default WorldSettings otherwise.
````

Before: `Habitat habitat{Habitat::maze};`

## Line 23

````cpp
/// Simulated seconds a class lives before its graduate is taken.
````

Before: `std::uint64_t class_seconds{900};`

## Line 25

````cpp
/// Simulated seconds of each duel of the exam, and of each of its foraging trials.
````

Before: `std::uint64_t duel_seconds{600}, forage_seconds{60};`

## Line 29

````cpp
/// Seeds of an exam: each has a duel both ways round, and a foraging trial for the graduate
````

Before: `inline constexpr std::array<std::uint32_t, 3> exam_seeds{101, 102, 103};`

## Line 30

````cpp
/// and one for its pupil.
````

Before: `inline constexpr std::array<std::uint32_t, 3> exam_seeds{101, 102, 103};`

## Line 32

````cpp
/// Duels of one exam.
````

Before: `inline constexpr std::uint32_t exam_duels = 2 * static_cast<std::uint32_t>(exam_seeds.size());`

## Line 35

````cpp
/// A graduate of a habitat's school, and how it did in its exam.
````

Before: `struct Graduate {`

## Line 37

````cpp
/// Seed of its class.
````

Before: `std::uint32_t seed{};`

## Line 39

````cpp
/// The tribe its line carried in the class: that of the founder it descends from, such as
````

Before: `std::uint8_t tribe{};`

## Line 40

````cpp
/// the lab's school that founder went to.
````

Before: `std::uint8_t tribe{};`

## Line 42

````cpp
/// Births between that founder and the graduate, and the children it had in its class.
````

Before: `std::uint32_t generation{}, children{};`

## Line 44

````cpp
/// Its brain as its creature code holds it (evo/code.h), which is what the exam examined
````

Before: `Brain brain;`

## Line 45

````cpp
/// and what a record keeps.
````

Before: `Brain brain;`

## Line 47

````cpp
/// The exam's duels against its pupil that it won, that ended level and that it lost;
````

Before: `std::uint32_t won{}, level{}, lost{};`

## Line 48

````cpp
/// together exam_duels once examined.
````

Before: `std::uint32_t won{}, level{}, lost{};`

## Line 50

````cpp
/// Pieces of food its copies ate in the exam's foraging trials, and its pupil's copies in
````

Before: `std::uint64_t eaten{}, pupil_eaten{};`

## Line 51

````cpp
/// the same trials.
````

Before: `std::uint64_t eaten{}, pupil_eaten{};`

## Line 55

````cpp
/// The graduate of the class `world` is, for the class of `seed`: its living grazer with the
````

Before: `std::optional<Graduate> graduate_of(const World &world, std::uint32_t seed);`

## Line 56

````cpp
/// most children, the oldest of equals, not yet examined. Nothing when no grazer lives.
````

Before: `std::optional<Graduate> graduate_of(const World &world, std::uint32_t seed);`

## Line 59

````cpp
/// Examines `graduate` against `pupil`, the brain its line began as, both as their codes hold
````

Before: `void examine(Graduate &graduate, const Brain &pupil, const Course &course);`

## Line 60

````cpp
/// them: on each of exam_seeds a duel both ways round in `course.habitat` for
````

Before: `void examine(Graduate &graduate, const Brain &pupil, const Course &course);`

## Line 61

````cpp
/// `course.duel_seconds`, and a foraging trial for each of the two (evo/trials.h). Fills the
````

Before: `void examine(Graduate &graduate, const Brain &pupil, const Course &course);`

## Line 62

````cpp
/// graduate's `won`, `level`, `lost`, `eaten` and `pupil_eaten`.
````

Before: `void examine(Graduate &graduate, const Brain &pupil, const Course &course);`

## Line 65

````cpp
/// Holds the class of `seed`: a world of `course.habitat` on that seed, founded by `founders`
````

Before: `std::optional<Graduate> hold_class(const Course &course, std::uint32_t seed,`

## Line 66

````cpp
/// as a habitat of the lab is, lives for `course.class_seconds`, and its graduate is examined
````

Before: `std::optional<Graduate> hold_class(const Course &course, std::uint32_t seed,`

## Line 67

````cpp
/// against the founder whose tribe it carries. Nothing when no grazer lives at the end.
````

Before: `std::optional<Graduate> hold_class(const Course &course, std::uint32_t seed,`

## Line 68

````cpp
/// Throws as World does for founders it cannot start from.
````

Before: `std::optional<Graduate> hold_class(const Course &course, std::uint32_t seed,`

## Line 72

````cpp
/// What a habitat's school came to: how it was held, and its graduates in the order of their
````

Before: `struct SchoolRecord {`

## Line 73

````cpp
/// classes.
````

Before: `struct SchoolRecord {`

## Line 79

````cpp
/// Writes `record` as text: a header with the course, then a line per graduate with its
````

Before: `void write(std::ostream &out, const SchoolRecord &record);`

## Line 80

````cpp
/// class, its line of descent, its exam and its creature code.
````

Before: `void write(std::ostream &out, const SchoolRecord &record);`

## Line 82

````cpp
/// Reads what write() wrote. Throws std::runtime_error that says what is wrong for anything
````

Before: `SchoolRecord read_school(std::istream &in);`

## Line 83

````cpp
/// else: another format or version, an unknown habitat, a missing or malformed line, a number
````

Before: `SchoolRecord read_school(std::istream &in);`

## Line 84

````cpp
/// out of range, or a code that evo::decode refuses or that is no grazer's.
````

Before: `SchoolRecord read_school(std::istream &in);`

## Line 87

````cpp
/// The schools of this release: the records of labs/evo/schools, one per habitat in the order
````

Before: `const std::vector<SchoolRecord> &stored_schools();`

## Line 88

````cpp
/// of evo::habitats, as they were compiled into the program. They were held with
````

Before: `const std::vector<SchoolRecord> &stored_schools();`

## Line 89

````cpp
/// `kinetra_evo --hold-school` under the rules of the release they were stored in. Throws as
````

Before: `const std::vector<SchoolRecord> &stored_schools();`

## Line 90

````cpp
/// read_school() does when a stored record is damaged.
````

Before: `const std::vector<SchoolRecord> &stored_schools();`

## Line 92

````cpp
/// The stored school of `habitat`. Throws std::invalid_argument for a habitat without one.
````

Before: `const SchoolRecord &stored_school(Habitat habitat);`

## Line 95

````cpp
/// The seed of the open world of a release. The world is one world: the same for everyone who
````

Before: `inline constexpr std::uint32_t open_world_seed = 4;`

## Line 96

````cpp
/// opens a release, and the same place in every release after it.
````

Before: `inline constexpr std::uint32_t open_world_seed = 4;`

## Line 99

````cpp
/// The founders of a world of graduates: every graduate of `schools` as a grazer's founder
````

Before: `std::vector<Founder> graduate_founders(std::span<const SchoolRecord> schools);`

## Line 100

````cpp
/// whose tribe is the place of its school in `schools`; for stored_schools() that is the
````

Before: `std::vector<Founder> graduate_founders(std::span<const SchoolRecord> schools);`

## Line 101

````cpp
/// place of the school's habitat in evo::habitats. They come class by class, a graduate of
````

Before: `std::vector<Founder> graduate_founders(std::span<const SchoolRecord> schools);`

## Line 102

````cpp
/// each school in turn, so a world, which makes its creatures from its founders in turn,
````

Before: `std::vector<Founder> graduate_founders(std::span<const SchoolRecord> schools);`

## Line 103

````cpp
/// gives every school as many when its creatures are a multiple of the schools. Throws
````

Before: `std::vector<Founder> graduate_founders(std::span<const SchoolRecord> schools);`

## Line 104

````cpp
/// std::invalid_argument for more schools than a tribe can number.
````

Before: `std::vector<Founder> graduate_founders(std::span<const SchoolRecord> schools);`

## Line 107

````cpp
/// What the exams of a school's graduates come to together.
````

Before: `struct ExamTotals {`

## Line 111

````cpp
/// The duels the graduates took.
````

Before: `std::uint64_t duels() const { return won + level + lost; }`

## Line 116

````cpp
// namespace evo
````
