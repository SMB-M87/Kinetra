# Comments of labs/shared/include/kinetra_lab/control.h

Raw material, not published: the comments removed from `labs/shared/include/kinetra_lab/control.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// The agent channel's command line, the same in every lab (SMB-M87/Kinetra#425): the flags
````

Before: `namespace kinetra_lab {`

## Line 18

````cpp
/// that open it, and the headless run it drives. The channel itself, its commands and answers,
````

Before: `namespace kinetra_lab {`

## Line 19

````cpp
/// is Kinetra's (kinetra/control/interpreter.h); a lab fills a kinetra::ControlTarget.
````

Before: `namespace kinetra_lab {`

## Line 22

````cpp
/// What the channel's flags asked for.
````

Before: `struct ControlOptions {`

## Line 24

````cpp
/// `--control-port N`: the port on 127.0.0.1 the run listens on; 0 lets the system choose.
````

Before: `std::optional<std::uint16_t> port{};`

## Line 25

````cpp
/// None: no channel, the default.
````

Before: `std::optional<std::uint16_t> port{};`

## Line 29

````cpp
/// The usage text of the channel's flags, for a program's usage line.
````

Before: `inline constexpr std::string_view control_usage = "[--control-port N]";`

## Line 32

````cpp
/// Reads `--control-port N` into `options`: true when `option` is it, false for any other
````

Before: `inline bool control_argument(std::string_view option, std::string_view value, ControlOptions &options) {`

## Line 33

````cpp
/// option. Throws std::invalid_argument for a port that is not a whole number up to 65535.
````

Before: `inline bool control_argument(std::string_view option, std::string_view value, ControlOptions &options) {`

## Line 41

````cpp
/// The one syntax of `--inspect` and of the channel's `inspect`: `--inspect OBJECT` names one
````

Before: `inline constexpr std::string_view inspect_usage = "--inspect OBJECT";`

## Line 42

````cpp
/// object in the lab's own words (Demo `X,Y`, a home; Dotio `SLOT-GENERATION`; i4sim a mover's
````

Before: `inline constexpr std::string_view inspect_usage = "--inspect OBJECT";`

## Line 43

````cpp
/// id or index; Evo an animal's id), and the channel's `inspect OBJECT` takes the same words, so
````

Before: `inline constexpr std::string_view inspect_usage = "--inspect OBJECT";`

## Line 44

````cpp
/// a trace and a session read the same object.
````

Before: `inline constexpr std::string_view inspect_usage = "--inspect OBJECT";`

## Line 47

````cpp
/// A headless run under the channel on `socket`: until `quit` is true, serves the socket
````

Before: `inline void run_controlled(kinetra::ControlSocket &socket, kinetra::ControlInterpreter &interpreter,`

## Line 48

````cpp
/// (kinetra::serve) and runs one `frame`, which runs the ticks `time` lets it. The run starts
````

Before: `inline void run_controlled(kinetra::ControlSocket &socket, kinetra::ControlInterpreter &interpreter,`

## Line 49

````cpp
/// paused, so nothing happens before the agent asks: `step`, `run-to` or `resume`. While nothing
````

Before: `inline void run_controlled(kinetra::ControlSocket &socket, kinetra::ControlInterpreter &interpreter,`

## Line 50

````cpp
/// is due it waits on the socket instead of spinning.
````

Before: `inline void run_controlled(kinetra::ControlSocket &socket, kinetra::ControlInterpreter &interpreter,`

## Line 63

````cpp
/// The same on a socket it opens on 127.0.0.1 at `port`, after writing `Control port: N` to
````

Before: `inline void run_controlled(std::uint16_t port, kinetra::ControlInterpreter &interpreter,`

## Line 64

````cpp
/// `out`, so an agent that asked for port 0 learns the one the system chose. Throws
````

Before: `inline void run_controlled(std::uint16_t port, kinetra::ControlInterpreter &interpreter,`

## Line 65

````cpp
/// std::runtime_error when the port cannot be opened.
````

Before: `inline void run_controlled(std::uint16_t port, kinetra::ControlInterpreter &interpreter,`

## Line 74

````cpp
// namespace kinetra_lab
````
