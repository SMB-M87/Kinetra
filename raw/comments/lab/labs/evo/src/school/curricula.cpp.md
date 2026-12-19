# Comments of labs/evo/src/school/curricula.cpp

Raw material, not published: the comments removed from `labs/evo/src/school/curricula.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// The labs, as their cell streams tell them apart.
````

Before: `enum class Lab : std::uint32_t { demo, dotio, i4sim };`

## Line 15

````cpp
/// The stream that draws the cells of the subject at `place` of `lab` for the run's `seed`:
````

Before: `std::mt19937 cell_stream(Lab lab, std::uint32_t seed, std::size_t place) {`

## Line 16

````cpp
/// apart from the pupil's stream, which is seeded with `seed` alone.
````

Before: `std::mt19937 cell_stream(Lab lab, std::uint32_t seed, std::size_t place) {`

## Line 22

````cpp
/// Refuses a count of cells out of range.
````

Before: `void check_cells(std::size_t cells) {`

## Line 28

````cpp
/// A factor of variation_factors, from one draw.
````

Before: `float factor(std::mt19937 &stream) {`

## Line 34

````cpp
/// The lessons of `cells` one after another, each watched by `watch`.
````

Before: `template <typename Cell, typename Watch> Lessons pooled(const std::vector<Cell> &cells, Watch watch) {`

## Line 43

````cpp
// namespace
````

Before: `std::vector<DemoCourse> demo_cells(std::string_view scenario, std::size_t place, std::uint32_t seed,`

## Line 56

````cpp
// Drawn for every scenario, so the draws do not depend on which it is.
````

Before: `const auto agents = terrain_agents[static_cast<std::size_t>(`

## Line 135

````cpp
// namespace evo::school
````
