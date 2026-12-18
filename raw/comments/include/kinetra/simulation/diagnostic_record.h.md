# Comments of include/kinetra/simulation/diagnostic_record.h

Raw material, not published: the comments removed from `include/kinetra/simulation/diagnostic_record.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// The record of what a simulation's tick diagnosed per body for its debug views, which knows
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 3

````cpp
// the choice it was filled for, and the step that fills it again from the tick's kept inputs
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 4

````cpp
// when the choice changes while no tick runs, as in a paused simulation.
````

Before: `#include <kinetra/simulation/physics.h>`

## Line 19

````cpp
/// For which bodies a fill of a DiagnosticRecord records the aids.
````

Before: `enum class AidedBodies {`

## Line 21

````cpp
/// None: a fill computes no aid, as in a headless run.
````

Before: `none,`

## Line 23

````cpp
/// The one body the choice selects (DiagnosticChoice::selected), if any.
````

Before: `selected,`

## Line 25

````cpp
/// Every body of the fill.
````

Before: `all,`

## Line 29

````cpp
/// The slot of a key of a DiagnosticRecord: the index of its entry, which the record's memory
````

Before: `template <class Key> struct DiagnosticSlot;`

## Line 30

````cpp
/// grows to. Specialized for BodyHandle (its slot) and `std::size_t` (the index itself); an
````

Before: `template <class Key> struct DiagnosticSlot;`

## Line 31

````cpp
/// application specializes it for another key type of small, dense numbers.
````

Before: `template <class Key> struct DiagnosticSlot;`

## Line 34

````cpp
/// A World's handle: its slot, so a later body in the slot is another key in the same entry.
````

Before: `template <> struct DiagnosticSlot<BodyHandle> {`

## Line 39

````cpp
/// An index, such as a body's place in the application's own list: the index itself.
````

Before: `template <> struct DiagnosticSlot<std::size_t> {`

## Line 44

````cpp
/// A key that names a body in a DiagnosticRecord: a regular value with a DiagnosticSlot.
````

Before: `template <class Key>`

## Line 50

````cpp
/// What a debug view asks a fill of a DiagnosticRecord to record: the forces of every body or
````

Before: `template <DiagnosticKey Key> struct DiagnosticChoice {`

## Line 51

````cpp
/// none, and the aids of no body, of the selected one or of every body.
````

Before: `template <DiagnosticKey Key> struct DiagnosticChoice {`

## Line 52

````cpp
///
````

Before: `template <DiagnosticKey Key> struct DiagnosticChoice {`

## Line 53

````cpp
/// A plain value. `selected` matters only under AidedBodies::selected, so two choices compare
````

Before: `template <DiagnosticKey Key> struct DiagnosticChoice {`

## Line 54

````cpp
/// equal when they differ only in a selection that does not count; under
````

Before: `template <DiagnosticKey Key> struct DiagnosticChoice {`

## Line 55

````cpp
/// AidedBodies::selected an empty `selected` aids no body.
````

Before: `template <DiagnosticKey Key> struct DiagnosticChoice {`

## Line 57

````cpp
/// Whether a fill records the forces of every body it diagnoses.
````

Before: `bool forces{};`

## Line 59

````cpp
/// For which bodies a fill records the aids.
````

Before: `AidedBodies aided{AidedBodies::none};`

## Line 61

````cpp
/// The body aided under AidedBodies::selected; ignored otherwise.
````

Before: `std::optional<Key> selected{};`

## Line 64

````cpp
/// The body this choice aids under AidedBodies::selected; empty under any other.
````

Before: `std::optional<Key> aided_body() const { return aided == AidedBodies::selected ? selected : std::nullopt; }`

## Line 66

````cpp
/// Whether this choice records the aids of `body`.
````

Before: `bool aids(const Key &body) const {`

## Line 70

````cpp
/// Whether both choices record the same: `selected` is compared only under
````

Before: `friend bool operator==(const DiagnosticChoice &a, const DiagnosticChoice &b) {`

## Line 71

````cpp
/// AidedBodies::selected.
````

Before: `friend bool operator==(const DiagnosticChoice &a, const DiagnosticChoice &b) {`

## Line 77

````cpp
/// Whether the application kept what a fill of a DiagnosticRecord read, so that the record
````

Before: `enum class DiagnosticInputs {`

## Line 78

````cpp
/// can be filled again for another choice without another tick (DiagnosticRecord::restart()).
````

Before: `enum class DiagnosticInputs {`

## Line 80

````cpp
/// Not kept: the record stays what the fill recorded until the next fill.
````

