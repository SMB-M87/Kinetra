# Comments of labs/evo/src/application.cpp

Raw material, not published: the comments removed from `labs/evo/src/application.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Logical pixels kept free around the meadow, and below it for the statistics and the graph.
````

Before: `constexpr float fit_margin = 24, fit_footer = 96;`

## Line 17

````cpp
/// The camera zooms out to half the fit and in to this many pixels per unit.
````

Before: `constexpr float closest_zoom = 120;`

## Line 19

````cpp
/// A click selects the nearest creature within this many body radii.
````

Before: `constexpr float select_radii = 3;`

## Line 21

````cpp
/// The gait's wheel, in body radii: a stride of 2 pi times this, near four radii.
````

Before: `constexpr float gait_radii = 0.6f;`

## Line 23

````cpp
// namespace
````

Before: `float gait_radius(const Body &body, float creature_radius) {`

## Line 30

````cpp
// A body at rest keeps its phase, and a paused frame costs no wrap.
````

Before: `if (distance == 0)`

## Line 48

````cpp
// Its largest push and its turn rate at rest, as World::move_body() takes them.
````

Before: `const float push = settings.max_acceleration * scale.forward, rate = settings.turn_rate * scale.turn_rate;`

## Line 57

````cpp
// The sine of the angle it turned, which is the angle for the small turns of one tick.
````

Before: `angular = kinetra::cross(tick_before->facing, creature.facing) / settings.tick_seconds;`

## Line 149

````cpp
/// The names the camera gives at a hand-over (Application::one_line()), in turn; past the
````

Before: `constexpr std::array<std::string_view, 8> hand_over_names{"TOLA", "KAI", "MIRA", "ODE",`

## Line 150

````cpp
/// last, they start again with a number: TOLA 2.
````

Before: `constexpr std::array<std::string_view, 8> hand_over_names{"TOLA", "KAI", "MIRA", "ODE",`

## Line 153

````cpp
// namespace
````

Before: `bool Application::one_line() const {`

## Line 190

````cpp
// The followed creature died: the oldest living grazer takes the camera, the first born
````

Before: `const Creature *oldest = nullptr;`

## Line 191

````cpp
// among equals.
````

Before: `const Creature *oldest = nullptr;`

## Line 273

````cpp
// The map's point wins over a jump in the same frame: it is where the user pointed.
````

Before: `if (commands.look_at)`

## Line 278

````cpp
// The place walks on through recomputations, so repeated jumps visit the groups in turn
````

Before: `const auto &cluster = clusters_[next_cluster_ % clusters_.size()];`

## Line 279

````cpp
// instead of returning to the largest whenever the groups are found again.
````

Before: `const auto &cluster = clusters_[next_cluster_ % clusters_.size()];`

## Line 301

````cpp
// Creatures are kept oldest first, and a newer one has a higher id.
````

Before: `const auto found =`

## Line 310

````cpp
/// `creature` drawn between `before`, its pose a tick before the last if it had one, and `now`,
````

Before: `Pose blend(const Pose &now, const Pose *before, float share) {`

## Line 311

````cpp
/// its pose with its lean and swing (posed()), at `share` (Application::drawn()).
````

Before: `Pose blend(const Pose &now, const Pose *before, float share) {`

## Line 316

````cpp
// Lean and swing blend together, as the two parts of one vector.
````

Before: `const auto turning = kinetra::lerp({before->lean, before->swing}, {now.lean, now.swing}, share);`

## Line 318

````cpp
// A facing that turned half round in one tick blends through zero: it shows the new one.
````

Before: `return {kinetra::lerp(before->position, now.position, share),`

## Line 323

````cpp
/// The entry of `id` in `list`, ordered by id, or none.
````

Before: `template <typename List> auto *entry_of(List &list, std::uint32_t id) {`

## Line 328

````cpp
// namespace
````

Before: `Pose Application::drawn(const Creature &creature) const {`

## Line 331

````cpp
// Creatures are kept oldest first, and a newer one has a higher id.
````

Before: `const auto *earlier = entry_of(previous_, creature.id);`

## Line 333

````cpp
// Glide's lean and swing need its pose exactly a tick before.
````

Before: `const bool tick_before = earlier && previous_tick_ && *previous_tick_ + 1 == world_.ticks();`

## Line 356

````cpp
// With one tick in this frame, the poses a tick before are the earlier poses of the last.
````

Before: `if (!(older_tick_ && *older_tick_ + 1 == now)) {`

## Line 363

````cpp
// Both are in the order of their ids: one walk pairs them all.
````

Before: `auto older = older_.begin();`

## Line 379

````cpp
// Both lists and the living are in the order of their ids: one walk pairs them all.
````

Before: `auto earlier = gait_.begin();`

## Line 397

````cpp
// The dead are not carried over.
````

Before: `gait_.swap(gait_spare_);`

## Line 404

````cpp
// Before anything changes, so a bad frame leaves the camera and a queued tick alone.
````

Before: `if (!std::isfinite(elapsed) || elapsed < 0)`

## Line 419

````cpp
// An enclosed habitat has an overview to return to; the open world has none.
````

Before: `const bool from_overview =`

## Line 430

````cpp
// The ground under the finger moves with it: the camera moves by the world distance the
````

Before: `if (commands.drag != kinetra::Vec2{})`

## Line 431

````cpp
// drag spans, the other way.
````

Before: `if (commands.drag != kinetra::Vec2{})`

## Line 472

````cpp
// A queued single tick runs in a paused meadow: exactly one, whatever time has passed. Slow
````

Before: `run_.follow_rate(time_.rate(static_cast<double>(ups)));`

## Line 473

````cpp
// motion lowers the rate, not the length of a tick.
````

Before: `run_.follow_rate(time_.rate(static_cast<double>(ups)));`

## Line 475

````cpp
// A run to a tick (the agent channel's run-to) stops there: no frame runs past it.
````

Before: `const auto ticks = run_.advance(elapsed, time_.limit(tick_limit), time_.mode());`

## Line 485

````cpp
// A run that resumes blends from where it stands, not from before the pause.
````

Before: `if (run_.resumed())`

## Line 528

````cpp
// Unlocked in the brain panel, by a click beside every creature or by its death.
````

Before: `if (!camera_locked_ && std::exchange(return_to_overview_, false)) {`

## Line 543

````cpp
/// The cards of the debug menu's rows (labs/evo/docs/cards.md, "The debug menu"), by section.
````

Before: `constexpr kinetra_lab::RowCard simulation_cards[]{`

## Line 557

````cpp
// namespace
````

Before: `std::vector<kinetra::DebugEntry> Application::debug_entries() {`

## Line 692

````cpp
// A tick of a whole number of them to the second counts whole seconds; any other, its own.
````

Before: `const auto seconds = per_second > 0 ? ticks / per_second + (ticks % per_second != 0 ? 1U : 0U)`

## Line 693

````cpp
// Rounded up without ticks + per_second - 1, which wraps near the largest count.
````

Before: `const auto seconds = per_second > 0 ? ticks / per_second + (ticks % per_second != 0 ? 1U : 0U)`

## Line 699

````cpp
// namespace evo
````
