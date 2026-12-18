# Comments of labs/dotio/include/dotio/entities/enemy.h

Raw material, not published: the comments removed from `labs/dotio/include/dotio/entities/enemy.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// An enemy: a body in a pool slot of the Simulation, driven by its AI state, one of the
````

Before: `class Enemy final : public PhysicsObject {`

## Line 18

````cpp
/// state types of EnemyStates (dotio/ai/state.h).
````

Before: `class Enemy final : public PhysicsObject {`

## Line 19

````cpp
///
````

Before: `class Enemy final : public PhysicsObject {`

## Line 20

````cpp
/// Every update the Simulation calls update() (movement of the current state, separation from
````

Before: `class Enemy final : public PhysicsObject {`

## Line 21

````cpp
/// neighbors); every third update the Application calls tick() (sight, contact, decisions).
````

Before: `class Enemy final : public PhysicsObject {`

## Line 24

````cpp
/// A neighbor the latest update pushed the enemy out of: where it stood after the
````

Before: `struct Contact {`

## Line 25

````cpp
/// push, and its radius, in legacy pixels of the resident window.
````

Before: `struct Contact {`

## Line 32

````cpp
/// The bow; its cooldown counts down by the 20 Hz decision period.
````

Before: `Weapon weapon_;`

## Line 34

````cpp
/// Seconds between shots before DifficultySettings::fire_interval_multiplier scales it.
````

Before: `float max_cooldown_{1.0f};`

## Line 36

````cpp
/// The world this enemy belongs to; borrowed, it owns the enemy.
````

Before: `Simulation *simulation_{};`

## Line 38

````cpp
/// The current AI state, and what Recover remembers between its visits.
````

Before: `EnemyStates states_;`

## Line 42

````cpp
/// The push of the latest update's separation step, and whether `steering_` came from
````

Before: `kinetra::Vec2 separation_{};`

## Line 43

````cpp
/// the approach to a passing target instead of the state.
````

Before: `kinetra::Vec2 separation_{};`

## Line 46

````cpp
/// What the latest update recorded for the AIDS layer: the wanted velocity, the area it
````

Before: `kinetra::Vec2 wanted_{};`

## Line 47

````cpp
/// searched for neighbors (none when it did not move) and the neighbors it touched.
````

Before: `kinetra::Vec2 wanted_{};`

## Line 53

````cpp
/// Applies friction and moves the held body along its velocity over `delta` updates, then
````

Before: `void separate_from_neighbors(const float delta);`

## Line 54

````cpp
/// pushes it out of every simulated enemy it overlaps, in pool order, each push moving the
````

Before: `void separate_from_neighbors(const float delta);`

## Line 55

````cpp
/// enemy before the next is tested and moving the neighbor too. Each neighbor meets the
````

Before: `void separate_from_neighbors(const float delta);`

## Line 56

````cpp
/// enemy at the velocity of that move; afterwards the velocity is the enemy's displacement
````

Before: `void separate_from_neighbors(const float delta);`

## Line 57

````cpp
/// per update.
````

Before: `void separate_from_neighbors(const float delta);`

## Line 59

````cpp
/// Accelerates toward passing_target with the force of the current state, slowing down
````

Before: `void steer_passing(float delta);`

## Line 60

````cpp
/// near it so the enemy stops there.
````

Before: `void steer_passing(float delta);`

## Line 64

````cpp
/// Range of `fear` for a spawned or reset enemy, drawn from Simulation::behavior_random(). Fear
````

Before: `static constexpr float spawn_fear_min = 2.0f, spawn_fear_max = 10.0f;`

## Line 65

````cpp
/// is in grid cells: the distance an attacking enemy keeps grows with it.
````

Before: `static constexpr float spawn_fear_min = 2.0f, spawn_fear_max = 10.0f;`

## Line 67

````cpp
/// Largest `fear` after a reload: a reloaded enemy is bolder than a fresh one.
````

Before: `static constexpr float reloaded_fear_max = 6.0f;`

## Line 70

````cpp
/// The player's position and velocity, set by the Simulation before every update; legacy
````

Before: `kinetra::Vec2 target{};`

## Line 71

````cpp
/// pixels and legacy pixels per update.
````

Before: `kinetra::Vec2 target{};`

## Line 74

````cpp
/// The trip along a route that the current state follows, with route_settings. It follows
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 75

````cpp
/// nothing while the state needs no route or found none; while it follows, its route has
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 76

````cpp
/// a waypoint left and its goal is the route's last waypoint.
````

Before: `kinetra::RouteFollower route{route_settings};`

## Line 78

````cpp
/// Where the enemy pursues to instead of the player while it is a member of the pursuit
````

Before: `std::optional<kinetra::Vec2> pursuit_goal;`

## Line 79

````cpp
/// group (#248, PursuitPlanner): the center of its cell a few rounds down the group's line of
````

Before: `std::optional<kinetra::Vec2> pursuit_goal;`

## Line 80

````cpp
/// best play, in legacy pixels of the resident window. Set before every decision tick at a
````

Before: `std::optional<kinetra::Vec2> pursuit_goal;`

## Line 81

````cpp
/// strength above 0, cleared at 0, by a respawn and when the window streams; Pursue and a
````

Before: `std::optional<kinetra::Vec2> pursuit_goal;`

## Line 82

````cpp
/// Kamikaze without sight plan their routes to the player through it.
````

Before: `std::optional<kinetra::Vec2> pursuit_goal;`

## Line 84

````cpp
/// The cell of the pursuit goal the route last planned to the player leads through; none
````

Before: `std::optional<math::GridEntry> route_via;`

## Line 85

````cpp
/// when it led straight there. While the enemy has a pursuit goal, Pursue and Kamikaze plan
````

Before: `std::optional<math::GridEntry> route_via;`

## Line 86

````cpp
/// again when it is not the goal's cell.
````

Before: `std::optional<math::GridEntry> route_via;`

## Line 88

````cpp
/// Where the enemy heads in a passing plan, in legacy pixels; set by the Simulation before
````

Before: `std::optional<kinetra::Vec2> passing_target;`

## Line 89

````cpp
/// every update, empty outside a plan. While set, it replaces the state's movement.
````

Before: `std::optional<kinetra::Vec2> passing_target;`

## Line 91

````cpp
/// How far the enemy keeps from the player when it attacks, in grid cells, scaled by the
````

Before: `float fear{};`

## Line 92

````cpp
/// ammunition used; also the number of hidden cells it passes before taking a shelter.
````

Before: `float fear{};`

## Line 94

````cpp
/// Bolt hits it still takes; DifficultySettings::enemy_hits on spawn and reset.
````

Before: `int hits_remaining{1};`

## Line 96

````cpp
/// Whether the player was in sight at the last decision tick (no wall between them).
````

Before: `bool line_of_sight{false};`

## Line 98

````cpp
/// Invulnerable debug mode: a kamikaze contact does no damage, and the body shows the
````

Before: `bool invulnerable{false};`

## Line 99

````cpp
/// color of its state.
````

Before: `bool invulnerable{false};`

## Line 101

````cpp
/// Whether the AIDS layer draws this enemy's aids: wanted(), sensed_cells() and contacts(),
````

Before: `bool aided{false};`

## Line 102

````cpp
/// which every update records for every enemy, so that a choice made while the world stands
````

Before: `bool aided{false};`

## Line 103

````cpp
/// still shows at once. The Application sets it every frame for the enemies it draws them
````

Before: `bool aided{false};`

## Line 104

````cpp
/// for. It changes no motion.
````

Before: `bool aided{false};`

## Line 106

````cpp
/// Outside the activity window: the enemy stands still and keeps no route.
````

Before: `bool frozen{};`

## Line 108

````cpp
/// Direction this enemy wanders in under WanderMode::steering, in radians in legacy
````

Before: `float wander_heading{};`

## Line 109

````cpp
/// coordinates: it points along (cos, sin), and +Y is down the screen. Kept in
````

Before: `float wander_heading{};`

## Line 110

````cpp
/// [-pi, pi]; initialize() and reset() draw a new one from Simulation::wander_random().
````

Before: `float wander_heading{};`

## Line 112

````cpp
/// Side this enemy turns to first when a wall blocks its wander heading: +1 adds to
````

Before: `float wander_side{1.f};`

## Line 113

````cpp
/// wander_heading, -1 subtracts. It changes only when the other side is the free one, so
````

Before: `float wander_side{1.f};`

## Line 114

````cpp
/// the enemy does not turn back and forth in front of a wall.
````

Before: `float wander_side{1.f};`

## Line 122

````cpp
/// Lifetime counter for this pool slot. reset() begins a new lifetime.
````

Before: `std::uint64_t generation() const { return generation_; }`

## Line 124

````cpp
/// Velocity change applied by the AI state during the latest update, in legacy pixels/update;
````

Before: `kinetra::Vec2 steering() const { return steering_; }`

## Line 125

````cpp
/// while a passing target is set, by the approach to it, which replaces the state's movement
````

Before: `kinetra::Vec2 steering() const { return steering_; }`

## Line 126

````cpp
/// (steered_passing()).
````

Before: `kinetra::Vec2 steering() const { return steering_; }`

## Line 128

````cpp
/// Whether steering() of the latest update was the approach to a passing target.
````

Before: `bool steered_passing() const { return steered_passing_; }`

## Line 130

````cpp
/// Velocity change of the latest update's separation step: the push out of the neighbors
````

Before: `kinetra::Vec2 separation() const { return separation_; }`

## Line 131

````cpp
/// the enemy would overlap after its move, in legacy pixels per update. It is a contact
````

Before: `kinetra::Vec2 separation() const { return separation_; }`

## Line 132

````cpp
/// push, not a prediction: zero until the bodies touch.
````

Before: `kinetra::Vec2 separation() const { return separation_; }`

## Line 134

````cpp
/// The velocity the latest update aimed for, in legacy pixels per update: under a
````

Before: `kinetra::Vec2 wanted() const { return wanted_; }`

## Line 135

````cpp
/// passing target the speed its approach wanted toward it; otherwise the direction the
````

Before: `kinetra::Vec2 wanted() const { return wanted_; }`

## Line 136

````cpp
/// state pushed in at the speed that push settles at under friction
````

Before: `kinetra::Vec2 wanted() const { return wanted_; }`

## Line 137

````cpp
/// (settling_speed(steering_limit())). Zero when it did not move.
````

Before: `kinetra::Vec2 wanted() const { return wanted_; }`

## Line 139

````cpp
/// The cells the latest update searched for neighbors to push out of, as rows and columns
````

Before: `std::vector<dotio::math::GridEntry> sensed_cells() const;`

## Line 140

````cpp
/// of the Simulation's grid: those the enemy's body covers at its next position, inside
````

Before: `std::vector<dotio::math::GridEntry> sensed_cells() const;`

## Line 141

````cpp
/// the grid. Empty when it did not move.
````

Before: `std::vector<dotio::math::GridEntry> sensed_cells() const;`

## Line 143

````cpp
/// The neighbors the latest update touched and pushed out of. Empty when it touched none.
````

Before: `std::span<const Contact> contacts() const { return contacts_; }`

## Line 145

````cpp
/// The force of the current state in the Simulation's EnemyTuning, before
````

Before: `float state_force();`

## Line 146

````cpp
/// DifficultySettings::movement_multiplier scales it, in legacy pixels per update.
````

Before: `float state_force();`

## Line 148

````cpp
/// The largest velocity change the current state applies in an update, in legacy pixels
````

Before: `float steering_limit();`

## Line 149

````cpp
/// per update: state_force() times the movement multiplier. A debug view draws steering()
````

Before: `float steering_limit();`

## Line 150

````cpp
/// and separation() as shares of it.
````

Before: `float steering_limit();`

## Line 153

````cpp
/// Movement of one update: the current state's execute(), or the approach to
````

Before: `void update(float delta);`

## Line 154

````cpp
/// passing_target while that is set, then separation: a push out of each simulated enemy
````

Before: `void update(float delta);`

## Line 155

````cpp
/// its body overlaps at its next position, one after another in pool order, found through
````

Before: `void update(float delta);`

## Line 156

````cpp
/// Simulation::neighbors(). Does nothing while frozen.
````

Before: `void update(float delta);`

## Line 159

````cpp
/// The decision tick: counts the cooldown down, handles contact with the player (a
````

Before: `void tick();`

## Line 160

````cpp
/// kamikaze explodes, any other enemy is caught and rewards mana), updates
````

Before: `void tick();`

## Line 161

````cpp
/// line_of_sight and runs the current state's update(). Does nothing while frozen.
````

Before: `void tick();`

## Line 164

````cpp
/// Sets the hits of the world's difficulty and draws a wander heading. Call once the enemy
````

Before: `void initialize();`

## Line 165

````cpp
/// sits in its pool slot.
````

Before: `void initialize();`

## Line 170

````cpp
/// `planned`, a route planned from the enemy's position, smoothed as the simulation's
````

Before: `std::vector<kinetra::Vec2> smoothed(std::vector<kinetra::Vec2> planned);`

## Line 171

````cpp
/// EnemyTuning::paths asks (smooth_route(), #247): with the enemy's radius as its
````

Before: `std::vector<kinetra::Vec2> smoothed(std::vector<kinetra::Vec2> planned);`

## Line 172

````cpp
/// footprint and a fillet of the turn radius of the pursuit push, the pursue force times
````

Before: `std::vector<kinetra::Vec2> smoothed(std::vector<kinetra::Vec2> planned);`

## Line 173

````cpp
/// the difficulty's movement multiplier, at the speed it settles at. Counts the smoothing's
````

Before: `std::vector<kinetra::Vec2> smoothed(std::vector<kinetra::Vec2> planned);`

## Line 174

````cpp
/// fallbacks in the simulation. With smoothing off, `planned` unchanged.
````

Before: `std::vector<kinetra::Vec2> smoothed(std::vector<kinetra::Vec2> planned);`

## Line 177

````cpp
/// Whether the current AI state is `State`.
````

Before: `template <class State> bool is() const { return states_.template is<State>(); }`

## Line 179

````cpp
/// Leaves the current AI state and enters a new `Next`, from the next update on: the data
````

Before: `template <class Next> void enter() { states_.template change<Next>(*this); }`

## Line 180

````cpp
/// of a visit starts afresh, and a state's Memory is the one its last visit left. A
````

Before: `template <class Next> void enter() { states_.template change<Next>(*this); }`

## Line 181

````cpp
/// state's decision may call it for its own enemy; the decision then runs to its end.
````

Before: `template <class Next> void enter() { states_.template change<Next>(*this); }`

## Line 183

````cpp
/// The label, the color and the force of the current AI state.
````

Before: `const EnemyStateTraits &state_traits() const {`

## Line 187

````cpp
/// The state machine itself: the current state through visit() and get_if(), and the
````

Before: `EnemyStates &states() { return states_; }`

## Line 188

````cpp
/// memory a state keeps between visits through memory(). Never move it during a visit.
````

Before: `EnemyStates &states() { return states_; }`

## Line 191

````cpp
/// Whether no wall lies on the segment to the player.
````

Before: `bool is_in_line_of_sight();`

## Line 193

````cpp
/// The bow: arrows fired since the last reload and the cooldown.
````

Before: `Weapon &weapon() { return weapon_; }`

## Line 196

````cpp
/// The larger axis distance to the player, in legacy pixels.
````

Before: `float distance() const;`

## Line 199

````cpp
/// Starts a cooldown of max_cooldown_ times the difficulty's fire interval multiplier.
````

Before: `void reset_cooldown();`

## Line 201

````cpp
/// Prepares a spawn: full hits, a new fear and wander heading, wander state, full
````

Before: `void reset();`

## Line 202

````cpp
/// ammunition, no route and no pursuit goal; activates the enemy.
````

Before: `void reset();`

## Line 205

````cpp
// namespace dotio
````
