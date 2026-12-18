# Comments of labs/shared/include/kinetra_lab/session.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/session.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 25

````cpp
/// Height in logical pixels that every Lab session keeps free at the bottom of the window
````

Before: `inline constexpr float statistics_space = 70;`

## Line 26

````cpp
/// for its statistics lines: the inspector ends above it (kinetra::inspector_area).
````

Before: `inline constexpr float statistics_space = 70;`

## Line 29

````cpp
/// Base of every Lab session. Lab applications leave through their settings panel (the
````

Before: `class Session : public kinetra::Session {`

## Line 30

````cpp
/// application's SCENARIOS, DIFFICULTY or BLUEPRINTS, or EXIT), the LAUNCHER button of the
````

Before: `class Session : public kinetra::Session {`

## Line 31

````cpp
/// page that leads to, an end screen's own LAUNCHER (Dotio's, #1056, which Escape takes too while
````

Before: `class Session : public kinetra::Session {`

## Line 32

````cpp
/// the card shows), or the window's close button; Escape never closes the window, because their
````

Before: `class Session : public kinetra::Session {`

## Line 33

````cpp
/// screens use it themselves.
````

Before: `class Session : public kinetra::Session {`

## Line 37

````cpp
/// One-line summary of the session's state (pause, counters, last action) for tests
````

Before: `virtual std::string status() = 0;`

## Line 38

````cpp
/// and diagnostics. The window title shows only the application's name, so this text
````

Before: `virtual std::string status() = 0;`

## Line 39

````cpp
/// is never on screen.
````

Before: `virtual std::string status() = 0;`

## Line 41

````cpp
/// The rows of the session's debug menu as they stand, top to bottom, whether the menu
````

Before: `virtual std::vector<kinetra::DebugRowLabel> debug_rows() { return {}; }`

## Line 42

````cpp
/// shows or not; empty when the session has none at the moment. For tools and tests
````

Before: `virtual std::vector<kinetra::DebugRowLabel> debug_rows() { return {}; }`

## Line 43

````cpp
/// that click a row by its label instead of its number. The rows change with every
````

Before: `virtual std::vector<kinetra::DebugRowLabel> debug_rows() { return {}; }`

## Line 44

````cpp
/// click that opens a section or a list, so ask again after one.
````

Before: `virtual std::vector<kinetra::DebugRowLabel> debug_rows() { return {}; }`

## Line 46

````cpp
/// What the last frame showed, for explain mode (kinetra_lab/guide.h): every element and
````

Before: `virtual const kinetra::ui::ExplainRegistry &explained() const {`

## Line 47

````cpp
/// world object with the id of its card. A test requires that each id is among cards().
````

Before: `virtual const kinetra::ui::ExplainRegistry &explained() const {`

## Line 48

````cpp
/// Empty for a session without the guide.
````

Before: `virtual const kinetra::ui::ExplainRegistry &explained() const {`

## Line 53

````cpp
/// The device the user acted with last, as the guide saw it in the latest frame
````

Before: `virtual kinetra::Device device() const { return kinetra::Device::none; }`

## Line 54

````cpp
/// (Guide::device()): its kind chooses the hints' words. None until the session overrides
````

Before: `virtual kinetra::Device device() const { return kinetra::Device::none; }`

## Line 55

````cpp
/// it.
````

Before: `virtual kinetra::Device device() const { return kinetra::Device::none; }`

## Line 57

````cpp
/// The sound effects queued since the last render(), oldest first (SoundCues::pending(),
````

Before: `virtual std::span<const SoundCues::Cue> sounds() const { return {}; }`

## Line 58

````cpp
/// labs/README.md, "Sound"): for tests, which see a moment's effect without a sound device.
````

Before: `virtual std::span<const SoundCues::Cue> sounds() const { return {}; }`

## Line 59

````cpp
/// Empty for a session that plays none.
````

Before: `virtual std::span<const SoundCues::Cue> sounds() const { return {}; }`

## Line 61

````cpp
/// Every explain card of the application, from the card blocks of its cards page
````

Before: `virtual const kinetra::ui::CardCatalog &cards() const {`

## Line 62

````cpp
/// (`labs/<lab>/docs/cards.md`).
````

Before: `virtual const kinetra::ui::CardCatalog &cards() const {`

## Line 67

````cpp
/// From now on, every frame runs all the ticks that fell due, whatever they cost.
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 68

````cpp
///
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 69

````cpp
/// By default a frame runs at most the ticks that fit in tick_share of its interval, at
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 70

````cpp
/// the cost the earlier ticks took in wall-clock time (kinetra::TickBudget), and drops
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 71

````cpp
/// the rest, so a slow machine slows the simulation down instead of the window. That
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 72

