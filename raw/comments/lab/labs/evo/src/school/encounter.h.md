# Comments of labs/evo/src/school/encounter.h

Raw material, not published: the comments removed from `labs/evo/src/school/encounter.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the teachers share to read a lab's debug layer AIDS into a lesson (#633).
````

Before: `#include "evo/brain.h"`

## Line 12

````cpp
/// The slot of `objects`, as sense() filled them for `sensor` within `range`, that holds the
````

Before: `std::optional<std::size_t> encounter_slot(const Objects &objects, const Sensor &sensor, SenseRange range,`

## Line 13

````cpp
/// neighbor centered at `position` with `radius`: the moving object (kin, stranger or hunter)
````

Before: `std::optional<std::size_t> encounter_slot(const Objects &objects, const Sensor &sensor, SenseRange range,`

## Line 14

````cpp
/// whose direction and nearness are those sense() gives that neighbor, within a rounding's
````

Before: `std::optional<std::size_t> encounter_slot(const Objects &objects, const Sensor &sensor, SenseRange range,`

## Line 15

````cpp
/// tolerance; the first such slot, or none when the neighbor is not among the objects.
````

Before: `std::optional<std::size_t> encounter_slot(const Objects &objects, const Sensor &sensor, SenseRange range,`

## Line 19

````cpp
// namespace evo::school
````