Before: `dropped,`

## Line 82

````cpp
/// Kept until the bodies change (DiagnosticRecord::forget()).
````

Before: `kept,`

## Line 86

````cpp
/// The forces type of a DiagnosticRecord that keeps no forces, because the application
````

Before: `struct NoForces {};`

## Line 87

````cpp
/// writes them into its own bodies. The record then has no forces() and no set_forces(); it
````

Before: `struct NoForces {};`

## Line 88

````cpp
/// still holds the choice of forces and whether its fill recorded them.
````

Before: `struct NoForces {};`

## Line 91

````cpp
/// What the steering, or any other part of a tick, diagnosed per body for the debug views:
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 92

````cpp
/// the forces of every body it diagnosed, while forces are chosen, and the aids of the bodies
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 93

````cpp
/// chosen; and the choice they were filled for, so that a choice made while no tick runs
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 94

````cpp
/// shows at once.
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 95

````cpp
///
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 96

````cpp
/// **Choice and fill.** The debug views set the choice (record_forces(), record_aids(),
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 97

````cpp
/// select(), or choose()); it takes effect at the next fill. A fill starts with begin(),
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 98

````cpp
/// which drops every entry, for the bodies of a tick, and then the tick's code records into it
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 99

````cpp
/// (start_aids(), set_forces()) for the bodies that aided() or records_forces() names. The
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 100

````cpp
/// record knows what its entries were filled for (filled()); current() says whether that is
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 101

````cpp
/// the choice now. Switching forces or aids off drops them at once, so that is current at
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 102

````cpp
/// once; switching them on, or another selection under AidedBodies::selected, is not current
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 103

````cpp
/// until the next fill.
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 104

````cpp
///
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 105

````cpp
/// **Filling again.** When the application kept what its fill read (DiagnosticInputs::kept
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 106

````cpp
/// to begin()), needs_refill() says when the choice differs from the fill, and restart()
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 107

````cpp
/// begins the record again for the same bodies under the choice now: the application then
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 108

````cpp
/// replays its fill from the kept inputs, without moving anything, which gives bit for bit
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 109

````cpp
/// what the tick would have recorded under that choice. RefillDiagnostics is that step, for
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 110

````cpp
/// a Pipeline or a direct call once per frame. forget() drops the entries and the kept
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 111

````cpp
/// bodies when the bodies change, as when streaming adds or removes some.
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 112

````cpp
///
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 113

````cpp
/// **Keys.** `Key` names a body: a BodyHandle, an index (`std::size_t`) or another key with
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 114

````cpp
/// a DiagnosticSlot. An entry is stored per slot with its key, so a key whose slot another
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 115

````cpp
/// key of the fill holds, such as a stale handle after a removal, finds nothing. The memory
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 116

````cpp
/// grows with the largest slot of a fill.
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 117

````cpp
///
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 118

````cpp
/// **Types.** `Aids` is what one body's diagnosis took into account, `Forces` the parts of
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 119

````cpp
/// its result; both are the application's types, or `Forces` is NoForces for an application
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 120

````cpp
/// that keeps its forces in its own bodies. Recording changes nothing a tick computes, so a
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 121

````cpp
/// run is the same with any choice.
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 122

````cpp
///
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 123

````cpp
/// A value type: a copy is a second record. Not thread-safe. Functions that reject their
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 124

````cpp
/// input throw before changing anything.
````

Before: `template <class Aids, class Forces = NoForces, DiagnosticKey Key = BodyHandle> class DiagnosticRecord {`

## Line 127

````cpp
/// What the debug views ask the next fill to record.
````

Before: `using Choice = DiagnosticChoice<Key>;`

## Line 129

````cpp
/// Whether the record holds forces; false for NoForces.
````

Before: `static constexpr bool keeps_forces = !std::same_as<Forces, NoForces>;`

## Line 132

````cpp
/// An empty record that records nothing and has no kept inputs.
````

Before: `DiagnosticRecord() = default;`

## Line 135

````cpp
/// The choice the next fill records.
````

Before: `const Choice &choice() const { return choice_; }`

## Line 137

````cpp
/// Whether fills record the forces of every body they diagnose.
````

Before: `bool records_forces() const { return choice_.forces; }`

## Line 139

````cpp
/// For which bodies fills record the aids.
````

Before: `AidedBodies aided_bodies() const { return choice_.aided; }`

## Line 141

````cpp
/// The body aided under AidedBodies::selected, if any; kept under the other values.
````

Before: `const std::optional<Key> &selected() const { return choice_.selected; }`

