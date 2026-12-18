# Comments of labs/shared/tests/shared_tests.cpp

Raw material, not published: the comments removed from `labs/shared/tests/shared_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Window-free tests for the policy shared by the Lab applications
````

Before: `#include "kinetra_lab/arguments.h"`

## Line 2

````cpp
// (labs/shared/include/kinetra_lab/): the shared actions and their key binding (input.h), the
````

Before: `#include "kinetra_lab/arguments.h"`

## Line 3

````cpp
// labels and limits of the debug-menu rows every application shows and their ids (debug.h),
````

Before: `#include "kinetra_lab/arguments.h"`

## Line 4

````cpp
// the session's log of its swaps (session.h), the settings rows (settings.h), numbers from the command line
````

Before: `#include "kinetra_lab/arguments.h"`

## Line 5

````cpp
// (arguments.h) and the inspector trace's records (inspector_trace.h). The mechanisms these rows
````

Before: `#include "kinetra_lab/arguments.h"`

## Line 6

````cpp
// and bindings use are Kinetra's and are tested there.
````

Before: `#include "kinetra_lab/arguments.h"`

## Line 38

````cpp
/// The frame in which `keys` go down together, and are held.
````

Before: `kinetra::Input holding(std::initializer_list<kinetra::Key> keys) {`

## Line 45

````cpp
// namespace
````

Before: `TEST_CASE("wasd and arrows map to the same world direction") {`

## Line 71

````cpp
// direction() reads the same binding, so this shows that both read one binding; the direction
````

Before: `TEST_CASE("the shared actions move as direction() does") {`

## Line 72

````cpp
// cases above pin its keys.
````

Before: `TEST_CASE("the shared actions move as direction() does") {`

## Line 107

````cpp
// The keys the browser keeps are no time key.
````

Before: `for (const Key key : {Key::escape, Key::tab})`

## Line 121

````cpp
// A held key acts once, in the frame it goes down.
````

Before: `kinetra_lab::read_time_keys(synthetic.next_frame(), time, true);`

## Line 139

````cpp
// V halves the speed down to 1/8 and then goes back to the base rate.
````

Before: `for (const double speed : {0.5, 0.25, 0.125, 1.0}) {`

## Line 149

````cpp
// Space and T in one frame: the step still runs one tick, from a paused run.
````

Before: `synthetic.press(Key::space);`

## Line 245

````cpp
// A row found by its label counts MY DATA's rows before the help sections, and none before VOLUME.
````

Before: `CHECK(kinetra_lab::settings_row("SOUND", 2) == 4);`

## Line 295

````cpp
// A menu longer than the window: the menu scales with the window's height, so only a
````

Before: `std::vector<kinetra::DebugRowLabel> long_menu;`

## Line 296

````cpp
// long section reaches below its edge. The first such row is refused, the one above it
````

Before: `std::vector<kinetra::DebugRowLabel> long_menu;`

## Line 297

````cpp
// is not.
````

Before: `std::vector<kinetra::DebugRowLabel> long_menu;`

## Line 424

````cpp
// From `first` on only: the rows before keep no id, yet set the section.
````

Before: `std::vector<DebugEntry> later{{.label = "MOTION", .kind = DebugEntryKind::group},`

## Line 433

````cpp
/// A lab session with nothing to show, which hands out its log helpers to the test.
````

Before: `class LoggedSession final : public kinetra_lab::Session {`

## Line 443

````cpp
// namespace
````

Before: `TEST_CASE("a lab session writes a switch through its menu at the tick and frame of its log time") {`

## Line 453

````cpp
// Without a log the rows stay as they are and nothing is written.
````

Before: `session.log_time(3);`

## Line 485

````cpp
// Through a run-time value, so the compiler cannot fold the parse.
````

Before: `const std::vector<std::string> texts{"0", "42", "4294967295", "-7", "100000"};`

## Line 506

````cpp
// What std::stoi and std::stoull let through or answer with their own name.
````

Before: `for (const std::string text : {"", "abc", "+5", " 5", "5 ", "5x", "0x10", "1e3", "5.0", "--5"}) {`

## Line 526

````cpp
// SoundSettings::ui switches only the interface's click (SMB-M87/Kinetra-Lab#946): a game
````

Before: `auto settings = std::make_shared<kinetra::SoundSettings>();`

## Line 527

````cpp
// cue such as Dotio's hit() still queues with UI sounds switched off.
````

Before: `auto settings = std::make_shared<kinetra::SoundSettings>();`

## Line 537

````cpp
// The run switches UI sounds off again through the shared settings: the next click is silent.
````

Before: `settings->ui = true;`

## Line 568

````cpp
// Since SMB-M87/Kinetra-Lab#946 the UI kit's sounds are the felt set (sounds::ui) and
````

Before: `auto settings = std::make_shared<kinetra::SoundSettings>();`

## Line 569

````cpp
// SoundSettings::ui is on by default: a lab's interface click is that set's click, the same
````

Before: `auto settings = std::make_shared<kinetra::SoundSettings>();`

## Line 570

````cpp
// one run_launcher() plays for its menu, so the launcher and the labs sound alike.
````

Before: `auto settings = std::make_shared<kinetra::SoundSettings>();`
