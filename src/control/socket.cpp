#include <kinetra/control/interpreter.h>
#include <kinetra/control/socket.h>
#include <kinetra/network/detail/tcp.h>

#include <array>
#include <span>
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

}

#else

namespace kinetra {
namespace {

constexpr int waiting_clients = 1;
constexpr std::chrono::milliseconds longest_send_wait{1000};

}

struct ControlSocket::State {
    tcp::Library library{};
    tcp::Socket listener{}, client{};
    std::uint16_t port{};
    std::string buffer{};
    bool accepted{};

    void drop_client() {
        client.close();
        buffer.clear();
    }

    void read(std::vector<std::string> &kept) {
        std::array<char, 4096> chunk{};
        for (;;) {
            const auto got = client.read(chunk);
            if (got.outcome == tcp::Outcome::moved) {
                buffer.append(chunk.data(), got.bytes);
                if (buffer.size() > ControlSocket::max_line_bytes && buffer.find('\n') == std::string::npos) {
                    drop_client();
                    return;
                }
                continue;
            }
            if (got.outcome == tcp::Outcome::would_block)
                return;
            kept = lines();
            drop_client();
            return;
        }
    }

    void accept() {
        client = listener.accept();
        accepted = accepted || client.open();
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

ControlSocket::ControlSocket(std::uint16_t port) {
    try {
        state_ = std::make_unique<State>();
        state_->listener = tcp::Socket::listen(port, waiting_clients);
        state_->port = state_->listener.port();
    } catch (const std::runtime_error &error) {
        throw std::runtime_error(std::string("Control socket on 127.0.0.1:") + std::to_string(port) + ": " +
                                 error.what());
    }
}

ControlSocket::~ControlSocket() = default;
ControlSocket::ControlSocket(ControlSocket &&) noexcept = default;
ControlSocket &ControlSocket::operator=(ControlSocket &&) noexcept = default;

std::uint16_t ControlSocket::port() const {
    return state_ ? state_->port : 0;
}
bool ControlSocket::connected() const {
    return state_ && state_->client.open();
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
    const auto &watched = state.client.open() ? state.client : state.listener;
    if (!watched.wait_readable(wait))
        return {};
    if (!state.client.open()) {
        state.accept();
        if (!state.client.open())
            return {};
    }
    std::vector<std::string> kept;
    state.read(kept);
    return state.client.open() ? state.lines() : kept;
}

void ControlSocket::send(std::string_view line) {
    if (!state_ || !state_->client.open())
        return;
    auto &state = *state_;
    std::string text(line);
    text += '\n';
    std::span<const char> rest(text);
    while (!rest.empty()) {
        const auto sent = state.client.write(rest);
        if (sent.outcome == tcp::Outcome::moved) {
            rest = rest.subspan(sent.bytes);
            continue;
        }
        if (sent.outcome == tcp::Outcome::would_block && state.client.wait_writable(longest_send_wait))
            continue;
        state.drop_client();
        return;
    }
}

}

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

}
