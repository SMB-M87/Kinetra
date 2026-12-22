# The toolbar, its shortcuts and the panel layout

In the top left corner of every game are two to four small buttons, and two key combinations do the same as two of them. This page explains how they work together with the settings panel and the debug menu, and how a test or a tool clicks on a panel without knowing its measurements.

## Table of contents

- [The toolbar](#the-toolbar)
- [The GIF button](#the-gif-button)
- [Small buttons and one finger](#small-buttons-and-one-finger)
- [Two shortcuts](#two-shortcuts)
- [The debug menu with the panel](#the-debug-menu-with-the-panel)
- [Clicking the panel from a test](#clicking-the-panel-from-a-test)
- [How the layout works](#how-the-layout-works)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## The toolbar

While the [settings panel](Engine-launcher-overlays-settings) is closed it draws a row of small buttons, in cells:

| Cell | From x | To x | Shows |
| --- | --- | --- | --- |
| SETTINGS | 0 | 64 | A gear; opens the panel |
| Help | 64 | 88 | Nothing: the application draws its `?` here |
| GIF | 88 | 122 | Nothing, unless the application [asks for it](#the-gif-button) |
| DEBUG | 88, or 122 beside GIF | 136, or 170 beside GIF | Shows or hides the debug menu, only in debug mode |

*Takeaway:* debug mode never shifts anything, because the place of DEBUG stays free without it; only an application that shows GIF moves DEBUG, by 34 pixels.

These numbers are window pixels and are named in `SettingsOverlay`, such as `help_button_right`. The row is 24 pixels high. Put your own buttons to the right of `debug_cell(overlay.gif_button())`, and they are right with and without GIF.

There are no buttons for time here. A game that wants pause and slow motion as buttons draws its own [buttons](Engine-ui-widgets#choosing-and-setting) and passes each press to its [`TimeControl`](Engine-runtime-time-control). Kinetra-Lab puts them on keys, in debug mode only.

## The GIF button

An application that can make a film of its [last seconds](Engine-runtime-history) wants a button for it that every game puts in the same place. The toolbar has one, hidden until you ask:

```cpp
overlay.show_gif_button(GifButton::shown);        // once; again for a new overlay

const bool panel_open = overlay.update(input, camera);
if (overlay.gif_pressed())
    start_saving();
if (!panel_open && !overlay.pointer_taken())
    handle_the_pointer(input);
```

The button does nothing by itself. Kinetra draws it and tells of the press; making the film, the file and the message are the application's work. `gif_pressed()` is true in one frame per press.

**The game goes on, without that press.** `update` answers false, since no panel opened and there is no reason to pause. The press itself must still not fire a shot. `pointer_taken()` is therefore true from the press until the frame of the release, also when the pointer slides off the button. Keep the pointer from your game in those frames; held keys may go on. A finger is different: only its lifting makes a tap, so while it still rests on the button the game sees it.

There is a key for the same purpose, `Key::f9`. The overlay does not react to it: read it in your application, next to `gif_pressed()`. For [explain mode](Engine-ui-explain) the button's card is `gif_button` in `SettingsCards`.

## Small buttons and one finger

The buttons are small, so a finger gets [more room](Engine-ui-sizing#touch-targets) around each, and those areas overlap. Two functions keep everyone agreed on who gets a press:

- `toolbar_at(point, device, density, gif, debug)` says which button a press belongs to, never two.
- `toolbar_targets(gif, debug)` gives the rectangles of SETTINGS, help, DEBUG and GIF, in that order. Pass all but the second to your help button as its `rivals`. A button without a place has an empty rectangle, which is never hit.

For `gif` and `debug` pass `overlay.gif_button()` and `overlay.debug_button()`. If you leave them out, you get the row without GIF.

**A hidden DEBUG keeps its area while GIF is hidden too.** Otherwise the help button would answer in a different place in debug mode. Beside GIF it is the other way round: a DEBUG that is not drawn has no area, or it would catch the taps that land just right of GIF.

## Two shortcuts

**Ctrl** opens and closes the settings. **Ctrl and Shift together**, in either order, switch on debug mode and show or hide the [debug menu](Engine-launcher-overlays-debug-menu).

These two get in each other's way: whoever wants Ctrl and Shift nearly always presses Ctrl first. If the settings opened at that moment, the debug menu could never be reached. So Ctrl works when it is *released*, and only if Shift was not pressed in the meantime.

There is a second trap. A desktop shortcut that begins with Ctrl takes the window's focus away, which also counts as a release. The panel does not react to such a release.

## The debug menu with the panel

After `update`, call `update_debug` every frame with your [debug menu](Engine-launcher-overlays-debug-menu) and its rows. It handles the DEBUG button and the shortcut and places the menu below the toolbar. It returns true while the pointer is on the menu, so that a click there does not reach the game. While the settings are open or debug mode is off, it hides the menu, so you need no conditions around it.

An overlay without a pointer to a debug flag has no debug menu at all.

## Clicking the panel from a test

A test wants to click STATISTICS. If it held the pixel position, every new row would break it. So ask the panel:

```cpp
const Vec2 row = overlay.row_point(viewport, 1);          // the label of the second row
const Vec2 plus = overlay.row_point(viewport, 0, SettingsOverlay::zoom_in_x);   // [+] of the zoom row
```

`screen_point(viewport, point)` does this for any point of the panel, such as the button RESUME at `{resume_x, actions_y() + 3}`. The panel draws and picks through the same functions, so what you click is what a player sees, also with a help section unfolded. Do not work out a place yourself with `SettingsOverlay::scale(viewport)`: without the panel's height it answers for a panel of ordinary height, and a click on a taller one can land beside the button.

## How the layout works

The panel is 208 panel pixels wide and stands in the middle of the window. Its height grows with the rows. Every row is 18 high. A help section grows with its lines, and the buttons come last.

**The panel keeps its size up to a height of 440.** The scale is then computed as if the panel were exactly that high, so unfolding a section does not change the size of anything. It is twice the normal size at most, multiplied by the [density](Engine-ui-sizing#display-density) of the desktop.

**A taller panel shrinks until it fits.** Otherwise a game with many rows and all its help open would push RESUME and EXIT out of the window. Above 440 the panel's own height sets the scale, with 2 panel pixels free above and below. In a window without room to spare, the whole panel therefore gets a little smaller when you open the section that takes it past 440, and grows back when you fold it. In a window of 1280 by 800, a panel 485 high is drawn at 1.64 times the normal size instead of 1.82.

**A click hits what you saw.** `update` computes the layout and the scale *before* it carries out the click. If a section unfolds, the rows move only in the next picture.

**A finger stays in its row.** On a phone the panel is small, and grown areas reach into the next row. A tap inside a row can reach only the buttons of that row, so tapping a label never changes the row below. A tap between the rows goes to the nearest button.

## Limits

- The panel always fits, but it does not scroll and its scale has no lower limit. A panel 721 high in a window of 932 by 430 is drawn at 0.59, with text too small to read well.
- Functions that take a row throw `std::out_of_range` when it does not exist.
- A slider follows the finger that pressed it until that finger lifts, also beside the bar. A finger that comes down beside the bar starts nothing.
