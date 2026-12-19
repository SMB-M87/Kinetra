# Comments of labs/evo/include/evo/school/curricula.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/curricula.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// Cells of its matrix of variations a subject is watched in unless a run says otherwise: one,
````

Before: `inline constexpr std::size_t default_cells = 1;`

## Line 18

````cpp
/// the lab's own scene alone, until the version's measurements show that the matrix helps.
````

Before: `inline constexpr std::size_t default_cells = 1;`

## Line 20

````cpp
/// The most cells a subject is watched in.
````

Before: `inline constexpr std::size_t most_cells = 8;`

## Line 22

````cpp
/// The weight of a lesson's encounter beside its action when a mind's school reads the labs'
````

Before: `inline constexpr float encounter_weight = 0.5f;`

## Line 23

````cpp
/// debug layers (Watching::encounters, Schooling::attention_weight).
````

Before: `inline constexpr float encounter_weight = 0.5f;`

## Line 26

````cpp
/// How a school's pupils watch the labs.
````

Before: `struct Watching {`

## Line 28

````cpp
/// Cells of its matrix of variations each subject is watched in, 1 to most_cells.
````

Before: `std::size_t cells{default_cells};`

## Line 30

````cpp
/// Whether the lessons carry the encounter of the labs' debug layer AIDS (#633), which a
````

Before: `bool encounters{};`

## Line 31

````cpp
/// mind's school then teaches its attention with encounter_weight: the neighbor that Demo's
````

Before: `bool encounters{};`

## Line 32

````cpp
/// agent or i4sim's mover steered around (DemoCourse::encounters,
````

Before: `bool encounters{};`

## Line 33

````cpp
/// I4simCourse::encounters). Dotio shows none. Off by default, which leaves every lesson
````

Before: `bool encounters{};`

## Line 34

````cpp
/// and pupil as it was.
````

Before: `bool encounters{};`

## Line 36

````cpp
/// Whether Demo's curriculum holds a subject of Reynolds' flocks besides its scenarios,
````

Before: `bool boids{};`

## Line 37

````cpp
/// "boids" (watch_boids()), of weight one (#633). Off by default, which leaves every
````

Before: `bool boids{};`

## Line 38

````cpp
/// subject and pupil as it was.
````

Before: `bool boids{};`

## Line 42

````cpp
/// The factors a variation draws from, for each of its axes: lower, the lab's own, higher.
````

Before: `inline constexpr std::array<float, 3> variation_factors{0.75f, 1.f, 1.25f};`

## Line 44

````cpp
/// The agents Demo's terrain sandbox may start with in a drawn cell; the lab's own cell
````

Before: `inline constexpr std::array<int, 3> terrain_agents{0, 24, 48};`

## Line 45

````cpp
/// starts with none, as the school always did.
````

Before: `inline constexpr std::array<int, 3> terrain_agents{0, 24, 48};`

## Line 48

````cpp
/// Simulated seconds a pupil watches of a Demo scenario, a Dotio difficulty, and an i4sim
````

Before: `inline constexpr double demo_seconds = 30, dotio_seconds = 120, i4sim_seconds = 20;`

## Line 49

````cpp
/// showcase or floor, when it watches the lab's own scene alone; in a matrix of more cells it
````

Before: `inline constexpr double demo_seconds = 30, dotio_seconds = 120, i4sim_seconds = 20;`

## Line 50

````cpp
/// watches each cell for half as long.
````

Before: `inline constexpr double demo_seconds = 30, dotio_seconds = 120, i4sim_seconds = 20;`

## Line 53

````cpp
/// Seconds of each of `cells` cells of a subject whose own scene alone is watched for
````

Before: `constexpr double cell_seconds(double seconds, std::size_t cells) {`

## Line 54

````cpp
/// `seconds`: all of them for one cell, half of them each for more.
````

Before: `constexpr double cell_seconds(double seconds, std::size_t cells) {`

## Line 59

