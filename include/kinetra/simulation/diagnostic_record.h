#pragma once
// The record of what a simulation's tick diagnosed per body for its debug views, which knows
// the choice it was filled for, and the step that fills it again from the tick's kept inputs
// when the choice changes while no tick runs, as in a paused simulation.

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

/// For which bodies a fill of a DiagnosticRecord records the aids.
enum class AidedBodies {
    /// None: a fill computes no aid, as in a headless run.
    none,
    /// The one body the choice selects (DiagnosticChoice::selected), if any.
    selected,
    /// Every body of the fill.
    all,
};

/// The slot of a key of a DiagnosticRecord: the index of its entry, which the record's memory
/// grows to. Specialized for BodyHandle (its slot) and `std::size_t` (the index itself); an
/// application specializes it for another key type of small, dense numbers.
template <class Key> struct DiagnosticSlot;

/// A World's handle: its slot, so a later body in the slot is another key in the same entry.
template <> struct DiagnosticSlot<BodyHandle> {
    static constexpr std::size_t of(BodyHandle body) { return body.slot; }
};

/// An index, such as a body's place in the application's own list: the index itself.
template <> struct DiagnosticSlot<std::size_t> {
    static constexpr std::size_t of(std::size_t index) { return index; }
};

/// A key that names a body in a DiagnosticRecord: a regular value with a DiagnosticSlot.
template <class Key>
concept DiagnosticKey = std::regular<Key> && requires(const Key &key) {
    { DiagnosticSlot<Key>::of(key) } -> std::convertible_to<std::size_t>;
};

/// What a debug view asks a fill of a DiagnosticRecord to record: the forces of every body or
/// none, and the aids of no body, of the selected one or of every body.
///
/// A plain value. `selected` matters only under AidedBodies::selected, so two choices compare
/// equal when they differ only in a selection that does not count; under
/// AidedBodies::selected an empty `selected` aids no body.
template <DiagnosticKey Key> struct DiagnosticChoice {
    /// Whether a fill records the forces of every body it diagnoses.
    bool forces{};
    /// For which bodies a fill records the aids.
    AidedBodies aided{AidedBodies::none};
    /// The body aided under AidedBodies::selected; ignored otherwise.
    std::optional<Key> selected{};

    /// The body this choice aids under AidedBodies::selected; empty under any other.
    std::optional<Key> aided_body() const { return aided == AidedBodies::selected ? selected : std::nullopt; }
    /// Whether this choice records the aids of `body`.
    bool aids(const Key &body) const {
        return aided == AidedBodies::all || (aided == AidedBodies::selected && selected == body);
    }
    /// Whether both choices record the same: `selected` is compared only under
    /// AidedBodies::selected.
    friend bool operator==(const DiagnosticChoice &a, const DiagnosticChoice &b) {
        return a.forces == b.forces && a.aided == b.aided && a.aided_body() == b.aided_body();
    }
};

/// Whether the application kept what a fill of a DiagnosticRecord read, so that the record
/// can be filled again for another choice without another tick (DiagnosticRecord::restart()).
enum class DiagnosticInputs {
    /// Not kept: the record stays what the fill recorded until the next fill.
    dropped,
    /// Kept until the bodies change (DiagnosticRecord::forget()).
    kept,
};

/// The forces type of a DiagnosticRecord that keeps no forces, because the application
/// writes them into its own bodies. The record then has no forces() and no set_forces(); it
/// still holds the choice of forces and whether its fill recorded them.
struct NoForces {};

