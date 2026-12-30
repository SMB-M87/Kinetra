# Telling a finger's gestures apart

A finger does everything that a mouse does with several buttons: it selects, it pushes the view, and with a second finger it zooms. Which of these is meant shows only from how it moves. This page explains how Kinetra tells them apart, and how a long press works.

## Table of contents

- [Four gestures](#four-gestures)
- [Alone or together](#alone-or-together)
- [Fingers and the mouse](#fingers-and-the-mouse)
- [Long press](#long-press)
- [Limits](#limits)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Four gestures

| Gesture | What the fingers do | What you read in [actions](Engine-runtime-actions) |
| --- | --- | --- |
| Tap | A finger down and up again, almost without moving, alone or as the last one to join | `point.started`, at the tap |
| Press | One finger that rests: a tap may still follow | `press` |
| Drag | One finger that moves | `pan` |
| Pinch | Two fingers whose distance changes | `zoom` |

*Takeaway:* they end up in the same fields that the mouse fills, so a view needs no code for touch.

"Almost without moving" is about 15 pixels, a third of the smallest [touch target](Engine-ui-sizing#touch-targets). A finger drifts more than a mouse, so its limit is wider. For zooming, 40 pixels of spread count as one notch of the wheel. Both numbers are in `GestureThresholds` ([gestures.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/gestures.h)).

A tap counts when the finger *lifts*. Had it counted on the way down, every drag would also press the button on which it starts.

Kinetra's own menus use all this: tap a card, drag a list, tap the gear for the settings. Only the debug menu is made for a mouse and a keyboard, although a tap works there too.

## Alone or together

A thumb holds the stick, or a finger drags the view, and a second finger taps beside it. That is a tap: the last finger to come down taps when it lifts almost without moving, while every finger it found on the screen is still there. The finger that was there first carries on with what it did once the second one is gone, although its press does not come back.

When you pinch, one finger always lifts first. The other one then moves a little and lifts too. Is that a tap? No: a finger whose older companion has gone, or that had a younger finger beside it, is never a tap any more, however still it was. Two fingers that go down in the same frame are no tap either. Each finger therefore remembers how many others it has met, when it went down, and how far it has been from where it began.

While two fingers are down together, nothing drags and nothing presses: their distance is read as a pinch. A tap beside a dragging finger therefore pauses that drag for as long as it lasts.

Thumbs that take turns are different. If the one lifts before the other goes down, even within one frame, both are taps.

All of this can be read from the fingers of a single frame. The gestures need no memory of their own, so a skipped frame does not confuse them.

## Fingers and the mouse

Many systems turn a touch into a fake mouse click as well. That would do everything twice, so Kinetra switches it off. A finger also never moves the mouse pointer.

A finger can rest on the screen while someone clicks with a mouse. Then the click points where the mouse is.

When the window loses focus, all fingers are gone at once, without a last frame in which they lift. So a cancelled touch is never a tap.

## Long press

Holding a finger still can mean something too, such as placing an object. That needs time, and a single frame has none. A small clock adds it ([long_press.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/long_press.h)):

```cpp
if (const auto held = long_press.update(actions.press, elapsed))
    place_object_at(held->at);
```

It answers once per touch, when the finger has rested for 0.4 seconds. While that is on its way, `pressing()` tells how far along it is, for drawing a ring that fills up.

**Drop the tap that follows.** When the finger lifts after a long press, that is still a tap to everything else. In that one frame `released()` is true. Ignore the tap then, or the player places an object *and* selects something.

After the long press the same finger can still drag. If it should do nothing more, remember the number of that touch and ignore the finger with the same `went_down`.

## Limits

- A drag that starts on a control of the [on-screen controls](Engine-runtime-touch-controls) never shows up here; those take their fingers away first.
- A pinch whose second finger rests and lifts first ends with a tap at that finger: nothing tells a pinch's resting finger from a tap beside a held one.
- A tap has no time limit: a finger that rests for seconds and then lifts still taps.
- On Linux desktops that measure in real pixels, the 15 pixels of a tap grow along with the [density](Engine-ui-sizing#display-density). The 40 pixels of a pinch do not.
- A length of a long press that is not positive counts as 0.4 seconds.
