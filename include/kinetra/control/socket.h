#pragma once
// The agent channel over a local TCP socket: lines in, lines out, one client at a time, on
// 127.0.0.1 only. The project's own code over POSIX sockets and Winsock; no library.

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {

class ControlInterpreter;

/// A listening socket on 127.0.0.1 that carries the agent channel's lines
/// (kinetra/control/interpreter.h): it accepts one client at a time, splits what the client
/// sends into lines, and sends each answer as a line.
///
/// Never blocks longer than the wait a call is given: a run polls it once per frame (wait 0),
/// or, paused and headless, waits on it. A client that leaves frees the socket for the next;
/// its complete lines are still returned (their answers go nowhere), and what it sent without a
/// final line break is dropped. Lines end at `\n`; a `\r` before it is
/// dropped. Not thread-safe. On the web there is no socket: the constructor throws.
class ControlSocket {
  public:
    /// Listens on 127.0.0.1 at `port`; 0 lets the system choose a free one (see port()).
    /// Throws std::runtime_error when the port cannot be opened, such as one already in use.
    explicit ControlSocket(std::uint16_t port);
    ~ControlSocket();
    ControlSocket(const ControlSocket &) = delete;
    ControlSocket &operator=(const ControlSocket &) = delete;
    ControlSocket(ControlSocket &&) noexcept;
    ControlSocket &operator=(ControlSocket &&) noexcept;

    /// The port it listens on: the one given, or the one the system chose for 0.
    std::uint16_t port() const;
    /// Whether a client is connected.
    bool connected() const;

    /// Waits at most `wait` until a client connects or sends something, accepts a waiting
    /// client when none is connected, and returns the complete lines received, in order,
    /// without their line breaks. Returns at once when it has lines.
    std::vector<std::string> receive(std::chrono::milliseconds wait = std::chrono::milliseconds{});
    /// Sends `line` and a line break to the client; with no client, or one that left, it is
    /// dropped.
    void send(std::string_view line);

  private:
    struct State;
    std::unique_ptr<State> state_;
};

/// One frame of the channel: hands the lines that arrived to `interpreter` and sends back the
/// answers that are ready (ControlInterpreter::submit and drain). Waits at most `wait` for a
/// line when nothing is queued. Returns whether a client is connected.
bool serve(ControlSocket &socket, ControlInterpreter &interpreter,
           std::chrono::milliseconds wait = std::chrono::milliseconds{});

} // namespace kinetra
