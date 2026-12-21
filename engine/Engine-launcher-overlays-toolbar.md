# Toolbar, shortcuts and panel layout

In the top left corner of every game are two or three small buttons, and two key combinations do the same. This page explains how they work together with the settings panel and the debug menu, and how a test or a tool clicks on a panel without knowing its measurements.

## Table of contents

- [The toolbar](#the-toolbar)
- [Three buttons and one finger](#three-buttons-and-one-finger)
- [Two shortcuts](#two-shortcuts)
- [The debug menu with the panel](#the-debug-menu-with-the-panel)
- [Clicking the panel from a test](#clicking-the-panel-from-a-test)
- [How the layout works](#how-the-layout-works)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## The toolbar

While the [settings panel](Engine-launcher-overlays-settings) is closed it draws a row of small buttons, in three cells:

| Cell | From x | To x | Shows |
| --- | --- | --- | --- |
| SETTINGS | 0 | 64 | A gear; opens the panel |
| Help | 64 | 88 | Nothing: the application draws its `?` here |
| DEBUG | 88 | 136 | Shows or hides the debug menu, only in debug mode |

*Takeaway:* the row always ends at 136, whether DEBUG shows or not, so nothing shifts; your own buttons go to the right of that.

These numbers are window pixels and are named in `SettingsOverlay`, such as `help_button_right`. The row is 24 pixels high.

There are no buttons for time here. A game that wants pause and slow motion as buttons draws them [itself](Engine-ui-widgets#time-controls). Kinetra-Lab puts them on keys, in debug mode only.

## Three buttons and one finger

The buttons are small, so a finger gets [more room](Engine-ui-sizing#touch-targets) around each, and those areas overlap. `toolbar_at(point, device)` says which button a press belongs to, never two. Pass the other two rectangles of `toolbar_targets()` to your help button as its `rivals`, and both sides agree.

The area of DEBUG counts even while the button is hidden. Otherwise the help button would answer in a different place in debug mode.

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

`screen_point(viewport, point)` does this for any point of the panel, such as the button RESUME at `{resume_x, actions_y() + 3}`. The panel draws and picks through the same functions, so what you click is what a player sees, also with a help section unfolded.

## How the layout works

The panel is 208 panel pixels wide and stands in the middle of the window. Its height grows with the rows. Every row is 18 high. A help section grows with its lines, and the buttons come last.

**The scale does not depend on the content.** It is computed as if the panel were 440 high, enough for the tallest one in Kinetra-Lab with every section open. So nothing jumps when you unfold a section. It is twice the normal size at most, multiplied by the [density](Engine-ui-sizing#display-density) of the desktop. When a game's panel becomes taller than that, this number has to grow.

**A click hits what you saw.** `update` computes the layout *before* it carries out the click. If a section unfolds, the rows below it move only in the next picture.

**A finger stays in its row.** On a phone the panel is small, and grown areas reach into the next row. A tap inside a row can reach only the buttons of that row, so tapping a label never changes the row below. A tap between the rows goes to the nearest button.

## Limits

- Functions that take a row throw `std::out_of_range` when it does not exist.
- A slider follows the finger that pressed it until that finger lifts, also beside the bar. A finger that comes down beside the bar starts nothing.
