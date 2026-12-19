# Comments of labs/demo/include/demo/control.h

Raw material, not published: the comments removed from `labs/demo/include/demo/control.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Demo under the agent channel (SMB-M87/Kinetra#425): a run without a window that a program
````

Before: `#include "demo/application.h"`

## Line 3

````cpp
// drives through kinetra::ControlInterpreter, and the one syntax of the object that `--inspect`
````

Before: `#include "demo/application.h"`

## Line 4

````cpp
// and the channel's `inspect` name. Headless.
````

Before: `#include "demo/application.h"`

## Line 29

````cpp
/// The home of the agent that `object` names, `X,Y` in world units, as `--inspect X,Y` and the
````

Before: `inline kinetra::Vec2 inspected_home(std::string_view object) {`

## Line 30

````cpp
/// channel's `inspect X,Y` take it. Throws std::invalid_argument for other text.
````

Before: `inline kinetra::Vec2 inspected_home(std::string_view object) {`

## Line 44

````cpp
/// A Demo run without a window that the agent channel drives: the application and its debug
````

Before: `class ControlledRun {`

## Line 45

````cpp
/// choices, a camera, and a scripted keyboard and mouse whose frames become the frame's
````

Before: `class ControlledRun {`

## Line 46

````cpp
/// commands as a window's would. One frame() runs the ticks its TimeControl lets it.
````

Before: `class ControlledRun {`

## Line 49

````cpp
/// The run of `scenario` from `seed`, with Demo's starting agents. Writes its menu changes
````

Before: `ControlledRun(std::uint32_t seed, Scenario scenario, kinetra::Log *log = nullptr)`

## Line 50

````cpp
/// as swap records and each command to `log`, when given, which must outlive the run.
````

Before: `ControlledRun(std::uint32_t seed, Scenario scenario, kinetra::Log *log = nullptr)`

## Line 59

````cpp
/// The ticks run since the start.
````

Before: `std::uint64_t ticks() const { return ticks_; }`

## Line 61

````cpp
/// Whether the channel's `quit` came.
````

Before: `bool quit() const { return quit_; }`

## Line 63

````cpp
/// The same, as a flag a loop watches (kinetra_lab::run_controlled).
````

Before: `const bool &quit_flag() const { return quit_; }`

## Line 66

````cpp
/// What the channel steers: Demo's debug menu as it stands, Application::time(), the ticks
````

Before: `kinetra::ControlTarget target() {`

## Line 67

````cpp
/// run, the agent at a home (inspected_home), the scripted input, and the log.
````

Before: `kinetra::ControlTarget target() {`

## Line 87

````cpp
/// One frame of real time (tick_seconds): the scripted input's frame becomes the commands,
````

Before: `void frame() {`

## Line 88

````cpp
/// the debug choices complete them, and the application advances.
````

Before: `void frame() {`

## Line 110

````cpp
// namespace demo
````
