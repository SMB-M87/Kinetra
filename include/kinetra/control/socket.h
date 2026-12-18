#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace kinetra {

class ControlInterpreter;

class ControlSocket {
  public:
    static constexpr std::size_t max_line_bytes = 64 * 1024;

    explicit ControlSocket(std::uint16_t port);
    ~ControlSocket();
    ControlSocket(const ControlSocket &) = delete;
    ControlSocket &operator=(const ControlSocket &) = delete;
    ControlSocket(ControlSocket &&) noexcept;
    ControlSocket &operator=(ControlSocket &&) noexcept;

    std::uint16_t port() const;
    bool connected() const;

    std::vector<std::string> receive(std::chrono::milliseconds wait = std::chrono::milliseconds{});
    bool accepted() const;
    void send(std::string_view line);

  private:
    struct State;
    std::unique_ptr<State> state_;
};

bool serve(ControlSocket &socket, ControlInterpreter &interpreter,
           std::chrono::milliseconds wait = std::chrono::milliseconds{});

}
