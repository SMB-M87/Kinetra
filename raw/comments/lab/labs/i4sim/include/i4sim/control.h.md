# Comments of labs/i4sim/include/i4sim/control.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/control.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// i4sim under the agent channel (SMB-M87/Kinetra#425): a factory without a window that a
````

Before: `#include "i4sim/controller.h"`

## Line 3

````cpp
// program drives through kinetra::ControlInterpreter, and the one syntax of the object that
````

Before: `#include "i4sim/controller.h"`

## Line 4

````cpp
// `--inspect` and the channel's `inspect` name. Headless.
````

Before: `#include "i4sim/controller.h"`

## Line 28

````cpp
/// The mover that `object` names among `simulation`'s fleet, as `--inspect` and the channel's
````

Before: `inline std::size_t inspected_mover(const Simulation &simulation, std::string_view object) {`

## Line 29

````cpp
/// `inspect` take it: a mover's id, or else its index in the fleet. Throws
````

Before: `inline std::size_t inspected_mover(const Simulation &simulation, std::string_view object) {`

## Line 30

````cpp
/// std::invalid_argument for an id no mover has, an index past the fleet, or a number too
````

Before: `inline std::size_t inspected_mover(const Simulation &simulation, std::string_view object) {`

## Line 31

````cpp
/// large.
````

Before: `inline std::size_t inspected_mover(const Simulation &simulation, std::string_view object) {`

## Line 47

````cpp
/// A factory without a window that the agent channel drives: a FactoryController with its
````

Before: `class ControlledRun {`

## Line 48

````cpp
/// blueprint loaded and running, a camera, and a scripted keyboard and mouse whose frames the
````

Before: `class ControlledRun {`

## Line 49

````cpp
/// controller reads as a window's (FactoryController::run_frame). One frame() lasts one tick at
````

Before: `class ControlledRun {`

## Line 50

````cpp
/// the controller's UPS and runs the ticks its TimeControl lets it.
````

Before: `class ControlledRun {`

## Line 53

````cpp
/// The factory of `blueprint` from `seed` at `updates_per_second`. Writes its menu changes as
````

Before: `ControlledRun(const std::filesystem::path &blueprint, std::uint32_t seed, unsigned updates_per_second,`

## Line 54

````cpp
/// swap records and each command to `log`, when given, which must outlive the run. Throws
````

Before: `ControlledRun(const std::filesystem::path &blueprint, std::uint32_t seed, unsigned updates_per_second,`

## Line 55

````cpp
/// std::runtime_error with the controller's message when the blueprint does not load.
````

Before: `ControlledRun(const std::filesystem::path &blueprint, std::uint32_t seed, unsigned updates_per_second,`

## Line 66

````cpp
/// Whether the channel's `quit` came, or the blueprint closed.
````

Before: `bool quit() const { return quit_; }`

## Line 68

````cpp
/// The same, as a flag a loop watches (kinetra_lab::run_controlled).
````

Before: `const bool &quit_flag() const { return quit_; }`

## Line 71

````cpp
/// What the channel steers: i4sim's debug menu as it stands, the controller's time, the
````

Before: `kinetra::ControlTarget target() {`

## Line 72

````cpp
/// simulation's ticks, a mover by id or index (inspected_mover), the scripted input, and
````

Before: `kinetra::ControlTarget target() {`

## Line 73

````cpp
/// the log.
````

Before: `kinetra::ControlTarget target() {`

## Line 93

````cpp
/// One frame of one tick's length: the controller's frame with the scripted input.
````

Before: `void frame() {`

## Line 110

````cpp
// namespace i4sim
````
