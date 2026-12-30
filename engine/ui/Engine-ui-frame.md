# How a widget works within one frame

A button on the screen has to be drawn, has to notice the pointer, and has to know what it means. Many toolkits keep an object for every button that remembers all this. Kinetra does not: every frame you call the button again, and it does those three things in that one call. This page explains what that asks of you, and where the few things live that must outlast a frame.

## Table of contents

- [One call, three jobs](#one-call-three-jobs)
- [What lasts longer than a frame](#what-lasts-longer-than-a-frame)
- [How a widget is recognized](#how-a-widget-is-recognized)
- [When something lies on top](#when-something-lies-on-top)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## One call, three jobs

```cpp
ui::Frame frame(runtime.input(), runtime.theme(), scale, state, &runtime);
if (ui::button(frame, rect, "RUN", "demo.run"))
    start_run();
```

The call draws the button in `rect`, returns true on the frame it is pressed, and records that this rectangle is explained by the card `demo.run`. Because drawing and picking use the same rectangle in the same call, a button is always clicked exactly where you see it. There is nothing to register, move or delete: a button you do not call this frame is gone.

This style is called *immediate mode*. Its center is the `ui::Frame` ([frame.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/frame.h)). You make one per frame from that frame's input, a [theme](Engine-ui-theme), a scale and a small state, and then call the widgets in the order in which they lie on top of each other.

The frame only refers to what you give it, so all of that must live at least as long as the frame. A theme made on the spot, such as `ui::default_theme()` between the brackets, would be gone at the end of the line, so the compiler refuses it. Give the theme a name before you make the frame:

```cpp
const ui::Theme theme = ui::default_theme();
ui::Frame frame(input, theme, scale, state);
```

The last argument, the window, may be left out. Then the widgets draw nothing but still answer input and record their cards. That is how the tests click through whole screens without opening a window, with a [scripted input](Engine-runtime-scripted-input).

## What lasts longer than a frame

Four things cannot be rebuilt every frame.

**Who holds the pointer.** You press a slider and drag past its end. The slider must keep following your hand, and the button you happen to cross must not light up. The `FrameState` remembers which widget the left button went down on, and that widget keeps the pointer until the button is up. Keep one `FrameState` per screen of widgets. A new press always starts a new hold, even when the previous release arrived in the same poll.

**Who holds a finger.** A finger has no button that stays down, so for a touch the frame would forget the widget at once. The `FrameState` therefore also remembers one finger and the widget it went down on. That widget stays the active one for as long as the finger is on the screen, so the widgets around it leave the finger alone, as with a held mouse button. One finger holds the frame at a time: while it does, a second finger's touch on another widget is not taken.

**Where a moving value stands.** A health bar that drops from 80 to 20 reads better when it slides there. `Frame::follow(widget, target, half_life)` returns a value that moves smoothly to its target; the state keeps it by widget. This needs time, so call `state.advance(real_seconds)` once per frame before you make the frame. A state that is never advanced returns the target itself, so nothing moves. A value that nobody asks for during a frame is forgotten.

**What belongs to the application.** Which row of a list is selected, whether a legend is folded, the text in a field: these are small values such as `ListState` and `TextFieldState` that you keep and pass in. Widgets keep nothing themselves.

## How a widget is recognized

Between two frames the state has to know that this slider is the same one as before. A widget is known by an id computed from its label and its card together. Two widgets with the same label and the same card are told apart by the order in which you call them, so keep that order the same from frame to frame. Zero means no widget.

When you write a widget of your own, use the same tools. `id(label, card)` gives the id, `hovered(rect, id)` tells whether the pointer is on it and free, `activate(id)` takes the pointer until the left button goes up, and `explain(rect, card)` records its card.

A widget that follows a finger takes it in the frame of its touch down: when the finger started on a part of the widget that is not covered, and no other widget is active, call `hold(id, finger)`. In every frame after that, `held_by(id)` returns that finger while it is still down, and nothing once it is lifted or when another widget holds it. Taking the finger only at its touch down is what leaves a resting finger alone when a widget appears under it.

## When something lies on top

Widgets called later are drawn on top, but input is answered in the order of the calls, so a button below would take the click first. `cover(rect)` solves that. Every widget called after it ignores the pointer inside that rectangle, until the next `cover()`; an empty rectangle covers nothing. It returns the rectangle it replaces, so a widget that covers something for a moment can put the caller's back.

A panel that grows over others uses it like this: at the start of the frame, cover the place the panel had in the *previous* frame, call the widgets below, then uncover and call the panel's own. `covered(point)` answers the same question for the position of a finger.

The opposite also happens. An overlay such as a panel's [title buttons](Engine-ui-moving#small-buttons-in-the-title-row) should get the press before the widgets below it. Those you call first, because the first widget to take a press keeps it.

## Limits

- Keep one state per screen of widgets, and make a frame only once per frame of the window.
- Changing the order of widgets with the same label and card swaps their ids, and with them a drag or a moving value.
- A held finger is known by its id alone. If the system gave that id to a new finger within one poll, the hold would pass to that finger.
- A target that is not a finite number is returned as it is, without following it.
