# The bounded escape: getting movers moving again

Two movers meet in a corridor. One has a wall on its left, the other a parked mover on its right, and both have goals close by. Simple swerving makes them shiver, or stand there forever. The bounded escape is a set of rules that gets them moving again: slide instead of overshoot, go around, back off, step aside. This page walks through those rules, from the simple to the odd.

## Table of contents

- [Slide along the edge](#slide-along-the-edge)
- [Already too close](#already-too-close)
- [Something stands in front of the goal](#something-stands-in-front-of-the-goal)
- [Sides that are closed](#sides-that-are-closed)
- [Only one gives way](#only-one-gives-way)
- [A goal that is too close to someone](#a-goal-that-is-too-close-to-someone)
- [A point along the way](#a-point-along-the-way)
- [The order of the neighbors does not matter](#the-order-of-the-neighbors-does-not-matter)
- [What it costs, and where it ends](#what-it-costs-and-where-it-ends)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Slide along the edge

You choose this behavior with `SteerAvoidance::bounded_escape`, in [`steer`](Engine-navigation-steering). Each obstacle has an enlarged box around it: its own size, plus that of the mover, plus a clearance. The mover looks ahead and sees whether it will run into such a box. The plain escape turns away at full strength, overshoots, sees nothing, and turns back.

The bounded escape stops exactly at the edge. It uses only as much of its acceleration as brings its velocity to the point where it just misses the box. What is left it may use along that edge, to go faster. The same limit holds the other way around: when nothing is ahead and the mover pulls toward its target, it may not turn into a box either.

```mermaid
flowchart TD
    Start{"Already inside<br/>an enlarged box?"} -->|yes| Slide["Give up only the speed<br/>toward its nearest face"]
    Start -->|no| Ahead{"Box ahead?"}
    Ahead -->|no| Seek["Toward the target,<br/>up to the edge of any box"]
    Ahead -->|yes| Side{"Is a side open?"}
    Side -->|yes| Past["Past it on that side,<br/>up to the edge"]
    Side -->|no| Back["Back off, or let<br/>the other back off"]
```

*Takeaway:* every branch is limited, so no single update can carry the mover across an edge.

The mover needs to know how long one update is, so `Steering::step` must be positive.

## Already too close

Inside the enlarged box every look ahead meets it, so "just miss it" means nothing. There the mover gives up only the part of its velocity that goes toward the nearest face, and keeps the rest. It slides along.

It goes around on the side it is already moving to. If it stands still it takes the side where its target is. If that side is closed, it takes the other.

## Something stands in front of the goal

A mover that stands still in front of a parked one must do more than avoid it: it must go around. It drives along the face it stands before, at full speed. Near the end of that face it stops speeding up, because more speed only makes the turn around the corner harder.

One exception saves a lot of trouble. If the mover reaches its target before it reaches the obstacle, the obstacle is not in the way. It simply stops at its target, or its route takes it elsewhere.

## Sides that are closed

Going around on the left is no use if there is a wall. That is why `steer` can take a list of `walls`. They decide only which side is open. They do not push, and they add no clearance, so a mover may still drive close along a wall. The plain escape ignores them.

A side is closed when, before the mover is past the obstacle, it would hit a wall or come too close to another body, or when it would make no headway there.

If both sides are closed, the mover backs off. It tries these ways, and takes the first that is free for twice its own radius:

1. backward, against the way it wants to go;
2. against the way it is moving now;
3. straight away from the obstacle, but out of the way of where that one is heading;
4. against the direction the other is heading.

It never backs off toward the other or in the direction the other drives, because then it would only be pushed along. If none of the four is free, it goes straight away from the obstacle; and if bodies close that too, it stands.

## Only one gives way

Two movers face each other in a corridor that is too narrow. If both back off, nothing is won. So exactly one does:

- If only one of them *can* back off, that one does.
- Otherwise the one with the smaller x does; if those are equal, the smaller y, and then the smaller velocity.

The other follows it out, never faster than it retreats. Both movers work this out from the same two bodies and the walls, so they agree without speaking, and it makes no difference which of them is computed first. Two bodies with exactly the same position and velocity both give way.

Moving neighbors share the work in general. Against a body that is not fixed, the mover takes half of the correction and trusts the other to take the other half. Inside the enlarged box that holds only while both come closer. If the neighbor stands or drives away, the mover does all of it.

If a neighbor inside the enlarged box is driving away, the mover does not flee from it. It goes on toward its own target, and does not accelerate after that neighbor.

## A goal that is too close to someone

Sometimes the target itself lies within the enlarged box of a parked body. The mover cannot reach it without coming too close. It goes to the edge and waits there. Standing is right here: sliding along would only take it away from its goal.

But what if the other is waiting too, because our mover stands in *its* way? That cannot be seen from the bodies alone. If you pass each neighbor's goal in `goals`, the mover does see it. It then steps sideways out of the lane between the neighbor and its goal, or runs ahead a little to where it can. When it is out of the lane, it stops.

```mermaid
flowchart LR
    Wait["I wait at the edge<br/>of my neighbor"] --> Goals{"Do I stand between<br/>it and its goal?"}
    Goals -->|"no, or not told"| Stay["Keep waiting"]
    Goals -->|yes| Aside["Step out of its lane"]
    Aside --> Passed["It passes"] --> Go["I go to my goal"]
```

*Takeaway:* without `goals` two polite movers can wait for each other forever.

If each stands on the goal of the other, the smaller one steps aside, and of two equal ones the one that gives way by position. The other waits only while it sees that this is really happening; otherwise it steps aside as well.

## A point along the way

A route may pass a parked mover so closely that one of its points lies inside the enlarged box. As a goal, that point would stop the mover at the edge. As a point along the way it should not.

Tell `steer` which of the two it is. `Steering::final_target` is true by default; set it to false for a point on the way. The mover then aims for a spot just outside the box, the nearest one that is free of every other box too. The game must let the mover pass the point from there. A [follower](Engine-navigation-following#where-to-steer) that sees the next point does so. A rule that asks the mover to touch the point does not.

## The order of the neighbors does not matter

The rules take obstacles one after another, so their order could change the result. To prevent that, the bounded escape first sorts them by position. You get the same answer, bit for bit, in whatever order you pass them. `SteerForces::encounter` still uses your own numbering. The plain escape keeps your order.

## What it costs, and where it ends

An update looks ahead at each obstacle once more than the plain escape does. For each obstacle whose edge it would cross, it searches the right share in 24 halvings, which is as fine as a `float` can tell apart.

The rules do not promise that movers never touch. The escape answers the obstacle it meets first; the others only stop an update that would *turn into* them, not a mover that was already heading there. If you need a promise, use [guaranteed avoidance](Engine-navigation-guarantee). And in a real dead end only a [new route](Engine-navigation-planning) helps.

Each of these rules answers something that went wrong once. [Why the escape has these rules](Engine-navigation-escape-faults) tells what.
