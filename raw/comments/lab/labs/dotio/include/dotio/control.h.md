# Comments of labs/dotio/include/dotio/control.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/control.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Dotio under the agent channel (SMB-M87/Kinetra#425): a run without a window that a program
````

Before: `#include "dotio/application.h"`

## Line 3

````cpp
// drives through kinetra::ControlInterpreter, and the one syntax of the object that `--inspect`
````

Before: `#include "dotio/application.h"`

## Line 4

````cpp
// and the channel's `inspect` name. Headless.
````

Before: `#include "dotio/application.h"`

## Line 25

````cpp
/// An enemy's pool slot and the lifetime in it, `SLOT-GENERATION`, as `--inspect` and the
````

Before: `struct InspectedEnemy {`

## Line 26

````cpp
/// channel's `inspect` name it.
````

Before: `struct InspectedEnemy {`

## Line 32

````cpp
/// The enemy that `object` names. Throws std::invalid_argument for other text.
````

Before: `inline InspectedEnemy inspected_enemy(std::string_view object) {`

## Line 44

````cpp
/// A Dotio run without a window that the agent channel drives: the application and a camera.
````

Before: `class ControlledRun {`

## Line 45

````cpp
/// One frame() runs the ticks its TimeControl lets it. It takes no input: the keys and the
````

Before: `class ControlledRun {`

## Line 46

````cpp
/// pointer become commands in the presentation layer (dotio::read_commands), so a run without a
````

Before: `class ControlledRun {`

## Line 47

````cpp
/// window moves no player.
````

Before: `class ControlledRun {`

## Line 50

````cpp
/// The run of `seed` at `difficulty`. Writes its menu changes as swap records and each
````

Before: `ControlledRun(std::uint32_t seed, Difficulty difficulty, kinetra::Log *log = nullptr)`

## Line 51

````cpp
/// command to `log`, when given, which must outlive the run.
````

Before: `ControlledRun(std::uint32_t seed, Difficulty difficulty, kinetra::Log *log = nullptr)`

## Line 60

````cpp
/// The ticks run since the start.
````

Before: `std::uint64_t ticks() const { return ticks_; }`

## Line 62

````cpp
/// Whether the channel's `quit` came.
````

Before: `bool quit() const { return quit_; }`

## Line 64

````cpp
/// The same, as a flag a loop watches (kinetra_lab::run_controlled).
````

Before: `const bool &quit_flag() const { return quit_; }`

## Line 67

````cpp
/// What the channel steers: Dotio's debug menu as it stands, Application::time(), the ticks
````

Before: `kinetra::ControlTarget target() {`

## Line 68

````cpp
/// run, an enemy by slot and generation (inspected_enemy), and the log.
````

Before: `kinetra::ControlTarget target() {`

## Line 88

````cpp
/// One frame of real time (Application::tick_seconds) without commands.
````

Before: `void frame() {`

## Line 104

````cpp
// namespace dotio
````
