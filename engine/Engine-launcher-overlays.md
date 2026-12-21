# Launcher, sessions and overlays

Every game built on Kinetra starts from the same menu, has the same settings panel, and can be opened up with the same debug tools. A game gets all of that for free and adds only its own rows and texts. This page shows the parts, how a game uses them, and who is responsible for what.

## Table of contents

- [From the menu into a game and back](#from-the-menu-into-a-game-and-back)
- [Panels over a game](#panels-over-a-game)
- [Who owns what](#who-owns-what)
- [The help panel](#the-help-panel)
- [In the look of the game](#in-the-look-of-the-game)
- [A frame of a game with everything in it](#a-frame-of-a-game-with-everything-in-it)
- [Tests](#tests)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [Sessions and their host](Engine-launcher-overlays-sessions) · [The launcher's menu](Engine-launcher-overlays-menu) · [The launcher's loop](Engine-launcher-overlays-loop) · [Settings panel](Engine-launcher-overlays-settings) · [Toolbar, shortcuts and layout](Engine-launcher-overlays-toolbar) · [Debug menu](Engine-launcher-overlays-debug-menu) · [Changing rows from a program](Engine-launcher-overlays-steering) · [Debug layers](Engine-launcher-overlays-layers) · [Agent inspector](Engine-launcher-overlays-inspector)

## From the menu into a game and back

![The launcher: cards, an application's page, a scenario started and the way back](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-launcher.gif)

A player sees a [shelf of cards](Engine-launcher-overlays-menu), one per game. Rest on a card and a small preview plays on it. A click starts the game, or first shows its scenarios. Later the player opens the settings, clicks SCENARIOS or LAUNCHER, and is back.

A running game is a [session](Engine-launcher-overlays-sessions). It computes, it draws, and it can *ask* to leave. It knows nothing about the menu. [One loop](Engine-launcher-overlays-loop) joins the two: it starts a session, reads what it asks for, destroys it and shows the menu again.

```mermaid
flowchart LR
    Menu["The menu"] -->|the player picks a card| Host["The host starts a session"]
    Host --> Game["The game runs"]
    Game -->|asks for the menu| Menu
    Game --- Panels["Settings, debug menu,<br/>inspector, help"]
```

*Takeaway:* there is at most one game at a time, and every way back goes through a question of the game.

You can do without the menu. `run_session` runs a single game directly, with the same panels.

## Panels over a game

These panels lie on top of the picture and are called *overlays*:

- **The [settings panel](Engine-launcher-overlays-settings)** holds switches, sliders and help. The game stands still behind it. The small buttons at the top left and the shortcuts are explained [separately](Engine-launcher-overlays-toolbar).
- **The [debug menu](Engine-launcher-overlays-debug-menu)** changes numbers and methods while the game runs. Its rows can also be [changed by a program](Engine-launcher-overlays-steering), and it switches [layers](Engine-launcher-overlays-layers) that draw speeds, routes and shapes over the picture.
- **The [inspector](Engine-launcher-overlays-inspector)** shows what is going on inside one selected agent.
- **The help panel** is a short list of keys, below.

Numbers, messages and errors over the picture have [a page of their own](Engine-ui-messages).

## Who owns what

One rule runs through all of it. **Kinetra owns the form, the application owns the content.** Kinetra lays out, draws and handles the input. The application supplies the rows, the texts and the actions, and keeps every value.

A panel therefore never holds a copy of a setting. It points to the variable in the game and changes it in place. That saves keeping two values in step, but asks one thing of you: the variable has to outlive the panel that points to it.

Two habits prevent most mistakes:

- **Update before you play.** Call the overlays' `update` first in each frame. If one says that it took the input, the game skips it. Otherwise a click on RESUME also fires a shot.
- **Draw last.** The menu draws a whole frame itself. Every other overlay draws inside the frame that you began, so call it after the world.

## The help panel

The simplest overlay: a list of lines, such as the keys of the game, at the top left. The H key folds it to a single line, `H: SHOW CONTROLS`. `HelpOverlay` ([help_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/help_view.h)) keeps whether it is unfolded, and `HelpStyle` its size, place and colors. It never takes input. H only folds it, so every other key keeps working in the game.

## In the look of the game

All overlays draw with the [UI kit](Engine-ui) and in the [theme](Engine-ui-theme) of the window. If a game brings its own colors, its settings panel follows. Every overlay also has a function `explain`, which tells [explain mode](Engine-ui-explain) what it shows, so that the question mark works there too.

## A frame of a game with everything in it

1. The settings panel updates. If it is open, the game [pauses](Engine-runtime-time-control#pausing-for-a-panel).
2. The debug menu updates, with rows that were just made.
3. The inspector updates, if something is selected.
4. The game handles what is left of the input, and computes its [ticks](Engine-runtime-clocks).
5. The game draws the world, then the layers, the numbers and the overlays.

[Demo](https://github.com/SMB-M87/Kinetra-Lab/wiki/Demo) uses all of these parts and is the best example to read.

## Tests

All of this can be tested without a window, except the drawing itself. The suites are listed with [the tests of the runtime](Engine-runtime-module-tests#menu-and-overlays). How the GIFs are made and when they are refreshed is in [shared UI in GIFs](Engine-media).
