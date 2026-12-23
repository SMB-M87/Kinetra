#include "kinetra/network/detail/tcp.h"

#if !defined(__EMSCRIPTEN__)

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace kinetra::tcp {
namespace {

#if defined(_WIN32)
using Native = SOCKET;
using Length = int;
void close_native(Native handle) {
    closesocket(handle);
}
bool would_block() {
    return WSAGetLastError() == WSAEWOULDBLOCK;
}
bool prepare(Native handle) {
    u_long on = 1;
    return ioctlsocket(handle, static_cast<long>(FIONBIO), &on) == 0;
}
int select_range(Native) {
    return 0;
}
#else
using Native = int;
using Length = std::size_t;
void close_native(Native handle) {
    ::close(handle);
}
bool would_block() {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
}
bool prepare(Native handle) {
    const int flags = ::fcntl(handle, F_GETFL, 0);
    return flags >= 0 && ::fcntl(handle, F_SETFL, flags | O_NONBLOCK) == 0 &&
           ::fcntl(handle, F_SETFD, FD_CLOEXEC) == 0;
}
int select_range(Native handle) {
    return handle + 1;
}
#endif

#if defined(MSG_NOSIGNAL)
constexpr int send_flags = MSG_NOSIGNAL;
#else
constexpr int send_flags = 0;
#endif

Native native(std::intptr_t handle) {
    return static_cast<Native>(handle);
}

Length length_of(std::size_t bytes) {
    return static_cast<Length>(std::min(bytes, static_cast<std::size_t>(std::numeric_limits<int>::max())));
}

void keep_signals_away([[maybe_unused]] Native handle) {
#if defined(SO_NOSIGPIPE)
    const int on = 1;
    ::setsockopt(handle, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof on);
#endif
}

timeval timeout_of(std::chrono::milliseconds wait) {
    const auto count = wait.count() < 0 ? 0 : wait.count();
    timeval timeout{};
    timeout.tv_sec = static_cast<decltype(timeout.tv_sec)>(count / 1000);
    timeout.tv_usec = static_cast<decltype(timeout.tv_usec)>((count % 1000) * 1000);
    return timeout;
}

void require(bool done, const char *problem) {
    if (!done)
        throw std::runtime_error(problem);
}

}

#if defined(_WIN32)
Library::Library() {
    WSADATA data{};
    require(WSAStartup(MAKEWORD(2, 2), &data) == 0, "Winsock did not start");
}
Library::~Library() {
    WSACleanup();
}
#else
Library::Library() = default;
Library::~Library() = default;
#endif

Socket::~Socket() {
    close();
}

Socket::Socket(Socket &&other) noexcept : handle_(std::exchange(other.handle_, none)) {
}

Socket &Socket::operator=(Socket &&other) noexcept {
    if (this != &other) {
        close();
        handle_ = std::exchange(other.handle_, none);
    }
    return *this;
}

void Socket::close() {
    if (open())
        close_native(native(handle_));
    handle_ = none;
}

Socket Socket::listen(std::uint16_t port, int waiting_clients) {
    Socket listener(static_cast<std::intptr_t>(::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)));
    require(listener.open(), "no socket");
    const Native handle = native(listener.handle_);
#if !defined(_WIN32)
    const int on = 1;
    ::setsockopt(handle, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on);
#endif
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    require(::bind(handle, reinterpret_cast<const sockaddr *>(&address), sizeof address) == 0,
            "the port is in use or not allowed");
    require(::listen(handle, waiting_clients) == 0, "cannot listen");
    require(prepare(handle), "cannot set up the socket");
    require(listener.port() != 0, "no port");
    return listener;
}

std::uint16_t Socket::port() const {
    sockaddr_in bound{};
    socklen_t length = sizeof bound;
    if (::getsockname(native(handle_), reinterpret_cast<sockaddr *>(&bound), &length) != 0)
        return 0;
    return ntohs(bound.sin_port);
}

Socket Socket::accept() const {
    Socket client(static_cast<std::intptr_t>(::accept(native(handle_), nullptr, nullptr)));
    if (!client.open())
        return client;
    if (!prepare(native(client.handle_)))
        client.close();
    else
        keep_signals_away(native(client.handle_));
    return client;
}

Transfer Socket::read(std::span<char> bytes) const {
    const auto got = ::recv(native(handle_), bytes.data(), length_of(bytes.size()), 0);
    if (got > 0)
        return {Outcome::moved, static_cast<std::size_t>(got)};
    if (got == 0)
        return {Outcome::closed, 0};
    return {would_block() ? Outcome::would_block : Outcome::failed, 0};
}

Transfer Socket::write(std::span<const char> bytes) const {
    const auto sent = ::send(native(handle_), bytes.data(), length_of(bytes.size()), send_flags);
    if (sent > 0)
        return {Outcome::moved, static_cast<std::size_t>(sent)};
    return {sent < 0 && would_block() ? Outcome::would_block : Outcome::failed, 0};
}

bool Socket::wait_readable(std::chrono::milliseconds wait) const {
    const Native handle = native(handle_);
    fd_set readable;
    FD_ZERO(&readable);
    FD_SET(handle, &readable);
    auto timeout = timeout_of(wait);
    return ::select(select_range(handle), &readable, nullptr, nullptr, &timeout) > 0;
}

bool Socket::wait_writable(std::chrono::milliseconds wait) const {
    const Native handle = native(handle_);
    fd_set writable;
    FD_ZERO(&writable);
    FD_SET(handle, &writable);
    auto timeout = timeout_of(wait);
    return ::select(select_range(handle), nullptr, &writable, nullptr, &timeout) > 0;
}

}

#endif
