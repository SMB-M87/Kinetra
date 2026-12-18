# Comments of labs/dotio/src/presentation/end_screen.cpp

Raw material, not published: the comments removed from `labs/dotio/src/presentation/end_screen.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 37

````cpp
// Legacy coordinates: +Y points down the screen.
````

Before: `return from.y < 0 ? "above" : "below";`

## Line 42

````cpp
/// Whole seconds of `seconds`, rounded down; negative and non-finite read as zero. Capped at
````

Before: `long whole_seconds(float seconds) {`

## Line 43

````cpp
/// 100 000 hours, so the cast stays in range for any float.
````

Before: `long whole_seconds(float seconds) {`

## Line 48

````cpp
// namespace
````

Before: `std::string survival_time(float seconds) {`

## Line 76

````cpp
/// A span of whole seconds: `39 s` under a minute, `m:ss` from one.
````

Before: `std::string span(long seconds) {`

## Line 81

````cpp
/// A bullet speed as the card shows it, one decimal.
````

Before: `std::string speed_text(float speed) {`

## Line 88

````cpp
/// The comparison of the time survived with the record before the round: `+11 s` for a new
````

Before: `void compare_time(kinetra::ui::EndFigure &figure, float seconds, const Record &before, bool new_record) {`

## Line 89

````cpp
/// record, `39 s short of 4:21` otherwise, `ties 4:21` at the same whole second.
````

Before: `void compare_time(kinetra::ui::EndFigure &figure, float seconds, const Record &before, bool new_record) {`

## Line 104

````cpp
// namespace
````

Before: `SeedEntry parse_seed_entry(std::string_view text) {`

## Line 148

````cpp
// The figure's lines as the end screen stacks them: the label, then the value.
````

Before: `const float label = (ui::text_height(theme, ui::TextRole::small) + theme.metrics.gap) * scale;`

## Line 153

````cpp
// The field as wide as the longest seed, NEW beside it; the row no wider than both.
````

Before: `const float digits =`

## Line 171

````cpp
// The card's padding and the space between its parts, as ui::end_screen() lays them out.
````

Before: `const float left = layout.card.left() + 2 * metrics.padding * scale;`

## Line 218

````cpp
// One column: the field the session draws over the value takes the card's width.
````

Before: `ui::EndFigures shown{{figure(std::string(seed_label), std::to_string(*seed))}, 1};`

## Line 235

````cpp
// namespace dotio
````
