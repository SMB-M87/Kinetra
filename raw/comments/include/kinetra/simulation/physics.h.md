# Comments of include/kinetra/simulation/physics.h

Raw material, not published: the comments removed from `include/kinetra/simulation/physics.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 20

````cpp
/// Collision geometry of a Body: Body::radius, Body::half_extents or Body::vertices.
````

Before: `enum class Shape { circle, box, polygon };`

## Line 22

````cpp
/// How a Body responds to integration and contacts.
````

Before: `enum class Motion { fixed, controlled, dynamic };`

## Line 23

````cpp
///
````

Before: `enum class Motion { fixed, controlled, dynamic };`

## Line 24

````cpp
/// `fixed` never moves and has infinite mass. `controlled` integrates and is pushed apart
````

Before: `enum class Motion { fixed, controlled, dynamic };`

## Line 25

````cpp
/// by contacts, but receives no collision torque or restitution, so the caller keeps
````

Before: `enum class Motion { fixed, controlled, dynamic };`

## Line 26

````cpp
/// control of its velocity. `dynamic` receives linear and angular impulses.
````

Before: `enum class Motion { fixed, controlled, dynamic };`

## Line 29

````cpp
/// Rigid body state, in world units, seconds and radians; positive angles rotate
````

Before: `struct Body {`

## Line 30

````cpp
/// counterclockwise.
````

Before: `struct Body {`

## Line 31

````cpp
///
````

Before: `struct Body {`

## Line 32

````cpp
/// A value type: World stores copies, and the free functions below take bodies by reference
````

Before: `struct Body {`

## Line 33

````cpp
/// without keeping them. validate() states the accepted ranges; the functions below validate
````

Before: `struct Body {`

## Line 34

````cpp
/// their bodies and throw std::invalid_argument, except local_extents(), bounding_radius(),
````

Before: `struct Body {`

## Line 35

````cpp
/// bounds(), swept_box_overlaps() and swept_path_overlaps().
````

Before: `struct Body {`

## Line 37

````cpp
/// Which geometry field applies.
````

Before: `Shape shape{Shape::circle};`

## Line 39

````cpp
/// Response to integration and contacts.
````

Before: `Motion motion{Motion::dynamic};`

## Line 41

````cpp
/// Center of mass in world units, linear velocity in units per second, and acceleration
````

Before: `Vec2 position{}, velocity{}, acceleration{};`

## Line 42

````cpp
/// in units per second squared. Acceleration persists until the caller changes it.
````

Before: `Vec2 position{}, velocity{}, acceleration{};`

## Line 44

````cpp
/// Half width and half height of a box, before rotation. Ignored for other shapes, but
````

Before: `Vec2 half_extents{0.5f, 0.5f};`

## Line 45

````cpp
/// must still be positive.
````

Before: `Vec2 half_extents{0.5f, 0.5f};`

## Line 47

````cpp
/// `radius`: circle radius in world units; ignored but positive for other shapes.
````

Before: `float radius{0.5f}, angle{}, angular_velocity{};`

## Line 48

````cpp
/// `angle`: orientation in radians. `angular_velocity`: radians per second.
````

Before: `float radius{0.5f}, angle{}, angular_velocity{};`

## Line 50

````cpp
/// `mass`: positive. `restitution` (bounciness) and `friction`: both in [0, 1].
````

Before: `float mass{1}, restitution{0.4f}, friction{0.3f};`

## Line 52

````cpp
/// Polygon outline: 3 to 32 strictly convex vertices in counterclockwise order, relative
````

Before: `std::vector<Vec2> vertices;`

## Line 53

````cpp
/// to the center of mass. Used only when `shape` is Shape::polygon.
````

Before: `std::vector<Vec2> vertices;`

## Line 57

````cpp
/// Writes every field of `body` to `out` (state_text.h).
````

Before: `void store_state(StateWriter &out, const Body &body);`

## Line 59

````cpp
/// Reads what store_state() wrote into `body`. Throws std::runtime_error for text it did not
````

Before: `void restore_state(StateReader &in, Body &body);`

## Line 60

````cpp
/// write; the body is not validated, as a Body is not.
````

Before: `void restore_state(StateReader &in, Body &body);`

## Line 63

````cpp
/// Result of a contact test between two bodies, in world coordinates.
````

Before: `struct Contact {`

## Line 65

````cpp
/// Unit normal from the first body toward the second; correction moves them apart.
````

Before: `Vec2 normal;`

## Line 67

````cpp
/// Representative contact point.
````

Before: `Vec2 point;`

## Line 69

````cpp
/// Overlap depth along `normal`; zero for touching shapes.
````

Before: `float penetration;`

## Line 73

````cpp
/// Conservative half extents of the body in its local (unrotated) frame.
````

Before: `Vec2 local_extents(const Body &body);`

## Line 74

````cpp
/// Does not validate the body.
````

Before: `Vec2 local_extents(const Body &body);`

## Line 76

````cpp
/// Radius of a circle around the center that encloses the whole shape.
````

Before: `float bounding_radius(const Body &body);`

## Line 77

````cpp
/// Does not validate the body.
````

Before: `float bounding_radius(const Body &body);`

## Line 79

````cpp
/// Radius of the largest circle around the center that stays inside the shape: the radius of
````

Before: `float inner_radius(const Body &body);`

## Line 80

````cpp
/// a circle, the smaller half extent of a box, and for a polygon its least distance from the
````

Before: `float inner_radius(const Body &body);`

## Line 81

````cpp
/// local origin to an edge's line, `cross(a, b) / length(b - a)` over each edge from `a` to
````

Before: `float inner_radius(const Body &body);`

## Line 82

````cpp
/// `b`, which for the convex counterclockwise outline that validate() accepts is the distance
````

Before: `float inner_radius(const Body &body);`

## Line 83

````cpp
/// to the nearest edge. World::step bounds its resting tolerance with it. Does not validate the
````

Before: `float inner_radius(const Body &body);`

## Line 84

````cpp
/// body; a polygon without vertices gives the largest float.
````

Before: `float inner_radius(const Body &body);`

## Line 86

````cpp
/// Regular centered convex polygon with 3..32 vertices on a circle of `radius` world units.
````

Before: `Body regular_polygon(int sides, float radius);`

## Line 87

````cpp
/// Throws std::invalid_argument for other side counts, a radius below 0.0001 or degenerate
````

Before: `Body regular_polygon(int sides, float radius);`

## Line 88

````cpp
/// geometry. The other Body fields keep their defaults.
````

Before: `Body regular_polygon(int sides, float radius);`

## Line 90

````cpp
/// World-space axis-aligned bounds of the body at its current position and angle.
````

Before: `Aabb bounds(const Body &body);`

## Line 91

````cpp
/// Does not validate the body.
````

Before: `Aabb bounds(const Body &body);`

## Line 93

````cpp
/// Tolerances and thresholds of contacts in world units, which World::step(), collide(),
````

Before: `struct ContactSettings {`

## Line 94

````cpp
/// resolve_contact(), sweep_circle(), sweep_translation() and collide_grid() take. The defaults
````

Before: `struct ContactSettings {`

## Line 95

````cpp
/// suit bodies of about a unit. A caller that scales a scene by a power of two scales every
````

Before: `struct ContactSettings {`

## Line 96

````cpp
/// field with it, and then gets every result scaled bit for bit
````

Before: `struct ContactSettings {`

## Line 97

````cpp
/// (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling"). validate(const
````

Before: `struct ContactSettings {`

## Line 98

````cpp
/// ContactSettings &) states the accepted values.
````

Before: `struct ContactSettings {`

## Line 100

````cpp
/// Penetration in world units that a correction leaves: resolve_contact(), collide_grid()
````

Before: `float penetration_slop{0.001f};`

## Line 101

````cpp
/// and World::step()'s correction passes push a pair apart only by the depth beyond it, and
````

Before: `float penetration_slop{0.001f};`

## Line 102

````cpp
/// World::step()'s swept events leave a pair that touches and closes by at most it over the
````

Before: `float penetration_slop{0.001f};`

## Line 103

````cpp
/// remaining time to the correction passes (by at most a hundredth of the thinner body's
````

Before: `float penetration_slop{0.001f};`

## Line 104

````cpp
/// inner_radius() where that is smaller).
````

Before: `float penetration_slop{0.001f};`

## Line 106

````cpp
/// Closing speed in world units per second below which a pair does not bounce: only a pair
````

Before: `float bounce_speed{0.5f};`

## Line 107

````cpp
/// closing at this speed or faster takes its restitution.
````

Before: `float bounce_speed{0.5f};`

## Line 109

````cpp
/// Distance in world units at or below which two centers count as coincident: collide()
````

Before: `float coincident_distance{0.000001f};`

## Line 110

````cpp
/// between two circles, or a circle and a box, then takes a fixed normal instead of the
````

Before: `float coincident_distance{0.000001f};`

## Line 111

````cpp
/// direction between them. A rounding guard: with ToleranceMode::relative it is 8 float
````

Before: `float coincident_distance{0.000001f};`

## Line 112

````cpp
/// epsilons times the largest coordinate of both centers and bounding_radius() of the pair.
````

Before: `float coincident_distance{0.000001f};`

## Line 114

````cpp
/// Depth in world units within which a clipped point of a box or polygon contact counts as
````

Before: `float clip_depth{0.00001f};`

## Line 115

````cpp
/// touching: collide() and sweep_translation() average those points into the contact point.
````

Before: `float clip_depth{0.00001f};`

## Line 116

````cpp
/// A rounding guard: with ToleranceMode::relative it is 64 float epsilons times the
````

Before: `float clip_depth{0.00001f};`

## Line 117

````cpp
/// magnitude that `coincident_distance` takes.
````

Before: `float clip_depth{0.00001f};`

## Line 119

````cpp
/// Length in world units below which sweep_translation()'s tolerance for rebuilding a convex
````

Before: `float sweep_length_floor{1};`

## Line 120

````cpp
/// contact does not shrink: it is 32 float epsilons times the largest of this, both bodies'
````

Before: `float sweep_length_floor{1};`

## Line 121

````cpp
/// bounding_radius() and the coordinates of both positions at impact. With
````

Before: `float sweep_length_floor{1};`

## Line 122

````cpp
/// ToleranceMode::relative the floor is zero.
````

Before: `float sweep_length_floor{1};`

## Line 124

````cpp
/// Speed in world units per second below which World::step()'s closing tolerance does not
````

Before: `float closing_speed_floor{1};`

## Line 125

````cpp
/// shrink: a swept event counts only where the pair closes faster than 8 float epsilons
````

Before: `float closing_speed_floor{1};`

## Line 126

````cpp
/// times the largest of this and both contact-point speeds. With ToleranceMode::relative the
````

Before: `float closing_speed_floor{1};`

## Line 127

````cpp
/// floor is zero.
````

Before: `float closing_speed_floor{1};`

## Line 129

````cpp
/// How the four rounding guards above are sized: from their fields, the default, or
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 130

````cpp
/// relative to the pair's magnitudes, which ignores the fields. `penetration_slop` and
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 131

````cpp
/// `bounce_speed` are model thresholds and count in both modes.
````

Before: `ToleranceMode tolerances{ToleranceMode::absolute};`

## Line 135

````cpp
/// Throws std::invalid_argument unless every length and speed of `settings` is finite and
````

Before: `void validate(const ContactSettings &settings);`

## Line 136

````cpp
/// nonnegative and its ToleranceMode a known value.
````

Before: `void validate(const ContactSettings &settings);`

## Line 139

````cpp
/// Detects circle, oriented box and convex polygon contact, including touching shapes, with the
````

Before: `std::optional<Contact> collide(const Body &a, const Body &b, const ContactSettings &settings = {});`

## Line 140

````cpp
/// tolerances of `settings`. Returns std::nullopt when the shapes are apart. Validates both
````

Before: `std::optional<Contact> collide(const Body &a, const Body &b, const ContactSettings &settings = {});`

## Line 141

````cpp
/// bodies and the settings.
````

Before: `std::optional<Contact> collide(const Body &a, const Body &b, const ContactSettings &settings = {});`

## Line 143

````cpp
/// Resolves an existing contact using the same impulses and correction as World::step with the
````

Before: `void resolve_contact(Body &a, Body &b, const Contact &contact, const ContactSettings &settings = {});`

## Line 144

````cpp
/// same `settings`. Throws std::invalid_argument for invalid bodies or settings, a non-unit
````

Before: `void resolve_contact(Body &a, Body &b, const Contact &contact, const ContactSettings &settings = {});`

## Line 145

````cpp
/// normal or a negative or nonfinite penetration.
````

Before: `void resolve_contact(Body &a, Body &b, const Contact &contact, const ContactSettings &settings = {});`

## Line 147

````cpp
/// Applies a world-space impulse at a world-space point. Dynamic bodies also gain angular
````

Before: `void apply_body_impulse(Body &body, Vec2 impulse, Vec2 point);`

## Line 148

````cpp
/// momentum; fixed bodies do not move. Throws std::invalid_argument for nonfinite input.
````

Before: `void apply_body_impulse(Body &body, Vec2 impulse, Vec2 point);`

## Line 150

````cpp
/// Semi-implicit Euler integration over `seconds`: acceleration updates velocity, then
````

Before: `void integrate(Body &body, float seconds, float damping = 0);`

## Line 151

````cpp
/// velocity updates position and angle. `damping` is a nonnegative linear drag rate per
````

Before: `void integrate(Body &body, float seconds, float damping = 0);`

## Line 152

````cpp
/// second. Fixed bodies are left unchanged. Throws std::invalid_argument for negative or
````

Before: `void integrate(Body &body, float seconds, float damping = 0);`

## Line 153

````cpp
/// nonfinite time or damping.
````

Before: `void integrate(Body &body, float seconds, float damping = 0);`

## Line 155

````cpp
/// The substeps World::step() splits each step into: each integrates the forces over its share
````

Before: `inline constexpr int world_step_substeps = 2;`

## Line 156

````cpp
/// of the step and then moves the bodies along their new velocities (semi-implicit Euler).
````

Before: `inline constexpr int world_step_substeps = 2;`

## Line 158

````cpp
/// The position World::step() gives a body over `seconds` while it meets nothing, sleeps not and
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 159

````cpp
/// keeps its `acceleration` (gravity included), bit for bit: each substep of n =
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 160

````cpp
/// world_step_substeps adds `acceleration × seconds / n` to the velocity and then the velocity
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 161

````cpp
/// times `seconds / n` to the position. It moves the body by `velocity × seconds +
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 162

````cpp
/// acceleration × seconds² × (n + 1) / (2 n)`, ¾ of the velocity change for two, up to rounding.
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 163

````cpp
/// AvoidanceGuarantee::hard computes with it under StepDisplacement::world_step. Units as
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 164

````cpp
/// integrate_velocity() takes them; throws std::invalid_argument for a `seconds` that is negative
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 165

````cpp
/// or not finite.
````

Before: `Vec2 world_step_position(Vec2 position, Vec2 velocity, Vec2 acceleration, float seconds);`

## Line 167

````cpp
/// The velocity half of semi-implicit (symplectic) Euler, Kinetra's one integration scheme:
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 168

````cpp
/// `velocity + acceleration × dt`, capped at `speed_limit` by limited(). The position half is
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 169

````cpp
/// advance(position, new velocity × dt, carry), which reads the velocity this returns, so a
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 170

````cpp
/// caller that integrates by itself runs both halves in that order, as integrate() and
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 171

````cpp
/// World::step() do. A caller whose time unit is its update passes `dt = 1`, and the result is
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 172

````cpp
/// then `limited(velocity + acceleration, speed_limit)` bit for bit. The scheme is first order:
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 173

````cpp
/// a trajectory integrated at `dt`, `dt/2` and `dt/4` differs between successive halvings by
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 174

````cpp
/// about half as much each time (tests/convergence_tests.cpp).
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 175

````cpp
///
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 176

````cpp
/// Units are the caller's: velocity per time unit, acceleration per squared time unit, `dt`
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 177

````cpp
/// in the time unit. The default `speed_limit` caps nothing. Nonfinite velocity or
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 178

````cpp
/// acceleration propagates as IEEE arithmetic does. Throws std::invalid_argument for a `dt`
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 179

````cpp
/// that is negative or not finite, or a `speed_limit` that is negative or NaN.
````

Before: `Vec2 integrate_velocity(Vec2 velocity, Vec2 acceleration, float dt,`

## Line 182

````cpp
/// Earliest fraction in [0, 1] at which the segment from `start` to `end` touches the
````

Before: `std::optional<float> segment_circle(Vec2 start, Vec2 end, Vec2 center, float radius);`

## Line 183

````cpp
/// circle; zero when `start` is inside or on it, std::nullopt on a miss. Throws
````

Before: `std::optional<float> segment_circle(Vec2 start, Vec2 end, Vec2 center, float radius);`

## Line 184

````cpp
/// std::invalid_argument for nonfinite input or a negative radius.
````

Before: `std::optional<float> segment_circle(Vec2 start, Vec2 end, Vec2 center, float radius);`

## Line 186

````cpp
/// Result of a sweep query.
````

Before: `struct SweepContact {`

## Line 188

````cpp
/// Earliest hit along the swept center segment, in [0, 1].
````

Before: `float fraction;`

## Line 190

````cpp
/// Contact at that fraction; the normal points from the moving body toward the obstacle.
````

Before: `Contact contact;`

## Line 193

````cpp
/// Sweeps a circle from its current position to `end` against an obstacle's current pose.
````

Before: `std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,`

## Line 194

````cpp
/// Includes initial overlap or touch (fraction zero); ignores obstacle velocity and
````

Before: `std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,`

## Line 195

````cpp
/// acceleration; `settings` are collide()'s at the start. Throws std::invalid_argument for a
````

Before: `std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,`

## Line 196

````cpp
/// noncircle mover, invalid bodies or settings or a nonfinite endpoint.
````

Before: `std::optional<SweepContact> sweep_circle(const Body &circle, Vec2 end, const Body &obstacle,`

## Line 199

````cpp
/// Bounds of an axis-aligned box with half extents `extent` swept from `from` to `to`.
````

Before: `Aabb swept_box_bounds(Vec2 from, Vec2 to, Vec2 extent);`

## Line 202

````cpp
/// Whether an axis-aligned box swept from `from` to `to` overlaps the interior of
````

Before: `bool swept_box_overlaps(Vec2 from, Vec2 to, Vec2 extent, const Body &other);`

## Line 203

````cpp
/// another axis-aligned box. Only the other's position and half extents are used.
````

Before: `bool swept_box_overlaps(Vec2 from, Vec2 to, Vec2 extent, const Body &other);`

## Line 204

````cpp
/// Supply finite positions and positive finite half extents. This function does not
````

Before: `bool swept_box_overlaps(Vec2 from, Vec2 to, Vec2 extent, const Body &other);`

## Line 205

````cpp
/// validate its inputs. Touching is clear. Equal endpoints test static overlap.
````

Before: `bool swept_box_overlaps(Vec2 from, Vec2 to, Vec2 extent, const Body &other);`

## Line 208

````cpp
/// Whether an axis-aligned box with half extents `extent`, swept from `from` through each point
````

Before: `bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);`

## Line 209

````cpp
/// of `path` in turn, overlaps the interior of another axis-aligned box: swept_box_overlaps()
````

Before: `bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);`

## Line 210

````cpp
/// over each leg, the first from `from` to `path[0]`, true at the first leg that overlaps. False
````

Before: `bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);`

## Line 211

````cpp
/// for an empty path. Each leg is tested on its own, so the bounds of the whole path may cover
````

Before: `bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);`

## Line 212

````cpp
/// the other box while no leg does. Like swept_box_overlaps(), it reads only the other's
````

Before: `bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);`

## Line 213

````cpp
/// position and half extents, counts touching as clear and does not validate its inputs.
````

Before: `bool swept_path_overlaps(Vec2 from, std::span<const Vec2> path, Vec2 extent, const Body &other);`

## Line 216

````cpp
/// A box Body covering `area`: Shape::box at `area.center()` with `area.half_extents()`, which
````

Before: `Body box_body(Aabb area);`

## Line 217

````cpp
/// swept_box_overlaps() and the other functions that read a box take as that area. The other
````

Before: `Body box_body(Aabb area);`

## Line 218

````cpp
/// fields keep their defaults, so it is a dynamic, unrotated, motionless box. Does not
````

Before: `Body box_body(Aabb area);`

## Line 219

````cpp
/// validate: an area narrower or lower than 0.0002 world units, twice the least half extent
````

Before: `Body box_body(Aabb area);`

## Line 220

````cpp
/// that validate() accepts, gives a body validate() rejects, and an inverted area gives
````

Before: `Body box_body(Aabb area);`

## Line 221

````cpp
/// negative half extents.
````

Before: `Body box_body(Aabb area);`

## Line 223

````cpp
/// A box Body at `position` with `half_extents` and `motion`: Shape::box, unrotated, the other
````

Before: `Body box_body(Vec2 position, Vec2 half_extents, Motion motion);`

## Line 224

````cpp
/// fields at their defaults. A wall is `box_body(position, half_extents, Motion::fixed)`. Throws
````

Before: `Body box_body(Vec2 position, Vec2 half_extents, Motion motion);`

## Line 225

````cpp
/// what validate() throws, so half extents below 0.0001 world units or a nonfinite value throw.
````

Before: `Body box_body(Vec2 position, Vec2 half_extents, Motion motion);`

## Line 227

````cpp
/// A circle Body at `position` with `radius` and `motion`: Shape::circle, the other fields at
````

Before: `Body circle_body(Vec2 position, float radius, Motion motion);`

## Line 228

````cpp
/// their defaults. A pillar is `circle_body(position, radius, Motion::fixed)`. Throws what
````

Before: `Body circle_body(Vec2 position, float radius, Motion motion);`

## Line 229

````cpp
/// validate() throws, so a radius below 0.0001 world units or a nonfinite value throws.
````

Before: `Body circle_body(Vec2 position, float radius, Motion motion);`

## Line 232

````cpp
/// When clear_box_move() and box_pair_time_of_impact() count a box as having left an axis on
````

Before: `enum class FlushExit {`

## Line 233

````cpp
/// which it starts a hair inside touching, no deeper than `flush`: the axis on which they treat
````

Before: `enum class FlushExit {`

## Line 234

````cpp
/// the boxes as flush.
````

Before: `enum class FlushExit {`

## Line 236

````cpp
/// As soon as the move turns away from the obstacle on that axis, by however little. The
````

Before: `moving_away,`

## Line 237

````cpp
/// default, and the behavior from before the setting existed. A box a hair inside on one axis
````

Before: `moving_away,`

## Line 238

````cpp
/// that moves away from it by less than its depth then is not cut on the other axis, and can
````

Before: `moving_away,`

## Line 239

````cpp
/// end overlapping the obstacle on both.
````

Before: `moving_away,`

## Line 241

````cpp
/// Once the move takes the box out to touching on that axis, at the share of the move where it
````

Before: `at_touch,`

## Line 242

````cpp
/// does; until then the boxes count as overlapping on it, and the other axis is cut where it
````

Before: `at_touch,`

## Line 243

````cpp
/// enters its region. Where a box at the edge of its region on both axes approaches on both,
````

Before: `at_touch,`

## Line 244

````cpp
/// a tie, the axis it is not flush on is cut, not y, and a box flush on both comes no closer
````

Before: `at_touch,`

## Line 245

````cpp
/// on either. From a start that is neither inside the region on both axes nor overlapping
````

Before: `at_touch,`

## Line 246

````cpp
/// deeper than `flush` on one, the box then never overlaps the obstacle on both axes deeper
````

Before: `at_touch,`

## Line 247

````cpp
/// than `flush` on one of them during the move.
````

Before: `at_touch,`

## Line 251

````cpp
/// The part of `move` that an axis-aligned box can travel without coming closer than `gap` to
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 252

````cpp
/// an axis-aligned obstacle, sliding along the obstacle where it would.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 253

````cpp
///
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 254

````cpp
/// `offset` is the box's center minus the obstacle's and `extent` the sum of both half
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 255

````cpp
/// extents, in world units, so the boxes touch where `|offset.x| = extent.x` with
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 256

````cpp
/// `|offset.y| <= extent.y`, or with the axes swapped; the result is therefore the same
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 257

````cpp
/// wherever the pair stands. On each axis the box may come no closer than `extent + gap`, or,
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 258

````cpp
/// where it already is closer than that but no deeper than `flush` inside touching, no closer
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 259

````cpp
/// than it is: rounding that left a box flush against the obstacle, or a hair inside, does not
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 260

````cpp
/// stop it sliding along. `flush` is a tolerance for that rounding, near the rounding of a
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 261

````cpp
/// position in the caller's world; `gap` is zero or more.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 262

````cpp
///
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 263

````cpp
/// - A move that never enters that region, touching its edge at most, or that only leaves it,
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 264

````cpp
///   is returned unchanged.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 265

````cpp
/// - A move that enters the region keeps the component of the axis on which it enters first,
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 266

````cpp
///   and the component of the axis on which it enters last is cut to the point of entry: the
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 267

````cpp
///   box stops at the region's edge on that axis and slides along the other. On a tie, as at a corner
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 268

````cpp
///   met exactly, the y component is cut.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 269

````cpp
/// - A box already inside the region on both axes, more than `flush` deep on each, as after a
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 270

````cpp
///   contact, keeps its move but for the component that approaches the obstacle on the axis
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 271

````cpp
///   it overlaps least, which becomes zero; on a tie that axis is x.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 272

````cpp
///
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 273

````cpp
/// `flush_exit` says when a move leaves an axis on which the box starts within `flush` inside
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 274

````cpp
/// touching: with FlushExit::moving_away, the default, as soon as it moves away on it; with
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 275

````cpp
/// FlushExit::at_touch only once it is out to touching there, so that a box a hair inside on one
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 276

````cpp
/// axis cannot move into the obstacle on the other.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 277

````cpp
///
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 278

````cpp
/// Each component of the result is the move's own or a share of it in [0, 1], so the result
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 279

````cpp
/// never turns the box. Throws std::invalid_argument for a nonfinite argument, for a
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 280

````cpp
/// negative component of `extent`, `gap` or `flush`, and for an unknown FlushExit.
````

Before: `Vec2 clear_box_move(Vec2 offset, Vec2 move, Vec2 extent, float gap, float flush,`

## Line 283

````cpp
/// clear_box_move() for a box centered on `center` and an obstacle centered on `obstacle`, with
````

Before: `Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,`

## Line 284

````cpp
/// `flush` a rounding guard derived from them (ToleranceMode::relative): 2 float epsilons times
````

Before: `Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,`

## Line 285

````cpp
/// the largest coordinate of both centers and component of `extent`, the rounding of the offset
````

Before: `Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,`

## Line 286

````cpp
/// between two positions that large. The same as the other with `offset = center - obstacle`
````

Before: `Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,`

## Line 287

````cpp
/// and that `flush`, so it scales with a scene by a power of two bit for bit without a caller's
````

Before: `Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,`

## Line 288

````cpp
/// tolerance. Throws what the other throws.
````

Before: `Vec2 clear_box_move(Vec2 center, Vec2 obstacle, Vec2 move, Vec2 extent, float gap,`

## Line 292

````cpp
/// The moves of two boxes over one step, as box_pair_time_of_impact() returns them, in world
````

Before: `struct BoxPairMoves {`

## Line 293

````cpp
/// units.
````

Before: `struct BoxPairMoves {`

## Line 295

````cpp
/// The first box's move.
````

Before: `Vec2 a;`

## Line 297

````cpp
/// The second box's move.
````

Before: `Vec2 b;`

## Line 299

````cpp
/// Both moves equal, component by component.
````

Before: `bool operator==(const BoxPairMoves &) const = default;`

## Line 302

````cpp
/// The moves of two axis-aligned boxes that both move over the same step, cut at their time of
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 303

````cpp
/// impact so that they come no closer than `gap`, each sliding along the other where it would.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 304

````cpp
///
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 305

````cpp
/// It is clear_box_move() on the pair's relative move `move_a - move_b`, with the cut shared by
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 306

````cpp
/// both boxes: where that cuts the relative move's component on one axis to a share `t` of it,
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 307

````cpp
/// both boxes' components on that axis become `t` times their own, so the pair stops at the
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 308

````cpp
/// region's edge on that axis at the time of impact `t`, and both keep their components on the
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 309

````cpp
/// other axis, the one they slide along. Only the component that causes the contact is cut; a cut
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 310

````cpp
/// of the whole move would stop a box that slides along the other's face. `offset` is the first
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 311

````cpp
/// box's center minus the second's and `extent` both half extents summed; `gap` and `flush` and
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 312

````cpp
/// the region they make are clear_box_move()'s, in world units, and so is `flush_exit`, which says
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 313

````cpp
/// when the relative move leaves an axis on which the pair starts flush. A pair that starts inside the
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 314

````cpp
/// region on both axes, as after a contact, stops approaching on the axis it overlaps least: both
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 315

````cpp
/// components on that axis become zero where the relative move approaches, otherwise nothing is
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 316

````cpp
/// cut.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 317

````cpp
///
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 318

````cpp
/// - **No overlap.** From a start outside the region on one axis at least, the relative move of
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 319

````cpp
///   the result does not enter the region, touching its edge at most: the boxes neither overlap
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 320

````cpp
///   nor come closer than `gap` during the step, up to the rounding of the offset.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 321

````cpp
/// - **Sliding.** At most one axis is cut, but for a pair flush on both axes under
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 322

````cpp
///   FlushExit::at_touch, which stops on both. Boxes moving along each other's face, or only apart,
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 323

````cpp
///   keep their moves bit for bit.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 324

````cpp
/// - **A fixed point.** Passing the result back in returns it bit for bit, so a caller that cuts
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 325

````cpp
///   many pairs in rounds, each round on the last round's moves, stops when no pair changes. For
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 326

````cpp
///   that `t` is lowered while the rounded cut components would still enter the region, by a
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 327

````cpp
///   unit in the last place and then by twice the last step, down to 0 at most, which is always
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 328

````cpp
///   clear.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 329

````cpp
/// - **Order-free.** Swapping the boxes, with `-offset` and the moves swapped, swaps the result
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 330

````cpp
///   bit for bit.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 331

````cpp
/// - **Scale.** Scaling every length by a power of two scales the result by it bit for bit.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 332

````cpp
/// - With `move_b` zero the second box is a fixed obstacle, and `a` is clear_box_move()'s result
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 333

````cpp
///   for `move_a` unless rounding lowered `t`.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 334

````cpp
///
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 335

````cpp
/// Each component of each result is that box's own or a share of it in [0, 1], the same share for
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 336

````cpp
/// both boxes, so the result never turns a box; a caller that combines several pairs per box takes
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 337

````cpp
/// the smaller share per axis. Throws std::invalid_argument for a nonfinite argument, for a
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 338

````cpp
/// negative component of `extent`, `gap` or `flush`, and for an unknown FlushExit.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 offset, Vec2 move_a, Vec2 move_b, Vec2 extent, float gap,`

## Line 341

````cpp
/// box_pair_time_of_impact() for boxes centered on `center_a` and `center_b`, with `flush` the
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,`

## Line 342

````cpp
/// rounding guard clear_box_move()'s overload on two centers derives from them and `extent`, so it
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,`

## Line 343

````cpp
/// scales with a scene by a power of two bit for bit without a caller's tolerance. The same as the
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,`

## Line 344

````cpp
/// other with `offset = center_a - center_b` and that `flush`; throws what the other throws.
````

Before: `BoxPairMoves box_pair_time_of_impact(Vec2 center_a, Vec2 center_b, Vec2 move_a, Vec2 move_b, Vec2 extent,`

## Line 348

````cpp
/// Sweeps any supported convex body to `end`, holding both orientations fixed.
````

Before: `std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);`

## Line 349

````cpp
/// Obstacle motion and both angular velocities are ignored; initial contact is included.
````

Before: `std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);`

## Line 350

````cpp
/// Polygon contact reconstruction uses a scale-dependent floating-point tolerance, bounded
````

Before: `std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);`

## Line 351

````cpp
/// below by ContactSettings::sweep_length_floor; throws std::runtime_error if a swept contact
````

Before: `std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);`

## Line 352

````cpp
/// cannot be reconstructed numerically, and std::invalid_argument for invalid bodies.
````

Before: `std::optional<SweepContact> sweep_translation(const Body &body, Vec2 end, const Body &obstacle);`

## Line 355

````cpp
/// sweep_translation() of one body with `settings`, which the overload below calls.
````

Before: `std::optional<SweepContact> sweep_translation_with(const Body &body, Vec2 end, const Body &obstacle,`

## Line 358

````cpp
// namespace detail
````

Before: `template <std::same_as<ContactSettings> Settings>`

## Line 359

````cpp
/// sweep_translation() of one body with the tolerances of `settings`; throws
````

Before: `template <std::same_as<ContactSettings> Settings>`

## Line 360

````cpp
/// std::invalid_argument for invalid settings too. A template only so that a braced endpoint of
````

Before: `template <std::same_as<ContactSettings> Settings>`

## Line 361

````cpp
/// the pair overload below, as in `sweep_translation(a, {2, 0}, b, {-2, 0})`, does not match it
````

Before: `template <std::same_as<ContactSettings> Settings>`

## Line 362

````cpp
/// as well: a braced list deduces no type, so it never becomes `Settings`.
````

Before: `template <std::same_as<ContactSettings> Settings>`

## Line 368

````cpp
/// Sweeps two translating bodies to their explicit endpoints with fixed orientations.
````

Before: `std::optional<SweepContact> sweep_translation(const Body &a, Vec2 end_a, const Body &b, Vec2 end_b,`

## Line 369

````cpp
/// The contact point is returned in world coordinates at the shared hit fraction.
````

Before: `std::optional<SweepContact> sweep_translation(const Body &a, Vec2 end_a, const Body &b, Vec2 end_b,`

## Line 370

````cpp
/// Motion modes do not override the endpoints.
````

Before: `std::optional<SweepContact> sweep_translation(const Body &a, Vec2 end_a, const Body &b, Vec2 end_b,`

## Line 373

````cpp
/// Throws std::invalid_argument unless the state is finite, mass and dimensions are at
````

Before: `void validate(const Body &body);`

## Line 374

````cpp
/// least 0.0001, restitution and friction lie in [0, 1], and a polygon has 3..32 strictly
````

Before: `void validate(const Body &body);`

## Line 375

````cpp
/// convex counterclockwise vertices centered on its area centroid.
````

Before: `void validate(const Body &body);`

## Line 377

````cpp
/// validate() with the convexity of a polygon decided by `predicates`: Predicates::filtered,
````

Before: `void validate(const Body &body, Predicates predicates);`

## Line 378

````cpp
/// as validate(const Body &) decides it, takes the sign of each corner's cross product in
````

Before: `void validate(const Body &body, Predicates predicates);`

## Line 379

````cpp
/// float, which rounding can flip for a vertex within an ulp of an edge's line; with
````

Before: `void validate(const Body &body, Predicates predicates);`

## Line 380

````cpp
/// Predicates::exact orient2d() decides it, so the accepted polygons are those exactly strictly
````

Before: `void validate(const Body &body, Predicates predicates);`

## Line 381

````cpp
/// convex for their float vertices, at every scale. Throws as validate() does, and for an
````

Before: `void validate(const Body &body, Predicates predicates);`

## Line 382

````cpp
/// unknown Predicates value.
````

Before: `void validate(const Body &body, Predicates predicates);`

## Line 385

````cpp
/// A Body that validate() accepted. The constructors make one; afterwards only an assignment
````

Before: `class ValidBody {`

## Line 386

````cpp
/// of another ValidBody and move_to(), which checks what it changes, change it, so a function that takes a
````

Before: `class ValidBody {`

## Line 387

````cpp
/// ValidBody need not validate it again: a caller that passes the same bodies to several functions, as
````

Before: `class ValidBody {`

## Line 388

````cpp
/// steering in a tick does, validates each once, and one whose bodies only move from step to step, as a stall
````

Before: `class ValidBody {`

## Line 389

````cpp
/// observation's do, checks only their motion. Copies stay valid; a move copies, so the source stays valid
````

Before: `class ValidBody {`

## Line 390

````cpp
/// too.
````

Before: `class ValidBody {`

## Line 393

````cpp
/// The default Body, which validate() accepts.
````

Before: `ValidBody() = default;`

## Line 395

````cpp
/// Throws as validate() does.
````

Before: `explicit ValidBody(Body body) : body_(std::move(body)) { validate(body_); }`

## Line 402

````cpp
/// Sets the body's position, velocity and acceleration, keeping its other fields. Of these
````

Before: `void move_to(Vec2 position, Vec2 velocity, Vec2 acceleration) {`

## Line 403

````cpp
/// three validate() asks only that they be finite, so that is all this checks: it throws
````

Before: `void move_to(Vec2 position, Vec2 velocity, Vec2 acceleration) {`

## Line 404

````cpp
/// std::invalid_argument for a nonfinite component and leaves the body unchanged then.
````

Before: `void move_to(Vec2 position, Vec2 velocity, Vec2 acceleration) {`

## Line 406

````cpp
// Inline and without a branch per component, as a caller moves every body every step.
````

Before: `constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;`

## Line 407

````cpp
// On the bits, so that it holds whatever floating-point flags a caller compiles with: a
````

Before: `constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;`

## Line 408

````cpp
// value is finite when its magnitude bits lie below those of infinity, so their
````

Before: `constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;`

## Line 409

````cpp
// difference has its top bit set, and the bitwise and of the differences has it exactly
````

Before: `constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;`

## Line 410

````cpp
// when every component is finite.
````

Before: `constexpr std::uint32_t magnitude = 0x7fffffffu, infinity = 0x7f800000u, top = 0x80000000u;`

## Line 424

````cpp
/// Throws the std::invalid_argument of move_to().
````

Before: `[[noreturn]] static void reject_motion();`

## Line 429

````cpp
/// Stable name of a body in a World, from World::insert() or World::handle().
````

Before: `struct BodyHandle {`

## Line 430

````cpp
///
````

Before: `struct BodyHandle {`

## Line 431

````cpp
/// A body's index, its position in World::bodies(), changes when World::remove() moves
````

Before: `struct BodyHandle {`

## Line 432

````cpp
/// another body into its place; its handle does not. A handle names its body until that body
````

Before: `struct BodyHandle {`

## Line 433

````cpp
/// is removed or the world cleared, and from then on names no body (World::contains() is
````

Before: `struct BodyHandle {`

## Line 434

````cpp
/// false), also once its slot holds a new body: the slot's next body gets the next
````

Before: `struct BodyHandle {`

## Line 435

````cpp
/// generation. A value type, equal when both fields are equal. The default handle, generation
````

Before: `struct BodyHandle {`

## Line 436

````cpp
/// 0, names no body in any world. A handle belongs to the World that gave it and to copies of
````

Before: `struct BodyHandle {`

## Line 437

````cpp
/// that world; another world reads its fields as its own and may hold a body under them.
````

Before: `struct BodyHandle {`

## Line 439

````cpp
/// The entry of the world's slot table that names the body.
````

Before: `std::uint32_t slot{};`

## Line 441

````cpp
/// Which body of the slot this is: its first body has generation 1, each later one the
````

Before: `std::uint32_t generation{};`

## Line 442

````cpp
/// next number.
````

Before: `std::uint32_t generation{};`

## Line 447

````cpp
/// Whether World::step() sweeps boxes and polygons that turn.
````

Before: `enum class RotationalSweep {`

## Line 449

````cpp
/// Translation sweeps only: a pair with a turning box or polygon is left to the discrete
````

Before: `off,`

## Line 450

````cpp
/// correction passes and can tunnel. The default, and the behavior from before the setting,
````

Before: `off,`

## Line 451

````cpp
/// bit for bit.
````

Before: `off,`

## Line 453

````cpp
/// A pair with a turning box or polygon is swept too, by time_of_impact() (geometry.h):
````

Before: `on,`

## Line 454

````cpp
/// conservative advancement over both bodies' linear and angular velocities, which never
````

Before: `on,`

## Line 455

````cpp
/// reports a contact late, so a thin box turning fast does not pass through a wall. Pairs
````

Before: `on,`

## Line 456

````cpp
/// without a turning box or polygon keep their translation sweep, bit for bit as with `off`.
````

Before: `on,`

## Line 460

````cpp
/// Impulse simulation with a spatial broad phase. Acceleration persists until changed by the
````

Before: `class World {`

## Line 461

````cpp
/// caller. step() accepts (0, 0.1] seconds; use a fixed timestep. Continuous sweeps cover
````

Before: `class World {`

## Line 462

````cpp
/// circles and nonrotating convex pairs, including moving/moving contacts.
````

Before: `class World {`

## Line 463

````cpp
/// Pairs containing rotating boxes/polygons remain discrete unless `rotational_sweep` is
````

Before: `class World {`

## Line 464

````cpp
/// RotationalSweep::on. Each substep has
````

Before: `class World {`

## Line 465

````cpp
/// 8 * max(1, moving body count) swept event iterations; exhausting the budget
````

Before: `class World {`

## Line 466

````cpp
/// discards remaining travel for all bodies, retaining velocities. Inspect
````

Before: `class World {`

## Line 467

````cpp
/// sweep_budget_exhausted() to detect this conservative fallback.
````

Before: `class World {`

## Line 468

````cpp
///
````

Before: `class World {`

## Line 469

````cpp
/// **Indices, handles and order.** The world keeps its bodies in one sequence, bodies(),
````

Before: `class World {`

## Line 470

````cpp
/// which step() visits in order: ties between equal-time contacts and the order of the
````

Before: `class World {`

## Line 471

````cpp
/// correction passes follow it. A body has an index, its position in that sequence, and a
````

Before: `class World {`

## Line 472

````cpp
/// BodyHandle. add() and insert() append a body at the end. remove() takes a body out by
````

Before: `class World {`

## Line 473

````cpp
/// swap-remove: the last body moves into the removed body's index, keeping its handle, and
````

Before: `class World {`

## Line 474

````cpp
/// the sequence shortens by one; every other body keeps its index. So a removal changes the
````

Before: `class World {`

## Line 475

````cpp
/// order of the bodies that remain, and with it the results of later steps, as adding them
````

Before: `class World {`

## Line 476

````cpp
/// in that order would. clear() removes every body. Without remove() an index is stable until
````

Before: `class World {`

## Line 477

````cpp
/// clear(), as handles are; with it, hold a handle and look the index up when needed.
````

Before: `class World {`

## Line 478

````cpp
///
````

Before: `class World {`

## Line 479

````cpp
/// **Determinism.** The sequence, the handles and so the results of step() follow only from
````

Before: `class World {`

## Line 480

````cpp
/// the bodies passed and the order of the calls of add(), insert(), remove() and clear(): a
````

Before: `class World {`

## Line 481

````cpp
/// freed slot goes to the next added body, the most recently freed first, with its next
````

Before: `class World {`

## Line 482

````cpp
/// generation. A copy of a world copies its slots, so a handle names the same body in both.
````

Before: `class World {`

## Line 483

````cpp
/// The slot table never shrinks: it holds as many slots as the world ever held bodies at
````

Before: `class World {`

## Line 484

````cpp
/// once, eight bytes each. A slot whose generation reaches the largest std::uint32_t is
````

Before: `class World {`

## Line 485

````cpp
/// retired when its body is removed, so that no handle ever names two bodies.
````

Before: `class World {`

## Line 486

````cpp
///
````

Before: `class World {`

## Line 487

````cpp
/// **Sleeping bodies.** sleep() freezes a body and wake() lets it go on; whether a body
````

Before: `class World {`

## Line 488

````cpp
/// sleeps is the caller's decision, and the world never puts a body to sleep or wakes it on
````

Before: `class World {`

## Line 489

````cpp
/// its own. During step() a sleeping body takes part as a fixed body, whose velocity and
````

Before: `class World {`

## Line 490

````cpp
/// angular velocity step() does not read: it is not integrated, gravity and its acceleration do
````

Before: `class World {`

## Line 491

````cpp
/// not act on it, contacts do not move or turn it, and other bodies collide with it as with any
````

Before: `class World {`

## Line 492

````cpp
/// fixed body, in its index's place in the order. After step() every field of a sleeping body is exactly as
````

Before: `class World {`

## Line 493

````cpp
/// before it, its motion, velocity, acceleration and angular velocity included, so a woken body
````

Before: `class World {`

## Line 494

````cpp
/// goes on from the state it fell asleep with, plus whatever the caller changed in between. A
````

Before: `class World {`

## Line 495

````cpp
/// caller may change a sleeping body through body(); the next step() takes it as a fixed body
````

Before: `class World {`

## Line 496

````cpp
/// at its new pose. Sleep belongs to the body: remove() and swap-remove carry it with the body,
````

Before: `class World {`

## Line 497

````cpp
/// insert() and add() give an awake body, clear() forgets it, and a copy copies it. A world
````

Before: `class World {`

## Line 498

````cpp
/// whose bodies all stay awake steps exactly as before sleep existed.
````

Before: `class World {`

## Line 501

````cpp
/// `cell_size` is the broad-phase grid cell in world units; it must be finite and
````

Before: `explicit World(float cell_size = 4) : grid_(cell_size), fixed_grid_(cell_size) {}`

## Line 502

````cpp
/// positive (std::invalid_argument otherwise).
````

Before: `explicit World(float cell_size = 4) : grid_(cell_size), fixed_grid_(cell_size) {}`

## Line 504

````cpp
/// Validates and appends a copy of `body` at the end of bodies(); returns its index. Its
````

Before: `std::size_t add(Body body);`

## Line 505

````cpp
/// handle is handle(index). Throws as insert() does, leaving the world unchanged.
````

Before: `std::size_t add(Body body);`

## Line 507

````cpp
/// Validates and appends a copy of `body` at the end of bodies(), as add() does; returns
````

Before: `BodyHandle insert(Body body);`

## Line 508

````cpp
/// its handle. Throws std::invalid_argument for an invalid body and std::length_error when
````

Before: `BodyHandle insert(Body body);`

## Line 509

````cpp
/// every one of the 2^32 - 1 slots a handle can name is in use or retired, in both cases
````

Before: `BodyHandle insert(Body body);`

## Line 510

````cpp
/// leaving the world unchanged.
````

Before: `BodyHandle insert(Body body);`

## Line 512

````cpp
/// Removes the body `handle` names by swap-remove (see the class summary): the last body
````

Before: `void remove(BodyHandle handle);`

## Line 513

````cpp
/// takes its index. Every handle of the removed body names no body from then on, and its
````

Before: `void remove(BodyHandle handle);`

## Line 514

````cpp
/// slot is free for the next add() or insert(). Throws std::out_of_range, leaving the world
````

Before: `void remove(BodyHandle handle);`

## Line 515

````cpp
/// unchanged, when `handle` names no body.
````

Before: `void remove(BodyHandle handle);`

## Line 517

````cpp
/// Removes all bodies and resets the step statistics. Previous indices become invalid and
````

Before: `void clear();`

## Line 518

````cpp
/// every handle names no body; the slots are freed in descending index order, so the next
````

Before: `void clear();`

## Line 519

````cpp
/// body added gets the slot of the first body that was cleared.
````

Before: `void clear();`

## Line 521

````cpp
/// Whether `handle` names a body of this world.
````

Before: `bool contains(BodyHandle handle) const noexcept {`

## Line 523

````cpp
// Comparing the whole handle with the one stored at the index rejects an old
````

Before: `if (handle.slot >= slots_.size())`

## Line 524

````cpp
// generation and a free slot alike.
````

Before: `if (handle.slot >= slots_.size())`

## Line 530

````cpp
/// Puts the body `handle` names to sleep (see the class summary); a sleeping body stays
````

Before: `void sleep(BodyHandle handle) { asleep_[index(handle)] = true; }`

## Line 531

````cpp
/// asleep. Changes no field of the body. Throws std::out_of_range, leaving the world
````

Before: `void sleep(BodyHandle handle) { asleep_[index(handle)] = true; }`

## Line 532

````cpp
/// unchanged, when `handle` names no body.
````

Before: `void sleep(BodyHandle handle) { asleep_[index(handle)] = true; }`

## Line 534

````cpp
/// Wakes the body `handle` names, which the next step() integrates and moves again from its
````

Before: `void wake(BodyHandle handle) { asleep_[index(handle)] = false; }`

## Line 535

````cpp
/// stored state; an awake body stays awake. Changes no field of the body. Throws
````

Before: `void wake(BodyHandle handle) { asleep_[index(handle)] = false; }`

## Line 536

````cpp
/// std::out_of_range, leaving the world unchanged, when `handle` names no body.
````

Before: `void wake(BodyHandle handle) { asleep_[index(handle)] = false; }`

## Line 538

````cpp
/// Whether the body `handle` names sleeps; std::out_of_range when it names none.
````

Before: `bool asleep(BodyHandle handle) const { return asleep_[index(handle)]; }`

## Line 540

````cpp
/// Index in bodies() of the body `handle` names; std::out_of_range when it names none. Valid
````

Before: `std::size_t index(BodyHandle handle) const;`

## Line 541

````cpp
/// until the next remove() or clear().
````

Before: `std::size_t index(BodyHandle handle) const;`

## Line 543

````cpp
/// Handle of the body at `index`; std::out_of_range for an index at or past the end.
````

Before: `BodyHandle handle(std::size_t index) const { return handles_.at(index); }`

## Line 545

````cpp
/// The handle of every body, in index order: handles()[i] names bodies()[i]. Valid until the
````

Before: `std::span<const BodyHandle> handles() const { return handles_; }`

## Line 546

````cpp
/// next add(), insert(), remove() or clear().
````

Before: `std::span<const BodyHandle> handles() const { return handles_; }`

## Line 548

````cpp
/// Stored body by index; throws std::out_of_range for an unknown index. The reference
````

Before: `Body &body(std::size_t id) { return bodies_.at(id); }`

## Line 549

````cpp
/// stays valid until the next add(), insert(), remove() or clear(). Changes take effect on
````

Before: `Body &body(std::size_t id) { return bodies_.at(id); }`

## Line 550

````cpp
/// the next step().
````

Before: `Body &body(std::size_t id) { return bodies_.at(id); }`

## Line 552

````cpp
/// Read-only stored body by index; throws std::out_of_range for an unknown index.
````

Before: `const Body &body(std::size_t id) const { return bodies_.at(id); }`

## Line 554

````cpp
/// Stored body by handle; throws std::out_of_range when `handle` names no body. The
````

Before: `Body &body(BodyHandle handle) { return bodies_[index(handle)]; }`

## Line 555

````cpp
/// reference stays valid as body(std::size_t)'s does.
````

Before: `Body &body(BodyHandle handle) { return bodies_[index(handle)]; }`

## Line 557

````cpp
/// Read-only stored body by handle; throws std::out_of_range when `handle` names no body.
````

Before: `const Body &body(BodyHandle handle) const { return bodies_[index(handle)]; }`

## Line 559

````cpp
/// All stored bodies in index order; valid until the next add(), insert(), remove() or
````

Before: `std::span<const Body> bodies() const { return bodies_; }`

## Line 560

````cpp
/// clear().
````

Before: `std::span<const Body> bodies() const { return bodies_; }`

## Line 562

````cpp
/// Advances all bodies by `seconds` in two substeps: forces, swept contacts on a shared
````

Before: `void step(float seconds);`

## Line 563

````cpp
/// timeline, then six discrete correction passes; a sleeping body takes part as a fixed
````

Before: `void step(float seconds);`

## Line 564

````cpp
/// one and keeps its state (see the class summary). Throws std::invalid_argument, before any
````

Before: `void step(float seconds);`

## Line 565

````cpp
/// change, for a step outside (0, 0.1], nonfinite gravity, invalid `contact_settings` or an
````

Before: `void step(float seconds);`

## Line 566

````cpp
/// invalid stored body, sleeping or awake. Whatever it throws, every sleeping body keeps its state.
````

Before: `void step(float seconds);`

## Line 568

````cpp
/// Gravity in world units per second squared, applied to every nonfixed body.
````

Before: `Vec2 gravity{};`

## Line 570

````cpp
/// Tolerances and thresholds of contacts in world units; step() throws std::invalid_argument, before
````

Before: `ContactSettings contact_settings{};`

## Line 571

````cpp
/// any change, for settings that validate() rejects.
````

Before: `ContactSettings contact_settings{};`

## Line 573

````cpp
/// Whether step() sweeps turning boxes and polygons (RotationalSweep); `off` by default. With
````

Before: `RotationalSweep rotational_sweep{RotationalSweep::off};`

## Line 574

````cpp
/// `on`, a pair with a turning box or polygon is swept by time_of_impact() with a touching
````

Before: `RotationalSweep rotational_sweep{RotationalSweep::off};`

## Line 575

````cpp
/// distance of a quarter of `contact_settings.penetration_slop` (at least the rounding of
````

Before: `RotationalSweep rotational_sweep{RotationalSweep::off};`

## Line 576

````cpp
/// the pair's coordinates), and its swept bounds cover the circle of bounding_radius() along
````

Before: `RotationalSweep rotational_sweep{RotationalSweep::off};`

## Line 577

````cpp
/// its travel. step() throws std::invalid_argument, before any change, for an unknown value.
````

Before: `RotationalSweep rotational_sweep{RotationalSweep::off};`

## Line 579

````cpp
/// Number of narrow-phase pair checks (swept and discrete) during the last step(); a
````

Before: `std::size_t candidate_pairs() const { return candidate_pairs_; }`

## Line 580

````cpp
/// cost diagnostic, not a count of distinct pairs.
````

Before: `std::size_t candidate_pairs() const { return candidate_pairs_; }`

## Line 582

````cpp
/// True if either substep discarded travel after reaching its swept-event budget.
````

Before: `bool sweep_budget_exhausted() const { return sweep_budget_exhausted_; }`

## Line 586

````cpp
/// An entry of the slot table. While the slot holds a body, `index` is that body's index
````

Before: `struct Slot {`

## Line 587

````cpp
/// and `generation` the generation of its handle; while it is free or retired, `index` is
````

Before: `struct Slot {`

## Line 588

````cpp
/// `vacant` and `generation` the one its next body gets (free) or its last (retired).
````

Before: `struct Slot {`

## Line 593

````cpp
/// Slot::index of a free or retired slot, and the number of slots a handle can name: slots
````

Before: `static constexpr std::uint32_t vacant = 0xffffffffu;`

## Line 594

````cpp
/// are numbered below it, and there are never more bodies than slots.
````

Before: `static constexpr std::uint32_t vacant = 0xffffffffu;`

## Line 606

````cpp
// The handles: `handles_[i]` names `bodies_[i]`, and `slots_[handle.slot].index` is the
````

Before: `std::vector<BodyHandle> handles_;`

## Line 607

````cpp
// index of its body. `free_slots_` is a stack of the free slots, the next to reuse last.
````

Before: `std::vector<BodyHandle> handles_;`

## Line 608

````cpp
// All are vectors, so that a moved-from world is an empty one, as with `bodies_` alone.
````

Before: `std::vector<BodyHandle> handles_;`

## Line 612

````cpp
// `asleep_[i]` is whether `bodies_[i]` sleeps; it moves with the body as `handles_` does.
````

Before: `std::vector<bool> asleep_;`

## Line 614

````cpp
// What step() may change in a sleeping body, which it takes as a fixed one: its motion and
````

Before: `struct Frozen {`

## Line 615

````cpp
// the fields step() writes in a fixed body, saved at its start and put back at its end.
````

Before: `struct Frozen {`

## Line 616

````cpp
// Kept between steps to reuse the storage.
````

Before: `struct Frozen {`

## Line 624

````cpp
// Broad phase of step(). Fixed bodies never move during a step, so they have their own
````

Before: `SpatialGrid grid_;`

## Line 625

````cpp
// index, rebuilt only when one of them differs from `fixed_bodies_`, the copies it was
````

Before: `SpatialGrid grid_;`

## Line 626

````cpp
// built from; `grid_` indexes the moving bodies again for every pass, from
````

Before: `SpatialGrid grid_;`

## Line 627

````cpp
// `moving_boxes_`. `fixed_ids_` and `moving_ids_` give the body index of each grid
````

Before: `SpatialGrid grid_;`

## Line 628

````cpp
// index, ascending. `boxes_` holds, by body index, the box of each moving body in the
````

Before: `SpatialGrid grid_;`

## Line 629

````cpp
// current pass and, while `fixed_index_valid_`, the box of each fixed body the index was
````

Before: `SpatialGrid grid_;`

## Line 630

````cpp
// built from.
````

Before: `SpatialGrid grid_;`

## Line 636

````cpp
// Query results of each grid, kept between queries to reuse their storage.
````

Before: `std::vector<std::size_t> fixed_found_, moving_found_;`

## Line 643

````cpp
// namespace kinetra
````
