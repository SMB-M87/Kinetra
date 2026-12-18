# Comments of labs/evo/tests/observatory_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/observatory_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 26

````cpp
/// A directory of its own for `name` under the system's temporary directory, empty.
````

Before: `std::filesystem::path empty_directory(std::string_view name) {`

## Line 50

````cpp
/// The lines of `lines` that hold `part`.
````

Before: `std::size_t holding(const std::vector<std::string> &lines, std::string_view part) {`

## Line 56

````cpp
/// The whole number after `"key":` in `line`.
````

Before: `std::uint64_t field(const std::string &line, std::string_view key) {`

## Line 63

````cpp
/// The stored open world, observed in `directory` for `seconds` simulated seconds.
````

Before: `evo::World observed(const std::filesystem::path &directory, double seconds, kinetra::Log *log = nullptr) {`

## Line 78

````cpp
/// The number that follows `prefix` in `line`.
````

Before: `double real_after(const std::string &line, std::string_view prefix) {`

## Line 85

````cpp
// namespace
````

Before: `TEST_CASE("an observatory writes every birth, death and event, and the tribes and camps once a minute") {`

## Line 102

````cpp
// Every id of the living has a line that brought it in.
````

Before: `for (const auto &creature : world.creatures())`

## Line 106

````cpp
// The chronicle from the start on, and none of the stored world's past.
````

Before: `const auto events = lines_of(directory / "events.jsonl");`

## Line 111

````cpp
// One observation after a minute and one at the end, each with a line per tribe that has
````

Before: `const auto tribes = lines_of(directory / "tribes.jsonl");`

## Line 112

````cpp
// lived and per camp.
````

Before: `const auto tribes = lines_of(directory / "tribes.jsonl");`

## Line 120

````cpp
// A tribe's `eaten` at the end is what its living ate and what those that died while it was
````

Before: `std::uint64_t eaten = 0, eaten_by_living = 0, eaten_by_dead = 0;`

## Line 121

````cpp
// watched ate; the stored world's genes are today's, so sizes do not spread and a reflex
````

Before: `std::uint64_t eaten = 0, eaten_by_living = 0, eaten_by_dead = 0;`

## Line 122

````cpp
// brain's time constant is one decision (#644).
````

Before: `std::uint64_t eaten = 0, eaten_by_living = 0, eaten_by_dead = 0;`

## Line 149

````cpp
// A world of pieces keeps no ledger and names no ecology, as before #653.
````

Before: `CHECK(run[0].find("ecology") == std::string::npos);`

## Line 162

````cpp
// The world it watched is the one that runs without it.
````

Before: `auto unobserved = evo::stored_open_world();`

## Line 181

````cpp
// The seed is the stored world's, known before either run, so a run that throws still
````

Before: `evidence.seed(evo::stored_open_world().seed());`

## Line 182

````cpp
// leaves it in the evidence.
````

Before: `evidence.seed(evo::stored_open_world().seed());`

## Line 193

````cpp
// One info record per line of events.jsonl, at the event's own tick, its kind the message.
````

Before: `const auto events = lines_of(logged / "events.jsonl");`

## Line 247

````cpp
// After the first and second minute, and at the close.
````

Before: `const auto lines = lines_of(directory / "ledger.jsonl");`

## Line 261

````cpp
// A minute of night took no light: its grazers' efficiency is null.
````

Before: `if (real_after(line, "\"flows\":{\"light\":") == 0)`

## Line 269

````cpp
// The flows of the lines add up to what flowed since the observatory opened.
````

Before: `const auto flowed = evo::flows_between(start, ledger);`
