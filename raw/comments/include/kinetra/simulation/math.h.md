# Comments of include/kinetra/simulation/math.h

Raw material, not published: the comments removed from `include/kinetra/simulation/math.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Two-component float vector for positions, directions, velocities and extents.
````

Before: `struct Vec2 {`

## Line 17

````cpp
///
````

Before: `struct Vec2 {`

## Line 18

````cpp
/// A plain value type: the arithmetic follows IEEE floating-point rules and never validates,
````

Before: `struct Vec2 {`

## Line 19

````cpp
/// so infinities and NaN propagate. Boundaries that need finite input check finite().
````

Before: `struct Vec2 {`

## Line 20

````cpp
/// Units are whatever the caller uses; the simulation uses world units and seconds.
````

Before: `struct Vec2 {`

## Line 22

````cpp
/// Horizontal and vertical component. In world space Y points up.
````

Before: `float x{}, y{};`

## Line 24

````cpp
/// Component-wise sum.
````

Before: `constexpr Vec2 operator+(Vec2 v) const { return {x + v.x, y + v.y}; }`

## Line 26

````cpp
/// Component-wise difference.
````

Before: `constexpr Vec2 operator-(Vec2 v) const { return {x - v.x, y - v.y}; }`

## Line 28

````cpp
/// Negation of both components.
````

Before: `constexpr Vec2 operator-() const { return {-x, -y}; }`

## Line 30

````cpp
/// Both components scaled by `s`.
````

Before: `constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }`

## Line 32

````cpp
/// Both components divided by `s`; division by zero yields infinities or NaN.
````

Before: `constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }`

## Line 34

````cpp
/// Adds `v` in place.
````

Before: `Vec2 &operator+=(Vec2 v) {`

## Line 40

````cpp
/// Subtracts `v` in place.
````

Before: `Vec2 &operator-=(Vec2 v) {`

## Line 46

````cpp
/// Exact equality of both components, by IEEE comparison: +0 equals -0, and a NaN
````

Before: `constexpr bool operator==(const Vec2 &) const = default;`

## Line 47

````cpp
/// component equals nothing, itself included. Meant for values that are copied or
````

Before: `constexpr bool operator==(const Vec2 &) const = default;`

## Line 48

````cpp
/// replayed, such as a position that must not have moved; results of arithmetic that can
````

Before: `constexpr bool operator==(const Vec2 &) const = default;`

## Line 49

````cpp
/// round differently want a tolerance instead.
````

Before: `constexpr bool operator==(const Vec2 &) const = default;`

## Line 53

````cpp
/// Dot product.
````

Before: `constexpr float dot(Vec2 a, Vec2 b) {`

## Line 57

````cpp
/// Z component of the 3D cross product; positive when `b` lies counterclockwise of `a`.
````

Before: `constexpr float cross(Vec2 a, Vec2 b) {`

## Line 61

````cpp
/// `a` rotated a quarter turn counterclockwise.
````

Before: `constexpr Vec2 perpendicular(Vec2 a) {`

## Line 65

````cpp
/// Euclidean length.
````

Before: `inline float length(Vec2 v) {`

## Line 69

````cpp
/// Unit vector in the direction of `v`; the zero vector for a zero-length input.
````

Before: `inline Vec2 normalized(Vec2 v) {`

## Line 74

````cpp
/// `v` scaled down to length `maximum` when it is longer; otherwise unchanged.
````

Before: `inline Vec2 limited(Vec2 v, float maximum) {`

## Line 79

````cpp
/// Whether both components are finite (neither infinite nor NaN).
````

Before: `inline bool finite(Vec2 v) {`

## Line 84

````cpp
/// Angle in radians of the point (`x`, `y`), in [-pi, pi], with std::atan2's quadrants, signed
````

Before: `inline float atan2(float y, float x) {`

## Line 85

````cpp
/// zeros, infinities and NaN. Use it instead of std::atan2 on floats in simulation code: the
````

Before: `inline float atan2(float y, float x) {`

## Line 86

````cpp
/// result is the correctly rounded float on every C library, except in rare double-rounding
````

Before: `inline float atan2(float y, float x) {`

## Line 87

````cpp
/// cases near a midpoint between two floats. `atan2f` itself differs in the last bit between,
````

Before: `inline float atan2(float y, float x) {`

## Line 88

````cpp
/// for example, glibc 2.39 and 2.41, and one bit changes a chaotic trajectory.
````

Before: `inline float atan2(float y, float x) {`

## Line 89

````cpp
/// Precondition: IEEE-conforming float semantics; `-ffast-math` or
````

Before: `inline float atan2(float y, float x) {`

## Line 90

````cpp
/// `-funsafe-math-optimizations` may let the compiler narrow the double call back to the C
````

Before: `inline float atan2(float y, float x) {`

## Line 91

````cpp
/// library's float function. The function is inline, so the flags are the caller's.
````

Before: `inline float atan2(float y, float x) {`

## Line 93

````cpp
// A double atan2 is accurate to about one double ulp on every C library, 29 bits beyond a
````

Before: `return static_cast<float>(std::atan2(static_cast<double>(y), static_cast<double>(x)));`

## Line 94

````cpp
// float, so one rounding to float gives the correctly rounded value except when the exact
````

Before: `return static_cast<float>(std::atan2(static_cast<double>(y), static_cast<double>(x)));`

## Line 95

````cpp
// angle lies within that ulp of the midpoint between two floats.
````

Before: `return static_cast<float>(std::atan2(static_cast<double>(y), static_cast<double>(x)));`

## Line 98

````cpp
/// Arc sine of `x` in radians, in [-pi/2, pi/2]; NaN outside [-1, 1]. Correctly rounded on
````

Before: `inline float asin(float x) {`

## Line 99

````cpp
/// every C library, for the same reason, in the same way and with the same exception and
````

Before: `inline float asin(float x) {`

## Line 100

````cpp
/// precondition as atan2(); GCC and Clang do narrow this one to `asinf` under `-ffast-math`.
````

Before: `inline float asin(float x) {`

## Line 104

````cpp
/// The angle in radians by which a shooter leads a target that moves at `target_speed`, so
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 105

````cpp
/// that a projectile of `projectile_speed` meets it: `asin(sin(angle) * target_speed /
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 106

````cpp
/// projectile_speed)`, with the sine clamped to [-1, 1] when the projectile is too slow to
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 107

````cpp
/// meet it, which leads by a quarter turn. `angle` is the signed angle from the target's
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 108

````cpp
/// velocity to the line from the target to the shooter. Speeds in any one unit. Takes this
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 109

````cpp
/// header's sin() and asin(), so it rounds the same on every C library; nonfinite input or a
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 110

````cpp
/// zero projectile speed propagates as IEEE arithmetic does.
````

Before: `inline float lead_angle(float target_speed, float projectile_speed, float angle);`

## Line 113

````cpp
/// The earliest time at which a projectile fired now at `projectile_speed` meets a target that
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 114

````cpp
/// is at `offset` from the shooter and keeps `target_velocity`: the smallest t > 0 with
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 115

````cpp
/// |`offset` + `target_velocity` t| = `projectile_speed` t. The target is then at `offset` +
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 116

````cpp
/// `target_velocity` t, which is where the shooter aims. Empty when no such t exists: the
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 117

````cpp
/// target outruns the projectile, is as fast and does not come closer, or is at the shooter.
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 118

````cpp
/// Positions, velocities and the time in any one set of units (pixels and ticks, meters and
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 119

````cpp
/// seconds); the result is in the time unit of the speeds.
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 120

````cpp
///
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 121

````cpp
/// The squared equation's quadratic term is |`target_velocity`|² − `projectile_speed`²;
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 122

````cpp
/// within `equal_speed_tolerance` of zero (in squared speed units, so it scales with the
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 123

````cpp
/// square of a change of units) the speeds count as equal and the equation is solved as
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 124

````cpp
/// linear, which a quadratic formula would divide by almost nothing. A negative or NaN
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 125

````cpp
/// tolerance never takes that path. A NaN in the offset, the velocity or the speed gives an
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 126

````cpp
/// empty result. Float arithmetic as written, with std::sqrt, which IEEE rounds the same on
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 127

````cpp
/// every C library. See lead_angle() for an aim by angle that always gives an answer.
````

Before: `inline std::optional<float> intercept_time(Vec2 offset, Vec2 target_velocity, float projectile_speed,`

## Line 131

````cpp
/// Sine of `x` radians. Correctly rounded on every C library, in the same way and with the
````

Before: `inline float sin(float x) {`

## Line 132

````cpp
/// same exception and precondition as atan2(): `sinf` differs in the last bit between glibc
````

Before: `inline float sin(float x) {`

## Line 133

````cpp
/// and Windows' C runtime.
````

Before: `inline float sin(float x) {`

## Line 147

````cpp
// |offset + v t|² = (s t)², as a t² + b t + c = 0.
````

Before: `const float a = dot(target_velocity, target_velocity) - projectile_speed * projectile_speed;`

## Line 153

````cpp
// Equal speeds: b t + c = 0, with a positive root only when the target comes closer.
````

Before: `if (b < 0)`

## Line 159

````cpp
// The earlier root when both lie ahead, else the later one, which may lie ahead alone.
````

Before: `time = std::min(first, second) > 0 ? std::min(first, second) : std::max(first, second);`

## Line 167

````cpp
/// Cosine of `x` radians, with the rounding, exception and precondition of sin().
````

Before: `inline float cos(float x) {`

## Line 171

````cpp
/// e to the power `x`, with the rounding, exception and precondition of sin(). Infinite
````

Before: `inline float exp(float x) {`

## Line 172

````cpp
/// above about 88.7, like `expf`.
````

Before: `inline float exp(float x) {`

## Line 177

````cpp
/// A rotation by one angle, kept as its cosine and sine, so that several vectors turn by
````

Before: `struct Rotation {`

## Line 178

````cpp
/// that angle with one pair of calls: `rotated(v, Rotation{angle})` is `rotated(v, angle)`,
````

Before: `struct Rotation {`

## Line 179

````cpp
/// bit for bit. Positive angles rotate counterclockwise.
````

Before: `struct Rotation {`

## Line 181

````cpp
/// Cosine and sine of the angle, from kinetra::cos() and kinetra::sin().
````

Before: `float cosine, sine;`

## Line 183

````cpp
/// The rotation by `angle` radians. A zero angle is its own sine and has cosine one, so
````

Before: `explicit Rotation(float angle)`

## Line 184

````cpp
/// a body that is not turned costs no call, and rotated() gives the same bits as with one.
````

Before: `explicit Rotation(float angle)`

## Line 188

````cpp
/// `v` turned by `rotation`.
````

Before: `inline Vec2 rotated(Vec2 v, Rotation rotation) {`

## Line 192

````cpp
/// `v` rotated by `angle` radians; positive angles rotate counterclockwise.
````

Before: `inline Vec2 rotated(Vec2 v, float angle) {`

## Line 197

````cpp
/// Moves `position` by `move` without losing what the sum's rounding drops: the dropped part
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 198

````cpp
/// stays in `carry` and joins the next move (compensated summation). A float position holds
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 199

````cpp
/// steps of about its magnitude times 6e-8 only, so a smaller move added on its own changes
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 200

````cpp
/// nothing, however often it repeats; with the carry, the moves add up to within one such
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 201

````cpp
/// step of their exact sum, whatever their size. Start `carry` at zero, keep one per
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 202

````cpp
/// position, and clear it when the position is set by other means. With fast-math or
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 203

````cpp
/// `-fassociative-math` a compiler removes the carry; the function is inline, so the flags are
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 204

````cpp
/// the caller's. Nonfinite input gives a nonfinite position and carry.
````

Before: `inline void advance(Vec2 &position, Vec2 move, Vec2 &carry) {`

## Line 212

````cpp
/// Euclidean distance between two points.
````

Before: `inline float distance(Vec2 a, Vec2 b) {`

## Line 216

````cpp
/// Shortest distance from `p` to the segment from `a` to `b`; a zero-length segment is a point.
````

Before: `inline float distance_to_segment(Vec2 p, Vec2 a, Vec2 b) {`

## Line 222

````cpp
/// Angle in radians from `a` to `b`, in [-pi, pi]; positive is counterclockwise.
````

Before: `inline float signed_angle(Vec2 a, Vec2 b) {`

## Line 226

````cpp
/// `point` mirrored in the X axis: Y negated, X unchanged. Converts between a space with Y
````

Before: `constexpr Vec2 flip_y(Vec2 point) {`

## Line 227

````cpp
/// down, such as a blueprint's or a screen's, and the world's Y up, in either direction, since
````

Before: `constexpr Vec2 flip_y(Vec2 point) {`

## Line 228

````cpp
/// the mirror is its own inverse. Scaling between the two spaces stays the caller's.
````

Before: `constexpr Vec2 flip_y(Vec2 point) {`

## Line 232

````cpp
/// `angle` in radians brought into [-pi, pi] by whole turns, as `std::remainder(angle, 2 *
````

Before: `inline float wrapped_angle(float angle) {`

## Line 233

````cpp
/// pi)` with pi as a float: exact, with no rounding of its own, so an angle that keeps turning
````

Before: `inline float wrapped_angle(float angle) {`

## Line 234

````cpp
/// stays as precise as a fresh one. An odd multiple of pi may come out as either end of the
````

Before: `inline float wrapped_angle(float angle) {`

## Line 235

````cpp
/// range. Nonfinite input gives NaN.
````

Before: `inline float wrapped_angle(float angle) {`

## Line 239

````cpp
/// The unit vector at `angle` radians counterclockwise from +X: {cos(angle), sin(angle)}, from
````

Before: `inline Vec2 unit_vector(float angle) {`

## Line 240

````cpp
/// this header's cos() and sin(), so it rounds the same on every C library. Nonfinite input
````

Before: `inline Vec2 unit_vector(float angle) {`

## Line 241

````cpp
/// gives NaN components.
````

Before: `inline Vec2 unit_vector(float angle) {`

## Line 246

````cpp
/// Linear interpolation: `a` at `t` = 0, `b` at `t` = 1. `t` is not clamped.
````

Before: `inline Vec2 lerp(Vec2 a, Vec2 b, float t) {`

## Line 250

````cpp
/// Angle in radians between `a` (`t` = 0) and `b` (`t` = 1) along the shorter way around,
````

Before: `inline float lerp_angle(float a, float b, float t) {`

## Line 251

````cpp
/// so 3.1 to -3.1 passes through pi rather than zero. The result is not wrapped to [-pi, pi].
````

Before: `inline float lerp_angle(float a, float b, float t) {`

## Line 255

````cpp
/// Line segment from `start` to `end`.
````

Before: `struct Segment {`

## Line 259

````cpp
/// Circle by center and radius, in the caller's units.
````

Before: `struct Circle {`

## Line 265

````cpp
/// Axis-aligned bounding box. Valid when `min` <= `max` on both axes; not checked here.
````

Before: `struct Aabb {`

## Line 268

````cpp
/// Whether the boxes intersect. Touching edges count as overlap.
````

Before: `bool overlaps(Aabb b) const {`

## Line 272

````cpp
/// Midpoint of the box, `(min + max) / 2`.
````

Before: `constexpr Vec2 center() const { return (min + max) / 2; }`

## Line 274

````cpp
/// Half the box's width and height, `(max - min) / 2`: a box Body over this box has these
````

Before: `constexpr Vec2 half_extents() const { return (max - min) / 2; }`

## Line 275

````cpp
/// `half_extents` at center().
````

Before: `constexpr Vec2 half_extents() const { return (max - min) / 2; }`

## Line 277

````cpp
/// The box moved out by `margin` on each side: `{min - margin, max + margin}`. A negative
````

Before: `constexpr Aabb expanded(Vec2 margin) const { return {min - margin, max + margin}; }`

## Line 278

````cpp
/// component shrinks the box on that axis, with the same bits as adding its magnitude to
````

Before: `constexpr Aabb expanded(Vec2 margin) const { return {min - margin, max + margin}; }`

## Line 279

````cpp
/// `min` and subtracting it from `max`; shrinking past the center leaves an invalid box.
````

Before: `constexpr Aabb expanded(Vec2 margin) const { return {min - margin, max + margin}; }`

## Line 281

````cpp
/// The smallest box around this box and `other`: the lower of the two `min` and the higher of
````

Before: `constexpr Aabb merged(Aabb other) const {`

## Line 282

````cpp
/// the two `max` on each axis. Both boxes should be valid; the result is then valid and holds
````

Before: `constexpr Aabb merged(Aabb other) const {`

## Line 283

````cpp
/// both, edges included.
````

Before: `constexpr Aabb merged(Aabb other) const {`

## Line 290

````cpp
/// Length of the polyline through `points`: the sum of the distances between neighbors, in
````

Before: `inline float polyline_length(std::span<const Vec2> points) {`

## Line 291

````cpp
/// order. Zero for fewer than two points.
````

Before: `inline float polyline_length(std::span<const Vec2> points) {`

## Line 298

````cpp
/// Length of the polyline from `start` through `points`, as polyline_within() reads a route:
````

Before: `inline float polyline_length(Vec2 start, std::span<const Vec2> points) {`

## Line 299

````cpp
/// the distance from `start` to the first point, then between neighbors. Zero for no points.
````

Before: `inline float polyline_length(Vec2 start, std::span<const Vec2> points) {`

## Line 308

````cpp
/// Length of the closed polyline through `points`: polyline_length() plus the leg from the
````

Before: `inline float loop_length(std::span<const Vec2> points) {`

## Line 309

````cpp
/// last point back to the first, added last. Zero for fewer than two points.
````

Before: `inline float loop_length(std::span<const Vec2> points) {`

## Line 314

````cpp
/// The part of the polyline from `start` through `points` that stays within `radius` of
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 315

````cpp
/// `start`: `start`, then every point while the polyline is still inside, then the place
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 316

````cpp
/// where it first leaves the circle. A polyline that comes back into the circle later is
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 317

````cpp
/// not followed further.
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 318

````cpp
///
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 319

````cpp
/// One point when `points` is empty or `radius` is not positive. To draw a body's own
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 320

````cpp
/// route over that body up to its edge, pass the body's radius less half the line's width,
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 321

````cpp
/// since the result is a center line.
````

Before: `inline std::vector<Vec2> polyline_within(Vec2 start, std::span<const Vec2> points, float radius) {`

## Line 334

````cpp
// `from` lies inside the circle and `point` outside, so the segment crosses it once,
````

Before: `const auto step = point - from;`

## Line 335

````cpp
// at the larger root of |from + t * step - start| = radius, with t in (0, 1].
````

Before: `const auto step = point - from;`

## Line 342

````cpp
// `from` on the circle itself leaves at once: no second point there.
````

Before: `if (t > 0)`

## Line 350

````cpp
/// How a mechanism sizes its rounding guards: the tolerances that only decide whether two
````

Before: `enum class ToleranceMode {`

## Line 351

````cpp
/// computed values are the same, as opposed to its model thresholds, which are choices about
````

Before: `enum class ToleranceMode {`

## Line 352

````cpp
/// the simulated world (https://github.com/SMB-M87/Kinetra/wiki/Engine-simulation, "Power-of-two scaling").
````

Before: `enum class ToleranceMode {`

## Line 353

````cpp
/// Each settings struct with guards carries one; World::step() takes the one of its ContactSettings.
````

Before: `enum class ToleranceMode {`

## Line 355

````cpp
/// Each guard is the value of its field in the settings, in world units, which a caller
````

Before: `absolute,`

## Line 356

````cpp
/// scales with its scene. The default, and the behavior from before the mode existed.
````

Before: `absolute,`

## Line 358

````cpp
/// Each guard is a few float epsilons times the magnitudes it compares (the speeds,
````

Before: `relative,`

## Line 359

````cpp
/// extents or coordinates of its inputs), as rounding_guard() computes it, and the guard
````

Before: `relative,`

## Line 360

````cpp
/// fields of the settings are ignored: it holds at every scale without the caller's help,
````

Before: `relative,`

## Line 361

````cpp
/// and a scene scaled by a power of two gives every result scaled bit for bit with the
````

Before: `relative,`

## Line 362

````cpp
/// guards left alone. A guard of zero, where every magnitude is zero, still counts an exact
````

Before: `relative,`

## Line 363

````cpp
/// zero as within it.
````

Before: `relative,`

## Line 367

````cpp
/// A rounding guard of `epsilons` float epsilons times `magnitude`: the size of the rounding of
````

Before: `constexpr float rounding_guard(float epsilons, float magnitude) {`

## Line 368

````cpp
/// `epsilons` operations on values as large as `magnitude`. Multiplying `magnitude` by a power
````

Before: `constexpr float rounding_guard(float epsilons, float magnitude) {`

## Line 369

````cpp
/// of two multiplies the guard by it exactly.
````

Before: `constexpr float rounding_guard(float epsilons, float magnitude) {`

## Line 374

````cpp
/// How a mechanism closes a gap with a time constant over one update: the gap between a
````

Before: `enum class Relaxation {`

## Line 375

````cpp
/// velocity and the one it is to reach, or an overlap that is to come apart. The continuous
````

Before: `enum class Relaxation {`

## Line 376

````cpp
/// model closes the share `1 - e^(-t/τ)` of the gap in time `t`; the mechanism asks for a rate,
````

Before: `enum class Relaxation {`

## Line 377

````cpp
/// the gap over relaxation_time(), which the caller then holds for one update `dt` (one step
````

Before: `enum class Relaxation {`

## Line 378

````cpp
/// of semi-implicit Euler, integrate_velocity()). Each settings struct with a time constant of
````

Before: `enum class Relaxation {`

## Line 379

````cpp
/// this kind carries one.
````

Before: `enum class Relaxation {`

## Line 381

````cpp
/// The gap over the time constant τ: explicit Euler of the continuous model, so one update
````

Before: `linear,`

## Line 382

````cpp
/// closes `dt / τ` of the gap, all of it at `dt = τ`, where the model closes 63 %. Its error
````

Before: `linear,`

## Line 383

````cpp
/// is of order `dt / τ`: a step as long as the time constant does not resolve it. The
````

Before: `linear,`

## Line 384

````cpp
/// default, and the behavior from before the mode existed.
````

Before: `linear,`

## Line 386

````cpp
/// The continuous model integrated exactly over the update: the gap over
````

Before: `exact,`

## Line 387

````cpp
/// `dt / (1 - e^(-dt/τ))`, so one update closes `1 - e^(-dt/τ)` of it, what the model
````

Before: `exact,`

## Line 388

````cpp
/// closes in `dt` at every step, 63 % at `dt = τ`. For `dt` much shorter than τ it equals
````

Before: `exact,`

## Line 389

````cpp
/// linear to first order in `dt / τ`; a limit the caller applies after it (a speed or
````

Before: `exact,`

## Line 390

````cpp
/// acceleration cap) still cuts the rate, as it does for linear.
````

Before: `exact,`

## Line 394

````cpp
/// The time over which a mechanism divides a gap to get the rate that closes it, for a time
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 395

````cpp
/// constant `time_constant` and an update `step` in one time unit: `time_constant` itself with
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 396

````cpp
/// Relaxation::linear, bit for bit, whatever `step` is; with Relaxation::exact
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 397

````cpp
/// `step / (1 - e^(-step / time_constant))`, which lies between `time_constant` and
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 398

````cpp
/// `time_constant + step` and tends to `step` as the time constant shrinks against the step.
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 399

````cpp
/// Computed in double with std::expm1, which keeps its precision for a step far shorter than
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 400

````cpp
/// the time constant, and rounded to float once, as kinetra::exp() rounds, so that it gives
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 401

````cpp
/// the same bits on every C library.
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 402

````cpp
///
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 403

````cpp
/// Throws std::invalid_argument for an unknown Relaxation, a time constant that is not finite
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 404

````cpp
/// and positive, or, with Relaxation::exact, a step that is not finite and positive.
````

Before: `inline float relaxation_time(float time_constant, float step, Relaxation relaxation) {`

## Line 416

````cpp
/// How a mechanism decides a sign that picks a branch of its geometry: which side of a line a
````

Before: `enum class Predicates {`

## Line 417

````cpp
/// point lies on, whether a polygon turns the same way at every corner, whether two segments
````

Before: `enum class Predicates {`

## Line 418

````cpp
/// cross. Each settings struct with such signs carries one, as it carries a ToleranceMode.
````

Before: `enum class Predicates {`

## Line 420

````cpp
/// The sign of the expression as each mechanism evaluates it in float or double, with its
````

Before: `filtered,`

## Line 421

````cpp
/// rounding guards: near zero rounding can flip it. The default, and the behavior from
````

Before: `filtered,`

## Line 422

````cpp
/// before the mode existed, bit for bit.
````

Before: `filtered,`

## Line 424

````cpp
/// The sign that exact arithmetic gives for the same float inputs, from orient2d() and the
````

Before: `exact,`

## Line 425

````cpp
/// exact sums behind it: a fast filter with a static error bound, and an exact evaluation
````

Before: `exact,`

## Line 426

````cpp
/// only where the filter cannot decide. Signs are invariant under scaling by a power of two.
````

Before: `exact,`

## Line 431

````cpp
/// The sign of the exact sum of `terms`: -1, 0 or 1. Adds each term to a nonoverlapping
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 432

````cpp
/// expansion with Knuth's two-sum (Shewchuk's Grow-Expansion with zero elimination), so no
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 433

````cpp
/// bit is lost; the sign of such an expansion is that of its largest component. Exact for
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 434

````cpp
/// every finite double whose sums do not overflow. Precondition: IEEE double arithmetic with
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 435

````cpp
/// round to nearest and no extended precision, so not under `-ffast-math` or
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 436

````cpp
/// `-fassociative-math`, which remove the error terms; the function is inline, so the flags
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 437

````cpp
/// are the caller's. A nonfinite term gives an unspecified sign.
````

Before: `template <std::size_t N> constexpr int exact_sum_sign(const std::array<double, N> &terms) {`

## Line 460

````cpp
// namespace detail
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 462

````cpp
/// The exact sign of cross(`b` - `a`, `c` - `a`) for float points: 1 when `c` lies to the left
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 463

````cpp
/// of the directed line from `a` through `b` (`a`, `b`, `c` counterclockwise), -1 to its right,
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 464

````cpp
/// 0 when the three are collinear, as real arithmetic on the float values decides it, at every
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 465

````cpp
/// magnitude: collinear within an ulp, far from the origin and with coordinates far apart in
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 466

````cpp
/// magnitude. cross(b - a, c - a) in float rounds the differences and the products, and near
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 467

````cpp
/// zero its sign can be wrong.
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 468

````cpp
///
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 469

````cpp
/// Adaptive, after Shewchuk: the determinant is evaluated in double from the float inputs,
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 470

````cpp
/// where no difference or product of floats can underflow or overflow, and its sign is taken
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 471

````cpp
/// when it exceeds Shewchuk's static error bound `(3 + 16 eps) eps` times the sum of the
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 472

````cpp
/// products' magnitudes, eps being 2^-53. Only within that bound, about 2^-52 of the products,
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 473

````cpp
/// which floats reach only when the points are collinear or nearly so, it falls back to the
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 474

````cpp
/// exact sum of the six products `a.x b.y`, ..., each exact in double (detail::exact_sum_sign).
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 475

````cpp
/// Scaling all three points by a power of two, or swapping two of them, leaves the result as
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 476

````cpp
/// it is or negates it, exactly. Precondition: finite input; a nonfinite coordinate gives an
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 477

````cpp
/// unspecified sign. IEEE double arithmetic as for detail::exact_sum_sign().
````

Before: `constexpr int orient2d(Vec2 a, Vec2 b, Vec2 c) {`

## Line 482

````cpp
// Shewchuk's ccwerrboundA for double: the determinant's rounding error, from the two
````

Before: `constexpr double epsilon = std::numeric_limits<double>::epsilon() / 2;`

## Line 483

````cpp
// differences per product, the products and their difference, is within it times the sum.
````

Before: `constexpr double epsilon = std::numeric_limits<double>::epsilon() / 2;`

## Line 484

````cpp
// 2^-53
````

Before: `constexpr double bound = (3 + 16 * epsilon) * epsilon;`

## Line 488

````cpp
// Both products are exactly zero: so is the determinant.
````

Before: `if (determinant > bound * magnitude)`

## Line 496

````cpp
// namespace kinetra
````