## Line 144

````cpp
/// Records the forces from the next fill on; off, a fill computes none and the recorded
````

Before: `void record_forces(bool record) {`

## Line 145

````cpp
/// ones are dropped at once.
````

Before: `void record_forces(bool record) {`

## Line 155

````cpp
/// Records the aids of `bodies` from the next fill on; AidedBodies::none drops the
````

Before: `void record_aids(AidedBodies bodies) {`

## Line 156

````cpp
/// recorded ones at once. Throws std::invalid_argument for a value outside the enum.
````

Before: `void record_aids(AidedBodies bodies) {`

## Line 168

````cpp
/// Selects `body`, or no body, as the one aided under AidedBodies::selected from the next
````

Before: `void select(std::optional<Key> body) { choice_.selected = std::move(body); }`

## Line 169

````cpp
/// fill on; the aids recorded so far stay until then.
````

Before: `void select(std::optional<Key> body) { choice_.selected = std::move(body); }`

## Line 171

````cpp
/// record_forces(), record_aids() and select() at once. Throws as record_aids() does,
````

Before: `void choose(const Choice &choice) {`

## Line 172

````cpp
/// before changing anything.
````

Before: `void choose(const Choice &choice) {`

## Line 179

````cpp
/// Begins a fill for `bodies`, such as the bodies of a tick: drops every entry, then
````

Before: `template <std::ranges::input_range Bodies>`

## Line 180

````cpp
/// gives each body an empty entry while forces or aids are chosen, and makes the choice
````

Before: `template <std::ranges::input_range Bodies>`

## Line 181

````cpp
/// now the one the entries are filled for. Under DiagnosticInputs::kept it also keeps the
````

Before: `template <std::ranges::input_range Bodies>`

## Line 182

````cpp
/// keys, for restart(); under DiagnosticInputs::dropped the record cannot be filled again
````

Before: `template <std::ranges::input_range Bodies>`

## Line 183

````cpp
/// until the next begin(). Of two bodies with the same slot the later one holds the entry.
````

Before: `template <std::ranges::input_range Bodies>`

## Line 184

````cpp
/// Throws std::invalid_argument for an `inputs` outside the enum.
````

Before: `template <std::ranges::input_range Bodies>`

## Line 200

````cpp
/// Begins the fill again for the bodies of the last begin(), under the choice now, for a
````

Before: `void restart() {`

## Line 201

````cpp
/// replay of that fill from the application's kept inputs; keeps those bodies. Throws
````

Before: `void restart() {`

## Line 202

````cpp
/// std::logic_error when they were not kept (replayable() is false), before changing
````

Before: `void restart() {`

## Line 203

````cpp
/// anything.
````

Before: `void restart() {`

## Line 209

````cpp
/// Drops every entry and the kept bodies, when the bodies of the last fill changed: the
````

Before: `void forget() {`

## Line 210

````cpp
/// record holds nothing and cannot be filled again until the next begin(). The choice
````

Before: `void forget() {`

## Line 211

````cpp
/// and filled() stay.
````

Before: `void forget() {`

## Line 218

````cpp
/// Whether the choice records the aids of `body`. A fill records them for exactly these
````

Before: `bool aided(const Key &body) const { return choice_.aids(body); }`

## Line 219

````cpp
/// bodies; the choice does not change during a fill.
````

Before: `bool aided(const Key &body) const { return choice_.aids(body); }`

## Line 221

````cpp
/// Whether a fill diagnoses `body`: it records its forces or its aids.
````

Before: `bool diagnosed(const Key &body) const { return choice_.forces || aided(body); }`

## Line 223

````cpp
/// The aids of `body` in this fill, new and empty, to be filled by the caller. Throws
````

Before: `Aids &start_aids(const Key &body) {`

## Line 224

````cpp
/// std::invalid_argument when `body` is not a body of the fill or not aided().
````

Before: `Aids &start_aids(const Key &body) {`

## Line 231

````cpp
/// Records `forces` for `body` in this fill. Throws std::invalid_argument when `body` is
````

Before: `void set_forces(const Key &body, const Forces &forces)`

## Line 232

````cpp
/// not a body of the fill or forces are not recorded.
````

Before: `void set_forces(const Key &body, const Forces &forces)`

## Line 242

````cpp
/// The forces recorded for `body`; null for a body that was not diagnosed or not in the
````

Before: `const Forces *forces(const Key &body) const`

## Line 243

````cpp
/// last fill, while forces are off, and after forget().
````

Before: `const Forces *forces(const Key &body) const`

