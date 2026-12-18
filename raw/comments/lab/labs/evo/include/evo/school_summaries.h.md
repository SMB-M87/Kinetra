# Comments of labs/evo/include/evo/school_summaries.h

Raw material, not published: the comments removed from `labs/evo/include/evo/school_summaries.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 8

````cpp
/// What one of Evo's schools taught and what came of it, as the launcher's LEARN page shows
````

Before: `struct SchoolSummary {`

## Line 9

````cpp
/// it beside its list.
````

Before: `struct SchoolSummary {`

## Line 11

````cpp
/// The row's label, such as "LAB: DEMO" or "HABITAT: MAZE".
````

Before: `std::string name;`

## Line 13

````cpp
/// The report: what was learned there, its measurement, and the tribe that came from it,
````

Before: `std::string text;`

## Line 14

````cpp
/// in paragraphs of a few short sentences.
````

Before: `std::string text;`

## Line 18

````cpp
/// The reports of Evo's schools: the three labs' schools, which a habitat's founders go to, and
````

Before: `std::vector<SchoolSummary> school_summaries();`

## Line 19

````cpp
/// then the four habitats' schools of the release, whose graduates found the open world. The
````

Before: `std::vector<SchoolSummary> school_summaries();`

## Line 20

````cpp
/// labs' reports carry the measurements of findings.md; the habitats' are counted from the
````

Before: `std::vector<SchoolSummary> school_summaries();`

## Line 21

````cpp
/// stored schools (stored_schools()), so they follow the records.
````

Before: `std::vector<SchoolSummary> school_summaries();`

## Line 24

````cpp
// namespace evo
````
