# A free camera that follows, orbits and flies

Some games are not seen from above. The camera rides behind a skater, circles them like a drone, or flies through the park by itself, and it may look at the horizon or up into the sky. Down between the ramps it must also stay out of the walls. This page describes the camera that can look in every direction, the three rules that move it, and what they do when a wall gets in the way.

## Table of contents

- [Which camera to use](#which-camera-to-use)
- [Looking from a place](#looking-from-a-place)
- [Following something that moves](#following-something-that-moves)
- [Orbiting around a point](#orbiting-around-a-point)
- [Flying](#flying)
- [Near a wall](#near-a-wall)
- [When the camera cuts](#when-the-camera-cuts)
- [Changing from one camera to another](#changing-from-one-camera-to-another)
- [Invariants and contracts](#invariants-and-contracts)

[Looking at the world at an angle](Engine-ui-camera-views) · [Many solids in one scene](Engine-math-physics-solid-scene) · [Documentation index](Home)

## Which camera to use

The question is what you hold on to: a point of the floor, or the place of the eye.

A map, a board or a city is about the floor. There the [`SceneCamera`](Engine-ui-camera-views#three-ways-to-look) fits: you say which point of the floor is in the middle and how far you are zoomed in. It always looks down at the floor, so every pixel in the window has a point of the floor under it. It cannot look level.

In a world you stand in, the eye itself has a place, and there may be no floor in sight. That is the `EyeCamera` ([eye_camera.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/eye_camera.h)). It has no zoom and no `ground(pixel)`. A [scene of the runtime](Engine-ui-camera-views-drawing#a-scene) takes a `SceneView` and not this camera; what draws with it uses its `matrix()`.

## Looking from a place

An `EyeView` is the place of the eye, a turn, a tilt and a field of view. The angles are in radians and have the same signs as in a `SceneView`. Turn 0 looks along y, and a larger turn looks further to the left. Tilt 0 is straight down, 90° is level and 180° is straight up. The horizon always stays level. `looking_at(view, target)` turns a view toward a point.

```cpp
const kinetra::EyeView view = kinetra::looking_at({.place = {0, -6, 2}}, {0, 0, 1});
const kinetra::EyeCamera eye{view, viewport};
if (const auto pixel = eye.screen({0, 0, 1}))
    draw_name(*pixel);
```

As with the other camera, `screen(point)` gives a pixel, `ray(pixel)` the line of sight through a pixel, and `pixels_per_unit(point)` the scale at a point. `depth(point)` is the distance straight ahead of the eye, in units of the world.

A `SightRange` says from how near to how far the matrix can show things: 0.05 to 1000 units, unless you give another. A point nearer than that has no pixel. Keep the near end well under half the radius of a moving camera, or a wall right beside it is cut open.

## Following something that moves

The next three cameras are in [camera_rig.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/camera_rig.h). Each moves by one rule and gives an `EyeView`. The rules are the engine's, the numbers are yours: how far back, how fast it turns, how wide the lens is. The settings have no usable default.

```cpp
FollowCamera camera{settings};
camera.cut(park, rider);

// every frame
camera.advance(park, rider, elapsed);
const EyeCamera eye{camera.view(), viewport};
```

`park` is the [`SolidScene`](Engine-math-physics-solid-scene) with everything the camera must stay out of. `rider` is a `Followed`: a point, a heading and a speed. Take a point at the middle of the rider and not under the wheels, so that it is at least the camera's radius away from the floor.

The camera stands `back` behind the point and `above` it, and looks at a place `look_ahead` in front of it. Over the floor it moves along with the point at once. If that were eased too, a fast rider would drive away from the camera: at 15 meters per second and a quarter of a second, by almost 4 meters. Height, turning and the way around walls are eased.

The heading may have any length. When its part along the floor is no longer than `hold_heading_below`, the camera keeps the heading it had, so a rider who stands still does not make it spin. What you pass as heading decides what happens when the board rolls backward. With the velocity the camera turns around; with the direction of the nose it stays behind the board.

The lens goes from `field_of_view` at rest to `field_at_full_speed`. In [calm mode](Engine-ui-theme#calm-mode), give both the same value with `set`.

## Orbiting around a point

An `OrbitCamera` circles a point at a distance and always looks at it. A drag calls `turn(turn, tilt)`, a wheel or a pinch calls `zoom(steps)`, and `advance(park, point, elapsed)` moves it there smoothly. One step of zoom brings it 1.1 times closer. `go` sends it to a chosen turn, tilt and distance, by the shortest way around.

The goal stays within the limits of the settings, so a drag past the limit stores nothing up.

## Flying

A `FlyCamera` follows nothing. Its `FlyInput` holds right, ahead and up, each from -1 to 1, and how far to turn and tilt in this frame. Ahead is where the camera looks, so looking up and moving ahead makes it climb; up is always straight up. Moving in two directions at once is not faster than in one. Against a wall it slides along it.

## Near a wall

A point can slip through a crack, and then half the picture shows the inside of a wall. So the camera is a ball with a radius, and wherever it goes, that ball is [swept](Engine-math-physics-solid-scene#what-a-ray-or-a-ball-meets) along the way. It never passes through a solid to get somewhere.

What happens when a rider goes around a corner, and the wall comes between them and the camera?

```mermaid
flowchart TD
    A{"Straight way from camera<br/>to rider open?"} -->|yes| B["Ease to its own place,<br/>or as near as the wall allows"]
    A -->|no| C{"Way past the corners<br/>the rider took open?"}
    C -->|yes| D["Follow the rider<br/>around those corners"]
    C -->|no| E["Cut to a free place"]
```

*Takeaway:* the camera goes the way the rider went, so it does not get stuck behind a wall, and it jumps only when no way is left.

When a wall suddenly closes the view, the camera hurries along that way. Its speed is then at most the length still to go divided by `place_seconds`. A longer `place_seconds` makes it calmer.

The camera aims to keep its whole radius free, and accepts half of it. In a gap too narrow for that there is no room for it, and it goes above the gap.

## When the camera cuts

A cut is a jump to a new place. `advance` returns `true` when it happened, so the application can react, for example with a short fade. A follow or orbit camera cuts by itself in these cases:

- The followed point went through a solid itself, out of the camera's sight.
- A solid was placed on the camera, or closed the way between it and the point.
- It is the first `advance`, and neither `cut` nor `start` came before it.

A flying camera returns `true` when it was inside a solid, or too close to one, and had to jump out. In a gap barely wider than its radius, pushing against the roof can cause that again and again.

After a reset of the game, call `cut` yourself. Otherwise the camera travels to the new place.

## Changing from one camera to another

`start(park, view, followed)` lets a follow camera take over from the view of any other camera and glide to its own place. An orbit camera has the same function with a point, and keeps circling from where the view was, within its limits. Both cut and return `false` when a solid stands around that view, or between it and the point.

`FlyCamera::start(view)` takes over any view. A tilt outside its limits stays until the player turns it back.

## Invariants and contracts

- **The frame rate does not change the path.** Each `advance` is cut into pieces of at most 1/120 second, and each piece solves the easing exactly. A frame longer than 2 seconds is cut into 240 longer pieces.
- **The easing times** are how long it takes to cover about 63% of the way to a goal that stands still.
- `EyeCamera` limits a tilt to straight down and straight up, and a field of view to between 0.05° and 120°. The turn wraps around. `view()` returns the limited values.
- It throws `std::invalid_argument` for a view that is not finite, a window without a size, and a sight range that does not run from above zero to farther away.
- `matrix()` is in OpenGL's clip space, with z from -1 to 1 and the depth in units of the world as w.
- The three moving cameras refuse, with the same exception, settings that make no sense: a radius, easing time or full speed that is not above zero, a field of view outside the limits, or tilts in the wrong order. They also refuse input that is not finite and a time below zero.
- Within two radii of its point, a camera keeps the direction of its rule, and straight above or below the point it keeps the turn. The direction to something that near would swing the view around.
- `goal()` of an orbit camera is where it is going; `view()` is where it is.
- None of this needs a window or a runtime.