/// What the steering, or any other part of a tick, diagnosed per body for the debug views:
/// the forces of every body it diagnosed, while forces are chosen, and the aids of the bodies
/// chosen; and the choice they were filled for, so that a choice made while no tick runs
/// shows at once.
///
/// **Choice and fill.** The debug views set the choice (record_forces(), record_aids(),
/// select(), or choose()); it takes effect at the next fill. A fill starts with begin(),
/// which drops every entry, for the bodies of a tick, and then the tick's code records into it
/// (start_aids(), set_forces()) for the bodies that aided() or records_forces() names. The
/// record knows what its entries were filled for (filled()); current() says whether that is
/// the choice now. Switching forces or aids off drops them at once, so that is current at
/// once; switching them on, or another selection under AidedBodies::selected, is not current
/// until the next fill.
///
/// **Filling again.** When the application kept what its fill read (DiagnosticInputs::kept
/// to begin()), needs_refill() says when the choice differs from the fill, and restart()
/// begins the record again for the same bodies under the choice now: the application then
/// replays its fill from the kept inputs, without moving anything, which gives bit for bit
/// what the tick would have recorded under that choice. RefillDiagnostics is that step, for
/// a Pipeline or a direct call once per frame. forget() drops the entries and the kept
/// bodies when the bodies change, as when streaming adds or removes some.
///
/// **Keys.** `Key` names a body: a BodyHandle, an index (`std::size_t`) or another key with
/// a DiagnosticSlot. An entry is stored per slot with its key, so a key whose slot another
/// key of the fill holds, such as a stale handle after a removal, finds nothing. The memory
/// grows with the largest slot of a fill.
///
/// **Types.** `Aids` is what one body's diagnosis took into account, `Forces` the parts of
/// its result; both are the application's types, or `Forces` is NoForces for an application
/// that keeps its forces in its own bodies. Recording changes nothing a tick computes, so a
/// run is the same with any choice.
///
/// A value type: a copy is a second record. Not thread-safe. Functions that reject their
/// input throw before changing anything.
template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {
  public:
    /// What the debug views ask the next fill to record.
    using Choice = DiagnosticChoice<Key>;
    /// Whether the record holds forces; false for NoForces.
    static constexpr bool keeps_forces = !std::same_as<Forces, NoForces>;

    /// An empty record that records nothing and has no kept inputs.
    DiagnosticRecord() = default;

    /// The choice the next fill records.
    const Choice &choice() const { return choice_; }
    /// Whether fills record the forces of every body they diagnose.
    bool records_forces() const { return choice_.forces; }
    /// For which bodies fills record the aids.
    AidedBodies aided_bodies() const { return choice_.aided; }
    /// The body aided under AidedBodies::selected, if any; kept under the other values.
    const std::optional<Key> &selected() const { return choice_.selected; }

    /// Records the forces from the next fill on; off, a fill computes none and the recorded
    /// ones are dropped at once.
    void record_forces(bool record) {
        choice_.forces = record;
        if (record || !filled_.forces)
            return;
        if constexpr (keeps_forces)
            for (auto &entry : entries_)
                entry.forces.reset();
        filled_.forces = false;
    }
    /// Records the aids of `bodies` from the next fill on; AidedBodies::none drops the
    /// recorded ones at once. Throws std::invalid_argument for a value outside the enum.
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
    /// Selects `body`, or no body, as the one aided under AidedBodies::selected from the next
    /// fill on; the aids recorded so far stay until then.
    void select(std::optional<Key> body) { choice_.selected = std::move(body); }
    /// record_forces(), record_aids() and select() at once. Throws as record_aids() does,
    /// before changing anything.
    void choose(const Choice &choice) {
        record_aids(choice.aided);
        record_forces(choice.forces);
        select(choice.selected);
    }

    /// Begins a fill for `bodies`, such as the bodies of a tick: drops every entry, then
    /// gives each body an empty entry while forces or aids are chosen, and makes the choice
    /// now the one the entries are filled for. Under DiagnosticInputs::kept it also keeps the
    /// keys, for restart(); under DiagnosticInputs::dropped the record cannot be filled again
    /// until the next begin(). Of two bodies with the same slot the later one holds the entry.
    /// Throws std::invalid_argument for an `inputs` outside the enum.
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
    /// Begins the fill again for the bodies of the last begin(), under the choice now, for a
    /// replay of that fill from the application's kept inputs; keeps those bodies. Throws
    /// std::logic_error when they were not kept (replayable() is false), before changing
    /// anything.
    void restart() {
        if (!replayable_)
            throw std::logic_error("No kept inputs to fill the diagnostic record again");
        fill_entries(kept_);
    }
    /// Drops every entry and the kept bodies, when the bodies of the last fill changed: the
    /// record holds nothing and cannot be filled again until the next begin(). The choice
    /// and filled() stay.
    void forget() {
        entries_.clear();
        kept_.clear();
        replayable_ = false;
    }

    /// Whether the choice records the aids of `body`. A fill records them for exactly these
    /// bodies; the choice does not change during a fill.
    bool aided(const Key &body) const { return choice_.aids(body); }
    /// Whether a fill diagnoses `body`: it records its forces or its aids.
    bool diagnosed(const Key &body) const { return choice_.forces || aided(body); }
    /// The aids of `body` in this fill, new and empty, to be filled by the caller. Throws
    /// std::invalid_argument when `body` is not a body of the fill or not aided().
    Aids &start_aids(const Key &body) {
        Entry *entry = find(body);
        if (!entry || !aided(body))
            throw std::invalid_argument("Body is not aided in this diagnostic fill");
        return entry->aids.emplace();
    }
    /// Records `forces` for `body` in this fill. Throws std::invalid_argument when `body` is
    /// not a body of the fill or forces are not recorded.
    void set_forces(const Key &body, const Forces &forces)
        requires keeps_forces
    {
        Entry *entry = find(body);
        if (!entry || !choice_.forces)
            throw std::invalid_argument("Body's forces are not recorded in this diagnostic fill");
        entry->forces = forces;
    }

    /// The forces recorded for `body`; null for a body that was not diagnosed or not in the
    /// last fill, while forces are off, and after forget().
    const Forces *forces(const Key &body) const
        requires keeps_forces
    {
        const Entry *entry = find(body);
        return entry && entry->forces ? &*entry->forces : nullptr;
    }
    /// The aids recorded for `body`; null for a body that was not aided or not in the last
    /// fill, while aids are off, and after forget().
    const Aids *aids(const Key &body) const {
        const Entry *entry = find(body);
        return entry && entry->aids ? &*entry->aids : nullptr;
    }

    /// The choice the entries were filled for: the choice at the last begin() or restart(),
    /// with forces or aids off once they were switched off.
    const Choice &filled() const { return filled_; }
    /// Whether the entries hold what a fill under the choice now records.
    bool current() const { return filled_ == choice_; }
    /// Whether the last begin() kept its bodies, so that restart() can begin the fill again;
    /// false before the first begin() and after forget().
    bool replayable() const { return replayable_; }
    /// Whether the choice changed since the fill and the fill can be replayed: the
    /// application then calls restart() and replays (RefillDiagnostics).
    bool needs_refill() const { return replayable_ && !current(); }

  private:
    /// What one body's diagnosis recorded.
    struct Entry {
        /// The body; empty for a slot that no body of the fill holds.
        std::optional<Key> body;
        std::optional<Forces> forces;
        std::optional<Aids> aids;
    };

    /// Drops every entry, gives each of `bodies` an empty one while the choice records
    /// anything, and marks the entries filled for the choice.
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

    /// The entry of `body`, or null when no body of the last fill is `body`.
    const Entry *find(const Key &body) const {
        const std::size_t slot = DiagnosticSlot<Key>::of(body);
        return slot < entries_.size() && entries_[slot].body == body ? &entries_[slot] : nullptr;
    }
    Entry *find(const Key &body) { return const_cast<Entry *>(std::as_const(*this).find(body)); }

    Choice choice_{};
    Choice filled_{};
    /// Per slot of the last fill's bodies, while it recorded forces or aids.
    std::vector<Entry> entries_;
    /// The bodies of the last begin() under DiagnosticInputs::kept.
    std::vector<Key> kept_;
    bool replayable_{};
};

