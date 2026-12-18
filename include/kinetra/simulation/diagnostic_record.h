#pragma once

#include <kinetra/simulation/physics.h>
#include <kinetra/simulation/pipeline.h>

#include <concepts>
#include <cstddef>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

namespace kinetra {

enum class AidedBodies {
    none,
    selected,
    all,
};

template <class Key> struct DiagnosticSlot;

template <> struct DiagnosticSlot<BodyHandle> {
    static constexpr std::size_t of(BodyHandle body) { return body.slot; }
};

template <> struct DiagnosticSlot<std::size_t> {
    static constexpr std::size_t of(std::size_t index) { return index; }
};

template <class Key>
concept DiagnosticKey = std::regular<Key> && requires(const Key &key) {
    { DiagnosticSlot<Key>::of(key) } -> std::convertible_to<std::size_t>;
};

template <DiagnosticKey Key> struct DiagnosticChoice {
    bool forces{};
    AidedBodies aided{AidedBodies::none};
    std::optional<Key> selected{};

    std::optional<Key> aided_body() const { return aided == AidedBodies::selected ? selected : std::nullopt; }
    bool aids(const Key &body) const {
        return aided == AidedBodies::all || (aided == AidedBodies::selected && selected == body);
    }
    friend bool operator==(const DiagnosticChoice &a, const DiagnosticChoice &b) {
        return a.forces == b.forces && a.aided == b.aided && a.aided_body() == b.aided_body();
    }
};

enum class DiagnosticInputs {
    dropped,
    kept,
};

struct NoForces {};

template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {
  public:
    using Choice = DiagnosticChoice<Key>;
    static constexpr bool keeps_forces = !std::same_as<Forces, NoForces>;

    DiagnosticRecord() = default;

    const Choice &choice() const { return choice_; }
    bool records_forces() const { return choice_.forces; }
    AidedBodies aided_bodies() const { return choice_.aided; }
    const std::optional<Key> &selected() const { return choice_.selected; }

    void record_forces(bool record) {
        choice_.forces = record;
        if (record || !filled_.forces)
            return;
        if constexpr (keeps_forces)
            for (auto &entry : entries_)
                entry.forces.reset();
        filled_.forces = false;
    }
    void record_aids(AidedBodies bodies) {
        if (bodies != AidedBodies::none && bodies != AidedBodies::selected && bodies != AidedBodies::all)
            throw std::invalid_argument("Unknown aided bodies");
        choice_.aided = bodies;
        if (bodies != AidedBodies::none || filled_.aided == AidedBodies::none)
            return;
        for (auto &entry : entries_)
            entry.aids.reset();
        filled_.aided = AidedBodies::none;
        filled_.selected.reset();
    }
    void select(std::optional<Key> body) { choice_.selected = std::move(body); }
    void choose(const Choice &choice) {
        record_aids(choice.aided);
        record_forces(choice.forces);
        select(choice.selected);
    }

    template <std::ranges::input_range Bodies>
        requires std::convertible_to<std::ranges::range_reference_t<Bodies>, Key>
    void begin(Bodies &&bodies, DiagnosticInputs inputs) {
        if (inputs != DiagnosticInputs::dropped && inputs != DiagnosticInputs::kept)
            throw std::invalid_argument("Unknown diagnostic inputs");
        kept_.clear();
        replayable_ = inputs == DiagnosticInputs::kept;
        if (replayable_)
            for (auto &&body : bodies)
                kept_.push_back(static_cast<Key>(body));
        if (replayable_)
            fill_entries(kept_);
        else
            fill_entries(bodies);
    }
    void restart() {
        if (!replayable_)
            throw std::logic_error("No kept inputs to fill the diagnostic record again");
        fill_entries(kept_);
    }
    void forget() {
        entries_.clear();
        kept_.clear();
        replayable_ = false;
    }

    bool aided(const Key &body) const { return choice_.aids(body); }
    bool diagnosed(const Key &body) const { return choice_.forces || aided(body); }
    Aids &start_aids(const Key &body) {
        Entry *entry = find(body);
        if (!entry || !aided(body))
            throw std::invalid_argument("Body is not aided in this diagnostic fill");
        return entry->aids.emplace();
    }
    void set_forces(const Key &body, const Forces &forces)
        requires keeps_forces
    {
        Entry *entry = find(body);
        if (!entry || !choice_.forces)
            throw std::invalid_argument("Body's forces are not recorded in this diagnostic fill");
        entry->forces = forces;
    }

    const Forces *forces(const Key &body) const
        requires keeps_forces
    {
        const Entry *entry = find(body);
        return entry && entry->forces ? &*entry->forces : nullptr;
    }
    const Aids *aids(const Key &body) const {
        const Entry *entry = find(body);
        return entry && entry->aids ? &*entry->aids : nullptr;
    }

    const Choice &filled() const { return filled_; }
    bool current() const { return filled_ == choice_; }
    bool replayable() const { return replayable_; }
    bool needs_refill() const { return replayable_ && !current(); }

  private:
    struct Entry {
        std::optional<Key> body;
        std::optional<Forces> forces;
        std::optional<Aids> aids;
    };

    template <class Bodies> void fill_entries(Bodies &&bodies) {
        entries_.clear();
        filled_ = choice_;
        if (!choice_.forces && choice_.aided == AidedBodies::none)
            return;
        for (auto &&body : bodies) {
            const Key key = static_cast<Key>(body);
            const std::size_t slot = DiagnosticSlot<Key>::of(key);
            if (slot >= entries_.size())
                entries_.resize(slot + 1);
            entries_[slot].body = key;
        }
    }

    const Entry *find(const Key &body) const {
        const std::size_t slot = DiagnosticSlot<Key>::of(body);
        return slot < entries_.size() && entries_[slot].body == body ? &entries_[slot] : nullptr;
    }
    Entry *find(const Key &body) { return const_cast<Entry *>(std::as_const(*this).find(body)); }

    Choice choice_{};
    Choice filled_{};
    std::vector<Entry> entries_;
    std::vector<Key> kept_;
    bool replayable_{};
};

template <class R, class Context>
concept DiagnosticReplay = TickSystem<R, Context> && requires(R &replay, Context &context) {
    { replay.record(context).needs_refill() } -> std::same_as<bool>;
    replay.record(context).restart();
    replay.record(context).forget();
};

template <class Replay> class RefillDiagnostics {
  public:
    RefillDiagnostics() = default;
    explicit RefillDiagnostics(Replay replay) : replay_(std::move(replay)) {}

    template <class Context>
        requires DiagnosticReplay<Replay, Context>
    void run(Context &context) {
        auto &record = replay_.record(context);
        refilled_ = record.needs_refill();
        if (!refilled_)
            return;
        record.restart();
        try {
            replay_.run(context);
        } catch (...) {
            record.forget();
            throw;
        }
    }

    bool refilled() const { return refilled_; }
    Replay &replay() { return replay_; }
    const Replay &replay() const { return replay_; }

  private:
    Replay replay_{};
    bool refilled_{};
};

}
