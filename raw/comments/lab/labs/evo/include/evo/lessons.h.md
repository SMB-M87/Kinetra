# Comments of labs/evo/include/evo/lessons.h

Raw material, not published: the comments removed from `labs/evo/include/evo/lessons.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 14

````cpp
/// One observed decision of a teacher: what it perceived and what it then did, in the terms
````

Before: `struct Lesson {`

## Line 15

````cpp
/// of a creature of this lab (evo::senses, Action), and the objects near it that a mind
````

Before: `struct Lesson {`

## Line 16

````cpp
/// attends to (evo::objects), which a reflex brain ignores.
````

Before: `struct Lesson {`

## Line 21

````cpp
/// The slot of `objects` that holds the neighbor the teacher's steering answered, as the
````

Before: `std::optional<std::size_t> encounter{};`

## Line 22

````cpp
/// lab's debug layer AIDS shows it (its encounter), when a course records it and that
````

Before: `std::optional<std::size_t> encounter{};`

## Line 23

````cpp
/// neighbor is among the objects (#633); a mind's school may teach its attention to it
````

Before: `std::optional<std::size_t> encounter{};`

## Line 24

````cpp
/// (Schooling::attention_weight).
````

Before: `std::optional<std::size_t> encounter{};`

## Line 28

````cpp
/// The lessons of a school, in the order they were recorded.
````

Before: `using Lessons = std::vector<Lesson>;`

## Line 31

````cpp
/// The lessons of one course of a school, such as one scenario of a lab, and its weight: the
````

Before: `struct Subject {`

## Line 32

````cpp
/// share of a school's draws it gets against the other subjects, whatever its number of
````

Before: `struct Subject {`

## Line 33

````cpp
/// lessons, so a course with many lessons does not drown the others.
````

Before: `struct Subject {`

## Line 35

````cpp
/// The course, for a report: the lab's name of its scenario or blueprint.
````

Before: `std::string name;`

## Line 38

````cpp
/// Finite and not negative; a subject of weight zero, or without lessons, is never drawn.
````

Before: `float weight{1};`

## Line 42

````cpp
/// The subjects of a school.
````

Before: `using Curriculum = std::vector<Subject>;`

## Line 45

````cpp
/// How a brain is taught.
````

Before: `struct Schooling {`

## Line 47

````cpp
/// Lessons a brain is shown in all, each drawn at random from the school's lessons.
````

Before: `std::size_t steps{60000};`

## Line 49

````cpp
/// Step of the gradient descent (Brain::learn).
````

Before: `float rate{0.05f};`

## Line 51

````cpp
/// Scale of the random weights a pupil starts with.
````

Before: `float initial_scale{0.3f};`

## Line 53

````cpp
/// The weight of a lesson's encounter as a second target of a mind's attention
````

Before: `float attention_weight{0};`

## Line 54

````cpp
/// (Brain::AttentionTarget); zero, the default, teaches none, and a lesson without an
````

Before: `float attention_weight{0};`

## Line 55

````cpp
/// encounter none either. Finite and not negative.
````

Before: `float attention_weight{0};`

## Line 59

````cpp
/// What a school did to a brain: its mean squared error over all lessons before and after.
````

Before: `struct SchoolReport {`

## Line 64

````cpp
/// The mean of the squared error of `brain` over `lessons`, summed over both outputs; zero
````

Before: `float mean_error(const Brain &brain, std::span<const Lesson> lessons);`

## Line 65

````cpp
/// for no lessons.
````

Before: `float mean_error(const Brain &brain, std::span<const Lesson> lessons);`

## Line 68

````cpp
/// The error of `brain` over `curriculum`: the mean_error() of each subject with lessons,
````

Before: `float mean_error(const Brain &brain, const Curriculum &curriculum);`

## Line 69

````cpp
/// weighted by its weight; zero when no subject has lessons and weight. Throws
````

Before: `float mean_error(const Brain &brain, const Curriculum &curriculum);`

## Line 70

````cpp
/// std::invalid_argument for a negative or non-finite weight.
````

Before: `float mean_error(const Brain &brain, const Curriculum &curriculum);`

## Line 73

````cpp
/// Teaches `brain` to imitate `lessons`: `schooling.steps` times one lesson, drawn with one
````

Before: `SchoolReport teach(Brain &brain, std::span<const Lesson> lessons, const Schooling &schooling,`

## Line 74

````cpp
/// draw of `random`, and one step of Brain::learn; a mind from rest, with its attention taught
````

Before: `SchoolReport teach(Brain &brain, std::span<const Lesson> lessons, const Schooling &schooling,`

## Line 75

````cpp
/// (Brain::Teaching::school), and with a positive Schooling::attention_weight toward each
````

Before: `SchoolReport teach(Brain &brain, std::span<const Lesson> lessons, const Schooling &schooling,`

## Line 76

````cpp
/// lesson's encounter. The same brain, lessons and generator state give the same
````

Before: `SchoolReport teach(Brain &brain, std::span<const Lesson> lessons, const Schooling &schooling,`

## Line 77

````cpp
/// graduate. Changes nothing for no lessons. Throws std::invalid_argument for a negative or
````

Before: `SchoolReport teach(Brain &brain, std::span<const Lesson> lessons, const Schooling &schooling,`

## Line 78

````cpp
/// non-finite Schooling::attention_weight.
````

Before: `SchoolReport teach(Brain &brain, std::span<const Lesson> lessons, const Schooling &schooling,`

## Line 82

````cpp
/// Teaches `brain` the subjects of `curriculum` as teach() teaches lessons, but each step
````

Before: `SchoolReport teach(Brain &brain, const Curriculum &curriculum, const Schooling &schooling,`

## Line 83

````cpp
/// first draws a subject by its weight, with one draw of `random`, and then one of its
````

Before: `SchoolReport teach(Brain &brain, const Curriculum &curriculum, const Schooling &schooling,`

## Line 84

````cpp
/// lessons, with another. The report is mean_error() over the curriculum. Changes nothing when
````

Before: `SchoolReport teach(Brain &brain, const Curriculum &curriculum, const Schooling &schooling,`

## Line 85

````cpp
/// no subject has lessons and weight. Throws std::invalid_argument for a negative or
````

Before: `SchoolReport teach(Brain &brain, const Curriculum &curriculum, const Schooling &schooling,`

## Line 86

````cpp
/// non-finite weight, of a subject or Schooling::attention_weight.
````

Before: `SchoolReport teach(Brain &brain, const Curriculum &curriculum, const Schooling &schooling,`

## Line 90

````cpp
/// The lessons of all subjects of `curriculum` together.
````

Before: `std::size_t lesson_count(const Curriculum &curriculum);`

## Line 93

````cpp
// namespace evo
````