````cpp
/// cost differs between runs, and with it the ticks a frame runs. A tool that must draw
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 73

````cpp
/// the same picture on every run, such as the capture tool, calls this right after it
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 74

````cpp
/// creates the session; the frame then takes as long as its ticks need.
````

Before: `void run_every_due_tick() { every_due_tick_ = true; }`

## Line 76

````cpp
/// Whether run_every_due_tick() was called.
````

Before: `bool runs_every_due_tick() const { return every_due_tick_; }`

## Line 78

````cpp
/// Gives the session the run's log (kinetra_lab::RunLog), which the program owns and keeps
````

Before: `void attach_log(kinetra::Log *log) { log_ = log; }`

## Line 79

````cpp
/// alive while the session runs; null, the default, logs nothing. The launcher attaches it
````

Before: `void attach_log(kinetra::Log *log) { log_ = log; }`

## Line 80

````cpp
/// to every lab session it starts (launcher::Options::log). With it, the session sets the
````

Before: `void attach_log(kinetra::Log *log) { log_ = log; }`

## Line 81

````cpp
/// log's time every frame (log_time()), writes every change made through its debug menu as
````

Before: `void attach_log(kinetra::Log *log) { log_ = log; }`

## Line 82

````cpp
/// a swap record (logged()) and, in i4sim and Evo, its events, as the runs without a window
````

Before: `void attach_log(kinetra::Log *log) { log_ = log; }`

## Line 83

````cpp
/// do.
````

Before: `void attach_log(kinetra::Log *log) { log_ = log; }`

## Line 85

````cpp
/// The log attach_log() gave; null for none.
````

Before: `kinetra::Log *log() const { return log_; }`

## Line 89

````cpp
/// The most ticks a frame of `interval` seconds may run: what `budget` allows in
````

Before: `std::uint64_t frame_tick_limit(const kinetra::TickBudget &budget, double interval) const {`

## Line 90

````cpp
/// tick_share of it, or no limit after run_every_due_tick(). Throws
````

Before: `std::uint64_t frame_tick_limit(const kinetra::TickBudget &budget, double interval) const {`

## Line 91

````cpp
/// std::invalid_argument for a negative or non-finite interval, as TickBudget does.
````

Before: `std::uint64_t frame_tick_limit(const kinetra::TickBudget &budget, double interval) const {`

## Line 97

````cpp
/// Sets the attached log's time to `ticks`, the ticks the simulation has run, and the
````

Before: `void log_time(std::uint64_t ticks) {`

## Line 98

````cpp
/// session's frame, which counts up by one per call: call it once per frame before the
````

Before: `void log_time(std::uint64_t ticks) {`

## Line 99

````cpp
/// frame's input acts, and the records of a change made through the menu then carry the tick
````

Before: `void log_time(std::uint64_t ticks) {`

## Line 100

````cpp
/// the change takes effect before. Does nothing without a log.
````

Before: `void log_time(std::uint64_t ticks) {`

## Line 106

````cpp
/// `rows`, a debug menu's rows with their ids (kinetra_lab::name_rows()), each change
````

Before: `std::vector<kinetra::DebugEntry> logged(std::vector<kinetra::DebugEntry> rows) const {`

## Line 107

````cpp
/// through them written to the attached log as a `debug.swap` record at the log's time
````

Before: `std::vector<kinetra::DebugEntry> logged(std::vector<kinetra::DebugEntry> rows) const {`

## Line 108

````cpp
/// (kinetra::log_swaps()); `rows` unchanged without a log. Wrap the rows a click acts on.
````

Before: `std::vector<kinetra::DebugEntry> logged(std::vector<kinetra::DebugEntry> rows) const {`

## Line 121

````cpp
/// Where a click acts on the debug-menu row labelled `label` among `rows` (a session's
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 122

````cpp
/// Session::debug_rows()), with the menu where the settings panel places it
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 123

````cpp
/// (kinetra::SettingsOverlay::debug_menu_origin) in a window of `viewport` logical pixels: on
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 124

````cpp
/// its label (kinetra::DebugMenu::row_point), or at panel x `panel_x` when given, such as a
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 125

````cpp
/// stepper button. For tools and tests that click a row by its label. Throws
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 126

````cpp
/// std::runtime_error when no row has `label` (debug_row, which lists the rows) or when the
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 127

````cpp
/// row lies below the window's bottom edge, where a click would miss it: the open sections
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 128

````cpp
/// make the menu longer than the window.
````

Before: `inline kinetra::Vec2 debug_row_point(kinetra::Vec2 viewport, std::span<const kinetra::DebugRowLabel> rows,`

## Line 142

````cpp
// namespace kinetra_lab
````
