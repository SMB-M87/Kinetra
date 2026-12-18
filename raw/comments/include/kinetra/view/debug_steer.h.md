# Comments of include/kinetra/view/debug_steer.h

Raw material, not published: the comments removed from `include/kinetra/view/debug_steer.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Steering a run through its debug menu: the rows that switch a tick pipeline's systems by
````

Before: `#include <kinetra/simulation/log.h>`

## Line 3

````cpp
// name, and a wrapper that writes every change made through a row to the run log as a `swap`
````

Before: `#include <kinetra/simulation/log.h>`

## Line 4

````cpp
// record at its tick. Headless, like the rows of kinetra/view/debug_menu.h.
````

Before: `#include <kinetra/simulation/log.h>`

## Line 23

````cpp
/// The heading of the debug-menu section whose rows switch the systems of an application's
````

Before: `inline constexpr std::string_view systems_section = "SYSTEMS";`

## Line 24

````cpp
/// tick pipeline (kinetra::Pipeline) off and on again: a debug function, never a setting.
````

Before: `inline constexpr std::string_view systems_section = "SYSTEMS";`

## Line 27

````cpp
/// One system of an application's tick pipeline, by name: a table of these, one per system in
````

Before: `struct SystemSwitch {`

## Line 28

````cpp
/// tick order, names a Pipeline's systems for its SYSTEMS rows, its summaries and a program
````

Before: `struct SystemSwitch {`

## Line 29

````cpp
/// that switches a system by name. A Pipeline holds its systems by type, so the names live in
````

Before: `struct SystemSwitch {`

## Line 30

````cpp
/// the application's table, next to the pipeline's type.
````

Before: `struct SystemSwitch {`

## Line 32

````cpp
/// The row text and the name in the `systems off` line, in capitals.
````

Before: `std::string_view label;`

## Line 34

````cpp
/// The system's index in the pipeline.
````

Before: `std::size_t index{};`

## Line 36

````cpp
/// Whether the SYSTEMS section has a row for it. False for a system a setting already
````

Before: `bool row{true};`

## Line 37

````cpp
/// switches: the setting stays its switch. Such a system is still named in the `systems off`
````

Before: `bool row{true};`

## Line 38

````cpp
/// line should anything switch it off.
````

Before: `bool row{true};`

## Line 40

````cpp
/// The system's name, the last part of its row's id; empty for debug_id_part(`label`).
````

Before: `std::string_view name{};`

## Line 44

````cpp
/// The name of `system`: its `name`, or debug_id_part() of its label when that is empty.
````

Before: `inline std::string system_name(const SystemSwitch &system) {`

## Line 49

````cpp
/// The pipeline index of the system named `name` (system_name()) in `systems`, or std::nullopt
````

Before: `inline std::optional<std::size_t> system_index(std::span<const SystemSwitch> systems, std::string_view name) {`

## Line 50

````cpp
/// when none is.
````

Before: `inline std::optional<std::size_t> system_index(std::span<const SystemSwitch> systems, std::string_view name) {`

## Line 58

````cpp
/// A kinetra::Pipeline, or anything with its run-time switches.
````

Before: `template <class P>`

## Line 66

````cpp
/// Appends a check row at depth 1 per entry of `systems` that has a row, in the given order
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 67

````cpp
/// (the tick's): on while the system runs, and a click switches it off or on. With an
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 68

````cpp
/// `id_prefix` (`<lab>.systems`), a row's id is the prefix, a dot and system_name(). The rows
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 69

````cpp
/// borrow `pipeline`. A row for an index outside the pipeline throws std::out_of_range when it
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 70

````cpp
/// is read or clicked, as kinetra::Pipeline does.
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 93

````cpp
/// Switches the system named `name` in `systems` on or off in `pipeline`, as a program does
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 94

````cpp
/// that steers by name; returns false, changing nothing, when no system has that name. Writes
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 95

````cpp
/// no record: the overload with a Log (below log_swaps()) writes the swap.
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 109