/// What RefillDiagnostics runs: a tick system of the application that replays its last fill
/// of a DiagnosticRecord from its kept inputs, and `record(context)`, that record.
template <class R, class Context>
concept DiagnosticReplay = TickSystem<R, Context> && requires(R &replay, Context &context) {
    { replay.record(context).needs_refill() } -> std::same_as<bool>;
    replay.record(context).restart();
    replay.record(context).forget();
};

/// The step that fills a DiagnosticRecord again when the debug views chose otherwise since
/// its fill: a tick system, for a Pipeline of the frame's steps or a direct call, that runs
/// once per frame after the frame's ticks, also in a frame without one, as a paused one.
///
/// run() asks `Replay::record(context)` whether it needs_refill(); if so, it calls restart()
/// and then the replay's run(context), which steers again from what the last tick kept,
/// records into the record and moves nothing. Otherwise it does nothing, so a frame whose
/// choice did not change costs one comparison. A replay that throws leaves the record
/// forgotten (DiagnosticRecord::forget()), so it shows nothing for the new choice rather than
/// a part of it, and the exception propagates.
///
/// Holds the replay by value, as a Pipeline holds its systems.
template <class Replay> class RefillDiagnostics {
  public:
    /// A default-constructed replay.
    RefillDiagnostics() = default;
    /// `replay`.
    explicit RefillDiagnostics(Replay replay) : replay_(std::move(replay)) {}

    /// Fills the replay's record again when it needs a refill; see the class.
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

    /// Whether the last run() filled the record again; false before the first.
    bool refilled() const { return refilled_; }
    /// The replay.
    Replay &replay() { return replay_; }
    /// The replay.
    const Replay &replay() const { return replay_; }

  private:
    Replay replay_{};
    bool refilled_{};
};

} // namespace kinetra
