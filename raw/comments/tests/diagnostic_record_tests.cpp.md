# Comments of tests/diagnostic_record_tests.cpp

Raw material, not published: the comments removed from `tests/diagnostic_record_tests.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// Contract tests for kinetra::DiagnosticRecord, kinetra::DiagnosticChoice and
````

Before: `#include <kinetra/simulation/diagnostic_record.h>`

## Line 2

````cpp
// kinetra::RefillDiagnostics (include/kinetra/simulation/diagnostic_record.h).
````

Before: `#include <kinetra/simulation/diagnostic_record.h>`

## Line 19

````cpp
/// What one body's diagnosis took into account: where it was, the velocity it wanted and how
````

Before: `struct Aids {`

## Line 20

````cpp
/// many neighbors it saw.
````

Before: `struct Aids {`

## Line 28

````cpp
/// The parts of one body's result.
````

Before: `struct Forces {`

## Line 38

````cpp
/// A small simulation of movers in a World that steer toward a target and away from each
````

Before: `struct Movers {`

## Line 39

````cpp
/// other, with a record of their diagnosis, as a lab's tick fills one.
````

Before: `struct Movers {`

## Line 44

````cpp
/// Whether ticks keep what the steering read.
````

Before: `bool keep{true};`

## Line 46

````cpp
/// What the last tick's steering read, per index: the bodies and the targets.
````

Before: `std::vector<kinetra::Body> kept_bodies;`

## Line 53

````cpp
/// The tick's context, and the frame's.
````

Before: `struct Frame {`

## Line 58

````cpp
/// Diagnoses the mover at index `index` of the kept inputs: its acceleration, and its forces
````

Before: `kinetra::Vec2 diagnose(Movers &movers, std::size_t index) {`

## Line 59

````cpp
/// and aids as the record chooses.
````

Before: `kinetra::Vec2 diagnose(Movers &movers, std::size_t index) {`

## Line 81

````cpp
/// The tick: reads every mover into the inputs, begins the record, steers every mover and
````

Before: `struct Steer {`

## Line 82

````cpp
/// moves it by 0.1 s.
````

Before: `struct Steer {`

## Line 100

````cpp
/// The replay of the last tick's steering from what it kept: diagnoses every mover that the
````

Before: `struct ReplaySteering {`

## Line 101

````cpp
/// choice now diagnoses and moves nothing.
````

Before: `struct ReplaySteering {`

## Line 113

````cpp
/// Five movers in a cross that head through its middle, so that each one sees others.
````

Before: `Movers crossing_movers() {`

## Line 128

````cpp
/// Whether `record` holds for each handle exactly what `full`, filled in the same tick under
````

Before: `void check_matches(const Record &record, const Record &full, const std::vector<BodyHandle> &handles) {`

## Line 129

````cpp
/// every force and aid, holds under the choice of `record`: the forces when it records
````

Before: `void check_matches(const Record &record, const Record &full, const std::vector<BodyHandle> &handles) {`

## Line 130

````cpp
/// forces, the aids when it aids the body, nothing otherwise.
````

Before: `void check_matches(const Record &record, const Record &full, const std::vector<BodyHandle> &handles) {`

## Line 151

````cpp
/// Throws on every run, after it recorded the aids of the first body.
````

Before: `struct FailingReplay {`

## Line 162

````cpp
/// A hook that writes the systems it saw run.
````

Before: `struct LogHook {`

## Line 171

````cpp
/// Whether a record of type `R` offers forces() for key `K`.
````

Before: `template <class R, class K>`

## Line 174

````cpp
/// Whether a record of type `R` offers set_forces() for key `K` and forces `F`.
````

Before: `template <class R, class K, class F>`

## Line 177

````cpp
// namespace
````

Before: `TEST_CASE("a diagnostic choice aids the bodies it names and compares only the selection that counts") {`

## Line 194

````cpp
// Under none and all the selection does not count; under selected it does, and an empty
````

Before: `CHECK(Choice{false, AidedBodies::all, a} == Choice{false, AidedBodies::all, b});`

## Line 195

````cpp
// one differs from a body.
````

Before: `CHECK(Choice{false, AidedBodies::all, a} == Choice{false, AidedBodies::all, b});`

## Line 210

````cpp
// Forces of every body, the aids of the selected one.
````

