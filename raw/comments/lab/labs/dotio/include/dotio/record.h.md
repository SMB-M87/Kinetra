# Comments of labs/dotio/include/dotio/record.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/record.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 9

````cpp
/// Dotio's record: the best round per difficulty, and the rule that decides when a round beats
````

Before: `namespace dotio {`

## Line 10

````cpp
/// it. Headless and without storage: the file it is kept in is Dotio's presentation
````

Before: `namespace dotio {`

## Line 11

````cpp
/// (dotio/presentation/record_file.h).
````

Before: `namespace dotio {`

## Line 14

````cpp
/// The numbers of one finished round, as Dotio's game over reports them.
````

Before: `struct RoundNumbers {`

## Line 17

````cpp
/// Simulated seconds from the round's start to the player's death.
````

Before: `float seconds_survived{};`

## Line 20

````cpp
/// The fastest bolt the player shot in the round.
````

Before: `float highest_bolt_speed{};`

## Line 24

````cpp
/// The best round of one difficulty: its numbers and the day it was played.
````

Before: `struct Record {`

## Line 29

````cpp
/// The day the round ended, `YYYY-MM-DD`.
````

Before: `std::string date;`

## Line 31

````cpp
/// Whether every field matches.
````

Before: `friend bool operator==(const Record &, const Record &) = default;`

## Line 35

````cpp
/// The record of each difficulty.
````

Before: `class RecordBook {`

## Line 38

````cpp
/// The record of `difficulty`, or nothing before a round of it counted.
````

Before: `[[nodiscard]] const std::optional<Record> &best(Difficulty difficulty) const;`

## Line 40

````cpp
/// Puts `record` as the record of `difficulty`, as loading a saved book does.
````

Before: `void set(Difficulty difficulty, std::optional<Record> record);`

## Line 43

````cpp
/// Takes `round` as the record of its difficulty when it `counts` and beats the record: a
````

Before: `bool offer(const RoundNumbers &round, bool counts, std::string date);`

## Line 44

````cpp
/// longer time survived, or the same time with more kills. The caller decides what counts
````

Before: `bool offer(const RoundNumbers &round, bool counts, std::string date);`

## Line 45

````cpp
/// (Dotio's game over: whether cheats or debug settings were on) and passes the day the
````

Before: `bool offer(const RoundNumbers &round, bool counts, std::string date);`

## Line 46

````cpp
/// round ended as `date`, because logic has no clock. Returns whether the record changed.
````

Before: `bool offer(const RoundNumbers &round, bool counts, std::string date);`

## Line 47

````cpp
/// Throws std::invalid_argument for a negative or nonfinite time or bolt speed, or negative
````

Before: `bool offer(const RoundNumbers &round, bool counts, std::string date);`

## Line 48

````cpp
/// kills.
````

Before: `bool offer(const RoundNumbers &round, bool counts, std::string date);`

## Line 51

````cpp
/// Whether every difficulty's record matches.
````

Before: `friend bool operator==(const RecordBook &, const RecordBook &) = default;`

## Line 58

````cpp
// namespace dotio
````
