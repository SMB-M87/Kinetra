# Comments of labs/evo/include/evo/school/founders.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/founders.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Which schools the grazers' founders of a run go to: one of them, all three, or none.
````

Before: `enum class Schools { none, demo, dotio, i4sim, all };`

## Line 19

````cpp
/// The school a run's hunter founder goes to, or `random` for a brain without school.
````

Before: `enum class HunterSchool { random, demo, dotio, i4sim };`

## Line 22

````cpp
/// Hunters a meadow with hunters starts with unless its program says otherwise.
````

Before: `inline constexpr int default_hunters = 8;`

## Line 25

````cpp
/// One pupil's school, for a program that reports it.
````

Before: `struct Graduation {`

## Line 27

````cpp
/// The lab it watched: "Demo", "Dotio" or "i4sim".
````

Before: `std::string_view school;`

## Line 29

````cpp
/// Whether the pupil founds the hunters.
````

Before: `bool hunter{};`

## Line 31

````cpp
/// Lessons the school gave.
````

Before: `std::size_t lessons{};`

## Line 33

````cpp
/// The pupil's error over them before and after.
````

Before: `SchoolReport report;`

## Line 37

````cpp
/// Called once per pupil, in the order the pupils leave school.
````

Before: `using Graduated = std::function<void(const Graduation &)>;`

## Line 40

````cpp
/// The grazers' founders of a run for `seed`: a pupil per school of `schools`, each the
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 41

````cpp
/// founder of its school's tribe (demo_tribe, dotio_tribe, i4sim_tribe), in that order; for
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 42

````cpp
/// Schools::none one random brain of tribe 0. A pupil is a random brain taught the curriculum
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 43

````cpp
/// of its school (evo/school/curricula.h) with the default Schooling: demo_curriculum(),
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 44

````cpp
/// dotio_curriculum() or i4sim_curriculum(), each with `seed` and as `watching` asks (by
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 45

````cpp
/// default one cell a subject, the labs' own scenes alone, without the matrix and without the
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 46

````cpp
/// labs' debug layers); a pupil of Watching::encounters is taught with encounter_weight as its
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 47

````cpp
/// Schooling::attention_weight. The same seed and schools give
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 48

````cpp
/// the same founders. The schools take seconds in a Release build and a minute or more in a
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 49

````cpp
/// Debug build. Throws as the schools do, for
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 50

````cpp
/// i4sim when its bundled blueprints are not beside the program. A pupil is a brain of `kind`
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 51

````cpp
/// (Brain::random()): a school of minds teaches their attention too, from the teachers' own
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 52

````cpp
/// objects (Lesson::objects); a random founder is a reflex brain, which a world of minds
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 53

````cpp
/// converts.
````

Before: `std::vector<Founder> grazer_founders(std::uint32_t seed, Schools schools, const Graduated &graduated = {},`

## Line 57

````cpp
/// The hunters' founder of a run for `seed`: a pupil of `school` in that school's tribe, or
````

Before: `Founder hunter_founder(std::uint32_t seed, HunterSchool school, const Graduated &graduated = {},`

## Line 58

````cpp
/// for HunterSchool::random a random brain of tribe 0. It draws from a stream of its own, so
````

Before: `Founder hunter_founder(std::uint32_t seed, HunterSchool school, const Graduated &graduated = {},`

## Line 59

````cpp
/// hunters change no grazer founder of the same seed. Throws as grazer_founders() does.
````

Before: `Founder hunter_founder(std::uint32_t seed, HunterSchool school, const Graduated &graduated = {},`

## Line 63

````cpp
/// What a meadow of `kinetra_evo` starts from: grazer_founders(), and with `hunters` the
````

Before: `std::vector<Founder> founders(std::uint32_t seed, Schools schools, std::optional<HunterSchool> hunters,`

## Line 64

````cpp
/// hunter_founder() after them.
````

Before: `std::vector<Founder> founders(std::uint32_t seed, Schools schools, std::optional<HunterSchool> hunters,`

## Line 69

````cpp
// namespace evo::school
````
