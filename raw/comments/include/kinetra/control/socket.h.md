# Comments of include/kinetra/control/socket.h

Raw material, not published: the comments removed from `include/kinetra/control/socket.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The agent channel over a local TCP socket: lines in, lines out, one client at a time, on
````

Before: `#include <chrono>`

## Line 3

````cpp
// 127.0.0.1 only. The project's own code over POSIX sockets and Winsock; no library.
````

Before: `#include <chrono>`

## Line 17

````cpp
/// A listening socket on 127.0.0.1 that carries the agent channel's lines
````

Before: `class ControlSocket {`

## Line 18

````cpp
/// (kinetra/control/interpreter.h): it accepts one client at a time, splits what the client
````

Before: `class ControlSocket {`

## Line 19

````cpp
/// sends into lines, and sends each answer as a line.
````

Before: `class ControlSocket {`

## Line 20

````cpp
///
````

Before: `class ControlSocket {`

## Line 21

````cpp
/// Never blocks longer than the wait a call is given: a run polls it once per frame (wait 0),
````

Before: `class ControlSocket {`

## Line 22

````cpp
/// or, paused and headless, waits on it. A client that leaves frees the socket for the next;
````

Before: `class ControlSocket {`

## Line 23

````cpp
/// its complete lines are still returned (their answers go nowhere), and what it sent without a
````

Before: `class ControlSocket {`

## Line 24

````cpp
/// final line break is dropped, as is a client whose line grows past max_line_bytes. Lines end at `\n`; a
````

Before: `class ControlSocket {`

## Line 25

````cpp
/// `\r` before it is dropped. Not thread-safe. On the web there is no socket: the constructor throws.
````

Before: `class ControlSocket {`

## Line 28

````cpp
/// The longest line it buffers: a client that sends more without a line break is dropped.
````

Before: `static constexpr std::size_t max_line_bytes = 64 * 1024;`

## Line 31

````cpp
/// Listens on 127.0.0.1 at `port`; 0 lets the system choose a free one (see port()).
````

Before: `explicit ControlSocket(std::uint16_t port);`

## Line 32

````cpp
/// Throws std::runtime_error when the port cannot be opened, such as one already in use.
````

Before: `explicit ControlSocket(std::uint16_t port);`

## Line 40

````cpp
/// The port it listens on: the one given, or the one the system chose for 0.
````

Before: `std::uint16_t port() const;`

## Line 42

````cpp
/// Whether a client is connected.
````

Before: `bool connected() const;`

## Line 45

````cpp
/// Waits at most `wait` until a client connects or sends something, accepts a waiting
````

Before: `std::vector<std::string> receive(std::chrono::milliseconds wait = std::chrono::milliseconds{});`

## Line 46

````cpp
/// client when none is connected, and returns the complete lines received, in order,
````

Before: `std::vector<std::string> receive(std::chrono::milliseconds wait = std::chrono::milliseconds{});`

## Line 47

````cpp
/// without their line breaks. Returns at once when it has lines.
````

Before: `std::vector<std::string> receive(std::chrono::milliseconds wait = std::chrono::milliseconds{});`

## Line 49

````cpp
/// Whether the last receive() accepted a new client: the lines it returned are that
````

Before: `bool accepted() const;`

## Line 50

````cpp
/// client's first, and nothing sent before belongs to it.
````

Before: `bool accepted() const;`

## Line 52

````cpp
/// Sends `line` and a line break to the client; with no client, or one that left, it is
````

Before: `void send(std::string_view line);`

## Line 53

````cpp
/// dropped.
````

Before: `void send(std::string_view line);`

## Line 61

````cpp
/// One frame of the channel: hands the lines that arrived to `interpreter` and sends back the
````

Before: `bool serve(ControlSocket &socket, ControlInterpreter &interpreter,`

## Line 62

````cpp
/// answers that are ready (ControlInterpreter::submit and drain). When a new client connects,
````

Before: `bool serve(ControlSocket &socket, ControlInterpreter &interpreter,`

## Line 63

````cpp
/// the interpreter forgets what the last one left (ControlInterpreter::forget), so each client
````

Before: `bool serve(ControlSocket &socket, ControlInterpreter &interpreter,`

## Line 64

````cpp
/// gets only its own answers. Waits at most `wait` for a line when nothing is queued. Returns
````

Before: `bool serve(ControlSocket &socket, ControlInterpreter &interpreter,`

## Line 65

````cpp
/// whether a client is connected.
````

Before: `bool serve(ControlSocket &socket, ControlInterpreter &interpreter,`

## Line 69

````cpp
// namespace kinetra
````
