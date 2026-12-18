# Comments of include/kinetra/view/debug_menu.h

Raw material, not published: the comments removed from `include/kinetra/view/debug_menu.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What a debug menu shows, as plain data. No drawing and no window: an application's logic
````

Before: `#include <kinetra/view/input.h>`

## Line 3

````cpp
// layer builds these rows and tests them headless; DebugMenu (kinetra/runtime/debug_menu.h)
````

Before: `#include <kinetra/view/input.h>`

## Line 4

````cpp
// draws them.
````

Before: `#include <kinetra/view/input.h>`

## Line 26

````cpp
/// How a debug-menu row shows its state, and what its state means.
````

Before: `enum class DebugEntryKind {`

## Line 28

````cpp
/// A command; it has no state.
````

Before: `button,`

## Line 30

````cpp
/// An on/off setting, drawn as a check box; `active` says whether it is on.
````

Before: `check,`

## Line 32

````cpp
/// One value of an open list, drawn as a radio mark; `active` says whether it is the
````

Before: `choice,`

## Line 33

````cpp
/// current value.
````

Before: `choice,`

## Line 35

````cpp
/// A heading that opens and closes the rows below it; `active` says whether it is open.
````

Before: `group,`

## Line 39

````cpp
/// One row of a debug menu, as data: DebugMenu in kinetra/runtime/debug_menu.h draws it and
````

Before: `struct DebugEntry {`

## Line 40

````cpp
/// runs its functions on a click.
````

Before: `struct DebugEntry {`

## Line 41

````cpp
///
````

Before: `struct DebugEntry {`

## Line 42

````cpp
/// The functions borrow whatever made the entry: call them only while that object is alive.
````

Before: `struct DebugEntry {`

## Line 43

````cpp
/// Build the rows anew after any of them ran, and for every update and every draw, because
````

Before: `struct DebugEntry {`

## Line 44

````cpp
/// open sections, open lists and current settings decide which rows exist.
````

Before: `struct DebugEntry {`

## Line 46

````cpp
/// Row text without indentation or state mark.
````

Before: `std::string label;`

## Line 48

````cpp
/// Runs when the row is clicked outside its buttons. Empty on a row that only shows
````

Before: `std::function<void()> action{};`

## Line 49

````cpp
/// something, such as a number that changes with `decrease` and `increase`.
````

Before: `std::function<void()> action{};`

## Line 51

````cpp
/// How the row shows its state.
````

Before: `DebugEntryKind kind{DebugEntryKind::button};`

## Line 53

````cpp
/// Current state for every kind but `button`; empty counts as false.
````

Before: `std::function<bool()> active{};`

## Line 55

````cpp
/// Current value, shown right-aligned: a number or the name of a choice. May be empty.
````

Before: `std::function<std::string()> value{};`

## Line 57

````cpp
/// Run by the row's `[-]` and `[+]` buttons, which exist only when these are set. Either
````

Before: `std::function<void()> decrease{}, increase{};`

## Line 58

````cpp
/// may be set alone.
````

Before: `std::function<void()> decrease{}, increase{};`

## Line 60

````cpp
/// Applies a whole number typed over the row: digits typed while the pointer is on the
````

Before: `std::function<void(std::uint64_t)> set{};`

## Line 61

````cpp
/// row replace its value on screen, and Enter passes them here (see DebugMenu). The
````

Before: `std::function<void(std::uint64_t)> set{};`

## Line 62

````cpp
/// function clamps or rejects a number outside its own limits. Empty on a row that takes
````

Before: `std::function<void(std::uint64_t)> set{};`

## Line 63

````cpp
/// no typed number.
````

Before: `std::function<void(std::uint64_t)> set{};`

## Line 65

````cpp
/// Nesting level: 0 for a section heading and for rows outside sections, 1 for the rows
````

Before: `int depth{};`

## Line 66

````cpp
/// of a section, 2 for the values of an open list and the parts of a row.
````

Before: `int depth{};`

## Line 68

````cpp
/// Color of a small square at the right edge, as a legend for what the row draws.
````

Before: `std::optional<Color> swatch{};`

## Line 70

````cpp
/// Draws a line across the menu above this row, to set commands apart from sections.
````

