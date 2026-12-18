# Comments of labs/evo/include/evo/observatory.h

Raw material, not published: the comments removed from `labs/evo/include/evo/observatory.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
/// Simulated seconds between two observations of the tribes and camps.
````

Before: `inline constexpr double observation_seconds = 60;`

## Line 20

````cpp
/// The side, in world units, of the square cells a tribe's territory is counted in.
````

Before: `inline constexpr float territory_cell = 8;`

## Line 22

````cpp
/// The version of the files an Observatory writes; raised when a field changes meaning or goes.
````

Before: `inline constexpr int observatory_format = 1;`

## Line 25

````cpp
/// Writes what happens in a world to a directory as lines of JSON, to analyse after the run
````

Before: `class Observatory {`

## Line 26

````cpp
/// ([issue 634](https://github.com/SMB-M87/Kinetra-Lab/issues/634)):
````

Before: `class Observatory {`

## Line 27

````cpp
///
````

Before: `class Observatory {`

## Line 28

````cpp
/// - `run.json`: the world's seed, habitat, rules that matter to a reader, and the names of
````

Before: `class Observatory {`

## Line 29

````cpp
///   its tribes.
````

Before: `class Observatory {`

## Line 30

````cpp
/// - `tribes.jsonl`: every observation_seconds, a line per tribe and role that has lived: how
````

Before: `class Observatory {`

## Line 31

````cpp
///   many live, the births, founders that walked in and deaths by cause since the last line,
````

Before: `class Observatory {`

## Line 32

````cpp
///   their mean energy, generation and mutation factors, the grazers that know each craft, their diligence,
````

Before: `class Observatory {`

## Line 33

````cpp
///   their territory, and the tribe's camps and fires.
````

Before: `class Observatory {`

## Line 34

````cpp
/// - `camps.jsonl`: at the same moments, a line per camp: where it stands and what it has.
````

Before: `class Observatory {`

## Line 35

````cpp
/// - `events.jsonl`: the chronicle, a line per event as it happens.
````

Before: `class Observatory {`

## Line 36

````cpp
/// - `lineage.jsonl`: a line per creature that is born, walks in or dies, and at the start one
````

Before: `class Observatory {`

## Line 37

````cpp
///   per creature alive; with ids and parents, so a line of descent can be walked back.
````

Before: `class Observatory {`

## Line 38

````cpp
/// - `ledger.jsonl`, only under Ecology::flow (#653): at each observation of the tribes, a line
````

Before: `class Observatory {`

## Line 39

````cpp
///   with the star, the stocks of energy (plants, fruit, litter, grazers, hunters) and of
````

Before: `class Observatory {`

## Line 40

````cpp
///   grains, the flows since the line before (Flows) and the trophic efficiency of each level,
````

Before: `class Observatory {`

## Line 41

````cpp
///   null where the level below took in nothing. `run.json` then names the ecology; a world of
````

Before: `class Observatory {`

## Line 42

````cpp
///   pieces writes neither.
````

Before: `class Observatory {`

## Line 43

````cpp
///
````

Before: `class Observatory {`

## Line 44

````cpp
/// It only reads the world: a world observed is the same world as one that is not. Floats are
````

Before: `class Observatory {`

## Line 45

````cpp
/// written as the shortest digits that read back as the same float, so two runs of the same
````

Before: `class Observatory {`

## Line 46

````cpp
/// world give the same files on every platform.
````

Before: `class Observatory {`

## Line 49

````cpp
/// Opens `directory`, made if missing, and writes `run.json` and the living of `world` as
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 50

````cpp
/// it stands. `tribes` names the tribes by number, as the census does; a tribe past its
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 51

````cpp
/// end is named by its number. Throws std::runtime_error when a file cannot be written.
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 52

````cpp
///
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 53

````cpp
/// With a `log` (the run's, which outlives the observatory), every event of the chronicle
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 54

````cpp
/// also goes there as `evo.observatory` at info, its kind as the message and its tribe, school
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 55

````cpp
/// and craft as fields, and every observation at debug; the files stay as they are.
````

Before: `Observatory(const std::filesystem::path &directory, const World &world,`

## Line 59

````cpp
/// Records what the last tick of `world` did; observes the tribes and camps once
````

Before: `void observe(const World &world);`

## Line 60

````cpp
/// observation_seconds have passed since the last observation. Call it after every tick.
````

Before: `void observe(const World &world);`

## Line 62

````cpp
/// Observes the tribes and camps as they stand, unless that was just done, and flushes
````

Before: `void close(const World &world);`

## Line 63

````cpp
/// the files. Throws std::runtime_error when a file could not be written.
````

Before: `void close(const World &world);`

## Line 66

````cpp
/// The observations of the tribes and camps written so far.
````

Before: `std::uint64_t observations() const { return observations_; }`

## Line 70

````cpp
/// What happened to a tribe's creatures of one role since its last line.
````

Before: `struct Changes {`

## Line 83

````cpp
/// Under flow, the ledger at the last observation, which the next line's flows start from.
````

Before: `std::optional<Ledger> ledger_at_;`

## Line 85

````cpp
/// The highest creature id written to the lineage, and the chronicle's events written.
````

Before: `std::uint32_t last_id_{};`

## Line 88

````cpp
/// The world's seconds at the last observation, and how many there were.
````

Before: `double observed_at_{};`

## Line 91

````cpp
/// Every tribe and role that has lived since the start, with what happened to it since its
````

Before: `std::map<std::pair<std::uint8_t, Role>, Changes> changes_;`

## Line 92

````cpp
/// last line; it keeps a line in every observation once it has one.
````

Before: `std::map<std::pair<std::uint8_t, Role>, Changes> changes_;`

## Line 94

````cpp
/// Pieces of food (a hunter: grazers caught) eaten by every creature of a tribe and role
````

Before: `std::map<std::pair<std::uint8_t, Role>, std::uint64_t> eaten_by_dead_;`

## Line 95

````cpp
/// that has died since the start; a line's `eaten` adds the living's.
````

Before: `std::map<std::pair<std::uint8_t, Role>, std::uint64_t> eaten_by_dead_;`

## Line 97

````cpp
/// The run's log, or null.
````

Before: `kinetra::Log *log_{};`

## Line 101

````cpp
// namespace evo
````
