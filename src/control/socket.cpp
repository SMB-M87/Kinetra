#include <kinetra/control/interpreter.h>
#include <kinetra/control/socket.h>

#include <stdexcept>
#include <utility>

#if defined(__EMSCRIPTEN__)

namespace kinetra {

struct ControlSocket::State {};

ControlSocket::ControlSocket(std::uint16_t) {
    throw std::runtime_error("The control socket is not available on the web");
}
ControlSocket::~ControlSocket() = default;
ControlSocket::ControlSocket(ControlSocket &&) noexcept = default;
ControlSocket &ControlSocket::operator=(ControlSocket &&) noexcept = default;
std::uint16_t ControlSocket::port() const {
    return 0;
}
bool ControlSocket::connected() const {
    return false;
}
std::vector<std::string> ControlSocket::receive(std::chrono::milliseconds) {
    return {};
}
bool ControlSocket::accepted() const {
    return false;
}
void ControlSocket::send(std::string_view) {
}

} // namespace kinetra

#else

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

#include <array>
#include <cstring>

namespace kinetra {
namespace {

#if defined(_WIN32)
using Handle = SOCKET;
constexpr Handle no_socket = INVALID_SOCKET;
void close_handle(Handle handle) {
    closesocket(handle);
}
bool would_block() {
    return WSAGetLastError() == WSAEWOULDBLOCK;
}
bool set_nonblocking(Handle handle) {
    u_long on = 1;
    // MinGW defines FIONBIO as an unsigned long; ioctlsocket takes a long.
    return ioctlsocket(handle, static_cast<long>(FIONBIO), &on) == 0;
}
#else
using Handle = int;
constexpr Handle no_socket = -1;
void close_handle(Handle handle) {
    ::close(handle);
}
bool would_block() {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
}
bool set_nonblocking(Handle handle) {
    const int flags = ::fcntl(handle, F_GETFL, 0);
    return flags >= 0 && ::fcntl(handle, F_SETFL, flags | O_NONBLOCK) == 0;
}
#endif

#if defined(MSG_NOSIGNAL)
constexpr int send_flags = MSG_NOSIGNAL;
#else
constexpr int send_flags = 0;
#endif

} // namespace

struct ControlSocket::State {
    Handle listener{no_socket}, client{no_socket};
    std::uint16_t port{};
    std::string buffer{};
    bool accepted{};
#if defined(_WIN32)
    bool started{};
#endif

    State() = default;
    State(const State &) = delete;
    State &operator=(const State &) = delete;
    ~State() {
        drop_client();
        if (listener != no_socket)
            close_handle(listener);
#if defined(_WIN32)
        if (started)
            WSACleanup();
#endif
    }

    void drop_client() {
        if (client != no_socket)
            close_handle(client);
        client = no_socket;
        buffer.clear();
    }

    void fail(const char *what) {
        throw std::runtime_error(std::string("Control socket on 127.0.0.1:") + std::to_string(port) + ": " +
                                 what);
    }

    /// Reads what the client sent so far; when it left, takes its complete lines into `kept`
    /// and drops it with the rest.
    void read(std::vector<std::string> &kept) {
        std::array<char, 4096> chunk{};
        for (;;) {
#if defined(_WIN32)
            const int got = ::recv(client, chunk.data(), static_cast<int>(chunk.size()), 0);
#else
            const auto got = ::recv(client, chunk.data(), chunk.size(), 0);
#endif
            if (got > 0) {
                buffer.append(chunk.data(), static_cast<std::size_t>(got));
                if (buffer.size() > ControlSocket::max_line_bytes && buffer.find('\n') == std::string::npos) {
                    drop_client();
                    return;
                }
                continue;
            }
            if (got < 0 && would_block())
                return;
            kept = lines();
            drop_client();
            return;
        }
    }

    void accept() {
        const Handle handle = ::accept(listener, nullptr, nullptr);
        if (handle == no_socket)
            return;
        if (!set_nonblocking(handle)) {
            close_handle(handle);
            return;
        }
#if defined(SO_NOSIGPIPE)
        // Where send() has no MSG_NOSIGNAL (macOS, the BSDs), a client that left would raise SIGPIPE.
        const int on = 1;
        ::setsockopt(handle, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof on);
#endif
        client = handle;
        accepted = true;
    }

