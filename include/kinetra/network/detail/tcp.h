#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>

namespace kinetra::tcp {

class Library {
  public:
    Library();
    ~Library();
    Library(const Library &) = delete;
    Library &operator=(const Library &) = delete;
};

enum class Outcome : std::uint8_t { moved, would_block, closed, failed };

struct Transfer {
    Outcome outcome{};
    std::size_t bytes{};
};

class Socket {
  public:
    Socket() = default;
    ~Socket();
    Socket(const Socket &) = delete;
    Socket &operator=(const Socket &) = delete;
    Socket(Socket &&other) noexcept;
    Socket &operator=(Socket &&other) noexcept;

    static Socket listen(std::uint16_t port, int waiting_clients);

    bool open() const { return handle_ != none; }
    void close();
    std::uint16_t port() const;

    Socket accept() const;
    Transfer read(std::span<char> bytes) const;
    Transfer write(std::span<const char> bytes) const;
    bool wait_readable(std::chrono::milliseconds wait) const;
    bool wait_writable(std::chrono::milliseconds wait) const;

  private:
    static constexpr std::intptr_t none = -1;
    explicit Socket(std::intptr_t handle) : handle_(handle) {}

    std::intptr_t handle_ = none;
};

}
