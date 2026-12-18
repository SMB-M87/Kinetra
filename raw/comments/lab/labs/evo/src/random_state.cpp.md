# Comments of labs/evo/src/random_state.cpp

Raw material, not published: the comments removed from `labs/evo/src/random_state.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The numbers of `text`, or empty when anything else is in it.
````

Before: `std::optional<std::vector<std::uint32_t>> numbers_of(std::string_view text) {`

## Line 34

````cpp
/// The word y of a twist, (a & upper) | (b & lower), from what the twist added: y >> 1, with
````

Before: `std::uint32_t untwisted(std::uint32_t added) {`

## Line 35

````cpp
/// the matrix where y was odd. The matrix's top bit tells, as y >> 1 never has it.
````

Before: `std::uint32_t untwisted(std::uint32_t added) {`

## Line 41

````cpp
/// The standard's words from libstdc++'s batch `batch` at `position`. The batch holds words
````

Before: `Words standard_of(const Words &batch, std::size_t position) {`

## Line 42

````cpp
/// that replaced the ones before it; those the standard still counts are found by undoing
````

Before: `Words standard_of(const Words &batch, std::size_t position) {`

## Line 43

````cpp
/// the twist, as each new word holds an old word's top bit and the next one's other bits.
````

Before: `Words standard_of(const Words &batch, std::size_t position) {`

## Line 54

````cpp
// The batch's word k is old[k + m], or for the last m words batch[k + m - n], with the
````

Before: `for (std::size_t k = n - m; k < n; ++k)`

## Line 55

````cpp
// twist of old[k] and old[k + 1] added; the latter are found first.
````

Before: `for (std::size_t k = n - m; k < n; ++k)`

## Line 60

````cpp
// The words the batch used up, after the old ones it has not yet passed. Only old[0]'s
````

Before: `Words words{};`

## Line 61

````cpp
// top bit is known, and only that is ever used again.
````

Before: `Words words{};`

## Line 71

````cpp
/// Whether this library writes an engine as libstdc++ does, with its position after it.
````

Before: `bool writes_position() {`

## Line 78

````cpp
// namespace
````

Before: `Words words_of(const std::mt19937 &engine) {`

## Line 112

````cpp
// The standard's words, with the position libstdc++ reads after them: a batch used up.
````

Before: `std::ostringstream standard;`

## Line 125

````cpp
// namespace evo::random_state
````
