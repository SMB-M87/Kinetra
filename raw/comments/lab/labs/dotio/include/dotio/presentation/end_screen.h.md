# Comments of labs/dotio/include/dotio/presentation/end_screen.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/presentation/end_screen.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The end of a Dotio round on screen (SMB-M87/Kinetra-Lab#476): the slow-down after the death,
````

Before: `#include "dotio/record.h"`

## Line 3

````cpp
// and the card that kinetra::ui::end_screen() draws from a RoundEnd. Headless: the session
````

Before: `#include "dotio/record.h"`

## Line 4

````cpp
// (session.cpp) runs them, tests read them without a window.
````

Before: `#include "dotio/record.h"`

## Line 22

````cpp
/// Real seconds over which the run slows to a stop after the death (the user's choice, 1.0 s),
````

Before: `inline constexpr double end_slowdown_seconds = 1.0;`

## Line 23

````cpp
/// and how long the picture then stands still before the card fades in.
````

Before: `inline constexpr double end_slowdown_seconds = 1.0;`

## Line 26

````cpp
/// Seconds after the card shows during which no input continues: a player who died while
````

Before: `inline constexpr double end_lock_seconds = 0.5;`

## Line 27

````cpp
/// firing does not skip the card unseen.
````

Before: `inline constexpr double end_lock_seconds = 0.5;`

## Line 29

````cpp
/// The explain card of the end screen (labs/dotio/docs/cards.md).
````

Before: `inline constexpr std::string_view end_screen_card = "dotio.hud.end_screen";`

## Line 32

````cpp
/// What the session adds to RoundEnd::counts(): whether, at any moment of the round, time ran
````

Before: `struct RoundTime {`

## Line 33

````cpp
/// slower than real time (a slower speed or a lower UPS) or a single tick was stepped. Pausing
````

Before: `struct RoundTime {`

## Line 34

````cpp
/// is allowed.
````

Before: `struct RoundTime {`

## Line 40

````cpp
/// What the card shows of the record (#476 step 3): the record of the round's difficulty as it
````

Before: `struct RecordShown {`

## Line 41

````cpp
/// was before the round, whether the round became the new record, and whether a changed book
````

Before: `struct RecordShown {`

## Line 42

````cpp
/// could not be saved (no room, a newer build's book).
````

Before: `struct RecordShown {`

## Line 49

````cpp
/// The slow-down after a death: end_slowdown_seconds then end_hold_seconds, or in calm mode a
````

Before: `kinetra::Slowdown end_slowdown(bool calm);`

## Line 50

````cpp
/// freeze at once followed by the same hold.
````

Before: `kinetra::Slowdown end_slowdown(bool calm);`

## Line 52

````cpp
/// A fresh state for the card when it shows: the lock of end_lock_seconds, and no fade in calm
````

Before: `kinetra::ui::EndScreenState end_screen_state(bool calm);`

## Line 53

````cpp
/// mode.
````

Before: `kinetra::ui::EndScreenState end_screen_state(bool calm);`

## Line 56

````cpp
/// The side the hit came from, in legacy coordinates (+Y down) as RoundEnd::from holds it:
````

Before: `std::string hit_side(kinetra::Vec2 from);`

## Line 57

````cpp
/// `the left`, `the right`, `above` or `below` by its larger component; empty for zero.
````

Before: `std::string hit_side(kinetra::Vec2 from);`

## Line 59

````cpp
/// `m:ss` for whole seconds, rounded down; negative and non-finite read as zero, and the time is
````

Before: `std::string survival_time(float seconds);`

## Line 60

````cpp
/// capped at 100 000 hours.
````

Before: `std::string survival_time(float seconds);`

## Line 62

````cpp
/// Why the round does not count for the record, one line each, in a fixed order: INVULNERABLE,
````

Before: `std::vector<std::string> not_counted_reasons(const RoundEnd &end, RoundTime time);`

## Line 63

````cpp
/// a changed balance, a slower speed, a single step. Empty when it counts.
````

Before: `std::vector<std::string> not_counted_reasons(const RoundEnd &end, RoundTime time);`

## Line 65

````cpp
/// Whether the round of `end` counts for the record: RoundEnd::counts() and the session's
````

Before: `bool counts(const RoundEnd &end, RoundTime time);`

## Line 66

````cpp
/// `time` neither slowed nor stepped.
````

Before: `bool counts(const RoundEnd &end, RoundTime time);`

## Line 68

````cpp
/// The seed entry of the end screen (#477): the most digits a seed has (4294967295), which the
````

Before: `inline constexpr std::size_t seed_digits = 10;`

## Line 69

````cpp
/// field takes, the label of its figure, the line under it, and the line that replaces it when
````

Before: `inline constexpr std::size_t seed_digits = 10;`

## Line 70

````cpp
/// an entry is refused.
````

Before: `inline constexpr std::size_t seed_digits = 10;`

## Line 76

````cpp
/// What a typed seed asks for: a random seed (an empty entry, spaces only), that seed, or
````

Before: `struct SeedEntry {`

## Line 77

````cpp
/// nothing because it is no seed.
````

Before: `struct SeedEntry {`

## Line 81

````cpp
/// The seed for Kind::seed, zero otherwise.
````