## Line 250

````cpp
/// The aids recorded for `body`; null for a body that was not aided or not in the last
````

Before: `const Aids *aids(const Key &body) const {`

## Line 251

````cpp
/// fill, while aids are off, and after forget().
````

Before: `const Aids *aids(const Key &body) const {`

## Line 257

````cpp
/// The choice the entries were filled for: the choice at the last begin() or restart(),
````

Before: `const Choice &filled() const { return filled_; }`

## Line 258

````cpp
/// with forces or aids off once they were switched off.
````

Before: `const Choice &filled() const { return filled_; }`

## Line 260

````cpp
/// Whether the entries hold what a fill under the choice now records.
````

Before: `bool current() const { return filled_ == choice_; }`

## Line 262

````cpp
/// Whether the last begin() kept its bodies, so that restart() can begin the fill again;
````

Before: `bool replayable() const { return replayable_; }`

## Line 263

````cpp
/// false before the first begin() and after forget().
````

Before: `bool replayable() const { return replayable_; }`

## Line 265

````cpp
/// Whether the choice changed since the fill and the fill can be replayed: the
````

Before: `bool needs_refill() const { return replayable_ && !current(); }`

## Line 266

````cpp
/// application then calls restart() and replays (RefillDiagnostics).
````

Before: `bool needs_refill() const { return replayable_ && !current(); }`

## Line 270

````cpp
/// What one body's diagnosis recorded.
````

Before: `struct Entry {`

## Line 272

````cpp
/// The body; empty for a slot that no body of the fill holds.
````

Before: `std::optional<Key> body;`

## Line 278

````cpp
/// Drops every entry, gives each of `bodies` an empty one while the choice records
````

Before: `template <class Bodies> void fill_entries(Bodies &&bodies) {`

## Line 279

````cpp
/// anything, and marks the entries filled for the choice.
````

Before: `template <class Bodies> void fill_entries(Bodies &&bodies) {`

## Line 294

````cpp
/// The entry of `body`, or null when no body of the last fill is `body`.
````

Before: `const Entry *find(const Key &body) const {`

## Line 303

````cpp
/// Per slot of the last fill's bodies, while it recorded forces or aids.
````

Before: `std::vector<Entry> entries_;`

## Line 305

````cpp
/// The bodies of the last begin() under DiagnosticInputs::kept.
````

Before: `std::vector<Key> kept_;`

## Line 310

````cpp
/// What RefillDiagnostics runs: a tick system of the application that replays its last fill
````

Before: `template <class R, class Context>`

## Line 311

````cpp
/// of a DiagnosticRecord from its kept inputs, and `record(context)`, that record.
````

Before: `template <class R, class Context>`

## Line 319

````cpp
/// The step that fills a DiagnosticRecord again when the debug views chose otherwise since
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 320

````cpp
/// its fill: a tick system, for a Pipeline of the frame's steps or a direct call, that runs
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 321

````cpp
/// once per frame after the frame's ticks, also in a frame without one, as a paused one.
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 322

````cpp
///
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 323

````cpp
/// run() asks `Replay::record(context)` whether it needs_refill(); if so, it calls restart()
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 324

````cpp
/// and then the replay's run(context), which steers again from what the last tick kept,
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 325

````cpp
/// records into the record and moves nothing. Otherwise it does nothing, so a frame whose
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 326

````cpp
/// choice did not change costs one comparison. A replay that throws leaves the record
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 327

````cpp
/// forgotten (DiagnosticRecord::forget()), so it shows nothing for the new choice rather than
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 328

````cpp
/// a part of it, and the exception propagates.
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 329

````cpp
///
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 330

````cpp
/// Holds the replay by value, as a Pipeline holds its systems.
````

Before: `template <class Replay> class RefillDiagnostics {`

## Line 333

````cpp
/// A default-constructed replay.
````

Before: `RefillDiagnostics() = default;`

## Line 335

````cpp
/// `replay`.
````

Before: `explicit RefillDiagnostics(Replay replay) : replay_(std::move(replay)) {}`

## Line 338

````cpp
/// Fills the replay's record again when it needs a refill; see the class.
````

Before: `template <class Context>`

## Line 355

````cpp
/// Whether the last run() filled the record again; false before the first.
````

Before: `bool refilled() const { return refilled_; }`

## Line 357

````cpp
/// The replay.
````

Before: `Replay &replay() { return replay_; }`

## Line 359

````cpp
/// The replay.
````

Before: `const Replay &replay() const { return replay_; }`

## Line 367

````cpp
// namespace kinetra
````
