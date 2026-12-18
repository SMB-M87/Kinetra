# Comments of labs/evo/src/ecology.cpp

Raw material, not published: the comments removed from `labs/evo/src/ecology.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
/// Draws for a free point of a piece of fruit in a cell that bears, before it gives up for
````

Before: `constexpr int bearing_tries = 8;`

## Line 14

````cpp
/// this second.
````

Before: `constexpr int bearing_tries = 8;`

## Line 16

````cpp
/// Draws for a cell that can bear, for the food at the start.
````

Before: `constexpr int cell_tries = 64;`

## Line 19

````cpp
/// Each rate of a cell in one place, in double from the float settings, rounded down to whole
````

Before: `double growth(const FlowSettings &flow, const Star &star, std::int64_t plants, std::int64_t capacity,`

## Line 20

````cpp
/// quanta or grains by the caller: no rule reassociates them, so the three compilers agree.
````

Before: `double growth(const FlowSettings &flow, const Star &star, std::int64_t plants, std::int64_t capacity,`

## Line 22

````cpp
/// Gross growth of `plants` in a second (Liebig: the scarcer of light and soil limits it).
````

Before: `double growth(const FlowSettings &flow, const Star &star, std::int64_t plants, std::int64_t capacity,`

## Line 32

````cpp
/// What `plants` burn into heat in a second.
````

Before: `double respiration(const FlowSettings &flow, const Star &star, std::int64_t plants) {`

## Line 38

````cpp
/// What of `plants` dies into the litter in a second.
````

Before: `double dieback(const FlowSettings &flow, std::int64_t plants) {`

## Line 43

````cpp
/// What of `amount` of litter (quanta or grains) decays in a second.
````

Before: `double decay(const FlowSettings &flow, const Star &star, std::int64_t amount) {`

## Line 49

````cpp
/// The chance that a cell of `plants` bears a piece of fruit in a second.
````

Before: `double bearing(const FlowSettings &flow, std::int64_t plants, std::int64_t capacity) {`

## Line 54

````cpp
/// `amount` rounded down to a whole number, at least zero.
````

Before: `std::int64_t whole(double amount) {`

## Line 59

````cpp
/// `amount` rounded up to a whole number, at least zero and at most `limit`.
````

Before: `std::int64_t whole_up(double amount, std::int64_t limit) {`

## Line 66

````cpp
// namespace
````

Before: `std::string_view ecology_name(Ecology ecology) {`

## Line 88

````cpp
/// A quotient that holds only when the level below took in something.
````

Before: `std::optional<double> share_of(double part, double whole) {`

## Line 98

````cpp
// namespace
````

Before: `std::optional<double> Flows::grazer_efficiency() const {`

## Line 132

````cpp
// The temperature lags the light by an eighth of a day; whole ticks keep the phase exact.
````

Before: `const auto lag = day / 8;`

## Line 138

````cpp
// Night is the second half of the day: dark there exactly, whatever the sine's last bit.
````

Before: `const auto phase = tick % day;`

## Line 203

````cpp
// The star of the last update: tick `ticks - 1`, or the first before any.
````

Before: `star_ = star_at(flow_, ticks > 0 ? ticks - 1 : 0, ticks_per_second_);`

## Line 370

````cpp
// grid_cell() puts a point on a square's far edge in the next square: clamp into this one.
````

Before: `const kinetra::Vec2 inside{std::clamp(point.x, box.min.x, box.max.x),`

## Line 391

````cpp
// Smoke stops fruit, except on a field.
````

Before: `const auto marks = block.marks.values()[index];`

## Line 447

````cpp
// The litter decays into heat, and its grains into the soil.
````

Before: `const auto decayed = whole_up(decay(flow_, star_, litter), litter);`

## Line 458

````cpp
// Plants that spread onto rock or wall die there.
````

Before: `litter += plants;`

## Line 470

````cpp
// The rock weathers into the soil; smoke and the rain on bare soil take it away.
````

Before: `soil += weathering_;`

## Line 487

````cpp
// A sown field grows faster, and faster again by its engine; a drought slows only the
````

Before: `double tended = wild_growth_;`

## Line 488

````cpp
// wild plants.
````

Before: `double tended = wild_growth_;`

## Line 492

````cpp
// Growth takes no more grains than the soil holds: the plants after it make at most
````

Before: `const auto room = (static_cast<std::int64_t>(grains) + soil) * quanta_per_grain_ - plants;`

## Line 493

````cpp
// what their grains and the soil's make.
````

Before: `const auto room = (static_cast<std::int64_t>(grains) + soil) * quanta_per_grain_ - plants;`

## Line 509

````cpp
// The plants keep a grain for every quanta_per_grain_ of them: taken from the soil as they
````

Before: `const auto held = static_cast<std::int32_t>(plants / quanta_per_grain_) - grains;`

## Line 510

````cpp
// grow, while it has them, and left in the litter as they shrink.
````

Before: `const auto held = static_cast<std::int32_t>(plants / quanta_per_grain_) - grains;`

## Line 538

````cpp
// The open world's budget of fruit holds from the chances of the second before.
````

Before: `if (budget_ > 0 && tick % parts == 0) {`

## Line 543

````cpp
// Every cell weathers in the second its update falls in, so the rate holds exactly over time.
````

Before: `const std::uint64_t whole_seconds = tick / parts;`

## Line 556

````cpp
// The open world's blocks take their second whole, each at its own tick: a block's
````

Before: `for (auto number = static_cast<std::size_t>(tick % parts); number < blocks_.size(); number += parts)`

## Line 557

````cpp
// cells cost the same, but its spread and its setup once a second instead of every tick.
````

Before: `for (auto number = static_cast<std::size_t>(tick % parts); number < blocks_.size(); number += parts)`

## Line 628

````cpp
// A float times a power of two is exact in double; the litter takes the whole quanta.
````

Before: `const auto quanta = whole(static_cast<double>(energy) * static_cast<double>(quanta_per_unit));`

## Line 669

````cpp
// namespace evo
````
