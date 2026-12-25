# How a ray meets the seam between two solids

A floor of tiles or a wall of blocks looks like one surface, but it is made of separate solids that touch. A ray has no width, so it can run exactly along the line where two of them meet. This page tells how the scene keeps such a ray from slipping through, what happens when a ray starts on a seam or in a corner, what that costs, and where it still goes wrong.

## Table of contents

- [Closed or open](#closed-or-open)
- [Starting on a seam or in a corner](#starting-on-a-seam-or-in-a-corner)
- [Which surface the hit names](#which-surface-the-hit-names)
- [What it costs](#what-it-costs)
- [Known limits](#known-limits)

[Many solids in one scene](Engine-math-physics-solid-scene) · [Solid shapes in 3D](Engine-math-physics-solids) · [Documentation index](Home)

## Closed or open

Shoot a ray straight down at the line between two tiles. It only grazes the side of each, and grazing a side does not stop a ray. Asked one by one, both tiles let it through, and it ends in the ground below.

So where a ray has two or more solids right beside it, the scene also looks at the rays closely around it. If one of those has room, there is an opening and the ray goes on. If all are blocked, the ray is stopped where it goes into the seam, as if the solids were one. A ray along a free side, or over the seams of a floor, goes on.

This holds for `cast`, and for `sweep` with radius 0. A ball with a radius gets no such extra look: it is wider than the seam.

"Closely" is measured in *tolerances*, the rounding within which the scene [finds contact](Engine-math-physics-solid-scene#known-limits): 0.12 millimeters at 30 meters from the origin. The rays around it lie up to eight tolerances aside.

## Starting on a seam or in a corner

A ray that starts exactly in the corner of a floor and two walls, and goes into the room, must not be stopped. Yet the rays around it start partly inside a wall or the floor, and seem blocked. The scene therefore lets the ray leave its start when both of these hold:

- no other solid begins within ten tolerances;
- there is a direction aside in which the ray gets clear of every solid beside it.

It then looks again a little further along, at most twice, and never past the start of the next solid. If the way is closed there too, that is where the ray stops.

## Which surface the hit names

The hit names the solid and the surface that the rays around it enter. On the seam of a floor, some of those rays start just below the top and meet the side of a tile, which nobody can see from above. A side that another solid covers therefore counts only when no ray around it meets an open one, and a face counts before an edge. A ray that goes down into a floor from its seam gets the normal of the floor.

## What it costs

A ray that goes into a seam costs a hundred times as much as another, or more, because of the rays around it. Two cases are worth knowing:

- **A face that solids share is cheap.** Where a block is set flush into a floor, the block and the floor have the same top. A ray that lands on it two tolerances or more from an edge skips the extra look, and costs about three times an ordinary ray.
- **A start on a border is dear.** A ray that starts within the tolerance of two solids gets the extra look, even when it goes straight up. The tolerance grows with the size of a solid: for a ground of a kilometer it is a few millimeters, so a start one millimeter above it is still beside it.

## Known limits

**Stopped too early**

- A hole between touching solids that is narrower than about two tolerances counts as closed: 0.24 millimeters at 30 meters.
- A ray that starts exactly in the crease of a groove narrower than about 15 degrees, runs along it and rises only a little, is often stopped at its start, at distance 0. Start it [about a millimeter off the surface](Engine-math-physics-solid-scene#a-wheel-a-ray-and-a-camera); in a groove of about 3 degrees, far from the origin, even that can be too little.
- A level ray along a row of flush blocks, towards a rise of about 2 centimeters in 100 meters, can stop where a next block begins.

**Passing through**

- A ray aimed exactly at the point where three solids meet passes between them in 1 to 3 of 100 cases.
- A ray that starts in a corner, with thin panels just ahead of it, very rarely passes through a panel.
- From the seam between two tiles of 1 to 3 millimeters thick, at 30 meters, up to 1 in 200 rays passes between them to the ground below.
- From the foot of two thin panels on a ground of 100 meters or more, a ray can pass through the seam between them when it rises steeper than about 67 degrees. If the panels stand on the ground, it also can when it rises less than about 11 degrees, or 22 for the thinnest. This was seen for panels up to ten of the ground's tolerances thick, the thickest tried.
- A ray whose reach ends right after it goes into a seam can miss that seam.

**Another surface named**

- A ray that starts on the seam of a floor at 30 meters and is almost level, with a slope under about 0.0007, can name a side of a tile instead of the top. Over all slopes this is about 1 ray in 1,000.
- Elsewhere the hit very rarely names a side that is hidden in another solid.