Before: `record.choose({true, AidedBodies::selected, three[1]});`

## Line 231

````cpp
// A body outside the fill, beyond its slots or in a slot it left free, has nothing.
````

Before: `CHECK(record.forces({7, 1}) == nullptr);`

## Line 235

````cpp
// Aids only: no body is diagnosed but the selected one.
````

Before: `record.choose({false, AidedBodies::selected, three[2]});`

## Line 243

````cpp
// A new fill starts every entry empty.
````

Before: `record.choose({true, AidedBodies::all, std::nullopt});`

## Line 252

````cpp
// A copy is a second record.
````

Before: `record.set_forces(three[0], {{1, 1}, {}});`

## Line 268

````cpp
// Another selection, no selection, forces on, or every body need a fill.
````

Before: `record.select(three[1]);`

## Line 282

````cpp
// What the fill recorded stays until the refill.
````

Before: `CHECK(record.aids(three[0]) != nullptr);`

## Line 288

````cpp
// Under all the selection does not count.
````

Before: `record.select(three[2]);`

## Line 292

````cpp
// Switching forces off drops them at once and is current.
````

Before: `record.record_forces(true);`

## Line 301

````cpp
// So does switching aids off, whatever was selected.
````

Before: `record.record_aids(AidedBodies::none);`

## Line 306

````cpp
// Switching back on needs a fill again.
````

Before: `record.record_aids(AidedBodies::selected);`

## Line 314

````cpp
// Not kept: the record stays the fill's, for the old choice, and cannot restart.
````

Before: `record.begin(three, DiagnosticInputs::dropped);`

## Line 324

````cpp
// Kept: restart begins again for the same bodies, under the choice now.
````

Before: `record.begin(std::views::all(three) | std::views::take(2), DiagnosticInputs::kept);`

## Line 333

````cpp
// The third body was not in the kept fill.
````

Before: `record.select(three[2]);`

## Line 338

````cpp
// A kept fill of no bodies can be filled again too.
````

Before: `record.begin(std::vector<BodyHandle>{}, DiagnosticInputs::kept);`

## Line 345

````cpp
// forget() drops the entries and the kept bodies; the choice and filled() stay.
````

Before: `record.begin(three, DiagnosticInputs::kept);`

## Line 376

````cpp
// Removing body 1 and inserting another reuses slot 1 with a later generation; the
````

Before: `world.remove(handles[1]);`

## Line 377

````cpp
// last body moves to index 1 and keeps its handle.
````

Before: `world.remove(handles[1]);`

## Line 394

````cpp
// A forged handle and a slot beyond the fill find nothing; so does a stale one after a
````

Before: `CHECK(record.aids({1, 99}) == nullptr);`

## Line 395

````cpp
// refill for another choice.
````

Before: `CHECK(record.aids({1, 99}) == nullptr);`

## Line 402

````cpp
// Fewer bodies: the removed ones find nothing.
````

Before: `world.remove(handles[2]);`

## Line 425

````cpp
// Forces chosen: every body is diagnosed, though the record holds none of them.
````

Before: `CHECK(record.diagnosed(0));`

## Line 434

````cpp
// The choice of forces is still kept and compared.
````

Before: `record.record_forces(false);`

## Line 456

````cpp
// Aids of a body that is not aided or not in the fill, forces of a body outside the fill.
````

Before: `CHECK_THROWS_AS(record.start_aids(three[1]), std::invalid_argument);`

## Line 466

````cpp
// Forces of a fill that does not record them.
````

Before: `record.choose({false, AidedBodies::all, std::nullopt});`

## Line 486

````cpp
// The reference records everything in the same last tick.
````

Before: `Movers full = paused;`

## Line 497

````cpp
// Paused: no tick runs, only the frame's refill, through choices made one by one.
````

Before: `const std::vector<Choice> choices{`

## Line 520

````cpp
// A second frame with the same choice refills nothing.
````

Before: `refill.run(frame);`

## Line 526

````cpp
// Nothing moved, and no tick ran.
````

Before: `CHECK(paused.ticks == 13);`

## Line 534

````cpp
// Resumed, the run goes on exactly as the reference, which recorded everything.
````

Before: `for (int i = 0; i < 5; ++i) {`

## Line 556

````cpp
// The next tick fills it again.
````

Before: `Steer{}.run(frame);`