````cpp
/// The `cells` cells of Demo's `scenario`, the subject at `place` in demo_scenarios(), for the
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 60

````cpp
/// run's `seed`, each of cell_seconds(demo_seconds, cells). The first is Demo's own on `seed`; each
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 61

````cpp
/// other draws a seed of Demo's and a factor of variation_factors for its speed, separation
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 62

````cpp
/// and horizon, and for the terrain sandbox a count of terrain_agents. The draws come from a
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 63

````cpp
/// stream of their own for the lab, the seed and the place, not from the pupil's; the same
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 64

````cpp
/// arguments give the same cells, and fewer cells the first of them. Throws
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 65

````cpp
/// std::invalid_argument for no cells or more than most_cells.
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 68

````cpp
/// The cells of Dotio's `difficulty` for the run's `seed`, as demo_cells() draws them: games
````

Before: `std::vector<DotioCourse> dotio_cells(DotioDifficulty difficulty, std::uint32_t seed, std::size_t cells);`

## Line 69

````cpp
/// with a drawn seed and factors of its speed and its enemies.
````

Before: `std::vector<DotioCourse> dotio_cells(DotioDifficulty difficulty, std::uint32_t seed, std::size_t cells);`

## Line 71

````cpp
/// The cells of i4sim's `blueprint`, the subject at `place` in i4sim_showcases() followed
````

Before: `std::vector<I4simCourse> i4sim_cells(std::string_view blueprint, std::size_t place, std::uint32_t seed,`

## Line 72

````cpp
/// by i4sim_floors(), for the run's `seed`, as demo_cells() draws them: with a drawn seed and
````

Before: `std::vector<I4simCourse> i4sim_cells(std::string_view blueprint, std::size_t place, std::uint32_t seed,`

## Line 73

````cpp
/// a factor of the movers' speed.
````

Before: `std::vector<I4simCourse> i4sim_cells(std::string_view blueprint, std::size_t place, std::uint32_t seed,`

## Line 77

````cpp
/// The lab's curriculum at Demo: a subject per scenario of demo_scenarios(), of weight one,
````

Before: `Curriculum demo_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 78

````cpp
/// whose lessons are those of its Watching::cells demo_cells() one after another
````

Before: `Curriculum demo_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 79

````cpp
/// (watch_demo), with their encounters when Watching::encounters asks for them. With one
````

Before: `Curriculum demo_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 80

````cpp
/// cell, each scenario is watched as itself for demo_seconds. With Watching::boids, a last
````

Before: `Curriculum demo_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 81

````cpp
/// subject "boids" of weight one: a scene of flocks on `seed` (watch_boids()) for
````

Before: `Curriculum demo_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 82

````cpp
/// demo_seconds, whatever the cells, without encounters, which flocks do not show.
````

Before: `Curriculum demo_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 85

````cpp
/// The lab's curriculum at Dotio: a subject per difficulty, easy, medium and hard, of weight
````

Before: `Curriculum dotio_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 86

````cpp
/// one, whose lessons are those of its Watching::cells dotio_cells() (watch_dotio), never
````

Before: `Curriculum dotio_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 87

````cpp
/// with an encounter.
````

Before: `Curriculum dotio_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 90

````cpp
/// The lab's curriculum at i4sim: a subject per showcase of i4sim_showcases() and per floor
````

Before: `Curriculum i4sim_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 91

````cpp
/// of i4sim_floors(), of weight one, whose lessons are those of its Watching::cells
````

Before: `Curriculum i4sim_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 92

````cpp
/// i4sim_cells() (watch_i4sim), with their encounters as demo_curriculum() has them. Throws as watch_i4sim()
````

Before: `Curriculum i4sim_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 93

````cpp
/// does when the bundled blueprints are not beside the program.
````

Before: `Curriculum i4sim_curriculum(std::uint32_t seed, const Watching &watching = {}, SenseRange range = {});`

## Line 96

````cpp
// namespace evo::school
````
