# Comments of labs/evo/include/evo/school/habitat_school.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school/habitat_school.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// Classes of a habitat's school unless its program says otherwise, on seeds 1 to 8: the
````

Before: `inline constexpr int default_classes = 8;`

## Line 12

````cpp
/// seeds the lab's measurements use.
````

Before: `inline constexpr int default_classes = 8;`

## Line 15

````cpp
/// Called after each class with its seed and its graduate, examined, or nothing when the
````

Before: `using ClassHeld = std::function<void(std::uint32_t seed, const std::optional<Graduate> &graduate)>;`

## Line 16

````cpp
/// class ended without a living grazer.
````

Before: `using ClassHeld = std::function<void(std::uint32_t seed, const std::optional<Graduate> &graduate)>;`

## Line 19

````cpp
/// Holds the school of `course.habitat`: a class (evo::hold_class) for each of `classes`
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 20

````cpp
/// seeds from `first_seed` on, each founded by the pupils of the labs' schools of its own
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 21

````cpp
/// seed (grazer_founders with `schools`), so every class starts where a habitat of that seed
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 22

````cpp
/// starts; its pupils watch the labs as `watching` asks (grazer_founders()). The record holds the graduates
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 23

````cpp
/// in the order of their classes; a class without one is left out. The same course, seeds and schools give
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 24

````cpp
/// the same record. Takes a few seconds a class in a Release build. Throws std::invalid_argument for fewer
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 25

````cpp
/// than one class, and as grazer_founders() does.
````

Before: `SchoolRecord hold_school(const Course &course, std::uint32_t first_seed = 1, int classes = default_classes,`

## Line 30

````cpp
// namespace evo::school
````