Before: `bool rule_above{};`

## Line 72

````cpp
/// Id of the explain card of what the row shows or does (`<lab>.<kind>.<name>`, see
````

Before: `std::string card{};`

## Line 73

````cpp
/// kinetra/view/ui/explain.h); empty when it has none yet.
````

Before: `std::string card{};`

## Line 75

````cpp
/// Stable id of the row itself (`<lab>.<section>.<name>`, see debug_id_valid()), by which a
````

Before: `std::string id{};`

## Line 76

````cpp
/// program finds and sets it (find_debug_entry()) and a swap record names it
````

Before: `std::string id{};`

## Line 77

````cpp
/// (kinetra/view/debug_steer.h). Unique among the rows of a session; empty when the row has
````

Before: `std::string id{};`

## Line 78

````cpp
/// none yet. Not the explain card: several rows may share a `card`, never an `id`.
````

Before: `std::string id{};`

## Line 82

````cpp
/// Whether `id` is a debug-row id: three or more nonempty parts joined by dots
````

Before: `inline bool debug_id_valid(std::string_view id) {`

## Line 83

````cpp
/// (`<lab>.<section>.<name>`, such as `dotio.systems.move_enemies`), each of lowercase ASCII
````

Before: `inline bool debug_id_valid(std::string_view id) {`

## Line 84

````cpp
/// letters, digits and `_`.
````

Before: `inline bool debug_id_valid(std::string_view id) {`

## Line 102

````cpp
/// One part of a debug-row id made from a row's `label`: ASCII letters in lowercase, digits
````

Before: `inline std::string debug_id_part(std::string_view label) {`

## Line 103

````cpp
/// kept, and every run of other characters one `_`, none at either end (`RESET PARAMETERS`
````

Before: `inline std::string debug_id_part(std::string_view label) {`

## Line 104

````cpp
/// gives `reset_parameters`, `UPS (1/s)` gives `ups_1_s`). Empty when `label` has no letter or
````

Before: `inline std::string debug_id_part(std::string_view label) {`

## Line 105

````cpp
/// digit.
````

Before: `inline std::string debug_id_part(std::string_view label) {`

## Line 123

````cpp
/// The ids that more than one row of `rows` carries, each once, in sorted order; empty rows'
````

Before: `inline std::vector<std::string> duplicate_debug_ids(std::span<const DebugEntry> rows) {`

## Line 124

````cpp
/// ids are not counted. Pass the rows of every page and section of a session together: a
````

Before: `inline std::vector<std::string> duplicate_debug_ids(std::span<const DebugEntry> rows) {`

## Line 125

````cpp
/// session's ids are unique when this is empty.
````

Before: `inline std::vector<std::string> duplicate_debug_ids(std::span<const DebugEntry> rows) {`

## Line 139

````cpp
/// The row of `rows`, a contiguous range of DebugEntry such as a vector or a span, whose id is
````

Before: `template <std::ranges::contiguous_range Rows>`

## Line 140

````cpp
/// `id`, or nullptr when none is (also for an empty `id`): a `const DebugEntry *` for const
````

Before: `template <std::ranges::contiguous_range Rows>`

## Line 141

````cpp
/// rows. The pointer is valid while `rows` is not changed; a temporary vector is refused, so the
````

Before: `template <std::ranges::contiguous_range Rows>`

## Line 142

````cpp
/// pointer never outlives its rows.
````

Before: `template <std::ranges::contiguous_range Rows>`

## Line 155

````cpp
/// A setting with a fixed set of values, of which one is in effect, as a list of a debug
````

Before: `template <typename Value> struct DebugChoices {`

## Line 156

````cpp
/// menu (see DebugFolds::choices). `Value` is what the setting holds, usually an enum.
````

Before: `template <typename Value> struct DebugChoices {`

## Line 157

````cpp
///
````

Before: `template <typename Value> struct DebugChoices {`

## Line 158

````cpp
/// The functions borrow whatever made them, like a DebugEntry's.
````

Before: `template <typename Value> struct DebugChoices {`

## Line 160

````cpp
/// Text of the heading row, and the list's name among the lists of its DebugFolds.
````

