# Comments of labs/evo/src/observatory.cpp

Raw material, not published: the comments removed from `labs/evo/src/observatory.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// The crafts by their place on the ladder, as the files name them.
````

Before: `constexpr std::array<std::string_view, craft_count> craft_names{"fire",     "building", "farming", "wheel",`

## Line 24

````cpp
/// The standard deviation of `living` sizes from their sum and the sum of their squares; 0 for
````

Before: `double size_spread(double sum, double squares, std::uint64_t living) {`

## Line 25

````cpp
/// fewer than two.
````

Before: `double size_spread(double sum, double squares, std::uint64_t living) {`

## Line 81

````cpp
/// One JSON object, written field by field. Keys and text are the program's own words and
````

Before: `class Line {`

## Line 82

````cpp
/// school names, which need no escaping but a quote or backslash, which are escaped anyway.
````

Before: `class Line {`

## Line 110

````cpp
/// A list of the names of the crafts in `know_how`, a bit per Craft, in ladder order.
````

Before: `Line &crafts(std::string_view key, std::uint8_t know_how) {`

## Line 126

````cpp
/// An object of `names` to `values`.
````

Before: `template <class Value, std::size_t Count>`

## Line 137

````cpp
/// An object, as `inner` holds it.
````

Before: `Line &object(std::string_view key, const Line &inner) {`

## Line 143

````cpp
/// A list of strings.
````

Before: `Line &texts(std::string_view key, std::span<const std::string> values) {`

## Line 155

````cpp
/// The object, closed.
````

Before: `std::string done() const { return text_ + '}'; }`

## Line 174

````cpp
/// The shortest digits that read back as `value`; JSON has no infinity or NaN, so null.
````

Before: `template <class Float> void append(Float value) {`

## Line 205

````cpp
/// A share that holds, or null.
````

Before: `double or_null(std::optional<double> share) {`

## Line 210

````cpp
/// The line of ledger.jsonl for `world` at an observation, with the flows since `before`.
````

Before: `Line ledger_line(const World &world, const Ledger &before) {`

## Line 259

````cpp
// namespace
````

Before: `Observatory::Observatory(const std::filesystem::path &directory, const World &world,`

## Line 312

````cpp
// A world of pieces writes its files as before #653: no ecology, no ledger.
````

Before: `if (world.plants()) {`

## Line 321

````cpp
// The living at the start: a stored world's have parents that no line names.
````

Before: `for (const auto &creature : world.creatures()) {`

## Line 336

````cpp
// The chronicle of a stored world is its past, already told.
````

Before: `events_written_ = world.chronicle().size();`

## Line 343

````cpp
// Names of tribes past the census's live as long as the observatory.
````

Before: `static const std::array<std::string, 256> numbers = [] {`

## Line 376

````cpp
// A hunter that leaves at dawn is no death of the census.
````

Before: `if (death.cause != Cause::left)`

## Line 391

````cpp
// New creatures are appended, with ids higher than any before them.
````

Before: `const auto creatures = world.creatures();`

## Line 397

````cpp
// A founder that walks in, a rescue or a graduate let in, is its own parent.
````

Before: `const bool founded = creature.id == creature.parent;`

## Line 448

````cpp
// Sums of the genes beside the brain, and of size squared for its spread.
````

Before: `double size{}, size_squared{}, elongation{}, boldness{}, curiosity{}, sociability{};`

## Line 450

````cpp
// The sum over the living of their hidden units' mean time constant (1 for reflex).
````

Before: `double time_constant{};`

## Line 561

````cpp
// namespace evo
````
