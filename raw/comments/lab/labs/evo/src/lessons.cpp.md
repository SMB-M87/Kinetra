# Comments of labs/evo/src/lessons.cpp

Raw material, not published: the comments removed from `labs/evo/src/lessons.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// Refuses a Schooling whose attention weight is negative or not finite.
````

Before: `void check(const Schooling &schooling) {`

## Line 18

````cpp
/// One step of Brain::learn on `lesson` as a school takes it.
````

Before: `void learn(Brain &brain, const Lesson &lesson, const Schooling &schooling) {`

## Line 20

````cpp
// Without a weight no target is passed at all, so the step is the one before #633's.
````

Before: `const Brain::AttentionTarget attend{lesson.encounter.value_or(0), schooling.attention_weight};`

## Line 25

````cpp
// namespace
````

Before: `float mean_error(const Brain &brain, std::span<const Lesson> lessons) {`

## Line 30

````cpp
// In double: a float sum over ten thousands of lessons would drop the small errors.
````

Before: `double sum = 0;`

## Line 58

````cpp
/// The weight `subject` is drawn with: zero without lessons.
````

Before: `float drawn_weight(const Subject &subject) {`

## Line 64

````cpp
// namespace
````

Before: `float mean_error(const Brain &brain, const Curriculum &curriculum) {`

## Line 83

````cpp
// Cumulative weights, so that one uniform draw picks a subject.
````

Before: `std::vector<double> bounds;`

## Line 98

````cpp
// The first subject whose bound lies above the draw, which skips those of weight zero;
````

Before: `const auto place = std::min(`

## Line 99

````cpp
// a product that rounds up to the total falls to the last subject that is drawn.
````

Before: `const auto place = std::min(`

## Line 118

````cpp
// namespace evo
````
