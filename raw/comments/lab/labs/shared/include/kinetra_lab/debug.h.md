# Comments of labs/shared/include/kinetra_lab/debug.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/debug.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// The labels and limits of the debug-menu rows every Lab application shows. Headless: it
````

Before: `namespace kinetra_lab {`

## Line 17

````cpp
/// uses only Kinetra's plain menu types, so an application's logic layer builds and tests
````

Before: `namespace kinetra_lab {`

## Line 18

````cpp
/// its menu with them. The row mechanisms are Kinetra's (view/debug_menu.h, view/zoom_control.h).
````

Before: `namespace kinetra_lab {`

## Line 21

````cpp
/// A row's label and the id of its explain card (`<lab>.<kind>.<name>`).
````

Before: `struct RowCard {`

## Line 26

````cpp
/// Gives every row from `first` on that has no card yet the card of its label in `cards`. The
````

Before: `inline void name_cards(std::vector<kinetra::DebugEntry> &entries, std::size_t first,`

## Line 27

````cpp
/// rows of the shared helpers (this header, kinetra::add_layer_rows) carry no card of their
````

Before: `inline void name_cards(std::vector<kinetra::DebugEntry> &entries, std::size_t first,`

## Line 28

````cpp
/// own, and a label is unique only within its section, so each section names its own.
````

Before: `inline void name_cards(std::vector<kinetra::DebugEntry> &entries, std::size_t first,`

## Line 37

````cpp
/// The ZOOM row of every Lab application's debug menu, over `zoom`, which the row borrows:
````

Before: `inline kinetra::DebugEntry zoom_entry(kinetra::ZoomControl &zoom) {`

## Line 38

````cpp
/// a row of SIMULATION, at depth 1 (kinetra::ZoomControl::entry).
````

Before: `inline kinetra::DebugEntry zoom_entry(kinetra::ZoomControl &zoom) {`

## Line 43

````cpp
/// Slowest and fastest UPS of every Lab application's UPS row, in ticks per wall-clock
````

Before: `inline constexpr std::uint64_t slowest_ups = 1, fastest_ups = 1000000;`

## Line 44

````cpp
/// second. A million is far above what the simulations reach; the rate the clock achieves
````

Before: `inline constexpr std::uint64_t slowest_ups = 1, fastest_ups = 1000000;`

## Line 45

````cpp
/// then falls behind the setting, and the statistics show by how much.
````

Before: `inline constexpr std::uint64_t slowest_ups = 1, fastest_ups = 1000000;`

## Line 48

````cpp
/// Share of a frame's interval (kinetra::FrameRateSetting::interval) that a frame's ticks may
````

Before: `inline constexpr double tick_share = 0.75;`

## Line 49

````cpp
/// use, for kinetra::TickBudget: the rest is for drawing and the window system, so the frame
````

Before: `inline constexpr double tick_share = 0.75;`

## Line 50

````cpp
/// rate holds when the UPS asks for more than the processor can do.
````

Before: `inline constexpr double tick_share = 0.75;`

## Line 53

````cpp
/// The UPS row of a debug menu over `ups`, which the row borrows: it shows the ticks per
````

Before: `inline kinetra::DebugEntry ups_entry(std::uint64_t &ups, int depth = 1) {`

## Line 54

````cpp
/// second, its buttons halve and double them, and a typed number sets them, within
````

Before: `inline kinetra::DebugEntry ups_entry(std::uint64_t &ups, int depth = 1) {`

## Line 55

````cpp
/// [slowest_ups, fastest_ups] (kinetra::debug_rate).
````

Before: `inline kinetra::DebugEntry ups_entry(std::uint64_t &ups, int depth = 1) {`

## Line 62

````cpp
/// Appends the first two rows of every Lab application's SIMULATION section over the lab's
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 63

````cpp
/// `time`, which the rows borrow, so its rows, keys and toolbar buttons share one state
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 64

````cpp
/// (SMB-M87/Kinetra-Lab#728): RUNNING, a check that is on while `time` is not paused and
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 65

````cpp
/// toggles its pause, and SINGLE TICK, a command that queues one tick
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 66

````cpp
/// (kinetra::TimeControl::request_step()), which pauses; both at depth 1. A click acts on `time`
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 67

````cpp
/// at once; the lab's next frame runs it. The UPS row stays the base rate that `time`'s speed is
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 68

````cpp
/// a factor on.
````

Before: `inline void add_run_rows(std::vector<kinetra::DebugEntry> &entries, kinetra::TimeControl &time) {`

## Line 78

````cpp
/// Gives every row of `entries` from `first` on that has no id yet (kinetra::DebugEntry::id)
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 79

````cpp
/// one from its place in the menu of the lab `lab` (`demo`, `dotio`, `i4sim`, `evo`), each part
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 80

````cpp
/// kinetra::debug_id_part() of a label:
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 81

````cpp
///
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 82

````cpp
/// - a section heading (a group at depth 0): `<lab>.sections.<heading>`;
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 83

````cpp
/// - any other row at depth 0, such as RESET PARAMETERS below the sections:
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 84

````cpp
///   `<lab>.commands.<label>`;
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 85

````cpp
/// - a row of a section (depth 1): `<lab>.<section>.<label>`, or `<lab>.menu.<label>` above
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 86

````cpp
///   every section;
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 87

````cpp
/// - a deeper row, such as a list's value or a layer's part: the id of the latest row above it
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 88

````cpp
///   one level up, a dot and its label (`demo.motion.avoidance.reciprocal`); a row with no such
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 89

````cpp
///   row since the last shallower one (a level skipped) is named as a row of its section.
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 90

````cpp
///
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 91

````cpp
/// An id set before stays, so a row whose label changes with its state sets its own. Call it
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 92

````cpp
/// after the menu's rows are built and before kinetra::log_swaps(), which copies the ids. Ids
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 93

````cpp
/// stay as stable as the labels they come from; a test over every section and list of a lab
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 94

````cpp
/// checks that they are unique (kinetra::duplicate_debug_ids).
````

Before: `inline void name_rows(std::vector<kinetra::DebugEntry> &entries, std::string_view lab,`

## Line 98

````cpp
// The ids of the latest row at each depth above the current one, to name deeper rows.
````

Before: `std::vector<std::string> above;`

## Line 120

````cpp
/// Index of the first row labelled `label` in `rows`, the rows of a debug menu as
````

Before: `inline std::size_t debug_row(std::span<const kinetra::DebugRowLabel> rows, std::string_view label) {`

## Line 121

````cpp
/// kinetra::debug_row_labels or kinetra_lab::Session::debug_rows() list them: for a test or a
````

Before: `inline std::size_t debug_row(std::span<const kinetra::DebugRowLabel> rows, std::string_view label) {`

## Line 122

````cpp
/// tool that clicks a row by its label instead of by a number kept up to date by hand.
````

Before: `inline std::size_t debug_row(std::span<const kinetra::DebugRowLabel> rows, std::string_view label) {`

## Line 123

````cpp
/// Throws std::runtime_error that lists the labels present when no row has `label`: the menu
````

Before: `inline std::size_t debug_row(std::span<const kinetra::DebugRowLabel> rows, std::string_view label) {`

## Line 124

````cpp
/// changed, or the wrong section is open.
````

Before: `inline std::size_t debug_row(std::span<const kinetra::DebugRowLabel> rows, std::string_view label) {`

## Line 136

````cpp
// namespace kinetra_lab
````
