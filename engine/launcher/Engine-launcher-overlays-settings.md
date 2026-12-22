# The settings panel every game shares

Tap Ctrl or click SETTINGS, and the game stops behind a panel with switches, sliders and help. The panel looks the same in every application. Kinetra draws it and handles the clicks; the application says which rows there are, and keeps the values itself.

## Table of contents

- [Putting it in a game](#putting-it-in-a-game)
- [Kinds of rows](#kinds-of-rows)
- [Rows every application shares](#rows-every-application-shares)
- [Without a mouse](#without-a-mouse)
- [Leaving the game](#leaving-the-game)
- [Explaining the rows](#explaining-the-rows)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## Putting it in a game

![The settings panel in Demo's Doorway](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-settings.gif)

*The GIF:* Ctrl opens the panel and Demo pauses; STATISTICS goes off and on; two help sections open and close; RESUME closes the panel.

```cpp
SettingsOverlay overlay({ZoomRow{[] { return ZoomLimits{5, 80}; }},
                         ToggleRow{"STATISTICS", &statistics},
                         volume_row(sound),
                         HelpSection{"CONTROLS", {"WASD  MOVE", "SPACE  JUMP"}}},
                        &debug_mode);

const bool panel_open = overlay.update(input, camera);   // every frame, in advance()
overlay.draw(runtime);                                   // last, in render()
```

`update` returns true while the panel is open, also in the frame of the click that closes it. Skip the game's own input then, or that click fires a shot. To let the game stand still meanwhile, use a [`ModalPause`](Engine-runtime-time-control#pausing-for-a-panel). A press on the [GIF button](Engine-launcher-overlays-toolbar#the-gif-button) opens no panel, so it is told by `pointer_taken()` instead.

**The values stay yours.** A row points to a variable of the application and changes it directly. There is no copy to keep in step and nothing to read back. The variable therefore has to live as long as the panel does. The panel itself remembers only whether it is open, which row has the focus and which help is unfolded.

## Kinds of rows

| Row | Shows | A click |
| --- | --- | --- |
| `ZoomRow` | ZOOM with `[-]` and `[+]` | Zooms one step, within limits you compute at that moment |
| `ToggleRow` | A check box | Switches a truth value |
| `SliderRow` | A bar with a number | Sets the number; you can drag it, also with a finger |
| `ChoiceRow` | Two or more names side by side | Chooses that name |
| `ActionRow` | A button with a text beside or below it | Calls your function |
| `HelpSection` | A heading with lines below it | Unfolds or folds the lines |

*Takeaway:* give the rows in the order in which they should appear, with the help sections last.

The declarations are in [settings_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/settings_view.h). A new kind of row needs a height in `SettingsOverlay::layout()`, a branch for clicking and one for drawing, and a test.

**Choice rows** suit a choice of a few names that a check box cannot express. You give a function that reads the choice and one that sets it, so the value can be of any type. The row can also name an [action](Engine-runtime-actions#kinetras-own-actions) as its `next`: its key goes to the next name and from the last to the first, also while the panel is shut.

**Action rows** run your function right in the frame of the click. That matters in a browser, which opens a file dialog only while it handles a click. For the same reason there is a rule: the function must not destroy the panel or replace its rows, since the panel is still busy. Note what has to happen and do it after `update`. A label may be about twelve capitals long. The text beside it can be longer and wraps.

## Rows every application shares

Four rows exist ready-made, so that they are called the same everywhere:

- `calm_mode_row(accessibility)` is CALM MODE. Keep the `Accessibility` for the whole run, and set the window's theme to `theme_for(accessibility)` so the choice reaches [everything that moves](Engine-ui-theme#calm-mode).
- `sound_row(sound)` is SOUND, on or off.
- `volume_row(sound)` is VOLUME, from 0 to 1 in steps of 0.05. Place it directly below SOUND, and hand the settings to [`audio().apply()`](Engine-runtime-sound#settings) after a change.
- `view_row(view)` is VIEW, with 2D, 2.5D and 3D, and TAB as its key. What the game does with it is on [Switching between 2D, 2.5D and 3D](Engine-ui-camera-views-switch).

## Without a mouse

The up and down arrows move a focus over the rows; Enter, Space or A does what a click would do. Left and right move a slider or the zoom one step. In a choice row they go along the names and stop at the ends, while Enter, Space or A goes round. The focused row looks as if the pointer were on it. In a frame with a click only the click counts, so nothing is ever pressed twice.

## Leaving the game

At the bottom are three buttons. RESUME closes the panel and EXIT asks to end the program. The left one is yours to name. By default it is LAUNCHER and asks for the menu. A game that offers a choice of scenario or difficulty lets it ask for `configurations` instead, as Demo does with SCENARIOS.

The panel only holds the wish. Return `overlay.request()` from your session's own [`request()`](Engine-launcher-overlays-sessions#asking-to-leave), and the host does the rest. If your game shows that choice on a screen of its own, handle it there and call `clear_request()`.

When a game runs without a launcher, LAUNCHER simply ends the program.

## Explaining the rows

Every row can carry the id of a card for [explain mode](Engine-ui-explain). The panel's own parts get theirs through `SettingsCards`. Call `overlay.explain(frame, viewport, cards)` each frame and the panel registers what it shows.

The VIEW row brings its own card, `kinetra.settings.view`. Its text is in `ui::kinetra_cards()`, from [kinetra_cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/kinetra_cards.h). Add those cards to your own catalog, or the row shows no card.

## Limits

- The panel does not scroll. With many rows and long help it [shrinks to fit the window](Engine-launcher-overlays-toolbar#how-the-layout-works), so keep the help short: in a low window the text of a very tall panel becomes hard to read.
- The constructor throws `std::invalid_argument` for a row without a value or function, for a row after a help section, and for a label that is too long. A choice row also needs at least two names, none of them empty, that fit beside its label. The left button holds about ten capitals.
- A slider's number is always brought into its range and onto a step.
