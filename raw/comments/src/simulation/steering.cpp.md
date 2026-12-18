# Comments of src/simulation/steering.cpp

Raw material, not published: the comments removed from `src/simulation/steering.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 15

````cpp
/// Float epsilons of Steering's rounding guards in ToleranceMode::relative, times the speeds
````

Before: `constexpr float standing_epsilons = 16, parallel_epsilons = 1;`

## Line 16

````cpp
/// they compare: each the largest power of two whose guard at the default `max_speed` of 5
````

Before: `constexpr float standing_epsilons = 16, parallel_epsilons = 1;`

## Line 17

````cpp
/// stays within the absolute default (16.8 and 1.7 epsilons there), so a scene of about a unit
````

Before: `constexpr float standing_epsilons = 16, parallel_epsilons = 1;`

## Line 18

````cpp
/// decides as before.
````

Before: `constexpr float standing_epsilons = 16, parallel_epsilons = 1;`

## Line 21

````cpp
/// The outward normal of the face of a box of half extents `extent` that a point at `origin`,
````

Before: `Vec2 nearest_face(Vec2 origin, Vec2 extent) {`

## Line 22

````cpp
/// on or inside it, is nearest to: of the axis it overlaps least, y on a tie.
````

Before: `Vec2 nearest_face(Vec2 origin, Vec2 extent) {`

## Line 28

````cpp
/// Ray versus expanded box. Return first entry time and outward normal; slab
````

Before: `bool ray_box(Vec2 origin, Vec2 velocity, Vec2 extent, float horizon, float parallel_speed, bool inclusive,`

## Line 29

````cpp
/// intersection also handles parallel rays, those with a velocity component below
````

Before: `bool ray_box(Vec2 origin, Vec2 velocity, Vec2 extent, float horizon, float parallel_speed, bool inclusive,`

## Line 30

````cpp
/// `parallel_speed` (or at it, when `inclusive`), and starts inside an obstacle.
````

Before: `bool ray_box(Vec2 origin, Vec2 velocity, Vec2 extent, float horizon, float parallel_speed, bool inclusive,`

## Line 65

````cpp
/// The bounds of `obstacle` widened for `agent` of bounding radius `agent_radius`, half extents
````

Before: `Vec2 widened_extent(const Body &agent, float agent_radius, const Body &obstacle, const Steering &s) {`

## Line 66

````cpp
/// in the obstacle's frame: grown by that radius and the clearance, or, for two unturned boxes
````

Before: `Vec2 widened_extent(const Body &agent, float agent_radius, const Body &obstacle, const Steering &s) {`

## Line 67

````cpp
/// with `rectangular_clearance`, both half extents and the clearance summed.
````

Before: `Vec2 widened_extent(const Body &agent, float agent_radius, const Body &obstacle, const Steering &s) {`

## Line 78

````cpp
/// The look ahead of steer() from `agent` along `looking`, the velocity of the agent it tests,
````

Before: `bool looks_into(const Body &agent, const Body &obstacle, Vec2 looking, Vec2 extent, const Steering &s,`

## Line 79

````cpp
/// against `obstacle` and its widened bounds `extent`: whether the ray meets them within
````

Before: `bool looks_into(const Body &agent, const Body &obstacle, Vec2 looking, Vec2 extent, const Steering &s,`

## Line 80

````cpp
/// `lookahead`, with the hit time and the local normal of ray_box(). `relative` sizes the
````

Before: `bool looks_into(const Body &agent, const Body &obstacle, Vec2 looking, Vec2 extent, const Steering &s,`

## Line 81

````cpp
/// parallel guard from the speeds, as ToleranceMode::relative does.
````

Before: `bool looks_into(const Body &agent, const Body &obstacle, Vec2 looking, Vec2 extent, const Steering &s,`

## Line 104

````cpp
/// Halvings of a share in [0, 1] that SteerAvoidance::bounded_escape searches: 24 reach the
````

Before: `constexpr int share_halvings = 24;`

## Line 105

````cpp
/// float spacing just below 1, finer than a share can be told apart in a velocity.
````

Before: `constexpr int share_halvings = 24;`

## Line 108

````cpp
/// The share in [0, 1], by halving, nearest the boundary between the shares where `meets` holds
````

Before: `template <class Meets> float clear_share(const Meets &meets) {`

## Line 109

````cpp
/// and where it does not, on the side where it does not; `meets(0)` and `meets(1)` differ. The
````

Before: `template <class Meets> float clear_share(const Meets &meets) {`

## Line 110

````cpp
/// shares where it holds form one interval that contains 0 or 1, so halving finds its end.
````

Before: `template <class Meets> float clear_share(const Meets &meets) {`

## Line 121

````cpp
/// The velocity `agent` has after one update of `step` with the share `share` of `acceleration`,
````

Before: `Vec2 velocity_after(const Body &agent, Vec2 acceleration, float share, float step, float max_speed) {`

## Line 122

````cpp
/// capped at `max_speed` as integrate_velocity() caps it.
````

Before: `Vec2 velocity_after(const Body &agent, Vec2 acceleration, float share, float step, float max_speed) {`

## Line 127

````cpp
/// Whether a point at `origin`, in an obstacle's frame, lies on or inside its widened bounds
````

Before: `bool within(Vec2 origin, Vec2 extent) {`

## Line 128

````cpp
/// `extent`, where every look ahead from it meets them at once.
````

Before: `bool within(Vec2 origin, Vec2 extent) {`

## Line 133

````cpp
/// The position of `agent` in the frame of `obstacle`, relative to its center.
````

Before: `Vec2 local_origin(const Body &agent, const Body &obstacle) {`

## Line 138

````cpp
/// The velocity steer() reads for `obstacle`: zero for a fixed one, whatever its field holds.
````

Before: `Vec2 velocity_of(const Body &obstacle) {`

## Line 143

````cpp
/// The speed, in the obstacle's frame, at which `velocity` closes in on the nearest face of
````

Before: `float opening_speed(const Body &obstacle, Vec2 origin, Vec2 extent, Vec2 velocity) {`

## Line 144

````cpp
/// widened bounds `extent` that `origin` lies within; negative when it closes in.
````

Before: `float opening_speed(const Body &obstacle, Vec2 origin, Vec2 extent, Vec2 velocity) {`

## Line 149

````cpp
/// Whether SteerAvoidance::bounded_escape splits a correction against `obstacle`, of widened
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 150

````cpp
/// bounds `extent`, reciprocally: only where both close in along the outward normal of the face
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 151

````cpp
/// of those bounds nearest the agent, the agent's velocity against it and the obstacle's along
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 152

````cpp
/// it. A neighbor that steers too answers that encounter in the same update and takes the other
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 153

````cpp
/// half. One that stands, moves away or does not steer answers nothing: against it, a half
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 154

````cpp
/// correction leaves the agent half of the rest each update, and where that neighbor's own
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 155

````cpp
/// correction turns against it each update, the two halves feed a dance of period two (i4sim,
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 156

````cpp
/// Kinetra-Lab#244, 200 steps per second: a mover driving away from one held by SAFETY STOP).
````

Before: `bool reciprocal(const Body &agent, const Body &obstacle, Vec2 extent) {`

## Line 167

````cpp
/// The velocity that SteerAvoidance::bounded_escape tests against `obstacle`, of widened bounds
````

Before: `Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {`

## Line 168

````cpp
/// `extent`, for `velocity`, the agent's after an update: that velocity itself, the whole
````

Before: `Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {`

## Line 169

````cpp
/// correction; where reciprocal(), the agent's velocity plus twice the update's change, the
````

Before: `Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {`

## Line 170

````cpp
/// reciprocal share of RVO. Tested against the velocity the neighbor had, a whole correction by
````

Before: `Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {`

## Line 171

````cpp
/// both overshoots the edge of the look ahead together, and the two turn back across it the next
````

Before: `Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {`

## Line 172

````cpp
/// update, a dance of period two.
````

Before: `Vec2 tested_velocity(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity) {`

## Line 177

````cpp
/// Whether `obstacle`, whose widened bounds `extent` the agent lies within at `origin`, in its
````

Before: `bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {`

## Line 178

````cpp
/// frame, drives away from it, for SteerAvoidance::bounded_escape: the obstacle moves away from
````

Before: `bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {`

## Line 179

````cpp
/// the agent along the outward normal of their nearest face, the agent does not move away from it,
````

Before: `bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {`

## Line 180

````cpp
/// and their relative velocity opens the gap. Two movers that both move apart, as after a mutual
````

Before: `bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {`

## Line 181

````cpp
/// escape, do not count: each answers the other, as reciprocal() splits it.
````

Before: `bool drives_away(const Body &agent, const Body &obstacle, Vec2 origin, Vec2 extent) {`

## Line 190

````cpp
/// Whether `velocity`, the velocity tested_velocity() gives for the agent's after an update,
````

Before: `bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,`

## Line 191

````cpp
/// heads into `obstacle` for SteerAvoidance::bounded_escape: outside the widened bounds
````

Before: `bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,`

## Line 192

````cpp
/// `extent`, whether its look ahead meets them; on or inside them, where every look ahead meets
````

Before: `bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,`

## Line 193

````cpp
/// them at once, whether it closes in on their nearest face. Each holds on a convex set of
````

Before: `bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,`

## Line 194

````cpp
/// velocities, so along a line of them it holds on one interval, whose end clear_share() finds.
````

Before: `bool heads_into(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s,`

## Line 205

````cpp
/// Sweeps of slide_along_faces() over the faces the agent is within: one settles faces at right
````

Before: `constexpr int slide_sweeps = 4;`

## Line 206

````cpp
/// angles, as of unturned boxes; turned ones meet at other angles, where each sweep, a projection
````

Before: `constexpr int slide_sweeps = 4;`

## Line 207

````cpp
/// onto every face in turn, comes closer to the velocities that close in on none.
````

Before: `constexpr int slide_sweeps = 4;`

## Line 210

````cpp
/// SteerAvoidance::bounded_escape for the obstacles whose widened bounds the agent is within and
````

Before: `template <class Obstacle>`

## Line 211

````cpp
/// does not close in on now: `acceleration` changed so that the velocity after the update loses
````

Before: `template <class Obstacle>`

## Line 212

````cpp
/// the part that would close in on their nearest face, and keeps the rest. The agent slides
````

Before: `template <class Obstacle>`

## Line 213

````cpp
/// along the face instead of stopping, as cutting the whole acceleration to a share would make
````

Before: `template <class Obstacle>`

## Line 214

````cpp
/// it: a mover flat between two neighbors, within the clearance of both, then still moves along
````

Before: `template <class Obstacle>`

## Line 215

````cpp
/// them, toward its goal or around them. An obstacle it closes in on already is the escape's.
````

Before: `template <class Obstacle>`

## Line 229

````cpp
// A neighbor that drives away: no acceleration toward it. An escape from another
````

Before: `if (drives_away(agent, obstacle, origin, extent)) {`

## Line 230

````cpp
// obstacle would otherwise push the agent after it, step by step at the cap.
````

Before: `if (drives_away(agent, obstacle, origin, extent)) {`

## Line 243

````cpp
// The reciprocal tested velocity changes twice as fast as the agent's own.
````

Before: `const float removed = reciprocal(agent, obstacle, extent) ? opening / 2 : opening;`

## Line 254

````cpp
/// The direction along the edge of the look ahead of `obstacle`, of widened bounds `extent`,
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 255

````cpp
/// at `velocity`, the agent's after an update, which lies on that edge. In the tested velocity
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 256

````cpp
/// relative to the obstacle, the velocities whose look ahead meets the bounds form a cone cut off
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 257

````cpp
/// at the horizon. On that cap, where the look ahead just reaches the bounds at `lookahead`, the
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 258

````cpp
/// edge runs along the face it reaches; on a side, where the look ahead grazes a corner sooner,
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 259

````cpp
/// it is a line through zero relative velocity, along that velocity. A world unit vector, or zero
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 260

````cpp
/// when the relative velocity is.
````

Before: `Vec2 edge_direction(const Body &agent, const Body &obstacle, Vec2 extent, Vec2 velocity, const Steering &s) {`

## Line 266

````cpp
// When the look ahead enters and leaves the slab of each axis.
````

Before: `std::array<float, 2> enter{}, leave{};`

## Line 288

````cpp
/// `acceleration` cut to `share`, which takes the velocity onto the edge of a look ahead, plus
````

Before: `Vec2 slid_along_edge(Vec2 acceleration, float share, Vec2 direction) {`

## Line 289

````cpp
/// the part of the rest along `direction`, the edge's direction there: what the cut would drop
````

Before: `Vec2 slid_along_edge(Vec2 acceleration, float share, Vec2 direction) {`

## Line 290

````cpp
/// and does not cross the edge, as speeding up or slowing down beside a neighbor, is kept.
````

Before: `Vec2 slid_along_edge(Vec2 acceleration, float share, Vec2 direction) {`

## Line 295

````cpp
/// `escape` cut to `share`, which takes the velocity out of the cone onto its edge, plus the part
````

Before: `Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,`

## Line 296

````cpp
/// of the rest along `direction`, the edge's direction there, that speeds the velocity relative
````

Before: `Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,`

## Line 297

````cpp
/// to `met` up along the edge. An escape that rides the edge then still speeds up along it, where
````

Before: `Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,`

## Line 298

````cpp
/// the cut alone would leave the speed with which the agent reached the edge, a speed that
````

Before: `Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,`

## Line 299

````cpp
/// depends on the step. The part that would slow it down is dropped: along a side of the cone,
````

Before: `Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,`

## Line 300

````cpp
/// a line through zero relative velocity, slowing down turns the agent back from its way around.
````

Before: `Vec2 ahead_along_edge(const Body &agent, const Body &met, Vec2 escape, float share, Vec2 direction,`

## Line 308

````cpp
/// The obstacle whose look ahead cuts an acceleration most in keep_clear(), its index, and the
````

Before: `struct Cut {`

## Line 309

````cpp
/// share of the acceleration it leaves; the index is past the end and the share 1 when none does.
````

Before: `struct Cut {`

## Line 315

````cpp
/// The cut of keep_clear() along a line: each obstacle whose widened bounds the agent lies
````

Before: `template <class Obstacle>`

## Line 316

````cpp
/// outside of, and whose look ahead its velocity does not meet now, cuts `acceleration` to the
````

Before: `template <class Obstacle>`

## Line 317

````cpp
/// largest share at which the velocity after the update still does not meet it.
````

Before: `template <class Obstacle>`

## Line 339

````cpp
/// SteerAvoidance::bounded_escape: `acceleration`, the escape's or seek's and separation's, as
````

Before: `template <class Obstacle>`

## Line 340

````cpp
/// one update of `step` may apply it. First slide_along_faces(). Then line_cut(), so that no
````

Before: `template <class Obstacle>`

## Line 341

````cpp
/// update carries the velocity across the edge of an obstacle's look ahead into the cone of
````

Before: `template <class Obstacle>`

## Line 342

````cpp
/// velocities that meet it; the rest slides along that edge (slid_along_edge()), and the result
````

Before: `template <class Obstacle>`

## Line 343

````cpp
/// is cut once more. Without the slide, seek at the edge would stand still in every direction:
````

Before: `template <class Obstacle>`

## Line 344

````cpp
/// a mover beside a neighbor could neither speed up nor turn along it. Cutting along a line keeps
````

Before: `template <class Obstacle>`

## Line 345

````cpp
/// what the slide along the faces reached: the velocities that close in on no face form a convex
````

Before: `template <class Obstacle>`

## Line 346

````cpp
/// set, which holds both ends. An obstacle whose cone the update would cross from one side to the
````

Before: `template <class Obstacle>`

## Line 347

````cpp
/// other within it is not seen; one update's change is far smaller than a look ahead.
````

Before: `template <class Obstacle>`

## Line 363

````cpp
/// Whether `met`, the obstacle the look ahead met first, of widened bounds `extent`, is a neighbor
````

Before: `template <class Obstacle>`

## Line 364

````cpp
/// that drives away from `agent` within them (drives_away()), for SteerAvoidance::bounded_escape,
````

Before: `template <class Obstacle>`

## Line 365

````cpp
/// while the agent closes in on no other obstacle whose widened bounds it lies within, which the
````

Before: `template <class Obstacle>`

## Line 366

````cpp
/// escape answers.
````

Before: `template <class Obstacle>`

## Line 385

````cpp
/// SteerAvoidance::bounded_escape within the widened bounds `extent` of `met`, a neighbor that
````

Before: `template <class Obstacle>`

## Line 386

````cpp
/// drives away (driven_away_from()): `acceleration`, seek's and separation's, as without avoidance,
````

Before: `template <class Obstacle>`

## Line 387

````cpp
/// less the part that would have the velocity after the update close in on their nearest face, and
````

Before: `template <class Obstacle>`

## Line 388

````cpp
/// then keep_clear(). The gap grows already; the escape, which aims away and along at top speed
````

Before: `template <class Obstacle>`

## Line 389

````cpp
/// and, inside, tests against the neighbor's velocity, would only drive the agent across its own
````

Before: `template <class Obstacle>`

## Line 390

````cpp
/// way, and where the app holds the agent back each update (i4sim's SAFETY STOP), step by step
````

Before: `template <class Obstacle>`

## Line 391

````cpp
/// toward the neighbor at the acceleration cap. The agent instead goes where it wants, and never
````

Before: `template <class Obstacle>`

## Line 392

````cpp
/// closer to the neighbor: it takes the whole correction, as reciprocal() gives a neighbor that
````

Before: `template <class Obstacle>`

## Line 393

````cpp
/// moves away.
````

Before: `template <class Obstacle>`

## Line 407

````cpp
/// SteerAvoidance::bounded_escape once the look ahead met `obstacle` first, of widened bounds
````

Before: `float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,`

## Line 408

````cpp
/// `extent`: the share of `escape`, the escape's acceleration, at which the agent's velocity
````

Before: `float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,`

## Line 409

````cpp
/// after the update just stops heading into it (heads_into()), and so does not overshoot the
````

Before: `float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,`

## Line 410

````cpp
/// edge, which seek would then turn it back across. Whole where the agent's own velocity does
````

Before: `float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,`

## Line 411

````cpp
/// not head into it, as when the look ahead went along the desired one, or where the whole
````

Before: `float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,`

## Line 412

````cpp
/// update does not take it out.
````

Before: `float escape_share(const Body &agent, const Body &obstacle, Vec2 escape, Vec2 extent, const Steering &s,`

## Line 426

````cpp
/// SteerAvoidance::bounded_escape from `met`, the obstacle the look ahead met first, of widened
````

Before: `template <class Obstacle>`

## Line 427

````cpp
/// bounds `extent`, toward `avoid_velocity`: the escape's acceleration, relaxed over `response`
````

Before: `template <class Obstacle>`

## Line 428

````cpp
/// and capped, cut to escape_share() and then by keep_clear().
````

Before: `template <class Obstacle>`

## Line 438

````cpp
// Within the bounds, closing in on their nearest face: the cut stops only the closing in,
````

Before: `acceleration =`

## Line 439

````cpp
// and the part of the escape along the face is kept whole. Cut along its whole line, an
````

Before: `acceleration =`

## Line 440

````cpp
// escape from a neighbor that creeps closer would shrink to the creep, and the agent stand.
````

Before: `acceleration =`

## Line 451

````cpp
/// The side along which the escape passes an obstacle of outward normal `normal`, for an agent
````

Before: `Vec2 passing_side(Vec2 normal, Vec2 offset) {`

## Line 452

````cpp
/// whose target lies at `offset` from it: a consistent passing side relative to the goal.
````

Before: `Vec2 passing_side(Vec2 normal, Vec2 offset) {`

## Line 453

````cpp
/// Choosing the side closest to the goal flips every time a centered agent crosses its ray.
````

Before: `Vec2 passing_side(Vec2 normal, Vec2 offset) {`

## Line 459

````cpp
/// SteerAvoidance::bounded_escape within the widened bounds of `met`, the obstacle met first, or
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 460

````cpp
/// around it toward a goal it blocks: the side along which the agent passes it, `tangent`, the
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 461

````cpp
/// side of passing_side(), or its opposite. The side the agent already moves along, relative to
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 462

````cpp
/// `met`, faster than `travel_speed`, so that it passes along one side to the end; else the side
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 463

````cpp
/// of `target` from the center of `met`, the short way around it, which points away from a wall
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 464

````cpp
/// the goal lies clear of, a wall steer() does not see; else `tangent`. passing_side() alone turns
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 465

````cpp
/// with the goal and not with the way out: flat against a wall beside a neighbor, it can point
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 466

````cpp
/// into the wall, where the agent would stand. The side of the target from the agent, not from
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 467

````cpp
/// `met`, would flip each update for an agent level with its target that steps to either side.
````

Before: `Vec2 chosen_side(const Body &agent, const Body &met, Vec2 tangent, Vec2 target, const Steering &s) {`

## Line 476

````cpp
/// The outward normal, in the obstacle's frame, of the face of widened bounds `extent` that an
````

Before: `Vec2 facing_face(Vec2 origin, Vec2 extent) {`

## Line 477

````cpp
/// agent at `origin`, outside them, lies in front of: of the axis on which it lies farthest out.
````

Before: `Vec2 facing_face(Vec2 origin, Vec2 extent) {`

## Line 478

````cpp
/// The look ahead along the desired velocity can enter by either face near a corner, and would
````

Before: `Vec2 facing_face(Vec2 origin, Vec2 extent) {`

## Line 479

````cpp
/// turn the way around from one face to the other and back between updates.
````

Before: `Vec2 facing_face(Vec2 origin, Vec2 extent) {`

## Line 486

````cpp
/// How far an agent at `origin`, in an obstacle's frame, moves along `local`, a unit vector along
````

Before: `float to_face_end(Vec2 origin, Vec2 extent, Vec2 local) {`

## Line 487

````cpp
/// one of that frame's axes, to the end of the face of widened bounds `extent` that runs along it:
````

Before: `float to_face_end(Vec2 origin, Vec2 extent, Vec2 local) {`

## Line 488

````cpp
/// where it passes them on that side.
````

Before: `float to_face_end(Vec2 origin, Vec2 extent, Vec2 local) {`

## Line 494

````cpp
/// How far a box of half extents `half` at `center` moves along the unit direction `direction`
````

Before: `float wall_distance(Vec2 center, Vec2 half, Vec2 direction, const Segment &wall) {`

## Line 495

````cpp
/// before its inside overlaps `wall`; infinity where it never does. Touching is no overlap: a box
````

Before: `float wall_distance(Vec2 center, Vec2 half, Vec2 direction, const Segment &wall) {`

## Line 496

````cpp
/// flush against a wall that moves along it never meets it. Where the box overlaps the wall already,
````

Before: `float wall_distance(Vec2 center, Vec2 half, Vec2 direction, const Segment &wall) {`

## Line 497

````cpp
/// zero when `direction` heads deeper toward the wall's line, else infinity. A slab test over the
````

Before: `float wall_distance(Vec2 center, Vec2 half, Vec2 direction, const Segment &wall) {`

## Line 498

````cpp
/// axes of the box and the normal of the wall, the sides of the convex sum of the two.
````

Before: `float wall_distance(Vec2 center, Vec2 half, Vec2 direction, const Segment &wall) {`

## Line 526

````cpp
/// How far a point at `origin`, in an obstacle's frame, moves along the unit direction `local`
````

Before: `float bounds_distance(Vec2 origin, Vec2 local, Vec2 extent) {`

## Line 527

````cpp
/// before it enters widened bounds `extent`; infinity where it never does. Moving along a face it
````

Before: `float bounds_distance(Vec2 origin, Vec2 local, Vec2 extent) {`

## Line 528

````cpp
/// lies on or beside never enters them. On or inside them, zero when `local` closes in on their
````

Before: `float bounds_distance(Vec2 origin, Vec2 local, Vec2 extent) {`

## Line 529

````cpp
/// nearest face, else infinity.
````

Before: `float bounds_distance(Vec2 origin, Vec2 local, Vec2 extent) {`

## Line 550

````cpp
/// Whether one of `walls` closes the unit direction `direction` to `agent` before it moves `reach`
````

Before: `bool wall_closes(const Body &agent, Vec2 direction, float reach, std::span<const Segment> walls) {`

## Line 551

````cpp
/// along it: the agent's bounds would meet the wall sooner (wall_distance()).
````

Before: `bool wall_closes(const Body &agent, Vec2 direction, float reach, std::span<const Segment> walls) {`

## Line 562

````cpp
/// Whether another of `obstacles` than `met` and `agent` itself closes the unit direction `direction` to
````

Before: `template <class Obstacle>`

## Line 563

````cpp
/// `agent` before it moves `reach` along it: the agent would enter its widened bounds sooner or, within them,
````

Before: `template <class Obstacle>`

## Line 564

````cpp
/// close in on them (bounds_distance()).
````

Before: `template <class Obstacle>`

## Line 578

````cpp
/// Whether `side`, a world unit vector along a face of `met`, of widened bounds `extent`, is closed
````

Before: `template <class Obstacle>`

## Line 579

````cpp
/// to `agent` before it moves along it to the end of that face, where it would pass `met`: by one
````

Before: `template <class Obstacle>`

## Line 580

````cpp
/// of `walls`, which its bounds would meet, or by another of `obstacles`, whose widened bounds it
````

Before: `template <class Obstacle>`

## Line 581

````cpp
/// would enter or, within them, close in on. A wall has no clearance and no push of its own; it
````

Before: `template <class Obstacle>`

## Line 582

````cpp
/// only tells steer() that a way out ends in it, as a corridor too narrow for two does. Where the
````

Before: `template <class Obstacle>`

## Line 583

````cpp
/// agent stands, as a neighbor that may move later stands now.
````

Before: `template <class Obstacle>`

## Line 594

````cpp
/// Whether `agent` gives way to `met`, a neighbor that moves, where every way past it is closed:
````

Before: `bool gives_way(const Body &agent, const Body &met) {`

## Line 595

````cpp
/// the one whose position is lexicographically smaller, x before y, and on equal positions the one
````

Before: `bool gives_way(const Body &agent, const Body &met) {`

## Line 596

````cpp
/// whose velocity is, gives way. Both see the same order whichever steers first, and neither needs
````

Before: `bool gives_way(const Body &agent, const Body &met) {`

## Line 597

````cpp
/// an identity; equal in every component, both give way.
````

Before: `bool gives_way(const Body &agent, const Body &met) {`

## Line 604

````cpp
/// Whether `agent` steps out of the way of `met` where each one's goal lies within the other's
````

Before: `bool yields_to(const Body &agent, const Body &met) {`

## Line 605

````cpp
/// widened bounds, for step_aside(): the smaller of the two by bounding radius, and on equal radii
````

Before: `bool yields_to(const Body &agent, const Body &met) {`

## Line 606

````cpp
/// the one that gives_way(); step_aside() says when the other steps aside too. Both read the same
````

Before: `bool yields_to(const Body &agent, const Body &met) {`

## Line 607

````cpp
/// two bodies, so exactly one of them yields, whichever steers first, unless they are equal in every
````

Before: `bool yields_to(const Body &agent, const Body &met) {`

## Line 608

````cpp
/// component that gives_way() reads.
````

Before: `bool yields_to(const Body &agent, const Body &met) {`

## Line 614

````cpp
/// The way a back off from `other`, for SteerAvoidance::bounded_escape, may not take: the unit
````

Before: `Vec2 heading_of(const Body &other, const Steering &s) {`

## Line 615

````cpp
/// direction of `other`'s velocity where it moves faster than `travel_speed`, else zero. steer()
````

Before: `Vec2 heading_of(const Body &other, const Steering &s) {`

## Line 616

````cpp
/// reads no neighbor's goal or desired velocity, which it is not always given; its velocity is where
````

Before: `Vec2 heading_of(const Body &other, const Steering &s) {`

## Line 617

````cpp
/// it goes.
````

Before: `Vec2 heading_of(const Body &other, const Steering &s) {`

## Line 623

````cpp
/// Whether `direction`, a unit vector or zero, may carry a back off of an agent from a neighbor:
````

Before: `bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {`

## Line 624

````cpp
/// nonzero, not toward the neighbor, against `away`, the outward normal of the face of its widened
````

Before: `bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {`

## Line 625

````cpp
/// bounds the agent backs off from, and, unless `across`, not along `heading`, the neighbor's
````

Before: `bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {`

## Line 626

````cpp
/// heading_of(), where the agent would only stay in its way. `across` marks the direction built
````

Before: `bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {`

## Line 627

````cpp
/// perpendicular to `heading`, whose rounding may leave a trace along it.
````

Before: `bool may_back_off(Vec2 direction, Vec2 away, Vec2 heading, bool across) {`

## Line 632

````cpp
/// The directions of a back off from a neighbor of heading `heading` (heading_of()), after the
````

Before: `std::array<Vec2, 3> back_offs(Vec2 approach, Vec2 away, Vec2 heading) {`

## Line 633

````cpp
/// agent's own approach `approach`: `away` less its part along `heading`, out of the neighbor's
````

Before: `std::array<Vec2, 3> back_offs(Vec2 approach, Vec2 away, Vec2 heading) {`

## Line 634

````cpp
/// way, then against `heading`. Each a unit vector, or zero where it has none.
````

Before: `std::array<Vec2, 3> back_offs(Vec2 approach, Vec2 away, Vec2 heading) {`

## Line 639

````cpp
/// The outward normal, in world space, of the face of `other`'s widened bounds that `body` backs
````

Before: `Vec2 away_from(const Body &body, const Body &other, const Steering &s) {`

## Line 640

````cpp
/// off from: their nearest face where it lies within them, else the face it lies in front of.
````

Before: `Vec2 away_from(const Body &body, const Body &other, const Steering &s) {`

## Line 641

````cpp
/// Both bodies of a pair compute it alike, from the two bodies alone.
````

Before: `Vec2 away_from(const Body &body, const Body &other, const Steering &s) {`

## Line 649

````cpp
/// Whether `body` can back off from `other` where both are closed in, for gives_way_bounded(): one
````

Before: `bool can_back_off(const Body &body, const Body &other, std::span<const Segment> walls, const Steering &s) {`

## Line 650

````cpp
/// of back_offs() after its own approach, against its velocity, is allowed (may_back_off()) and
````

Before: `bool can_back_off(const Body &body, const Body &other, std::span<const Segment> walls, const Steering &s) {`

## Line 651

````cpp
/// no wall closes it within twice its bounding radius, the room that lets `other` by. It reads
````

Before: `bool can_back_off(const Body &body, const Body &other, std::span<const Segment> walls, const Steering &s) {`

## Line 652

````cpp
/// only the two bodies and `walls`, so each of the pair decides it alike for both.
````

Before: `bool can_back_off(const Body &body, const Body &other, std::span<const Segment> walls, const Steering &s) {`

## Line 664

````cpp
/// gives_way() for SteerAvoidance::bounded_escape: where exactly one of the two can back off
````

Before: `bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,`

## Line 665

````cpp
/// (can_back_off()), that one gives way, and the other keeps to its goal; else gives_way(). In a
````

Before: `bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,`

## Line 666

````cpp
/// crossing, the one that came into the mouth of the arm the other heads for could only back off
````

Before: `bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,`

## Line 667

````cpp
/// into that arm, ahead of the other, and end shut in behind it; the other backs off the way it
````

Before: `bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,`

## Line 668

````cpp
/// came instead. Both decide it from the same two bodies and walls, whichever steers first.
````

Before: `bool gives_way_bounded(const Body &agent, const Body &met, std::span<const Segment> walls,`

## Line 675

````cpp
/// The unit direction in which `agent` backs off from `met`, past the face of outward normal
````

Before: `template <class Obstacle>`

## Line 676

````cpp
/// `away`, where every side is closed: the way it came, against `desired`, else the first of
````

Before: `template <class Obstacle>`

## Line 677

````cpp
/// back_offs() after the way against its velocity; the first that may_back_off() allows and that
````

Before: `template <class Obstacle>`

## Line 678

````cpp
/// neither a wall nor another of `obstacles` closes within twice its bounding radius
````

Before: `template <class Obstacle>`

## Line 679

````cpp
/// (wall_closes(), neighbor_closes()). `away` itself where all are closed, as before. Straight
````

Before: `template <class Obstacle>`

## Line 680

````cpp
/// away alone can run along the heading of `met`, into the way that one takes, and end with the
````

Before: `template <class Obstacle>`

## Line 681

````cpp
/// agent shut in ahead of it.
````

Before: `template <class Obstacle>`

## Line 699

````cpp
/// SteerAvoidance::bounded_escape for `agent`, outside the widened bounds `extent` of `met`, which
````

Before: `template <class Obstacle>`

## Line 700

````cpp
/// hold its goal: the unit direction in which it steps out of the way of `met`, or zero where it
````

Before: `template <class Obstacle>`

## Line 701

````cpp
/// cannot; step_aside() decides whether it does. Where the agent waited at their edge, a neighbor
````

Before: `template <class Obstacle>`

## Line 702

````cpp
/// whose way to `met_goal`, its own goal, ran through the agent waited too, for good (i4sim,
````

Before: `template <class Obstacle>`

## Line 703

````cpp
/// Kinetra-Lab#244 step 11: mover 8 waiting on its goal within mover 9, mover 9 heading north
````

Before: `template <class Obstacle>`

## Line 704

````cpp
/// through it). The way of `met` is its lane: the widened bounds swept from `met` toward `met_goal`.
````

Before: `template <class Obstacle>`

## Line 705

````cpp
/// The agent steps across it where it lies within it, ahead of `met` and short of `met_goal`, and no
````

Before: `template <class Obstacle>`

## Line 706

````cpp
/// wall ends the way of `met` before the agent. It steps to the nearer side of the lane, the one it
````

Before: `template <class Obstacle>`

## Line 707

````cpp
/// lies on from its middle, as far as the lane's half width, slow enough to stop there; where that is
````

Before: `template <class Obstacle>`

## Line 708

````cpp
/// closed, to the other; where both are, it leads `met` ahead along the lane first, along one straight
````

Before: `template <class Obstacle>`

## Line 709

````cpp
/// line to a point out of it, the shortest lead first, at most to `met_goal`; on the middle, the side
````

Before: `template <class Obstacle>`

## Line 710

````cpp
/// of the lexicographically smaller direction, x before y, for the agent that gives_way(), else the
````

Before: `template <class Obstacle>`

## Line 711

````cpp
/// other, less any part toward the face of `met` it lies in front of. A side is closed where a wall or
````

Before: `template <class Obstacle>`

## Line 712

````cpp
/// another of `obstacles` ends it before the agent leaves the lane (wall_closes(), neighbor_closes());
````

Before: `template <class Obstacle>`

## Line 713

````cpp
/// then the other side, and where both are closed it stands. Without a goal of `met`, a fixed `met` or
````

Before: `template <class Obstacle>`

## Line 714

````cpp
/// one whose goal is its position, it stands as before: steer() cannot tell a neighbor parked on its
````

Before: `template <class Obstacle>`

## Line 715

````cpp
/// own goal, where stepping aside only moves the agent away from its goal, from one held up by the
````

Before: `template <class Obstacle>`

## Line 716

````cpp
/// agent. It reads only the two bodies, `met_goal`, `walls` and `obstacles`, so it is the same
````

Before: `template <class Obstacle>`

## Line 717

````cpp
/// whichever steers first.
````

Before: `template <class Obstacle>`

## Line 723

````cpp
/// Leads that step_out() tries, in equal parts of the way left to the neighbor's goal: eight, a
````

Before: `constexpr int lead_steps = 8;`

## Line 724

````cpp
/// part of about 30 mm for a neighbor 250 mm short of its goal, finer than a mover's half width.
````

Before: `constexpr int lead_steps = 8;`

## Line 746

````cpp
// Never toward `met`: the lane turns as `met` moves, and across a lane turned toward the agent a
````

Before: `const Vec2 face = rotated(facing_face(local_origin(agent, met), extent), met.angle);`

## Line 747

````cpp
// step aside closes in on the face it lies in front of, where it ran within the clearance.
````

Before: `const Vec2 face = rotated(facing_face(local_origin(agent, met), extent), met.angle);`

## Line 749

````cpp
// Where walls or neighbors close both sides beside the agent, it may lead `met` ahead along the
````

Before: `const float room = length(way) - ahead;`

## Line 750

````cpp
// lane first, to where one opens: i4sim's mover 8 had a wall to its west, which ended 81 mm
````

Before: `const float room = length(way) - ahead;`

## Line 751

````cpp
// ahead, and a parked mover to its east. Each way is one straight line from the agent to a
````

Before: `const float room = length(way) - ahead;`

## Line 752

````cpp
// point out of the lane, at most as far ahead as the goal of `met`, the shortest lead first.
````

Before: `const float room = length(way) - ahead;`

## Line 766

````cpp
// Slow enough to stop where it leaves the lane, within `max_acceleration`: at
````

Before: `return direction * std::min(s.max_speed, std::sqrt(2 * s.max_acceleration * reach));`

## Line 767

````cpp
// `max_speed` it ran past, met another neighbor there and slid along it, away.
````

Before: `return direction * std::min(s.max_speed, std::sqrt(2 * s.max_acceleration * reach));`

## Line 774

````cpp
/// step_out() for `agent`, whose own goal is `agent_goal` where known, where it may step aside. Where
````

Before: `template <class Obstacle>`

## Line 775

````cpp
/// `met_goal` lies within the agent's widened bounds seen from `met`, each holds the other's goal
````

Before: `template <class Obstacle>`

## Line 776

````cpp
/// (i4sim 8640x4800, seed 12, Kinetra-Lab#244 step 11: movers 25 and 93, 2 mm apart, both stood for
````

Before: `template <class Obstacle>`

## Line 777

````cpp
/// 500 s): the one that yields_to() the other steps aside, and the other waits only while it sees that
````

Before: `template <class Obstacle>`

## Line 778

````cpp
/// one move out of its way, faster than `travel_speed` along the step that one would take as far as
````

Before: `template <class Obstacle>`

## Line 779

````cpp
/// the agent sees it with its own `obstacles` and `walls` (step_out() from that one's side); else it
````

Before: `template <class Obstacle>`

## Line 780

````cpp
/// steps aside too. Once it moves along its own step faster than `travel_speed`, it carries the step on
````

Before: `template <class Obstacle>`

## Line 781

````cpp
/// until it is out of the lane. The one that yields may not step aside at all: i4sim's mover 8, which
````

Before: `template <class Obstacle>`

## Line 782

````cpp
/// gives way by position, stood flush against a wall in a corner, heading for a waypoint that it moved
````

Before: `template <class Obstacle>`

## Line 783

````cpp
/// out of the bounds of mover 9 and so never stepping aside, and 9 waited for it until the end of the
````

Before: `template <class Obstacle>`

## Line 784

````cpp
/// run, where 9 saw no way out for 8 (test-environment, seed 6) and where it saw one along walls that
````

Before: `template <class Obstacle>`

## Line 785

````cpp
/// only 8 is given (seed 27). A step that stopped as soon as 8 seemed free stopped half way, for good.
````

Before: `template <class Obstacle>`

## Line 804

````cpp
/// SteerAvoidance::bounded_escape around `met`, of widened bounds `extent`, an obstacle that
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 805

````cpp
/// blocks the way to the goal while the agent's own velocity does not head into it: the velocity
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 806

````cpp
/// the agent aims for, along `side` at `max_speed`, capped at `max_speed`. Whatever the step, it
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 807

````cpp
/// passes at that speed, where seek alone, cut at the edge of the look ahead, would leave it the
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 808

````cpp
/// speed at which the escape that brought it there ended: just above `travel_speed`, and lower
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 809

````cpp
/// the finer the step. Within one look ahead of the end of the face, beside an obstacle that
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 810

````cpp
/// stands still, it holds the speed it has along the face: speeding up there would only turn it
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 811

````cpp
/// harder around the corner. An obstacle that moves carries the end of its face along, and the
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 812

````cpp
/// speed is not held. It keeps the part of the agent's velocity toward the face, of outward
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 813

````cpp
/// normal `normal`: its own look ahead is clear, and turning that part away would have seek
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 814

````cpp
/// turn it back once the goal is clear, update after update at the edge of that test.
````

Before: `Vec2 around_velocity(const Body &agent, const Body &met, Vec2 extent, Vec2 normal, Vec2 side,`

## Line 827

````cpp
/// SteerAvoidance::bounded_escape once a look ahead met `met`, of widened bounds `extent`, first,
````

Before: `template <class Obstacle>`

## Line 828

````cpp
/// with `normal` the world normal of the face it met: the avoidance acceleration toward `target`.
````

Before: `template <class Obstacle>`

## Line 829

````cpp
/// `around` when the look ahead along the desired velocity met it and the agent's own velocity
````

Before: `template <class Obstacle>`

## Line 830

````cpp
/// does not head into it. At most to the edge: an escape that carries the velocity past the edge
````

Before: `template <class Obstacle>`

## Line 831

````cpp
/// of the look ahead in one update has seek turn it back in the next, the limit cycle of a coarse
````

Before: `template <class Obstacle>`

## Line 832

````cpp
/// step. Nor into another obstacle's: the escape answers the obstacle met first alone, and could
````

Before: `template <class Obstacle>`

## Line 833

````cpp
/// otherwise drive the agent into a second one, as into a corner. `desired` is the velocity seek
````

Before: `template <class Obstacle>`

## Line 834

````cpp
/// aims for, which the agent keeps to where every side is closed and it does not give way.
````

Before: `template <class Obstacle>`

## Line 835

````cpp
/// `met_goal` is the goal of `met` where the caller gave one, which step_aside() reads.
````

Before: `template <class Obstacle>`

## Line 848

````cpp
// A goal within the widened bounds cannot be reached past them: from outside, the escape then
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 849

````cpp
// aims to stand, and the agent rests at their edge, where an escape away and along would slide
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 850

````cpp
// it along the face, away from the goal, for as long as it is there. It stands, the velocity
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 851

````cpp
// relaxing to zero within the acceleration cap: keeping the velocity less the part that closes
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 852

````cpp
// in left an agent drifting at the rest of its speed for as long as it was there, and against a
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 853

````cpp
// neighbor that closed in it backed off along that neighbor's heading, into the way that one
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 854

````cpp
// took (i4sim's crossing, Kinetra-Lab#244: 11 s of drift, then shut in ahead of it). From
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 855

````cpp
// inside, the agent still leaves them: in i4sim a mover within the clearance of the neighbor
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 856

````cpp
// standing on its goal would otherwise stand there, in the way of that neighbor.
````

Before: `const bool goal_within = !inside && within(rotated(target - met.position, -met.angle), extent);`

## Line 868

````cpp
// In the way of a neighbor that heads through the agent, it steps out of that way instead
````

Before: `if (goal_within) {`

## Line 869

````cpp
// (step_aside()), at `max_speed`, and stands once out.
````

Before: `if (goal_within) {`

## Line 875

````cpp
// A side is closed where a wall ends it before the end of the face (wall_closes()), or where
````

Before: `const float standing =`

## Line 876

````cpp
// another neighbor closes it: where the escape along it neither speeds the agent up along it
````

Before: `const float standing =`

## Line 877

````cpp
// nor leaves it moving along it, each by more than the standing guard in the update; a slide
````

Before: `const float standing =`

## Line 878

````cpp
// along that neighbor's face leaves a rounding rest. Within the bounds, an escape that does
````

Before: `const float standing =`

## Line 879

````cpp
// not speed the agent up along its side at all closes it too, and the agent takes the other.
````

Before: `const float standing =`

## Line 880

````cpp
// The escape must not stand while the other side is free: an agent between two neighbors
````

Before: `const float standing =`

## Line 881

````cpp
// whose way out along the chosen side a third one closes takes the other.
````

Before: `const float standing =`

## Line 895

````cpp
// Every side is closed: the agent backs off from `met`, where it would otherwise stand in its
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 896

````cpp
// way, or against one that moves, where both may be closed in, it gives way by
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 897

````cpp
// gives_way_bounded() and the other keeps to its goal: it aims for `desired` less the part
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 898

````cpp
// that would close in on the one giving way faster than that one moves away, and so follows it
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 899

````cpp
// out, cut at the edge as every escape is, against a neighbor that may move by the reciprocal
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 900

````cpp
// share. The back off is an escape whole, the way it came or out of the way of `met`
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 901

````cpp
// (back_off_direction()), else straight away from the face: cut at the edge, it would only
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 902

````cpp
// brake the approach, and two movers head-on would both creep to a stand at the clearance.
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 903

````cpp
// Only keep_clear() cuts it, so that it backs into no other obstacle; where neighbors close the
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 904

````cpp
// way back too, it stands.
````

Before: `const Vec2 away = inside ? rotated(nearest_face(origin, extent), met.angle) : normal;`

## Line 915

````cpp
/// Float steps by which past_face() moves a waypoint past the edge at most: the rotation into the
````

Before: `constexpr int edge_nudges = 8;`

## Line 916

````cpp
/// obstacle's frame and back, and the sum with its position, can leave the point on the edge or a
````

Before: `constexpr int edge_nudges = 8;`

## Line 917

````cpp
/// step inside, and the bounds count their edge as within.
````

Before: `constexpr int edge_nudges = 8;`

## Line 920

````cpp
/// Whether `point` lies within the widened bounds `extent` of `obstacle`, on their edge included.
````

Before: `bool holds(const Body &obstacle, Vec2 extent, Vec2 point) {`

## Line 925

````cpp
/// `point`, within the widened bounds `extent` of `obstacle`, moved across the face of outward
````

Before: `Vec2 past_face(const Body &obstacle, Vec2 extent, Vec2 point, Vec2 face, float stop_radius) {`

## Line 926

````cpp
/// normal `face`, in the obstacle's frame, to `stop_radius` past it, and then by at most
````

Before: `Vec2 past_face(const Body &obstacle, Vec2 extent, Vec2 point, Vec2 face, float stop_radius) {`

## Line 927

````cpp
/// `edge_nudges` float steps outward until the bounds no longer hold it.
````

Before: `Vec2 past_face(const Body &obstacle, Vec2 extent, Vec2 point, Vec2 face, float stop_radius) {`

## Line 943

````cpp
/// SteerAvoidance::bounded_escape for a target that is a waypoint on the way and not where the trip
````

Before: `template <class Obstacle>`

## Line 944

````cpp
/// ends (Steering::final_target false): `target`, where the widened bounds of one or more of
````

Before: `template <class Obstacle>`

## Line 945

````cpp
/// `obstacles` hold it, moved across one face of one of those bounds to `stop_radius` past their
````

Before: `template <class Obstacle>`

## Line 946

````cpp
/// edge (past_face()): the nearest point the agent can reach and stop at, arriving within
````

Before: `template <class Obstacle>`

## Line 947

````cpp
/// `stop_radius`, without entering them. A waypoint within a parked neighbor's bounds left the agent
````

Before: `template <class Obstacle>`

## Line 948

````cpp
/// standing at the edge it met first, as before its goal, until the route was planned again (i4sim,
````

Before: `template <class Obstacle>`

## Line 949

````cpp
/// Kinetra-Lab#244 step 11: mover 8 for 5 s, 34 mm from mover 9, its waypoint (840, 600) within the
````

Before: `template <class Obstacle>`

## Line 950

````cpp
/// bounds of 9); now it goes around to that point, and the caller's route passes the waypoint from
````

Before: `template <class Obstacle>`

## Line 951

````cpp
/// there. Of the four faces of every bounds that hold the target, the point clear of every
````

Before: `template <class Obstacle>`

## Line 952

````cpp
/// obstacle's bounds is taken, the shortest move first, and on an equal move the lexicographically
````

Before: `template <class Obstacle>`

## Line 953

````cpp
/// smaller point, x before y; where none is clear, the shortest move by the same order. It reads
````

Before: `template <class Obstacle>`

## Line 954

````cpp
/// the set of bounds and not their order: moved out of one obstacle after another, in their order,
````

Before: `template <class Obstacle>`

## Line 955

````cpp
/// the point depended on that order where two held it, and i4sim's movers passed a waypoint by
````

Before: `template <class Obstacle>`

## Line 956

````cpp
/// paths up to 439 mm apart as their order reversed.
````

Before: `template <class Obstacle>`

## Line 998

````cpp
/// Whether `x` comes before `y` in canonically_before(): by value, and -0 before +0, which compare
````

Before: `bool before(float x, float y) {`

## Line 999

````cpp
/// equal but can steer apart.
````

Before: `bool before(float x, float y) {`

## Line 1004

````cpp
/// The order in which steer() takes `obstacles` where their order would otherwise change its result:
````

Before: `bool canonically_before(const Body &x, Vec2 x_goal, const Body &y, Vec2 y_goal) {`

## Line 1005

````cpp
/// whether `x`, of goal `x_goal`, comes before `y`, of goal `y_goal`, by every field steer() reads of
````

Before: `bool canonically_before(const Body &x, Vec2 x_goal, const Body &y, Vec2 y_goal) {`

## Line 1006

````cpp
/// an obstacle, position first, x before y. Two obstacles equal in all of them steer alike in either
````

Before: `bool canonically_before(const Body &x, Vec2 x_goal, const Body &y, Vec2 y_goal) {`

## Line 1007

````cpp
/// order. The goal reads zero where none was given.
````

Before: `bool canonically_before(const Body &x, Vec2 x_goal, const Body &y, Vec2 y_goal) {`

## Line 1030

````cpp
/// steer_validated() under SteerAvoidance::bounded_escape, with `obstacles` and their `goals` taken
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1031

````cpp
/// in canonically_before() order, whatever order the caller passed; validates each obstacle when
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1032

````cpp
/// `Validate`. The escape and its cuts take obstacles one after another, in their order
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1033

````cpp
/// (slide_along_faces(), line_cut(), the first of equal look ahead hits), and two orders of the
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1034

````cpp
/// same scene steered apart, bit by bit and then by whole paths (i4sim, pressure-lane-intrusion,
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1035

````cpp
/// 200 steps per second: the same three movers arrived 1.1 s apart as their order reversed; a
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1036

````cpp
/// permutation test of crowded scenes found a quarter of them order-dependent, for the trip's end
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1037

````cpp
/// as for a waypoint). The encounter still names the caller's index.
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1067

````cpp
/// steer_forces() after the agent's validation; validates each obstacle when `Validate`. With
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1068

````cpp
/// `Explain` false, as for steer(), which returns the acceleration alone, it leaves `desired`
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1069

````cpp
/// and `encounter` empty: they would cost every call of a headless run and change nothing.
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1070

````cpp
///
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1071

````cpp
/// `step` is the update that an exact relaxation integrates over: `Steering::step` for steer(),
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1072

````cpp
/// the `dt` of reciprocal_steer().
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1103

````cpp
// The time seek and avoidance divide their velocity gap by: `response_time` itself when
````

Before: `const float response = relaxation_time(s.response_time, step, s.relaxation);`

## Line 1104

````cpp
// linear, bit for bit, so the default keeps every earlier result.
````

Before: `const float response = relaxation_time(s.response_time, step, s.relaxation);`

## Line 1106

````cpp
// A waypoint on the way is not stood before: the agent heads for the nearest point clear of
````

Before: `const Vec2 waypoint_given = target;`

## Line 1107

````cpp
// every obstacle whose widened bounds hold it, and every rule below reads that point. The
````

Before: `const Vec2 waypoint_given = target;`

## Line 1108

````cpp
// default `final_target` skips this, bit for bit.
````

Before: `const Vec2 waypoint_given = target;`

## Line 1143

````cpp
// The separation loop above validated every obstacle, or they were valid already.
````

Before: `Vec2 nearest_extent{};`

## Line 1144

````cpp
// The widened extent of the nearest hit, which the bounded escape reads.
````

Before: `Vec2 nearest_extent{};`

## Line 1146

````cpp
// Which obstacles a look ahead tests: `every` one; `beyond`, only those whose widened bounds
````

Before: `enum class Looked { every, beyond, holding };`

## Line 1147

````cpp
// the target lies outside of, that the agent could pass to reach it; `holding`, only those
````

Before: `enum class Looked { every, beyond, holding };`

## Line 1148

````cpp
// that may move and whose widened bounds hold the target, which step_aside() answers.
````

Before: `enum class Looked { every, beyond, holding };`

## Line 1163

````cpp
// An obstacle whose widened bounds hold the waypoint as given lies just behind the point
````

Before: `if (waypoint && hit * length(along) >= distance && holds(obstacle, extent, waypoint_given))`

## Line 1164

````cpp
// it was moved to: a look ahead that meets it no sooner than the agent travels to that
````

Before: `if (waypoint && hit * length(along) >= distance && holds(obstacle, extent, waypoint_given))`

## Line 1165

````cpp
// point does not block the way, else the agent would go around it, away from the point
````

Before: `if (waypoint && hit * length(along) >= distance && holds(obstacle, extent, waypoint_given))`

## Line 1166

````cpp
// it heads for. Exactly the obstacles that hold the waypoint, whatever their order.
````

Before: `if (waypoint && hit * length(along) >= distance && holds(obstacle, extent, waypoint_given))`

## Line 1169

````cpp
// Nor does a standing obstacle that a look ahead along the desired velocity meets no
````

Before: `if (bounded && along == desired && hit * length(along) >= distance &&`

## Line 1170

````cpp
// sooner than the agent reaches its target: the agent stops there or passes on along
````

Before: `if (bounded && along == desired && hit * length(along) >= distance &&`

## Line 1171

````cpp
// the caller's route, which may turn before the obstacle. Taken as blocking, it closed
````

Before: `if (bounded && along == desired && hit * length(along) >= distance &&`

## Line 1172

````cpp
// every side of i4sim's mover 77, its waypoint 15 mm ahead and a parked mover 62 mm
````

Before: `if (bounded && along == desired && hit * length(along) >= distance &&`

## Line 1173

````cpp
// ahead, and the mover backed off into the goal of the mover waiting behind it, for
````

Before: `if (bounded && along == desired && hit * length(along) >= distance &&`

## Line 1174

````cpp
// 500 s (Kinetra-Lab#244 step 11, 8640x4800, seed 25).
````

Before: `if (bounded && along == desired && hit * length(along) >= distance &&`

## Line 1188

````cpp
// Given the neighbors' goals, the bounded escape answers a neighbor that holds the goal and may
````

Before: `const bool holding = bounded && !goals.empty();`

## Line 1189

````cpp
// move, which the look ahead along the desired velocity meets, before any other: the agent
````

Before: `const bool holding = bounded && !goals.empty();`

## Line 1190

````cpp
// steps out of its way or stands at its edge. Its own look ahead meets another neighbor first
````

Before: `const bool holding = bounded && !goals.empty();`

## Line 1191

````cpp
// as it steps aside along that one's face, faster than `travel_speed`, and the escape from that
````

Before: `const bool holding = bounded && !goals.empty();`

## Line 1192

````cpp
// one carried it on at `max_speed` past the end of the lane; with the agent's own look ahead
````

Before: `const bool holding = bounded && !goals.empty();`

## Line 1193

````cpp
// clear, seek would turn it back into the lane.
````

Before: `const bool holding = bounded && !goals.empty();`

## Line 1200

````cpp
// The bounded escape goes around an obstacle that blocks the way to the goal while the
````

Before: `Vec2 looked = held ? desired : travel;`

## Line 1201

````cpp
// agent's own velocity does not head into it: one that the look ahead along the desired
````

Before: `Vec2 looked = held ? desired : travel;`

## Line 1202

````cpp
// velocity meets, the agent's own look ahead being clear of it or, below `travel_speed`,
````

Before: `Vec2 looked = held ? desired : travel;`

## Line 1203

````cpp
// the same look ahead.
````

Before: `Vec2 looked = held ? desired : travel;`

## Line 1207

````cpp
// Below `travel_speed` the look ahead went along the desired velocity already.
````

Before: `bool along_desired = held || length(a.velocity) <= s.travel_speed;`

## Line 1221

````cpp
// The bounded escape keeps seek from carrying the velocity into an obstacle's look ahead
````

Before: `if (bounded)`

## Line 1222

````cpp
// in one update, as it keeps the escape from carrying it out past the edge: an update
````

Before: `if (bounded)`

## Line 1223

````cpp
// ends at the edge from either side, which a finer step only resolves more finely. Seek
````

Before: `if (bounded)`

## Line 1224

````cpp
// alone would step a whole capped update into the cone after each escape, and the agent
````

Before: `if (bounded)`

## Line 1225

````cpp
// would run half that step inside the edge, a bias that grows with the step.
````

Before: `if (bounded)`

## Line 1232

````cpp
// Where the ray met the expanded bounds: the agent along the velocity it tested, the
````

Before: `const Body &obstacle = body_of(obstacles[nearest_index]);`

## Line 1233

````cpp
// obstacle along the velocity that the relative velocity took from it.
````

Before: `const Body &obstacle = body_of(obstacles[nearest_index]);`

## Line 1241

````cpp
// Give avoidance priority over arrival so a direct goal cannot cancel it.
````

Before: `const Vec2 avoid_velocity = normalized(avoidance_normal * 0.8f + tangent) * s.max_speed;`

## Line 1259

````cpp
/// `acceleration`, steer()'s for `agent` over `step`, with each component that would leave the
````

Before: `Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {`

## Line 1260

````cpp
/// velocity after the update subnormal ending it at zero instead. Relaxing a velocity toward zero
````

Before: `Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {`

## Line 1261

````cpp
/// closes a share of the rest in every update and never reaches it: i4sim's movers that stood for
````

Before: `Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {`

## Line 1262

````cpp
/// 500 s kept velocities of 5.6e-45 mm per step, slower than every sum still counts and costly on
````

Before: `Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {`

## Line 1263

````cpp
/// some processors. A velocity of zero or a normal float after the update, or a `step` of zero, under
````

Before: `Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {`

## Line 1264

````cpp
/// which steer() integrates nothing, keeps the acceleration bit for bit.
````

Before: `Vec2 flushed(const Body &agent, Vec2 acceleration, float step) {`

## Line 1273

````cpp
/// steer_validated() for steer() and steer_forces(), its acceleration flushed().
````

Before: `template <bool Validate, bool Explain, class Obstacle>`

## Line 1282

````cpp
/// The body that seek reads for `agent`: its position and velocity. steer_validated() without
````

Before: `Body seeking_body(const AvoidanceAgent &agent) {`

## Line 1283

````cpp
/// obstacles reads nothing else but the bounding radius, which this keeps.
````

Before: `Body seeking_body(const AvoidanceAgent &agent) {`

## Line 1292

````cpp
/// reciprocal_steer_forces(); with `Explain` false, as for reciprocal_steer(), it leaves
````

Before: `template <bool Explain>`

## Line 1293

````cpp
/// `desired` and `alone` empty, which would cost every call of a headless run.
````

Before: `template <bool Explain>`

## Line 1301

````cpp
// No obstacles: avoid_collisions() replaces steer()'s avoidance, so only seek remains, and
````

Before: `const SteerForces seek = steer_validated<false, Explain, Body>(`

## Line 1302

````cpp
// the agent's own fields are validated by avoid_collisions() below.
````

Before: `const SteerForces seek = steer_validated<false, Explain, Body>(`

## Line 1309

````cpp
// The same expression, in the same order, as a caller that adds seek to the velocity
````

Before: `const float time = preferred == PreferredVelocity::response_time ? steering.response_time : dt;`

## Line 1310

````cpp
// itself, so that adopting this changes no bit of its result.
````

Before: `const float time = preferred == PreferredVelocity::response_time ? steering.response_time : dt;`

## Line 1319

````cpp
// namespace
````

Before: `Vec2 steer(const Body &a, Vec2 target, std::span<const Body> obstacles, const Steering &s,`

## Line 1357

````cpp
// namespace kinetra
````