    std::vector<std::string> lines() {
        std::vector<std::string> out;
        std::size_t start = 0;
        for (auto end = buffer.find('\n'); end != std::string::npos; end = buffer.find('\n', start)) {
            auto line = buffer.substr(start, end - start);
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            out.push_back(std::move(line));
            start = end + 1;
        }
        buffer.erase(0, start);
        return out;
    }
};

ControlSocket::ControlSocket(std::uint16_t port) : state_(std::make_unique<State>()) {
    auto &state = *state_;
    state.port = port;
#if defined(_WIN32)
    WSADATA data{};
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        state.fail("Winsock did not start");
    state.started = true;
#endif
    state.listener = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (state.listener == no_socket)
        state.fail("no socket");
#if !defined(_WIN32)
    // A run restarted on the same port binds at once, even while the last one's close lingers.
    const int on = 1;
    ::setsockopt(state.listener, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on);
#endif
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (::bind(state.listener, reinterpret_cast<const sockaddr *>(&address), sizeof address) != 0)
        state.fail("the port is in use or not allowed");
    if (::listen(state.listener, 1) != 0)
        state.fail("cannot listen");
    if (!set_nonblocking(state.listener))
        state.fail("cannot stop blocking");
    sockaddr_in bound{};
    socklen_t length = sizeof bound;
    if (::getsockname(state.listener, reinterpret_cast<sockaddr *>(&bound), &length) != 0)
        state.fail("no port");
    state.port = ntohs(bound.sin_port);
}

ControlSocket::~ControlSocket() = default;
ControlSocket::ControlSocket(ControlSocket &&) noexcept = default;
ControlSocket &ControlSocket::operator=(ControlSocket &&) noexcept = default;

std::uint16_t ControlSocket::port() const {
    return state_ ? state_->port : 0;
}
bool ControlSocket::connected() const {
    return state_ && state_->client != no_socket;
}
bool ControlSocket::accepted() const {
    return state_ && state_->accepted;
}

std::vector<std::string> ControlSocket::receive(std::chrono::milliseconds wait) {
    if (!state_)
        return {};
    auto &state = *state_;
    state.accepted = false;
    if (auto ready = state.lines(); !ready.empty())
        return ready;
    const Handle watched = state.client != no_socket ? state.client : state.listener;
    fd_set readable;
    FD_ZERO(&readable);
    FD_SET(watched, &readable);
    const auto count = wait.count() < 0 ? 0 : wait.count();
    timeval timeout{};
    timeout.tv_sec = static_cast<decltype(timeout.tv_sec)>(count / 1000);
    timeout.tv_usec = static_cast<decltype(timeout.tv_usec)>((count % 1000) * 1000);
#if defined(_WIN32)
    const int ready = ::select(0, &readable, nullptr, nullptr, &timeout);
#else
    const int ready = ::select(watched + 1, &readable, nullptr, nullptr, &timeout);
#endif
    if (ready <= 0)
        return {};
    if (state.client == no_socket) {
        state.accept();
        if (state.client == no_socket)
            return {};
    }
    std::vector<std::string> kept;
    state.read(kept);
    // A client that sent its lines and left still has them run; their answers go nowhere.
    return state.client == no_socket ? kept : state.lines();
}

void ControlSocket::send(std::string_view line) {
    if (!state_ || state_->client == no_socket)
        return;
    auto &state = *state_;
    std::string text(line);
    text += '\n';
    std::size_t sent = 0;
    while (sent < text.size()) {
#if defined(_WIN32)
        const int wrote =
            ::send(state.client, text.data() + sent, static_cast<int>(text.size() - sent), send_flags);
#else
        const auto wrote = ::send(state.client, text.data() + sent, text.size() - sent, send_flags);
#endif
        if (wrote > 0) {
            sent += static_cast<std::size_t>(wrote);
            continue;
        }
        if (wrote < 0 && would_block()) {
            // The client reads slower than we write: wait until it can take more.
            fd_set writable;
            FD_ZERO(&writable);
            FD_SET(state.client, &writable);
            timeval timeout{1, 0};
#if defined(_WIN32)
            if (::select(0, nullptr, &writable, nullptr, &timeout) > 0)
#else
            if (::select(state.client + 1, nullptr, &writable, nullptr, &timeout) > 0)
#endif
                continue;
        }
        state.drop_client();
        return;
    }
}

} // namespace kinetra

#endif

namespace kinetra {

bool serve(ControlSocket &socket, ControlInterpreter &interpreter, std::chrono::milliseconds wait) {
    auto lines = socket.receive(interpreter.waiting() ? std::chrono::milliseconds{} : wait);
    if (socket.accepted())
        interpreter.forget();
    for (auto &line : lines)
        interpreter.submit(std::move(line));
    for (const auto &answer : interpreter.drain())
        socket.send(answer);
    return socket.connected();
}

} // namespace kinetra
