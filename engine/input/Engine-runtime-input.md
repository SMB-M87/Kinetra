# Reading the keyboard, mouse and controller

In one frame a player may press a key, let it go again and move the mouse. The runtime collects all of that and hands it to you as one plain value. This page explains how to read it, and how to prevent two parts of a program from reacting to the same key.

## Table of contents

- [One value per frame](#one-value-per-frame)
- [What is in it](#what-is-in-it)
- [When the window loses focus](#when-the-window-loses-focus)
- [Controllers](#controllers)
- [Taking keys away](#taking-keys-away)
- [Adding a key](#adding-a-key)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## One value per frame

`Runtime::poll()` empties the window's queue of events and fills an `Input` ([input.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/input.h)). It returns false when the player closed the window or pressed Escape; pass `false` to keep Escape for yourself.

There are two sorts of facts in it. **Events** happened since the previous poll: a key that was *pressed*, a button that was *clicked*, the turns of the wheel. **States** are true right now: a key that is *held*, where the mouse is. A quick press and release between two frames still counts as pressed, although the key is no longer held.

```cpp
const Input &input = runtime.input();
if (input.hit(Key::space))    // pressed this frame, once
    jump();
if (input.down(Key::d))       // held
    walk_right();
```

Most code should not look at keys at all but at [actions](Engine-runtime-actions), which say what the player *wants*. Then a controller and a finger work too.

`Input` needs no window. Logic and tests can make one through a [scripted input](Engine-runtime-scripted-input).

## What is in it

- **Keys.** Only the keys that some application uses exist in `Key`. Both Shift keys are one, and both Ctrl keys too. Holding a key down is one press, not many.
- **Any other press.** `other_pressed` says that a key, mouse button or controller button without a name here went down. It does not say which; it is there for "press any key".
- **Mouse.** The position in window pixels, y down, with the left and right button. The wheel counts notches, positive away from you. A touchpad gives fractions.
- **Typed text.** `text` holds letters as the keyboard layout makes them, so Shift and accents are already applied. Use it for text fields. Enter and Backspace are keys and not text.
- **Fingers.** Every finger on the screen, as [touch](Engine-runtime-touch) explains.
- **Dropped files.** The paths of files that were dropped on the window. In a browser this stays empty; there the page has its own file picker.
- **A chosen file.** What the player did in the [file dialog](Engine-runtime-file-dialog) you opened, in the one frame after it closed.
- **Density.** How many window units go into one logical pixel. It matters only on [some Linux desktops](Engine-ui-sizing#display-density).

## When the window loses focus

The player switches to another program with a key still down. The release goes to that other program, and your character would walk on for ever. So when focus is lost, all keys, buttons and fingers are released, and `focus_lost` is set in that one frame. Look at it if a *release* means something in your application: this release did not come from the player.

## Controllers

A game controller behaves as a set of extra keys: `pad_a`, `pad_b` and four directions, from the cross or the left stick. A stick counts as a direction when it leans more than half way. Several controllers act as one. You can plug them in and out while the game runs, and without any everything works as before.

The standard actions already include them, so a menu that reads actions works with a controller by itself.

## Taking keys away

A player types the number 120 into the debug menu. Without care, the 1 also picks the first weapon in the game. Whoever takes the keys must therefore hide them from the rest.

`without_keys(input)` gives the same input without keys and text. The mouse stays. Use it for a frame in which a panel took the keyboard, such as when the debug menu says `keys_captured()` or a [text field](Engine-ui-widgets#typing-text) has the focus.

`without_keys(input, keys)` removes only the keys you name. An application that does not use the arrow keys at all can drop them right where the input comes in, and then no menu it shows reacts to them either.

## Adding a key

A new key goes at the end of `Key`, just before `count`, so that the others keep their number. Two places must know it: the window ([window.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/window.cpp)), which translates it, and the list of names for the [control interface](Engine-control), with which a program can press it. Asking for `Key::count` itself throws `std::out_of_range`.