Before: `std::string label;`

## Line 162

````cpp
/// The values, in the order of their rows.
````

Before: `std::vector<Value> values{};`

## Line 164

````cpp
/// Row text of a value; the heading shows the text of the value in effect.
````

Before: `std::function<std::string(Value)> name{};`

## Line 166

````cpp
/// The value in effect.
````

Before: `std::function<Value()> current{};`

## Line 168

````cpp
/// Applies the value of a clicked row, also when it is the one in effect.
````

Before: `std::function<void(Value)> choose{};`

## Line 170

````cpp
/// Nesting level of the heading; the values sit one level deeper.
````

Before: `int depth{1};`

## Line 172

````cpp
/// Explain card of the setting, for its heading and its value rows; empty for none.
````

Before: `std::string card{};`

## Line 176

````cpp
/// One section of a debug menu: the label of its heading, and what appends its rows.
````

Before: `struct DebugSection {`

## Line 179

````cpp
/// Appends the section's rows; called only while the section is open.
````

Before: `std::function<void(std::vector<DebugEntry> &)> add{};`

## Line 181

````cpp
/// Explain card of the section's heading row; empty for none.
````

Before: `std::string card{};`

## Line 185

````cpp
/// Remembers which section and which list of a debug menu are open, and makes their heading
````

Before: `class DebugFolds {`

## Line 186

````cpp
/// rows.
````

Before: `class DebugFolds {`

## Line 187

````cpp
///
````

Before: `class DebugFolds {`

## Line 188

````cpp
/// At most one section is open: opening one closes the other, and a click on the open one
````

Before: `class DebugFolds {`

## Line 189

````cpp
/// closes it. A list belongs to the section it was opened in and closes with it. Sections
````

Before: `class DebugFolds {`

## Line 190

````cpp
/// and lists are known by their labels, which must be unique among their kind. Not copyable,
````

Before: `class DebugFolds {`

## Line 191

````cpp
/// because the rows it makes refer to it.
````

Before: `class DebugFolds {`

## Line 194

````cpp
/// Starts with the section `open_section` open; empty for none.
````

Before: `explicit DebugFolds(std::string open_section = {}) : section_(std::move(open_section)) {}`

## Line 199

````cpp
/// The heading row of section `label`, at depth 0, explained by card `card`.
````

Before: `DebugEntry section(std::string label, std::string card = {}) {`

## Line 211

````cpp
/// Whether section `label` is open, so its rows belong in the menu.
````

Before: `bool section_open(std::string_view label) const { return section_ == label; }`

## Line 213

````cpp
/// The heading row of the list `label` at `depth`, showing `value`, the name of the
````

Before: `DebugEntry list(std::string label, std::function<std::string()> value, int depth = 1,`

## Line 214

````cpp
/// current choice, explained by card `card`. A click opens the list or closes it.
````

Before: `DebugEntry list(std::string label, std::function<std::string()> value, int depth = 1,`

## Line 225

````cpp
/// Whether the list `label` is open, so its choices belong in the menu.
````

Before: `bool list_open(std::string_view label) const { return list_ == label; }`

## Line 227

````cpp
/// Closes the open list; a choice row calls this after it applied its value.
````

Before: `void close_list() { list_.clear(); }`

## Line 229

````cpp
/// Appends the rows of the list `setting` to `entries`: its heading (see list()) and,
````

Before: `template <typename Value> void choices(std::vector<DebugEntry> &entries, DebugChoices<Value> setting) {`

## Line 230

````cpp
/// while the list is open, one choice row per value, active for the value in effect. A
````

Before: `template <typename Value> void choices(std::vector<DebugEntry> &entries, DebugChoices<Value> setting) {`

## Line 231

````cpp
/// click on a value passes it to `setting.choose` and then closes the list. Throws
````

Before: `template <typename Value> void choices(std::vector<DebugEntry> &entries, DebugChoices<Value> setting) {`

## Line 232

````cpp
/// std::invalid_argument for a missing function, before it appends anything.
````

Before: `template <typename Value> void choices(std::vector<DebugEntry> &entries, DebugChoices<Value> setting) {`

## Line 253

````cpp
/// Appends to `entries` the heading of every section of `sections`, in order, and below
````

