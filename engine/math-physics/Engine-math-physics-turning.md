# Turning in 3D: rotations, poses and a bending arm

On a flat floor one angle says which way something faces. In space that is not enough: a skateboard can point north, lean to the left and tip its nose up, all at once. This page explains how such a turn is stored and combined, how a thing gets its place in the world, and how an arm or a leg finds out where to bend.

## Table of contents

- [One turn is one value](#one-turn-is-one-value)
- [Making a turn](#making-a-turn)
- [Blending and keeping on turning](#blending-and-keeping-on-turning)
- [A place and a turn together](#a-place-and-a-turn-together)
- [Reaching with two bones](#reaching-with-two-bones)
- [Invariants and contracts](#invariants-and-contracts)

[Math and physics](Engine-math-physics) · [Solid shapes in 3D](Engine-math-physics-solids) · [Documentation index](Home)

## One turn is one value

You could store a turn as three angles, one per axis. Then the result depends on which angle goes first, and halfway between two turns is a strange place. But every turn in space, however it came about, is the same as *one* turn by some angle around some axis. Kinetra stores that.

It does so in a `Quaternion`, four numbers `w`, `x`, `y` and `z`, in [quaternion.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/quaternion.h). The last three point along the axis, and all four together have length one. You rarely look at them. You make a turn, combine it, and apply it:

```cpp
const auto left = kinetra::rotation_about({0, 0, 1}, 1.5708f);
const auto nose_up = kinetra::rotation_about({0, 1, 0}, -0.3f);
const kinetra::Vec3 ahead = kinetra::rotated({1, 0, 0}, left * nose_up);
```

Read a product from right to left: this tips the nose up first and then turns the whole to the left. The other order gives another direction. `conjugate(q)` is the turn back, and a `Quaternion` made without numbers does not turn at all.

Z points up. A positive angle turns counterclockwise when the axis points at you, so around z it is the same turn as on the flat floor.

## Making a turn

`rotation_about(axis, angle)` turns around an axis of any length. `rotation_between(from, to)` gives the shortest turn that brings one direction onto another, such as a board's upward direction onto the slope below it. For two exactly opposite directions many half turns are equally short, and it picks one of them, always the same.

A direction or axis of zero length says nothing, so both functions then answer with no turn.

## Blending and keeping on turning

`slerp(a, b, t)` goes from one turn to another at an even pace: `t` is 0 at `a` and 1 at `b`. Every turn can be written in two ways, as `q` and as `-q`. `slerp` handles that and always takes the shorter way around.

Something that spins has a turning speed: a vector along the axis, in world directions, whose length is the speed in radians per second. `advanced(rotation, angular_velocity, seconds)` gives the turn after that time. As long as the speed stays the same, the answer is right for a long step too. It also brings the length back to one, so rounding does not pile up over a long run.

## A place and a turn together

A `Pose` is a position and a rotation: everything needed to put a thing somewhere. Describe a board once, around its own middle, and the pose does the rest. `to_world(pose, point)` turns the point and then moves it; `to_local(pose, point)` goes back. `to_matrix(pose)` gives the same as a `Mat4`, the form [the camera](Engine-ui-camera-views#from-the-world-to-the-screen) uses.

Both functions are for *points*. A direction, such as a normal, has no place: turn it with `rotated` alone.

## Reaching with two bones

A hand has to touch a rail. The shoulder is fixed and both bones have a fixed length, so where does the elbow go? The answer is a triangle, and it can still swing around the line from shoulder to hand. That is why you also say which way the elbow should point.

`two_joint_reach(root, target, upper, lower, bend_toward)` returns a `JointReach`: the place of the `joint`, the place of the `end`, and whether the target was `reached`. A target too far away gives a stretched arm that points at it. A target too close, which happens when one bone is longer than the other, gives an arm folded as far as it goes. In both cases the bones keep their length and `reached` is false.

`bend_toward` is a direction, not a point. When it is zero or runs along the arm it does not say where to bend, and the function picks a side itself.

## Invariants and contracts

- `rotated`, `conjugate` as the turn back, and the functions of a `Pose` expect a rotation of length one and do not check it. What the functions on this page return has that length. `normalized` repairs one you made or multiplied yourself, and turns four zeros into no turn.
- A `Quaternion` is made from no numbers or from all four, never from some of them.
- Two quaternions are equal only when their numbers are. `q` and `-q` are the same turn and yet not equal.
- `two_joint_reach` throws `std::invalid_argument` for a length that is negative or not finite.
- A [`Fingerprint`](Engine-simulation-determinism) takes a `Vec3` but no `Quaternion`: add its `w` and its `vector()`.
