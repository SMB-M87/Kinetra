# Comments of include/kinetra/simulation/geometry.h

Raw material, not published: the comments removed from `include/kinetra/simulation/geometry.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 12

````cpp
/// A convex shape in world coordinates for the distance, penetration and time-of-impact queries
````

Before: `struct ConvexShape {`

## Line 13

````cpp
/// below: the convex hull of its core points grown by `radius`, the Minkowski sum of the core
````

Before: `struct ConvexShape {`

## Line 14

````cpp
/// and a disc. A circle is one core point grown by its radius; a box or polygon is its corners
````

Before: `struct ConvexShape {`

## Line 15

````cpp
/// with radius zero; a capsule is two points grown by a radius. Its support in a direction is
````

Before: `struct ConvexShape {`

## Line 16

````cpp
/// the core's support plus `radius` along the direction, so one routine serves every shape, a
````

Before: `struct ConvexShape {`

## Line 17

````cpp
/// Minkowski sum of shapes and their rounded forms.
````

Before: `struct ConvexShape {`

## Line 18

````cpp
///
````

Before: `struct ConvexShape {`

## Line 19

````cpp
/// A value type of fixed size, so that a query builds shapes without allocating. The core is
````

Before: `struct ConvexShape {`

## Line 20

````cpp
/// `points[0, count)`; convex_hull() and convex_shape() give it in counterclockwise order with
````

Before: `struct ConvexShape {`

## Line 21

````cpp
/// no three points collinear, but the queries need only that it is nonempty and finite: they
````

Before: `struct ConvexShape {`

## Line 22

````cpp
/// work on the hull of the points, whatever their order.
````

Before: `struct ConvexShape {`

## Line 24

````cpp
/// The most core points a shape holds: room for the Minkowski sum of two polygons of
````

Before: `static constexpr std::size_t capacity = 128;`

## Line 25

````cpp
/// validate()'s 32 vertices each, twice over.
````

Before: `static constexpr std::size_t capacity = 128;`

## Line 27

````cpp
/// Core points in world units; only the first `count` count.
````

Before: `std::array<Vec2, capacity> points{};`

## Line 29

````cpp
/// Number of core points, 1 to `capacity`.
````

Before: `std::size_t count{};`

## Line 31

````cpp
/// Rounding radius in world units, zero or more.
````

Before: `float radius{};`

## Line 33

````cpp
/// The core points.
````

Before: `std::span<const Vec2> core() const { return {points.data(), count}; }`

## Line 37

````cpp
/// Throws std::invalid_argument unless `shape` has 1 to ConvexShape::capacity core points, every
````

Before: `void validate(const ConvexShape &shape);`

## Line 38

````cpp
/// one finite, and a finite nonnegative radius.
````

Before: `void validate(const ConvexShape &shape);`

## Line 41

````cpp
/// The convex hull of `points` grown by `radius`, its core counterclockwise from the lowest,
````

Before: `ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);`

## Line 42

````cpp
/// then leftmost, point, without collinear points: a single point when all are equal, the two
````

Before: `ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);`

## Line 43

````cpp
/// ends of a segment when all are collinear. Collinearity is decided by orient2d(), so the hull
````

Before: `ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);`

## Line 44

````cpp
/// is exact for the float points given. Throws std::invalid_argument for no points, a nonfinite
````

Before: `ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);`

## Line 45

````cpp
/// point or radius, a negative radius, and a hull of more than ConvexShape::capacity points.
````

Before: `ConvexShape convex_hull(std::span<const Vec2> points, float radius = 0);`

## Line 48

````cpp
/// The shape of `body` at its position and angle: a circle as its center grown by its radius;
````

Before: `ConvexShape convex_shape(const Body &body);`

## Line 49

````cpp
/// a box as its four corners and a polygon as its vertices, counterclockwise, turned and placed
````

Before: `ConvexShape convex_shape(const Body &body);`

## Line 50

````cpp
/// as collide() places them, so the queries below see the same float corners as SAT does.
````

Before: `ConvexShape convex_shape(const Body &body);`

## Line 51

````cpp
/// Validates the body (std::invalid_argument).
````

Before: `ConvexShape convex_shape(const Body &body);`

## Line 54

````cpp
/// `shape` grown by `radius` more: its core with the sum of both radii, a rounded form. Throws
````

Before: `ConvexShape rounded(const ConvexShape &shape, float radius);`

## Line 55

````cpp
/// std::invalid_argument for an invalid shape or a negative or nonfinite radius.
````

Before: `ConvexShape rounded(const ConvexShape &shape, float radius);`

## Line 58

````cpp
/// The Minkowski sum of `a` and `b`: the hull of every sum of a core point of `a` and one of `b`,
````

Before: `ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);`

## Line 59

````cpp
/// grown by both radii. Its support in any direction is the sum of theirs, up to the float
````

Before: `ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);`

## Line 60

````cpp
/// rounding of each sum of points. The sum of a shape and a disc is rounded(); the sum of a shape
````

Before: `ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);`

## Line 61

````cpp
/// and the reflection of another through the origin holds the origin exactly when they overlap.
````

Before: `ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);`

## Line 62

````cpp
/// Throws std::invalid_argument for an invalid shape or a sum of more than ConvexShape::capacity
````

Before: `ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);`

## Line 63

````cpp
/// hull points.
````

Before: `ConvexShape minkowski_sum(const ConvexShape &a, const ConvexShape &b);`

## Line 66

````cpp
/// The point of `shape` farthest along `direction`: the first core point of largest projection,
````

Before: `Vec2 support(const ConvexShape &shape, Vec2 direction);`

## Line 67

````cpp
/// plus `radius` times the unit direction. Throws std::invalid_argument for an invalid shape or a
````

Before: `Vec2 support(const ConvexShape &shape, Vec2 direction);`

## Line 68

````cpp
/// zero or nonfinite direction.
````

Before: `Vec2 support(const ConvexShape &shape, Vec2 direction);`

## Line 70

````cpp
/// support() of convex_shape(`body`): a circle's center plus its radius along `direction`, a
````

Before: `Vec2 support(const Body &body, Vec2 direction);`

## Line 71

````cpp
/// box's corner (any of the four) or a polygon's vertex farthest along it. Throws as
````

Before: `Vec2 support(const Body &body, Vec2 direction);`

## Line 72

````cpp
/// convex_shape() and the other overload do.
````

Before: `Vec2 support(const Body &body, Vec2 direction);`

## Line 75

````cpp
/// Settings of the geometry queries below.
````

Before: `struct GeometrySettings {`

## Line 77

````cpp
/// How GJK decides the signs that pick its branches: which side of a simplex edge the
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 78

````cpp
/// origin lies on, which gives the search direction, and whether the origin lies inside the
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 79

````cpp
/// simplex triangle, which decides overlap. Predicates::filtered, the default, takes them
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 80

````cpp
/// from double arithmetic on the Minkowski difference; Predicates::exact takes the sign that
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 81

````cpp
/// exact arithmetic gives for the float core points, through orient2d()'s exact sums
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 82

````cpp
/// (detail::exact_sum_sign) behind a static filter; EPA's test of which polytope edges a
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 83

````cpp
/// support lies beyond takes the same signs. Which feature is nearest (a dot product) and every
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 84

````cpp
/// measured quantity stay double.
````

Before: `Predicates predicates{Predicates::filtered};`

## Line 86

````cpp
/// Distance in world units at or below which time_of_impact() counts two shapes as touching:
````

Before: `float touching_distance{0.0001f};`

## Line 87

````cpp
/// it advances until they are this close. A model threshold: a caller that scales a scene by
````

Before: `float touching_distance{0.0001f};`

## Line 88

````cpp
/// a power of two scales it too. It never falls below the rounding of the pair's coordinates,
````

Before: `float touching_distance{0.0001f};`

## Line 89

````cpp
/// 64 float epsilons of their magnitude (rounding_guard()).
````

Before: `float touching_distance{0.0001f};`

## Line 93

````cpp
/// Throws std::invalid_argument for an unknown Predicates value or a touching distance that is
````

Before: `void validate(const GeometrySettings &settings);`

## Line 94

````cpp
/// not finite and positive.
````

Before: `void validate(const GeometrySettings &settings);`

## Line 97

````cpp
/// The distance between two convex shapes and the closest points, by GJK.
````

Before: `struct ShapeDistance {`

## Line 99

````cpp
/// Distance in world units between the shapes, zero or more: zero when they touch or overlap.
````

Before: `float distance;`

## Line 101

````cpp
/// The point of the first shape nearest the second, and of the second nearest the first, in
````

Before: `Vec2 point_a, point_b;`

## Line 102

````cpp
/// world coordinates: each core's nearest point moved by its radius along `normal`. Where only
````

Before: `Vec2 point_a, point_b;`

## Line 103

````cpp
/// the rounded forms overlap they lie past each other; both are zero where the cores meet,
````

Before: `Vec2 point_a, point_b;`

## Line 104

````cpp
/// and penetration() gives the deepest points instead.
````

Before: `Vec2 point_a, point_b;`

## Line 106

````cpp
/// Unit vector from the first core's nearest point toward the second's: the separating
````

Before: `Vec2 normal;`

## Line 107

````cpp
/// direction. Zero where the cores meet, as no direction separates them then.
````

Before: `Vec2 normal;`

## Line 109

````cpp
/// Whether the shapes touch or overlap. For the cores this is GJK's sign decision, which
````

Before: `bool overlap;`

## Line 110

````cpp
/// GeometrySettings::predicates makes exact: the origin lies in the simplex of their Minkowski
````

Before: `bool overlap;`

## Line 111

````cpp
/// difference; for rounded shapes also a core distance within the sum of the radii.
````

Before: `bool overlap;`

## Line 115

````cpp
/// The distance and closest points of `a` and `b` by GJK (Gilbert, Johnson and Keerthi) on their
````

Before: `ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});`

## Line 116

````cpp
/// cores, in double, the radii subtracted after: exact for polygons up to rounding, so the
````

Before: `ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});`

## Line 117

````cpp
/// distance of two separated polygons is the least distance from a vertex of one to an edge of the
````

Before: `ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});`

## Line 118

````cpp
/// other. Deterministic: ties go to the first core point. Validates both shapes and the settings
````

Before: `ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});`

## Line 119

````cpp
/// (std::invalid_argument).
````

Before: `ShapeDistance distance(const ConvexShape &a, const ConvexShape &b, const GeometrySettings &settings = {});`

## Line 121

````cpp
/// distance() of convex_shape(`a`) and convex_shape(`b`).
````

Before: `ShapeDistance distance(const Body &a, const Body &b, const GeometrySettings &settings = {});`

## Line 124

````cpp
/// How deep two convex shapes overlap, by EPA.
````

Before: `struct Penetration {`

## Line 126

````cpp
/// Overlap depth in world units, zero for touching shapes: the shortest translation of `b`
````

Before: `float depth;`

## Line 127

````cpp
/// along `normal` that separates them.
````

Before: `float depth;`

## Line 129

````cpp
/// Unit normal from the first shape toward the second, as Contact::normal: moving the second
````

Before: `Vec2 normal;`

## Line 130

````cpp
/// shape by `depth` along it, or the first against it, separates them.
````

Before: `Vec2 normal;`

## Line 132

````cpp
/// The point of the first shape deepest inside the second, and of the second deepest inside
````

Before: `Vec2 point_a, point_b;`

## Line 133

````cpp
/// the first, in world coordinates: `point_a - point_b` is `normal * depth` up to rounding.
````

Before: `Vec2 point_a, point_b;`

## Line 137

````cpp
/// The penetration depth and normal of `a` and `b`, std::nullopt when they are apart (distance()
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 138

````cpp
/// above zero). Where the cores overlap, EPA (the expanding polytope algorithm) on their Minkowski
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 139

````cpp
/// difference, seeded with GJK's simplex, gives the core depth, to which both radii add; where
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 140

````cpp
/// only the rounded forms overlap, the depth is the radii less the core distance. For boxes and
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 141

````cpp
/// polygons it is SAT's least overlap over every edge normal, and so equals collide()'s
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 142

````cpp
/// penetration and normal within rounding. Cores that meet in a point or a segment only, as two
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 143

````cpp
/// coincident circle centers, have no direction: the normal is then {1, 0}, as collide() takes
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 144

````cpp
/// for coincident circles, or the perpendicular of the segment. Validates both shapes and the
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 145

````cpp
/// settings (std::invalid_argument).
````

Before: `std::optional<Penetration> penetration(const ConvexShape &a, const ConvexShape &b,`

## Line 148

````cpp
/// penetration() of convex_shape(`a`) and convex_shape(`b`).
````

Before: `std::optional<Penetration> penetration(const Body &a, const Body &b, const GeometrySettings &settings = {});`

## Line 151

````cpp
/// The first time two moving and turning bodies touch, from time_of_impact().
````

Before: `struct TimeOfImpact {`

## Line 153

````cpp
/// Seconds from the start, in [0, seconds]: the bodies stand at `position + velocity * time`
````

Before: `float time;`

## Line 154

````cpp
/// and `angle + angular_velocity * time` then.
````

Before: `float time;`

## Line 156

````cpp
/// Unit normal from the first body toward the second at that time, as Contact::normal.
````

Before: `Vec2 normal;`

## Line 158

````cpp
/// The contact point at that time, midway between the closest points, in world coordinates.
````

Before: `Vec2 point;`

## Line 160

````cpp
/// Distance in world units between the bodies at that time: at most the touching distance,
````

Before: `float distance;`

## Line 161

````cpp
/// except after the iteration limit (below); zero for bodies that overlap at the start.
````

Before: `float distance;`

## Line 165

````cpp
/// A time within `seconds` at which `a` and `b`, each moving at its velocity and turning at its
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 166

````cpp
/// angular velocity about its position, are within the touching distance of `settings`, no later
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 167

````cpp
/// than their first contact, by conservative advancement (Mirtich): at each time it takes GJK's
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 168

````cpp
/// distance `d` and normal `n`, and the bound `mu = dot(v_a - v_b, n) + |w_a| R_a + |w_b| R_b` on
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 169

````cpp
/// how fast they can close, `R` being bounding_radius() for a box or polygon and zero for a
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 170

````cpp
/// circle, which turning does not change; it then advances by `(d - touching / 2) / mu`, over
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 171

````cpp
/// which their distance stays above half the touching distance. Where that step would pass
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 172

````cpp
/// `seconds`, it advances by `(d - touching) / mu` instead, over which the distance stays above
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 173

````cpp
/// the touching distance itself. So it never reports a time after the true first contact, no
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 174

````cpp
/// turning body passes through another between the times it visits, and a pair that comes
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 175

````cpp
/// within the touching distance before `seconds` gets a time.
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 176

````cpp
///
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 177

````cpp
/// - Returns std::nullopt exactly when they do not come within the touching distance within
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 178

````cpp
///   `seconds`: the bound keeps them beyond it until `seconds`, or `mu` is zero or less, so that
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 179

````cpp
///   they cannot approach.
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 180

````cpp
/// - A pair that starts within the touching distance, or overlapping, gives time zero, with
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 181

````cpp
///   penetration()'s normal where they overlap.
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 182

````cpp
/// - A body with Motion::fixed stands still, whatever its velocities, as in World::step().
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 183

````cpp
/// - Accelerations are ignored: the motion is the one World::step() takes between events.
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 184

````cpp
/// - After 128 advances it stops and reports the time reached, at which the bodies are still
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 185

````cpp
///   apart by more than the touching distance: a conservative time, never a late one.
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 186

````cpp
///
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 187

````cpp
/// Scaling every length and speed of both bodies and the touching distance by a power of two
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 188

````cpp
/// scales the result's lengths by it and leaves its time, bit for bit. Validates both bodies and
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 189

````cpp
/// the settings, and throws std::invalid_argument for a `seconds` that is not finite and positive.
````

Before: `std::optional<TimeOfImpact> time_of_impact(const Body &a, const Body &b, float seconds,`

## Line 193

````cpp
// namespace kinetra
````