Before: `void sections(std::vector<DebugEntry> &entries, std::initializer_list<DebugSection> sections) {`

## Line 254

````cpp
/// the heading of the one that is open its rows. Throws std::invalid_argument for a
````

Before: `void sections(std::vector<DebugEntry> &entries, std::initializer_list<DebugSection> sections) {`

## Line 255

````cpp
/// section without a function, before it appends anything.
````

Before: `void sections(std::vector<DebugEntry> &entries, std::initializer_list<DebugSection> sections) {`

## Line 271

````cpp
/// `value` for a menu row: three significant digits, and a whole number from 1000 on, so
````

Before: `inline std::string debug_number_text(float value) {`

## Line 272

````cpp
/// it stays short enough to end before the row's buttons.
````

Before: `inline std::string debug_number_text(float value) {`

## Line 282

````cpp
/// A check row over `flag`, which the row borrows: a click flips it.
````

Before: `inline DebugEntry debug_check(std::string label, bool &flag, int depth = 1) {`

## Line 291

````cpp
/// A check row for a debug layer over `flag`, which the row borrows, with a swatch of
````

Before: `inline DebugEntry debug_layer(std::string label, bool &flag, Color color, int depth = 1) {`

## Line 292

````cpp
/// `color`, the color the layer is drawn in.
````

Before: `inline DebugEntry debug_layer(std::string label, bool &flag, Color color, int depth = 1) {`

## Line 299

````cpp
/// How the buttons of a number row change its value.
````

Before: `struct DebugStep {`

## Line 301

````cpp
/// Inclusive limits; a step never leaves them.
````

Before: `float minimum, maximum;`

## Line 303

````cpp
/// Size of one step: a factor above 1 when `geometric`, otherwise an amount above 0.
````

Before: `float amount;`

## Line 305

````cpp
/// Whether a step multiplies or divides by `amount` instead of adding or subtracting it.
````

Before: `bool geometric{};`

## Line 309

````cpp
/// A number row over `value`, which the row borrows: it shows the value and its `[-]` and
````

Before: `inline DebugEntry debug_number(std::string label, float &value, DebugStep step, int depth = 1) {`

## Line 310

````cpp
/// `[+]` buttons step it within the limits of `step`. Throws std::invalid_argument for
````

Before: `inline DebugEntry debug_number(std::string label, float &value, DebugStep step, int depth = 1) {`

## Line 311

````cpp
/// limits that are not finite and ordered, or a step that would not change the value.
````

Before: `inline DebugEntry debug_number(std::string label, float &value, DebugStep step, int depth = 1) {`

## Line 319

````cpp
// Rounded to four decimals, so a step up and a step down return to the same value
````

Before: `return std::clamp(std::round(next * 10000) / 10000, step.minimum, step.maximum);`

## Line 320

````cpp
// instead of leaving the last bits of a float product behind.
````

Before: `return std::clamp(std::round(next * 10000) / 10000, step.minimum, step.maximum);`

## Line 330

````cpp
/// A number row over the whole number `value`, which the row borrows: its buttons add or
````

Before: `inline DebugEntry debug_count(std::string label, int &value, int minimum, int maximum, int depth = 1) {`

## Line 331

````cpp
/// subtract one within [`minimum`, `maximum`]. Throws std::invalid_argument when the limits
````

Before: `inline DebugEntry debug_count(std::string label, int &value, int minimum, int maximum, int depth = 1) {`

## Line 332

````cpp
/// are not ordered.
````

Before: `inline DebugEntry debug_count(std::string label, int &value, int minimum, int maximum, int depth = 1) {`

## Line 342

````cpp
/// A number row over a whole-number rate, such as ticks or frames per second: it shows
````

Before: `inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,`

## Line 343

````cpp
/// `get()`, its `[-]` and `[+]` buttons halve and double the rate, and a number typed over it
````

Before: `inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,`

## Line 344

````cpp
/// (see DebugMenu) sets it. Every new value is clamped to [`minimum`, `maximum`] before `set`
````

Before: `inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,`

## Line 345

````cpp
/// receives it, so the buttons halve and double from a typed value and stop at the limits.
````