````cpp
/// The labels of the entries of `systems` whose system is off in `pipeline`, in the given
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 110

````cpp
/// order; empty while every one runs.
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 120

````cpp
/// Switches every system of `systems` on again in `pipeline`, those without a row included:
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 121

````cpp
/// what an application's reset does to the SYSTEMS rows, so a reset run names no system off.
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 128

````cpp
/// The line a run's summary carries while a system of its tick is off: `systems off: ` and
````

Before: `inline std::string systems_off_line(std::span<const std::string_view> off) {`

## Line 129

````cpp
/// the labels, separated by `, `. Empty when `off` is, so an ordinary run's summary does not
````

Before: `inline std::string systems_off_line(std::span<const std::string_view> off) {`

## Line 130

````cpp
/// change.
````

Before: `inline std::string systems_off_line(std::span<const std::string_view> off) {`

## Line 138

````cpp
/// The category of the swap records log_swaps() writes unless told another.
````

Before: `inline constexpr std::string_view swap_category = "debug.swap";`

## Line 141

````cpp
/// What a row shows as its state, as a swap record's `old` and `new` field: its `value()` when
````

Before: `inline std::optional<LogValue> debug_state(const std::function<std::string()> &value,`

## Line 142

````cpp
/// it has one, else `active()` for every kind but `button` (empty counts as false), else
````

Before: `inline std::optional<LogValue> debug_state(const std::function<std::string()> &value,`

## Line 143

````cpp
/// std::nullopt for a button, which has no state.
````

Before: `inline std::optional<LogValue> debug_state(const std::function<std::string()> &value,`

## Line 153

````cpp
/// Wraps the `action`, `set`, `increase` and `decrease` of every row of `rows` but section and
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 154

````cpp
/// list headings (kind `group`, whose clicks only open and close the menu) so that each call
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 155

````cpp
/// that returns writes one record to `log`: level info, `category`, message `swap`, at the
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 156

````cpp
/// log's tick (Log::set_time()), with the fields, in this order:
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 157

````cpp
///
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 158

````cpp
/// - `id`: the row's id, empty when it has none;
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 159

````cpp
/// - `label`: the row's text;
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 160

````cpp
/// - `op`: `action`, `set`, `increase` or `decrease` (`switch` from switch_system());
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 161

````cpp
/// - `input`: the typed number, for `set` only;
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 162

````cpp
/// - `old` and `new`: the row's state before and after the call (debug_state()), text for a
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 163

````cpp
///   row with a value and a truth value for a check; left out for a button. A choice row
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 164

````cpp
///   (DebugFolds::choices()) logs the value of its list heading, the nearest row above it at a
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 165

````cpp
///   lower depth, so a pick reads `EASY` → `HARD`; without such a heading with a value, its
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 166

````cpp
///   truth value.
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 167

````cpp
///
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 168

````cpp
/// The wrapper copies the row's `id`, `label` and state functions when it wraps: set `id`
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 169

````cpp
/// before calling log_swaps(). A call that throws writes nothing, and the exception passes on.
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 170

````cpp
/// While the log would not write the record (Log::enabled()), the wrapped function is called
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 171

````cpp
/// alone. The rows borrow `log`, which must outlive them; wrap rows again whenever they are
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 172

````cpp
/// built anew.
````

Before: `inline void log_swaps(std::span<DebugEntry> rows, Log &log, std::string_view category = swap_category) {`

## Line 228

````cpp
/// switch_system(), and a swap record of it in `log` as log_swaps() writes one for a click on
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 229

````cpp
/// the system's row: `id` is `id_prefix`, a dot and the name (empty without a prefix), `label`
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 230

````cpp
/// the system's label, `op` `switch`, `old` and `new` whether the system ran before and after.
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 231

````cpp
/// A name no system has changes nothing, writes nothing and returns false. A system without a
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 232

````cpp
/// row (`row` false) gets the same id, though no row carries it.
````

Before: `template <SwitchablePipeline Pipeline>`

## Line 257

````cpp
// namespace kinetra
````
