#pragma once

#include "kinetra/simulation/exact_text.h"
#include "kinetra/simulation/fingerprint.h"
#include "kinetra/simulation/log.h"

#include <array>
#include <charconv>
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
} // namespace detail

/// The whole state of a run, written to a stream and read back: `store(out)` writes it,
/// `T::restored(in, rules...)` builds the state it wrote, and `fingerprint()` hashes it
/// (Fingerprinted). The contract is that a restored state goes on tick for tick as the stored
/// one would have: store, restore and run on gives the same fingerprints as running on.
///
/// restored() returns the state by value, or as a std::unique_ptr for a state that cannot be
/// moved, such as one whose parts point at each other. `Rules` are what restored() needs
/// besides the stream, such as settings the application keeps outside the state; most states
/// need none. What the stream holds is the state's own format; a state that writes a
/// SnapshotHeader first lets a reader check that the stream is its kind, of its version, and
/// that the restored state hashes as the stored one did.
template <class T, class... Rules>
concept Snapshot =
    Fingerprinted<T> && requires(const T &state, std::ostream &out, std::istream &in, const Rules &...rules) {
        state.store(out);
        { T::restored(in, rules...) } -> detail::RestoredAs<T>;
    };

/// The version of the header line itself (write_snapshot_header()); a header of another
/// version is refused.
inline constexpr std::uint32_t snapshot_header_version = 1;

/// The first line of a stored state: whose state it is, the version of that state's own
/// format, the tick it was stored at and its fingerprint then.
///
/// Written as one line of text,
/// `kinetra-snapshot 1 <kind> <version> tick <tick> fingerprint <16 hex digits>`, where `1` is
/// snapshot_header_version and `kind` names the state, such as "evo" or "i4sim"; the state's
/// own format follows on the next line.
struct SnapshotHeader {
    /// Whose state it is: a non-empty word of `a-z 0-9 _ - .`.
    std::string kind;
    /// The version of the state's own format, which its reader checks.
    std::uint32_t version{};
    /// The tick the state was stored at.
    std::uint64_t tick{};
    /// The state's fingerprint() when it was stored.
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

template <class Number> Number snapshot_number(std::string_view word, int base, std::string_view what) {
    Number value{};
    const auto [end, error] = std::from_chars(word.data(), word.data() + word.size(), value, base);
    if (word.empty() || error != std::errc{} || end != word.data() + word.size())
        throw std::runtime_error("Snapshot header has an invalid " + std::string(what) + ": " +
                                 std::string(word));
    return value;
}

} // namespace detail

/// Writes `header` as one line, ending in a line break. Throws std::invalid_argument when its
/// kind is not a non-empty word of `a-z 0-9 _ - .`, before writing anything.
inline void write_snapshot_header(std::ostream &out, const SnapshotHeader &header) {
    if (!detail::snapshot_kind_valid(header.kind))
        throw std::invalid_argument("Snapshot kind must be a word of a-z 0-9 _ - .: " + header.kind);
    out << "kinetra-snapshot " << snapshot_header_version << ' ' << header.kind << ' ' << header.version
        << " tick " << header.tick << " fingerprint " << hex_text(header.fingerprint) << '\n';
}

/// Reads the header line write_snapshot_header() wrote and leaves `in` at the line after it.
/// Throws std::runtime_error that says what is wrong when the line is missing or malformed,
/// is of another header version, or names another kind than `kind`.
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
    const auto header_version = detail::snapshot_number<std::uint32_t>(words[1], 10, "header version");
    if (header_version != snapshot_header_version)
        throw std::runtime_error("Snapshot header version " + std::to_string(header_version) +
                                 " is not supported, only " + std::to_string(snapshot_header_version));
    if (words[2] != kind)
        throw std::runtime_error("Snapshot of " + std::string(words[2]) + ", not of " + std::string(kind));
    if (words[7].size() != 16)
        throw std::runtime_error("Snapshot header has an invalid fingerprint: " + std::string(words[7]));
    return {std::string(words[2]), detail::snapshot_number<std::uint32_t>(words[3], 10, "version"),
            detail::snapshot_number<std::uint64_t>(words[5], 10, "tick"),
            detail::snapshot_number<std::uint64_t>(words[7], 16, "fingerprint")};
}

/// Throws std::runtime_error when `restored`'s fingerprint differs from the one `header`
/// stored: the restored state is not the state that was stored.
template <Fingerprinted State> void check_restored(const SnapshotHeader &header, const State &restored) {
    const std::uint64_t actual = restored.fingerprint();
    if (actual != header.fingerprint)
        throw std::runtime_error("Restored " + header.kind + " state at tick " + std::to_string(header.tick) +
                                 " does not match its stored fingerprint");
}

/// A PipelineHook that fingerprints a state after each system of a tick, while it is on.
///
/// It borrows `state`, which must outlive it, and reads it only through `fingerprint()`, so
/// a run with the hook goes as one without. Off, as it starts, it costs a branch per system.
/// On, after a Pipeline run (which calls start() first), tick() is the state's fingerprint after the last
/// system that ran, and system(i) the one after system `i`, or std::nullopt when `i` did not run in that run:
/// two runs that part show the first system whose fingerprints differ. `Count` is the
/// pipeline's size.
template <Fingerprinted State, std::size_t Count> class FingerprintHook {
  public:
    explicit FingerprintHook(const State &state) : state_(&state) {}

    /// Whether the hook fingerprints; switching it on or off forgets what it has.
    bool on() const { return on_; }
    void on(bool fingerprint) {
        on_ = fingerprint;
        forget();
    }

    /// Called by a Pipeline at the start of each run: forgets the last run's fingerprints.
    void start() { forget(); }
    /// Called by a Pipeline; does nothing but check `index`. Throws std::out_of_range when
    /// `index >= Count`.
    void before(std::size_t index) { check(index); }
    /// Called by a Pipeline: fingerprints the state when on. Throws std::out_of_range when
    /// `index >= Count`.
    void after(std::size_t index) {
        check(index);
        if (!on_)
            return;
        systems_[index] = state_->fingerprint();
        tick_ = systems_[index];
    }

    /// The fingerprint after the last system that ran in the last run, or std::nullopt when
    /// the hook is off or no system ran in the last run.
    std::optional<std::uint64_t> tick() const { return tick_; }
    /// The fingerprint after system `index` in the last run, or std::nullopt when it did not
    /// run then or the hook is off. Throws std::out_of_range when `index >= Count`.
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

/// Writes what a run leaves behind when a tick threw: the ring's records as JSON lines to
/// `log`, then one error record with `what` at `time`, in the category `simulation.fault`;
/// and `state`'s snapshot to `snapshot`. Only `state.store()` is called on it, so the state
/// is written as the throw left it, which may be part-way through a tick. A Snapshot whose
/// store() throws as well leaves `snapshot` as far as it got, and that exception propagates.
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

} // namespace kinetra