Before: `inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,`

## Line 346

````cpp
/// The functions are borrowed like a DebugEntry's. Throws std::invalid_argument for a zero
````

Before: `inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,`

## Line 347

````cpp
/// minimum, limits that are not ordered, or a missing function.
````

Before: `inline DebugEntry debug_rate(std::string label, std::function<std::uint64_t()> get,`

## Line 359

````cpp
// Doubling above the maximum stops at it, without overflowing first.
````

Before: `.increase = [get, apply, maximum] { apply(get() > maximum / 2 ? maximum : get() * 2); },`

## Line 365

````cpp
/// Rows of a debug menu over a settings value that its owner hands out as a copy through
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 366

````cpp
/// `get` and takes back whole through `set`, such as settings a simulation validates before
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 367

````cpp
/// it applies them, where debug_check() and debug_number() would need a reference into it.
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 368

````cpp
/// A row reads the value through `get` whenever it is drawn or asked, and a click reads it,
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 369

````cpp
/// changes the copy and passes the copy to `set`, which may reject it: what `set` does with a
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 370

````cpp
/// value it rejects, such as keeping the old one and showing a message, is the owner's, and an
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 371

````cpp
/// exception from `set` reaches the caller of the row's function.
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 372

````cpp
///
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 373

````cpp
/// The rows hold copies of `get` and `set`, not this object, so a setter made for one menu
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 374

````cpp
/// build may go out of scope before its rows; whatever `get` and `set` refer to is borrowed
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 375

````cpp
/// like a DebugEntry's functions.
````

Before: `template <typename Settings> struct DebugSetter {`

## Line 377

````cpp
/// The value in effect, as a copy.
````

Before: `std::function<Settings()> get{};`

## Line 379

````cpp
/// Applies a whole new value.
````

Before: `std::function<void(Settings)> set{};`

## Line 382

````cpp
/// Reads the value, applies `edit` to the copy and passes the copy to `set`. Throws
````

Before: `void change(const std::function<void(Settings &)> &edit) const {`

## Line 383

````cpp
/// std::invalid_argument for a missing function, before it reads or writes.
````

Before: `void change(const std::function<void(Settings &)> &edit) const {`

## Line 389

````cpp
/// A check row over the member `flag` of the value: it is active while `flag` is set, and
````

Before: `DebugEntry check(std::string label, bool Settings::*flag, int depth = 1) const {`

## Line 390

````cpp
/// a click passes the value with `flag` flipped to `set`. Throws std::invalid_argument for
````

Before: `DebugEntry check(std::string label, bool Settings::*flag, int depth = 1) const {`

## Line 391

````cpp
/// a missing function or a null member.
````

Before: `DebugEntry check(std::string label, bool Settings::*flag, int depth = 1) const {`

## Line 403

````cpp
/// A number row: it shows `text` of the value, and its `[-]` and `[+]` buttons pass the
````

Before: `DebugEntry number(std::string label, std::function<std::string(const Settings &)> text,`

## Line 404

````cpp
/// value changed by `decrease` or `increase` to `set`. The edits keep their own limits
````

Before: `DebugEntry number(std::string label, std::function<std::string(const Settings &)> text,`

## Line 405

````cpp
/// and steps, so a setting with a rule of its own, such as one that moves in whole steps
````

Before: `DebugEntry number(std::string label, std::function<std::string(const Settings &)> text,`

## Line 406

````cpp
/// of another, keeps it. Throws std::invalid_argument for a missing function.
````

Before: `DebugEntry number(std::string label, std::function<std::string(const Settings &)> text,`

## Line 435

````cpp
/// A row of a debug menu as a tool sees it: its text and its nesting level.
````

Before: `struct DebugRowLabel {`

## Line 441

````cpp
/// The label and depth of every entry of `entries`, in order, for a tool or a test that
````

Before: `inline std::vector<DebugRowLabel> debug_row_labels(std::span<const DebugEntry> entries) {`

## Line 442

````cpp
/// finds a row by its label instead of its number.
````

Before: `inline std::vector<DebugRowLabel> debug_row_labels(std::span<const DebugEntry> entries) {`

## Line 450

````cpp
// namespace kinetra
````
