# Comments of labs/demo/src/world/agent.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/agent.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 22

````cpp
// The route of an earlier trip stays until the next active tick plans this one.
````

Before: `trip_.head_for(destination);`

## Line 53

````cpp
// A wanderer that found no leg chooses one at once.
````

Before: `if (auto *wandering = activity_.get_if<Wandering>(); wandering && !trip_.following())`

## Line 64

````cpp
// A zero component keeps its axis bit for bit, as RouteFollower::translate() does.
````

Before: `if (offset.x != 0) {`

## Line 84

````cpp
// Commanded travel arrives, and so does a wander leg that still has a route.
````

Before: `if (holding() || (wandering() && trip_.route().empty()))`

## Line 125

````cpp
// A leg that ran out of time holds where it is, not at the goal it missed.
````

Before: `if (holding())`

## Line 134

````cpp
// A hold that the time limit started holds where the agent stands.
````

Before: `if (trip_.following())`

## Line 152

````cpp
// Off the field, the route is planned afresh from where the field left the agent.
````

Before: `if (was_on_field)`

## Line 156

````cpp
// A leg is chosen when the last one is over, or when its route was lost and is due again.
````

Before: `const bool lost_leg = trip_.following() && trip_.route().empty() && trip_.replan_in() - dt <= 0;`

## Line 160

````cpp
// The new leg's replan time has just started, so no time passes on it in this tick.
````

Before: `return trip_.advance(body.position, 0, target);`

## Line 170

````cpp
// A switch to route wander plans its first leg at once.
````

Before: `leave_trip(goal());`

## Line 173

````cpp
// The angle drifts by one draw per reference tick, at any tick rate: a random walk whose
````

Before: `wander_drift_due_ += dt;`

## Line 174

````cpp
// spread per second does not depend on the tick, which a draw per tick scaled by the tick
````

Before: `wander_drift_due_ += dt;`

## Line 175

````cpp
// would make shrink at finer ticks.
````

Before: `wander_drift_due_ += dt;`

## Line 186

````cpp
// The target always lies within a narrow cone around the heading, so a body
````

Before: `heading_ = wrapped_angle(heading_ + std::copysign(stall_turn_rate * dt, wander_angle_));`

## Line 187

````cpp
// that avoidance stopped or slowed to a crawl in front of terrain or other
````

Before: `heading_ = wrapped_angle(heading_ + std::copysign(stall_turn_rate * dt, wander_angle_));`

## Line 188

````cpp
// agents would keep aiming into them. It turns on the spot instead, to the
````

Before: `heading_ = wrapped_angle(heading_ + std::copysign(stall_turn_rate * dt, wander_angle_));`

## Line 189

````cpp
// side its wander angle points at, until the way ahead is free.
````

Before: `heading_ = wrapped_angle(heading_ + std::copysign(stall_turn_rate * dt, wander_angle_));`

## Line 198

````cpp
// Blend toward home gradually, so the agent turns back in a curve instead of
````

Before: `const float pull = std::min((away - leash_start) / (wander.range - leash_start), 1.f) *`

## Line 199

````cpp
// reversing at the edge of its range. The pull fades while the body is
````

Before: `const float pull = std::min((away - leash_start) / (wander.range - leash_start), 1.f) *`

## Line 200

````cpp
// stalled: when terrain blocks the straight way home, the agent first walks
````

Before: `const float pull = std::min((away - leash_start) / (wander.range - leash_start), 1.f) *`

## Line 201

````cpp
// out of the pocket it is in, and the pull returns as it travels.
````

Before: `const float pull = std::min((away - leash_start) / (wander.range - leash_start), 1.f) *`

## Line 206

````cpp
// Exactly opposed directions cancel halfway through the blend.
````

Before: `direction = length(blended) > 0 ? blended : homeward;`

## Line 231

````cpp
// Try again after the replan interval.
````

Before: `leave_trip(body.position);`

## Line 235

````cpp
// namespace demo
````
