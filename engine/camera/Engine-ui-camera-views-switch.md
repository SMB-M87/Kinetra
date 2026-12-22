# Switching between 2D, 2.5D and 3D

From straight above you read a map best; at an angle you see which tower is tall. A player wants both, and wants to change without losing the place. This page shows how an application offers that choice: one row in the settings panel and one key, after which the camera tips over while the world simply goes on.

## Table of contents

- [Putting it in a game](#putting-it-in-a-game)
- [How the player chooses](#how-the-player-chooses)
- [How the camera moves](#how-the-camera-moves)
- [Saving the choice](#saving-the-choice)
- [Angles of your own](#angles-of-your-own)
- [What to check in a game](#what-to-check-in-a-game)
- [Invariants and contracts](#invariants-and-contracts)

[Looking at the world at an angle](Engine-ui-camera-views) · [Documentation index](Home)

## Putting it in a game

Two values do the work. `ViewSettings` is what the player chose; keep it for the whole run, next to the sound and calm mode. `ViewSwitch` ([view_switch.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/view_switch.h)) is the camera's movement toward that choice; make one per session.

```cpp
ViewSettings settings;
ViewSwitch view{settings.mode};
SettingsOverlay overlay{{view_row(settings)}};

// every frame
view.follow(settings.mode);
view.advance(elapsed, runtime.theme().motion);
const auto scene = runtime.scene(view.view());
```

`view()` is the view of this moment, also halfway. Draw the [scene](Engine-ui-camera-views-drawing#a-scene) with it, and make the `SceneCamera` for clicks and names from the same value. Then a click during the movement lands on what the player sees.

The choice and the movement are apart for a reason. A preview in a menu and a running game can share the choice, while each moves at its own pace.

```mermaid
flowchart LR
    R["Row VIEW, or TAB"] -->|writes| S["ViewSettings:<br/>the choice"]
    S -->|follow| W["ViewSwitch:<br/>the movement"]
    W -->|view| D["Scene: drawing"]
    W -->|view| P["SceneCamera:<br/>clicks and names"]
```

*Takeaway:* everything reads one choice, and the simulation is not in the picture: it does not know which view is on.

## How the player chooses

`view_row(settings)` puts the row VIEW in the [settings panel](Engine-launcher-overlays-settings), with 2D, 2.5D and 3D side by side. A click or a tap picks one. TAB goes to the next view and from the last back to the first, whether the panel is open or shut.

TAB comes with the row: `overlay.update` listens to it. An application that uses TAB for something else gives that another key, so that TAB does the same in every game. If that is really impossible, empty the row's `next`, and only the row itself is left.

## How the camera moves

The camera takes 0.4 seconds of real time to tip over. In [calm mode](Engine-ui-theme#calm-mode) it jumps. Your place on the map and the zoom stay as they are. Choosing again halfway starts from where the camera is at that moment, so it never jumps back.

Between a view without depth and one with perspective lies a trick. The field of view starts at, or ends on, a twentieth of a degree. Perspective that narrow cannot be told from no perspective, so nobody sees the moment when one becomes the other.

## Saving the choice

`view_name(mode)` gives "2D", "2.5D" or "3D", the same words as on the screen, and `view_named(text)` turns them back into a mode. For any other text it returns no value, so an old or damaged file falls back to your default. Both are in [view_mode.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/view_mode.h), which includes nothing else of Kinetra. Code that only reads and writes settings needs no camera.

## Angles of your own

Without more, the switch uses `angled_view` and `perspective_view`. To look from another side, give it a `SceneViews` with your own two views:

```cpp
SceneViews views;
views.perspective = turned(perspective_view, radians(20), 0);
ViewSwitch view{settings.mode, views};
```

When the turns of two views differ, the camera takes the shortest way around.

## What to check in a game

A game drawn from above needs a few changes before it is ready for this row:

- The world is drawn in a scene, and text and panels [after it](Engine-ui-camera-views-drawing#what-belongs-inside).
- Things that are tall get [a height](Engine-ui-camera-views-solids), and marks on top of them are [raised](Engine-ui-camera-views-drawing#raised-shapes).
- A click asks the `SceneCamera`, and for tall things a [`SolidPicker`](Engine-ui-camera-views#finding-the-solid-under-the-pointer).
- What decides which part of the world to draw uses [`floor_in_view`](Engine-ui-camera-views#what-the-window-shows), and what fits the world in the window uses `fitted`. A tilted view shows another part of the floor, so fit again after a switch.
- The catalog for explain mode holds the row's card: see [explaining the rows](Engine-launcher-overlays-settings#explaining-the-rows).

## Invariants and contracts

- `mode()` is the view that was chosen last, also while the camera still moves. `settled()` tells whether it has arrived.
- `follow` with the mode that is already chosen does nothing, so call it every frame.
- The first view of a `SceneViews` must be `angled` and the second `perspective`; anything else throws `std::invalid_argument`.
- The angles are brought within the [limits of a view](Engine-ui-camera-views#invariants-and-contracts), at the start and in every frame between.
