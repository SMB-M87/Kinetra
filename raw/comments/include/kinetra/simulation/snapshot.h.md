# Comments of include/kinetra/simulation/snapshot.h

Raw material, not published: the comments removed from `include/kinetra/simulation/snapshot.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````cpp
// namespace detail
````

Before: `template <class T, class... Rules>`

## Line 26

````cpp
/// The whole state of a run, written to a stream and read back: `store(out)` writes it,
````

Before: `template <class T, class... Rules>`

## Line 27

````cpp
/// `T::restored(in, rules...)` builds the state it wrote, and `fingerprint()` hashes it
````

Before: `template <class T, class... Rules>`

## Line 28

````cpp
/// (Fingerprinted). The contract is that a restored state goes on tick for tick as the stored
````

Before: `template <class T, class... Rules>`

## Line 29

````cpp
/// one would have: store, restore and run on gives the same fingerprints as running on.
````

Before: `template <class T, class... Rules>`

## Line 30

````cpp
///
````

Before: `template <class T, class... Rules>`

## Line 31

````cpp
/// restored() returns the state by value, or as a std::unique_ptr for a state that cannot be
````

Before: `template <class T, class... Rules>`

## Line 32

````cpp
/// moved, such as one whose parts point at each other. `Rules` are what restored() needs
````

Before: `template <class T, class... Rules>`

## Line 33

````cpp
/// besides the stream, such as settings the application keeps outside the state; most states
````

Before: `template <class T, class... Rules>`

## Line 34

````cpp
/// need none. What the stream holds is the state's own format; a state that writes a
````

Before: `template <class T, class... Rules>`

## Line 35

````cpp
/// SnapshotHeader first lets a reader check that the stream is its kind, of its version, and
````

Before: `template <class T, class... Rules>`

## Line 36

````cpp
/// that the restored state hashes as the stored one did.
````

Before: `template <class T, class... Rules>`

## Line 44

````cpp
/// The version of the header line itself (write_snapshot_header()); a header of another
````

Before: `inline constexpr std::uint32_t snapshot_header_version = 1;`

## Line 45

````cpp
/// version is refused.
````

Before: `inline constexpr std::uint32_t snapshot_header_version = 1;`

## Line 48

````cpp
/// The first line of a stored state: whose state it is, the version of that state's own
````

Before: `struct SnapshotHeader {`

## Line 49

````cpp
/// format, the tick it was stored at and its fingerprint then.
````

Before: `struct SnapshotHeader {`

## Line 50

````cpp
///
````

Before: `struct SnapshotHeader {`

## Line 51

````cpp
/// Written as one line of text,
````

Before: `struct SnapshotHeader {`

## Line 52

````cpp
/// `kinetra-snapshot 1 <kind> <version> tick <tick> fingerprint <16 hex digits>`, where `1` is
````

Before: `struct SnapshotHeader {`

## Line 53

````cpp
/// snapshot_header_version and `kind` names the state, such as "evo" or "i4sim"; the state's
````

Before: `struct SnapshotHeader {`

## Line 54

````cpp
/// own format follows on the next line.
````

Before: `struct SnapshotHeader {`

## Line 56

````cpp
/// Whose state it is: a non-empty word of `a-z 0-9 _ - .`.
````

Before: `std::string kind;`

## Line 58

````cpp
/// The version of the state's own format, which its reader checks.
````

Before: `std::uint32_t version{};`

## Line 60

````cpp
/// The tick the state was stored at.
````

Before: `std::uint64_t tick{};`

## Line 62

````cpp
/// The state's fingerprint() when it was stored.
````

Before: `std::uint64_t fingerprint{};`

## Line 78

````cpp
// namespace detail
````

Before: `inline void write_snapshot_header(std::ostream &out, const SnapshotHeader &header) {`

## Line 80

````cpp
/// Writes `header` as one line, ending in a line break. Throws std::invalid_argument when its
````

Before: `inline void write_snapshot_header(std::ostream &out, const SnapshotHeader &header) {`

## Line 81

````cpp
/// kind is not a non-empty word of `a-z 0-9 _ - .`, before writing anything.
````

Before: `inline void write_snapshot_header(std::ostream &out, const SnapshotHeader &header) {`

## Line 89

````cpp
/// Reads the header line write_snapshot_header() wrote and leaves `in` at the line after it.
````

Before: `inline SnapshotHeader read_snapshot_header(std::istream &in, std::string_view kind) {`

## Line 90

````cpp
/// Throws std::runtime_error that says what is wrong when the line is missing or malformed,
````

Before: `inline SnapshotHeader read_snapshot_header(std::istream &in, std::string_view kind) {`

## Line 91

````cpp
/// is of another header version, or names another kind than `kind`.
````

Before: `inline SnapshotHeader read_snapshot_header(std::istream &in, std::string_view kind) {`

## Line 126

````cpp
/// Throws std::runtime_error when `restored`'s fingerprint differs from the one `header`
````

Before: `template <Fingerprinted State> void check_restored(const SnapshotHeader &header, const State &restored) {`

## Line 127

````cpp
/// stored: the restored state is not the state that was stored.
````

Before: `template <Fingerprinted State> void check_restored(const SnapshotHeader &header, const State &restored) {`

## Line 135

````cpp
/// A PipelineHook that fingerprints a state after each system of a tick, while it is on.
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 136

````cpp
///
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 137

````cpp
/// It borrows `state`, which must outlive it, and reads it only through `fingerprint()`, so
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 138

````cpp
/// a run with the hook goes as one without. Off, as it starts, it costs a branch per system.
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 139

````cpp
/// On, after a Pipeline run (which calls start() first), tick() is the state's fingerprint after the last
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 140

````cpp
/// system that ran, and system(i) the one after system `i`, or std::nullopt when `i` did not run in that run:
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 141

````cpp
/// two runs that part show the first system whose fingerprints differ. `Count` is the
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 142

````cpp
/// pipeline's size.
````

Before: `template <Fingerprinted State, std::size_t Count> class FingerprintHook {`

## Line 147

````cpp
/// Whether the hook fingerprints; switching it on or off forgets what it has.
````

Before: `bool on() const { return on_; }`

## Line 154

````cpp
/// Called by a Pipeline at the start of each run: forgets the last run's fingerprints.
````

Before: `void start() { forget(); }`

## Line 156

````cpp
/// Called by a Pipeline; does nothing but check `index`. Throws std::out_of_range when
````

Before: `void before(std::size_t index) { check(index); }`

## Line 157

````cpp
/// `index >= Count`.
````

Before: `void before(std::size_t index) { check(index); }`

## Line 159

````cpp
/// Called by a Pipeline: fingerprints the state when on. Throws std::out_of_range when
````

Before: `void after(std::size_t index) {`

## Line 160

````cpp
/// `index >= Count`.
````

Before: `void after(std::size_t index) {`

## Line 169

````cpp
/// The fingerprint after the last system that ran in the last run, or std::nullopt when
````

Before: `std::optional<std::uint64_t> tick() const { return tick_; }`

## Line 170

````cpp
/// the hook is off or no system ran in the last run.
````

Before: `std::optional<std::uint64_t> tick() const { return tick_; }`

## Line 172

````cpp
/// The fingerprint after system `index` in the last run, or std::nullopt when it did not
````

Before: `std::optional<std::uint64_t> system(std::size_t index) const {`

## Line 173

````cpp
/// run then or the hook is off. Throws std::out_of_range when `index >= Count`.
````

Before: `std::optional<std::uint64_t> system(std::size_t index) const {`

## Line 195

````cpp
/// Writes what a run leaves behind when a tick threw: the ring's records as JSON lines to
````

Before: `template <class State>`

## Line 196

````cpp
/// `log`, then one error record with `what` at `time`, in the category `simulation.fault`;
````

Before: `template <class State>`

## Line 197

````cpp
/// and `state`'s snapshot to `snapshot`. Only `state.store()` is called on it, so the state
````

Before: `template <class State>`

## Line 198

````cpp
/// is written as the throw left it, which may be part-way through a tick. A Snapshot whose
````

Before: `template <class State>`

## Line 199

````cpp
/// store() throws as well leaves `snapshot` as far as it got, and that exception propagates.
````

Before: `template <class State>`

## Line 212

````cpp
// namespace kinetra
````
