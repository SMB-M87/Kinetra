#pragma once

#include "kinetra/simulation/exact_text.h"
#include "kinetra/simulation/fingerprint.h"
#include "kinetra/simulation/log.h"

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <memory>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace kinetra {

namespace detail {
template <class Result, class T>
concept RestoredAs = std::same_as<Result, T> || std::same_as<Result, std::unique_ptr<T>>;
}

template <class T, class... Rules>
concept Snapshot =
    Fingerprinted<T> && requires(const T &state, std::ostream &out, std::istream &in, const Rules &...rules) {
        state.store(out);
        { T::restored(in, rules...) } -> detail::RestoredAs<T>;
    };

inline constexpr std::uint32_t snapshot_header_version = 1;

struct SnapshotHeader {
    std::string kind;
    std::uint32_t version{};
    std::uint64_t tick{};
    std::uint64_t fingerprint{};
    friend bool operator==(const SnapshotHeader &, const SnapshotHeader &) = default;
};

namespace detail {

inline bool snapshot_kind_valid(std::string_view kind) {
    if (kind.empty())
        return false;
    for (const char c : kind)
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.'))
            return false;
    return true;
}

}

inline void write_snapshot_header(std::ostream &out, const SnapshotHeader &header) {
    if (!detail::snapshot_kind_valid(header.kind))
        throw std::invalid_argument("Snapshot kind must be a word of a-z 0-9 _ - .: " + header.kind);
    out << "kinetra-snapshot " << snapshot_header_version << ' ' << header.kind << ' ' << header.version
        << " tick " << header.tick << " fingerprint " << hex_text(header.fingerprint) << '\n';
}

inline SnapshotHeader read_snapshot_header(std::istream &in, std::string_view kind) {
    std::string line;
    if (!std::getline(in, line))
        throw std::runtime_error("Snapshot has no header line");
    std::array<std::string_view, 8> words{};
    std::size_t count = 0;
    std::string_view rest = line;
    while (!rest.empty()) {
        const auto start = rest.find_first_not_of(' ');
        if (start == std::string_view::npos)
            break;
        rest.remove_prefix(start);
        const auto end = rest.find(' ');
        if (count == words.size())
            throw std::runtime_error("Snapshot header has too many words: " + line);
        words[count++] = rest.substr(0, end);
        rest.remove_prefix(end == std::string_view::npos ? rest.size() : end);
    }
    if (count != words.size() || words[0] != "kinetra-snapshot" || words[4] != "tick" ||
        words[6] != "fingerprint")
        throw std::runtime_error("Not a snapshot header: " + line);
    const auto header_version = number_of<std::uint32_t>(words[1], "snapshot header version");
    if (header_version != snapshot_header_version)
        throw std::runtime_error("Snapshot header version " + std::to_string(header_version) +
                                 " is not supported, only " + std::to_string(snapshot_header_version));
    if (words[2] != kind)
        throw std::runtime_error("Snapshot of " + std::string(words[2]) + ", not of " + std::string(kind));
    if (words[7].size() != 16)
        throw std::runtime_error("Snapshot header has an invalid fingerprint: " + std::string(words[7]));
    return {std::string(words[2]), number_of<std::uint32_t>(words[3], "snapshot version"),
            number_of<std::uint64_t>(words[5], "snapshot tick"),
            number_of<std::uint64_t>(words[7], "snapshot fingerprint", 16)};
}

template <Fingerprinted State> void check_restored(const SnapshotHeader &header, const State &restored) {
    const std::uint64_t actual = restored.fingerprint();
    if (actual != header.fingerprint)
        throw std::runtime_error("Restored " + header.kind + " state at tick " + std::to_string(header.tick) +
                                 " does not match its stored fingerprint");
}

template <Fingerprinted State, std::size_t Count> class FingerprintHook {
  public:
    explicit FingerprintHook(const State &state) : state_(&state) {}

    bool on() const { return on_; }
    void on(bool fingerprint) {
        on_ = fingerprint;
        forget();
    }

    void start() { forget(); }
    void before(std::size_t index) { check(index); }
    void after(std::size_t index) {
        check(index);
        if (!on_)
            return;
        systems_[index] = state_->fingerprint();
        tick_ = systems_[index];
    }

    std::optional<std::uint64_t> tick() const { return tick_; }
    std::optional<std::uint64_t> system(std::size_t index) const {
        check(index);
        return systems_[index];
    }

  private:
    static void check(std::size_t index) {
        if (index >= Count)
            throw std::out_of_range("System index out of range");
    }
    void forget() {
        systems_.fill(std::nullopt);
        tick_.reset();
    }

    const State *state_;
    bool on_{};
    std::array<std::optional<std::uint64_t>, Count> systems_{};
    std::optional<std::uint64_t> tick_;
};

template <class State>
    requires requires(const State &state, std::ostream &out) { state.store(out); }
void write_fault(std::string_view what, LogTime time, const RingLogSink &ring, const State &state,
                 std::ostream &log, std::ostream &snapshot) {
    for (const auto &record : ring.records())
        log << to_json_line(record) << '\n';
    log << to_json_line({time, LogLevel::error, "simulation.fault", std::string(what), {}}) << '\n';
    log.flush();
    state.store(snapshot);
    snapshot.flush();
}

}
