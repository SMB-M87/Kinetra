# Comments of tests/control_tests.cpp

Raw material, not published: the comments removed from `tests/control_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for the agent channel: TimeControl's step N and run to tick N
````

Before: `#include <kinetra/control/interpreter.h>`

## Line 2

````cpp
// (include/kinetra/view/time_control.h), the inspector's typed value
````

Before: `#include <kinetra/control/interpreter.h>`

## Line 3

````cpp
// (include/kinetra/view/inspector.h), the command interpreter
````

Before: `#include <kinetra/control/interpreter.h>`

## Line 4

````cpp
// (include/kinetra/control/interpreter.h) and the local socket (include/kinetra/control/socket.h).
````

Before: `#include <kinetra/control/interpreter.h>`

## Line 48

````cpp
/// A run as small as a lab's: a tick count, a check, a number, a button, an inspector and a
````

Before: `struct Run {`

## Line 49

````cpp
/// device; one frame runs the ticks TimeControl lets it.
````

Before: `struct Run {`

## Line 103

````cpp
/// One frame: at most `budget` ticks while running.
````

Before: `void frame(std::uint64_t budget = 4) {`

## Line 121

````cpp
// namespace
````

Before: `TEST_CASE("time control queues N single ticks") {`

## Line 341

````cpp
// The socket needs a network stack; on the web ControlSocket throws (the last case).
````

Before: `#if !defined(__EMSCRIPTEN__)`

## Line 368

````cpp
/// A blocking client of 127.0.0.1:`port`, as an agent's script would be.
````

Before: `struct Client {`

## Line 390

````cpp
/// The next line, while `serve` runs the other end.
````

Before: `template <typename Serve> std::string line(Serve &&serve) {`

## Line 415

````cpp
// namespace
````

Before: `TEST_CASE("the socket carries the commands and answers of a run on 127.0.0.1") {`

## Line 456

````cpp
// !defined(__EMSCRIPTEN__)
````

Before: `TEST_CASE("a failed step or run-to leaves the run's time as it was") {`

## Line 458

````cpp
// Tester's cases (SMB-M87/Kinetra#470): the contract's promises a careless channel breaks.
````

Before: `TEST_CASE("a failed step or run-to leaves the run's time as it was") {`

## Line 500

````cpp
// a person resumes the run
````

Before: `const auto ready = control.drain();`

## Line 608

````cpp
/// Serves `socket` frame by frame until `client` has `count` lines or 200 frames passed.
````

Before: `std::vector<std::string> lines_after(Client &client, std::size_t count, const std::function<void()> &serve) {`

## Line 616

````cpp
// namespace
````

Before: `TEST_CASE("the socket joins a line sent in pieces and answers each line of one send") {`

## Line 636

````cpp
// `printf 'pause\n' | nc -q1 127.0.0.1 <port>`: the client sends, closes its sending side
````

Before: `Run run;`

## Line 637

````cpp
// and reads the answers.
````

Before: `Run run;`

## Line 686

````cpp
// The client is gone; sending to it must drop the line, not end the process.
````

Before: `for (int i = 0; i < 20 && socket.connected(); ++i)`

## Line 759

````cpp
// !defined(__EMSCRIPTEN__)
````