Before: `std::uint32_t seed{};`

## Line 84

````cpp
/// Reads `text` as a seed entry: spaces around it ignored, empty is Kind::random, one to
````

Before: `SeedEntry parse_seed_entry(std::string_view text);`

## Line 85

````cpp
/// seed_digits decimal digits up to 4294967295 (leading zeros allowed) are Kind::seed, and
````

Before: `SeedEntry parse_seed_entry(std::string_view text);`

## Line 86

````cpp
/// anything else (a sign, a letter, a space inside, a larger number, more digits) is
````

Before: `SeedEntry parse_seed_entry(std::string_view text);`

## Line 87

````cpp
/// Kind::refused.
````

Before: `SeedEntry parse_seed_entry(std::string_view text);`

## Line 89

````cpp
/// The section of `screen` that shows the seed: the figures whose only figure is seed_label;
````

Before: `std::optional<std::size_t> seed_section(const kinetra::ui::EndScreen &screen);`

## Line 90

````cpp
/// nothing when it shows none.
````

Before: `std::optional<std::size_t> seed_section(const kinetra::ui::EndScreen &screen);`

## Line 92

````cpp
/// Shows on `screen` whether the last entry was refused: seed_refusal in the bad-news color under
````

Before: `void show_seed_refused(kinetra::ui::EndScreen &screen, bool refused);`

## Line 93

````cpp
/// the seed, or seed_tip again. Does nothing to a screen without a seed.
````

Before: `void show_seed_refused(kinetra::ui::EndScreen &screen, bool refused);`

## Line 96

````cpp
/// Where the session draws the seed field and NEW on `screen` over `area` in `frame`: `row`
````

Before: `struct SeedEntryLayout {`

## Line 97

````cpp
/// over the value of the seed's figure, under its label; `field` its left part, as wide as
````

Before: `struct SeedEntryLayout {`

## Line 98

````cpp
/// seed_digits digits where the card allows, and `fresh` (NEW) right after it. Nothing when `screen` shows no
````

Before: `struct SeedEntryLayout {`

## Line 99

````cpp
/// seed or the card left no room for the row (the card's own figure shows the seed then).
````

Before: `struct SeedEntryLayout {`

## Line 106

````cpp
/// The end screen's second way on (#1056): LAUNCHER, back to the launcher's front page. The
````

Before: `inline constexpr std::string_view launcher_label = "LAUNCHER";`

## Line 107

````cpp
/// settings panel takes no input while the card shows, so the card itself offers the ways on:
````

Before: `inline constexpr std::string_view launcher_label = "LAUNCHER";`

## Line 108

````cpp
/// PLAY AGAIN (the card's action), NEW and LAUNCHER (also Escape, once the lock is over and the
````

Before: `inline constexpr std::string_view launcher_label = "LAUNCHER";`

## Line 109

````cpp
/// seed field is not being edited).
````

Before: `inline constexpr std::string_view launcher_label = "LAUNCHER";`

## Line 111

````cpp
/// Where the session draws LAUNCHER on `screen` over `area` in `frame`: in the action's row, left
````

Before: `kinetra::ui::Rect launcher_layout(const kinetra::ui::Frame &frame, kinetra::ui::Rect area,`

## Line 112

````cpp
/// of PLAY AGAIN, within the card's padding, as high as the action and as wide as its label
````

Before: `kinetra::ui::Rect launcher_layout(const kinetra::ui::Frame &frame, kinetra::ui::Rect area,`

## Line 113

````cpp
/// needs or the room left of the action allows.
````

Before: `kinetra::ui::Rect launcher_layout(const kinetra::ui::Frame &frame, kinetra::ui::Rect area,`

## Line 117

````cpp
/// The card for `end`: the cause with its side, the figures (time survived, kills, highest
````

Before: `kinetra::ui::EndScreen end_screen_of(const RoundEnd &end, RoundTime time, const RecordShown &record = {},`

## Line 118

````cpp
/// bullet speed, difficulty), each but the difficulty compared with `record.before` when there
````

Before: `kinetra::ui::EndScreen end_screen_of(const RoundEnd &end, RoundTime time, const RecordShown &record = {},`

## Line 119

````cpp
/// is one (`39 s short of 4:21`, `+11 s`, `record 61`), the badge NEW RECORD for a new record,
````

Before: `kinetra::ui::EndScreen end_screen_of(const RoundEnd &end, RoundTime time, const RecordShown &record = {},`

## Line 120

````cpp
/// the health of the last 5 seconds, the world's `seed` with seed_tip under it when given (the
````

Before: `kinetra::ui::EndScreen end_screen_of(const RoundEnd &end, RoundTime time, const RecordShown &record = {},`

## Line 121

````cpp
/// session draws its field over the value), the reasons the round does not count, if any, and a
````

Before: `kinetra::ui::EndScreen end_screen_of(const RoundEnd &end, RoundTime time, const RecordShown &record = {},`

## Line 122

````cpp
/// note when the record could not be saved.
````

Before: `kinetra::ui::EndScreen end_screen_of(const RoundEnd &end, RoundTime time, const RecordShown &record = {},`

## Line 126

````cpp
// namespace dotio
````
