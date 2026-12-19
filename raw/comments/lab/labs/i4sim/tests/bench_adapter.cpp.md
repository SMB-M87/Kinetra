# Comments of labs/i4sim/tests/bench_adapter.cpp

Raw material, not published: the comments removed from `labs/i4sim/tests/bench_adapter.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// Most ticks a run of an experiment takes, as for the motion benchmark.
````

Before: `constexpr std::uint64_t most_ticks = 100000000;`

## Line 22

````cpp
/// The blueprint file a floor's name names.
````

Before: `std::filesystem::path floor_path(const std::string &name, const std::filesystem::path &base) {`

## Line 31

````cpp
/// The index of `name` among the comma-separated `columns`.
````

Before: `std::size_t column(std::string_view columns, std::string_view name) {`

## Line 45

````cpp
/// Columns of runs.csv: the compared ones, then elapsed_ms, ticks_per_second and replay.
````

Before: `const std::size_t compared_columns =`

## Line 50

````cpp
/// The number in the field of column `name` of a runs.csv line.
````

Before: `double number_field(std::span<const std::string> fields, std::string_view name) {`

## Line 72

````cpp
// namespace
````

Before: `NumericsSettings parse_numerics_settings(const std::string &json, const std::string &context) {`

## Line 78

````cpp
// A behavior change under study adds its switch here, a boolean that defaults to off. None
````

Before: `for (const auto &item : object.items())`

## Line 79

````cpp
// is open: the numerical foundation's were turned on and removed (#244, step 11).
````

Before: `for (const auto &item : object.items())`

## Line 114

````cpp
// A fault in a guarantee that is off would measure nothing it claims to.
````

Before: `if (settings.guarantee_mutation != kinetra::GuaranteeMutation::none && !settings.guaranteed_avoidance)`

## Line 131

````cpp
// Event logs are named by the floor's stem, so two floors may not share one, in any
````

Before: `std::string stem;`

## Line 132

````cpp
// case: a file system that ignores case would make the two logs one file.
````

Before: `std::string stem;`

## Line 155

````cpp
// A transform that does not apply to a floor fails here, before any run: the order a
````

Before: `if (!variants_.back().transform.identity())`

## Line 156

````cpp
// shuffle draws is a permutation for every seed, so seed 0 stands for all.
````

Before: `if (!variants_.back().transform.identity())`

## Line 169

````cpp
/// Ticks of `seconds` at `steps_per_second`, rounded up; the tolerance keeps 250 s at 200 steps
````

Before: `std::uint64_t ticks_of(double seconds, unsigned steps_per_second) {`

## Line 170

````cpp
/// per second at 50,000 ticks.
````

Before: `std::uint64_t ticks_of(double seconds, unsigned steps_per_second) {`

## Line 175

````cpp
// namespace
````

Before: `std::uint64_t BenchAdapter::ticks(const BenchVariant &variant) const {`

## Line 178

````cpp
// Rounded up, so a run lasts at least the seconds asked.
````

Before: `return std::max<std::uint64_t>(1, ticks_of(seconds_, variant.settings.steps_per_second));`

## Line 215

````cpp
// Ten digits: the rates are deterministic to the bit, and the text stays readable.
````

Before: `<< std::setprecision(10) << result.products_per_hour << ',' << result.waiting_seconds << ','`

## Line 279

````cpp
// Tier 1 leaves out the negligible cuts, a mover flush with a neighbor or border that
````

Before: `const double steering_contact_ticks =`

## Line 280

````cpp
// rounding puts a hair inside the gap (settled with the user on 2026-12-03, against D6's
````

Before: `const double steering_contact_ticks =`

## Line 281

````cpp
// every cut); they stay a descriptive metric. It counts in seconds at the variant's step
````

Before: `const double steering_contact_ticks =`

## Line 282

````cpp
// (settled with the user on 2026-12-04).
````

Before: `const double steering_contact_ticks =`

## Line 319

````cpp
// Without `per_floor`, one summary takes the runs of every floor.
````

Before: `const std::size_t floor_count = per_floor ? floors.size() : 1;`

## Line 324

````cpp
// The counters in ticks become seconds at this variant's step.
````

Before: `const double rate = variants[v].settings.steps_per_second;`

## Line 403

````cpp
// namespace i4sim::test
````
