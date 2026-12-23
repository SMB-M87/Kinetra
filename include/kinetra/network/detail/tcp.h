#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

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

enum class Attempt : std::uint8_t { pending, done, failed };

std::optional<std::uint32_t> ipv4_address(std::string_view host);

class Socket {
  public:
    Socket() = default;
    ~Socket();
    Socket(const Socket &) = delete;
    Socket &operator=(const Socket &) = delete;
    Socket(Socket &&other) noexcept;
    Socket &operator=(Socket &&other) noexcept;

    static Socket listen(std::uint16_t port, int waiting_clients);
    static Socket connect(std::uint32_t address, std::uint16_t port);

    bool open() const { return handle_ != none; }
    void close();
    std::uint16_t port() const;

    Attempt attempt() const;
    bool finish_writing() const;
    bool unbroken() const;
    void send_small_packets_at_once() const;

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
