# Comments of src/simulation/passing.cpp

Raw material, not published: the comments removed from `src/simulation/passing.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Headings at or below this cosine count as oncoming.
````

Before: `constexpr float oncoming_cosine = -0.8f;`

## Line 11

````cpp
/// A neighbor traveling against the lane faster than this share of the speed limit blocks it.
````

Before: `constexpr float oncoming_speed_fraction = 0.25f;`

## Line 21

````cpp
// namespace
````

Before: `std::optional<float> passing_conflict_time(const PassingApproach &first, const PassingApproach &second,`

## Line 51

````cpp
// The lane changes stay longitudinally separated even if one participant arrives first.
````

Before: `if (separation < 2 * along + margins.formation_room)`

## Line 71

````cpp
// Leave room after the exit to resume the original trip.
````

Before: `if (dot(first.destination - lanes[0].exit, axis) >= margins.gap &&`

## Line 98

````cpp
// Include enough room to stop before a predicted conflict.
````

Before: `float reach = prediction.speed * float(prediction.horizon) +`

## Line 126

````cpp
// The first leg often runs sideways. Judge traffic along the lane's entry-to-exit axis.
````

Before: `if (dot(neighbor.position - position_, axis_) <= 0)`

## Line 153

````cpp
// namespace kinetra
````
