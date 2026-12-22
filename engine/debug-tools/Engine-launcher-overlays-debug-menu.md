# Changing a running simulation in the debug menu

What happens to the crowd at the door if everybody walks twice as fast? The debug menu lets you try it while the simulation runs: change a number, switch a layer on, choose another method. An application describes the menu as a list of rows. Kinetra draws them and handles the clicks and the typing.

## Table of contents

- [In use](#in-use)
- [The menu is a list](#the-menu-is-a-list)
- [Folding and choosing](#folding-and-choosing)
- [Settings that must be checked](#settings-that-must-be-checked)
- [On the screen](#on-the-screen)
- [Finding and clicking rows](#finding-and-clicking-rows)
- [Adding a kind of row](#adding-a-kind-of-row)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## In use

![The debug menu in Doorway](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-debug-menu.gif)

*The GIF:* Ctrl and Shift open the menu; `[+]` raises UPS, the ticks per second, and the top speed; AVOIDANCE is set to another method and back; the section LAYERS opens.

## The menu is a list

A row is a plain value, a `DebugEntry` ([view/debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/debug_menu.h)): a label, what a click does, what it shows and how deep it is indented. It holds functions that read and change *your* settings. Nothing is copied.

For the usual cases there are ready-made rows:

```cpp
std::vector<DebugEntry> rows;
folds.sections(rows, {
    {"MOTION", [&](auto &rows) {
         rows.push_back(debug_number("MAX SPEED", max_speed, {0.5f, 10, 0.5f}));
         rows.push_back(debug_check("RECOVERY", recovery));
     }},
    {"LAYERS", [&](auto &rows) { rows.push_back(debug_layer("PATHS", paths, blue)); }},
});
```

- `debug_check` switches something on and off, and `debug_layer` does so with a colored square.
- `debug_number` goes up and down by an amount or by a factor, between two limits; `debug_count` by one.
- `debug_rate` halves and doubles a whole number, such as ticks per second, and lets you type it.

**Make the list anew** for every update and every drawing. Which rows exist depends on what is open and on the settings themselves, and any click can change that. `entries_while_visible(menu, build)` skips that work while the menu is hidden.

Because rows need no window, the part of your application that knows the rules can build and test them itself.

## Folding and choosing

A menu with sixty rows does not fit on the screen. `DebugFolds` keeps one section open at a time: open another and the first one closes. Its constructor names the section that starts open.

It also makes lists of choices. `choices()` shows a setting with its current value; a click unfolds all values, and a click on one of them chooses it and closes the list. Sections and lists are recognized by their labels, so use each label only once.

## Settings that must be checked

A simulation often checks its settings as a whole: a radius that is fine by itself may not fit the speed. Then you do not want a row that writes straight into a variable.

`DebugSetter` works on a copy. Give it a function that returns the settings and one that takes them back. A click reads them, changes the copy and hands over the whole thing. What happens with values that are not allowed is decided by the owner. i4sim changes its movement settings this way.

## On the screen

`DebugMenu` ([runtime/debug_menu.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/debug_menu.h)) draws the rows and handles the input. A click on the label runs the row's action, and `[-]` and `[+]` do only their own work. A near miss beside a button still counts for the nearest one.

**Everything inside the panel stays there.** A click on the menu never reaches the game, also when you hold the button and drag.

**Typing a number.** Rest the pointer on a row that takes numbers and type. The digits appear with a cursor, and only Enter makes them count. Escape, moving the pointer away or closing the menu drops them, so half a number never takes effect. While you type, `keys_captured()` is true. Take the keys [out of the input](Engine-runtime-input#taking-keys-away) for the rest of that frame, or the digits also act in the game.

The menu has no key of its own. The [settings panel](Engine-launcher-overlays-toolbar#the-debug-menu-with-the-panel) shows and hides it. It stands below the toolbar there; without a place of its own it stands at the top right.

It shrinks with a small window, so that about as many rows fit as in a large one, and grows with the [density](Engine-ui-sizing#display-density) of the desktop.

## Finding and clicking rows

In a test, `row_point(viewport, row)` is where to click for a row, and `row_point(viewport, row, x)` reaches one of its buttons. `debug_row_labels(entries)` gives all labels, so that you can look a row up by its name instead of counting. For a lasting name, give rows an [id](Engine-launcher-overlays-steering#a-name-that-stays).

Demo's rows also carry a `card`, the id of their explanation in [explain mode](Engine-ui-explain).

## Adding a kind of row

A new `DebugEntryKind` needs an icon in the theme, a branch in `DebugMenu::draw_mark`, a click in `launcher_tests.cpp` and a pixel in `runtime_tests.cpp`.

## Limits

- The functions in a row refer to the object that made it. Call them only while it lives.
- The ready-made rows throw `std::invalid_argument` for limits in the wrong order or a step that would change nothing.
- At most seven digits can be typed, enough for a million.
- `DebugFolds` cannot be copied, because its rows refer to it.
