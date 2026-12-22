# Binding keys and buttons to a game's actions

"Space goes down" is what the keyboard knows. "The player wants to jump" is what the game needs. Between the two lies a small translation. Because of it the same game can be played with other keys, a controller or a finger, without a change in the game itself.

## Table of contents

- [Your own actions](#your-own-actions)
- [What you get besides](#what-you-get-besides)
- [Kinetra's own actions](#kinetras-own-actions)
- [A button that clicks or drags](#a-button-that-clicks-or-drags)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Your own actions

Name what a player can do in an enum that ends in `count`, say which keys and buttons mean it, and read it every frame:

```cpp
enum class Play { fire, count };
kinetra::Bindings<Play> bindings;
bindings[Play::fire] = {{{Key::f}}, {kinetra::MouseButton::left}};
actions = kinetra::read_actions(runtime.input(), bindings, actions); // the previous frame's actions
if (actions[Play::fire].started) { /* ... */ }
```

An action is `held` as long as one of its keys or buttons is down, and `started` in the frame in which one goes down. A binding can also be a *chord*: several keys together, which starts when the last of them goes down.

`read_actions` ([actions.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/actions.h)) is a pure function. The same input, bindings and previous actions always give the same answer, so a test needs only a [scripted input](Engine-runtime-scripted-input).

## What you get besides

Each device reports moving, pointing and zooming in its own way. The actions bring them together, so a view reads one place:

| Field | What it says | Comes from |
| --- | --- | --- |
| `move` | A direction, -1 to 1 on both axes, y up | WASD or the arrows |
| `point` | Where the player points, and whether that starts | Left mouse button, or a tap |
| `pan`, `panning` | How far to push the view | Right mouse button, or one finger |
| `zoom` | Steps to zoom, positive is closer | The wheel, or two fingers |
| `device` | What acted last | Keyboard, mouse or touch |

*Takeaway:* a view that reads these fields works with a finger without knowing that fingers exist.

Two details. Diagonal movement is longer than 1, because x and y are simply both filled; shorten it yourself if speed must be equal in all directions. And opposite keys cancel each other.

## Kinetra's own actions

The menus, the settings panel and the other overlays also read actions, called `UiAction`. Their keys are fixed:

| Action | Keys |
| --- | --- |
| `confirm` | Enter, Space, A on a controller |
| `back` | Escape, B on a controller |
| `up`, `down`, `left`, `right` | The arrows, the cross or the stick |
| `menu` | M |
| `help` | H |
| `settings` | Ctrl |
| `debug_menu` | Ctrl and Shift together |
| `erase` | Backspace |
| `next_view` | Tab, in a game with the [VIEW row](Engine-ui-camera-views-switch#how-the-player-chooses) |

*Takeaway:* an application cannot change these, so every application's menus work alike.

`Runtime::actions()` holds them for the current frame. A piece of UI that has no previous frame at hand uses `ui_actions(input)`.

In two places the overlays look at the raw key, on purpose. Only Enter submits a text field, since Space has to type a space. And holding Shift prevents that a tap on Ctrl opens the settings.

Closing the window listens to Escape alone and not to `back`: the B button goes back in a menu, but must not end the program.

## A button that clicks or drags

On a map the left button does two things. A click selects what lies below the pointer; a drag moves the map. You want never to do both. But when the button goes down, nobody knows yet which it will be.

```mermaid
stateDiagram-v2
    [*] --> Armed: button goes down
    Armed --> Clicked: released within 10 pixels
    Armed --> Dragging: moves further than that
    Dragging --> [*]: released, selects nothing
    Clicked --> [*]: points at that spot
```

*Takeaway:* the decision falls at the release, or as soon as the pointer has moved more than 10 pixels, and it is never taken back.

Set `Bindings::drag` to the button, and empty `point`, so that the press itself does not point. A click then arrives in `point.started` at the moment of the *release*. A drag fills `pan`, exactly as the right button does.

**A press that was not meant for the map.** Suppose the player presses a button of a panel that lies over the map and moves the mouse. The map must stay still. `drag_from` tells where the press began. Set it to empty in the actions that you pass on as the previous frame's, and the map lets go of this press: no drag and no click follow.

A finger has its own, wider limit, because a finger always drifts a little: see [touch](Engine-runtime-touch). With two very fast clicks inside one frame, only the second counts.
