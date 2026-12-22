# Testing with scripted input

How do you test that Ctrl opens a panel only when it is *released*? You could fill in an input by hand for each frame, but it is easy to forget to release a key, or to report the same press twice. Kinetra has a pretend keyboard, mouse and touch screen that behaves like the real one and makes such mistakes impossible.

## Table of contents

- [A device you operate from code](#a-device-you-operate-from-code)
- [It refuses the impossible](#it-refuses-the-impossible)
- [One device per story](#one-device-per-story)
- [Is it really the same?](#is-it-really-the-same)
- [The rule for tests](#the-rule-for-tests)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## A device you operate from code

```cpp
kinetra::SyntheticInput keys;
overlay.update(keys.press(Key::control).next_frame(), camera);   // pressed and held
overlay.update(keys.next_frame(), camera);                       // held, nothing new
overlay.update(keys.release(Key::control).next_frame(), camera); // released: the panel opens
```

`SyntheticInput` ([synthetic_input.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/synthetic_input.h)) remembers which keys, buttons and fingers are down and where the pointer is. You change that between two frames, and `next_frame()` gives the `Input` that the window would have given for the same actions. No window is needed.

| You call | In the next frame | After that |
| --- | --- | --- |
| `press(key)`, `press_button(button)` | Pressed and held | Held until you release it |
| `tap(key)`, `click(button)` | Pressed, and already up again | Nothing |
| `press_other()` | A key or button without a name in `Key` was pressed | Nothing |
| `move_to(position)` | The pointer is there | It stays there |
| `scroll(notches)`, `type(text)` | The wheel turned, the text arrived | Nothing |
| `touch_down`, `touch_move`, `touch_up` | A finger does that | Down until it lifts |
| `touch_tap(id, position)` | A finger went down and up | Gone |
| `drop(path)` | A file was dropped | Nothing |
| `choose_file(path)`, `cancel_file()`, `fail_file(reason)` | The [file dialog](Engine-runtime-file-dialog) gave this answer | Nothing |
| `lose_focus()` | Everything is released | Nothing is held |

*Takeaway:* an event is in exactly one frame, and a state lasts until you change it.

## It refuses the impossible

On a real keyboard a key that is down cannot go down again. Here `press` on such a key throws `std::logic_error`, as does releasing a key that is up moving a finger that does not touch, or giving two answers of a file dialog in one frame. That sounds strict, but it catches a wrong test at the line where it goes wrong.

`lose_focus()` releases everything, so a release *after* it throws too: there is nothing left to release.

## One device per story

Keep one device for all frames that belong together. A new device has nothing down and its pointer at the top left corner, and it knows nothing about what came before. A copy takes the state along, which is useful for trying two endings of the same beginning.

## Is it really the same?

One test plays the same script twice: as real SDL events sent to a window, and as calls to this device. It then compares the two inputs of every frame, with keys, mouse buttons, the wheel, text, a dropped file and a lost focus. The one thing it does not compare is the position of the mouse, because an event cannot move the real mouse. The answer of a file dialog is no SDL event, so it has [tests of its own](Engine-runtime-file-dialog#testing-it).

So a new field in `Input` takes three steps: fill it in the window, give this device a call for it, and add it to that comparison.

## The rule for tests

No test in Kinetra fills an `Input` by itself. [check_test_input.py](Tools#check_test_inputpy) guards that in CI. The [rules for tests](Tools-testing#rules-for-tests) tell more. The same device also drives the capture tools and the [control interface](Engine-control), with which a program plays.
