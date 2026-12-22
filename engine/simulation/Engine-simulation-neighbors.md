# Finding points near each other

In a flock every bird looks at the birds around it. With a thousand birds you cannot compare each with all the others many times per second. This page describes an index that finds the neighbors of points quickly, and a function that tells which points together form a group.

## Table of contents

- [Finding neighbors](#finding-neighbors)
- [Finding groups](#finding-groups)
- [Throws and edge cases](#throws-and-edge-cases)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Finding neighbors

Lay squares over the world and put each point in its square. The neighbors of a point can then only be in its own square and the eight around it. That is a `PointIndex` ([point_index.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/point_index.h)). You fill it with `rebuild(points)` and ask one of three things:

- `query(area)`: which points lie in this box?
- `pairs_within(reach)`: which pairs lie at most this far apart?
- `neighbors_within(reach)`: the neighbors of every point, in one go. This is cheaper than a question per point.

Points are named by their place in the list you gave, and lists of neighbors are in rising order.

**The distance is measured per axis.** A pair counts when both its x and its y differ by at most the reach. That is a square, not a circle. If you need a real distance, check the pairs you get; none within the circle is missing.

**The reach must be smaller than the squares**, below 0.99 of their size. Otherwise a neighbor could lie two squares away. So choose the squares a little larger than the distance at which your points notice each other.

There is already a [grid for boxes](Engine-math-physics-broad-phase#a-grid-of-boxes) that also works for boxes of size zero. For points this one gives the same answers for less work, because a point lies in exactly one square.

When points spread out very far, the index takes larger squares by itself, so that it never holds many more squares than points. That changes the speed, not the answer.

## Finding groups

A crowd has spread over the map, and you want a camera on each group. When do creatures belong together? A simple rule: two that are close belong to the same group, and so does everyone who is close to one of them. A long chain is therefore one group, even though its ends are far apart.

`proximity_clusters(points, reach)` in [clusters.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/clusters.h) works by that rule. Here the reach is a real distance, in a circle. For each group you get the number of points, the center, the box around it and its lowest point number, which serves as its name. The largest group comes first. A list of labels tells for each point which group it is in. Evo uses it to find the groups its creatures form.

**Mind the cost.** The function keeps all close pairs for a moment. In a crowd that stands packed within one reach, almost everyone is close to everyone, and with ten thousand points that is about fifty million pairs. So do not call it in every frame on such a crowd.

## Throws and edge cases

- Rebuild the index whenever the points move. It cannot be updated a little.
- A rebuild with a point that is not finite throws, and the previous index stays.
- Two threads may not question one index at the same time, because it uses its own storage to sort the answer.
- `pairs_within` gives its pairs in no particular order, each with the lower number first.
- A negative or nonfinite reach throws. Points on top of each other always share a group, also at a reach of zero, and a point alone is a group of one.
