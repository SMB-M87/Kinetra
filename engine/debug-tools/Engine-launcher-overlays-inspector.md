# Inspecting one agent in a crowd

One agent in a crowd does something strange. Click it, and a panel at the top right shows what is going on inside it: its state, its speed, its goal. The numbers change along while the simulation runs. The application decides what is shown; Kinetra shows it.

## Table of contents

- [In use](#in-use)
- [A snapshot per frame](#a-snapshot-per-frame)
- [Showing it](#showing-it)
- [Where it stands](#where-it-stands)
- [Limits](#limits)

[Launcher, sessions and overlays](Engine-launcher-overlays) · [Documentation index](Home)

## In use

![The inspector in Doorway](https://github.com/SMB-M87/Kinetra/raw/main/docs/media/ui-inspector.gif)

*The GIF:* a click on an agent opens the inspector; FRAME TIMES in the settings puts the graph of the [frame times](Engine-runtime-pacing#seeing-the-frame-times) below it; a click on another agent switches to that one; the cross closes it.

## A snapshot per frame

The inspector knows nothing about the world. In every frame the application makes a snapshot of the selected thing and hands it over:

```cpp
InspectorSnapshot snapshot{.title = "AGENT 12"};
snapshot.groups.push_back({"MOTION", {inspector_row("SPEED", speed, "m/s"),
                                      inspector_row("SLEEPING", asleep)}});
```

An `InspectorSnapshot` ([view/inspector.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/inspector.h)) is a title with groups of rows. It owns all its text, so nothing breaks when the agent dies a moment later. What can be selected, and how, belongs to the application.

**Every value is there twice:** as text for people and as a number for programs. `inspector_row` fills in both from one value, so they never disagree. A program that [plays along](Engine-control) reads the number and does not have to take the text apart. Numbers get five significant digits unless you ask for more.

Making a snapshot needs no window. A test can use it to look inside an agent.

## Showing it

`InspectorView` ([inspector_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_view.h)) draws the snapshot and handles the input. Its `update` tells you three things:

- `captured`: the pointer is on the panel, so do not let the click reach the world.
- `close`: the player clicked the cross, so drop your selection.
- `toggle_lock`: the player clicked LOCKED.

LOCKED appears only if the snapshot has a value for `lock`. What it means is up to you. In Kinetra-Lab the camera then stays with the selected body.

More rows than fit can be scrolled, with the wheel or by dragging the card with a finger. When another thing is selected, call `reset()`, so the list starts at the top again.

## Where it stands

`inspector_area` ([inspector_layout.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/inspector_layout.h)) computes the room that is left: to the right of the debug menu, above the graph of the frame times, and above a strip at the bottom that you can keep free for your own text.

The panel never comes below the middle of the window. The center of the picture, where the selected agent usually is, thus stays visible and can be clicked. `draw_inspector` draws the panel in that room and the graph below it, smaller if necessary.

Use the same area for `update` and for drawing. Otherwise a click lands somewhere else than it seems.

For [explain mode](Engine-ui-explain), call `explain_inspector` with the same menu, viewport and bottom space as `draw_inspector`, and with the ids of your cards. It gives the panel and the graph their cards exactly where they were drawn, because both functions ask `inspector_layout` for the places. Call that one yourself if you need to know where the two stand. It leaves out what is not drawn, such as a panel without room.

## Limits

- In a window that has no room for a title and one row the panel is not drawn and takes no clicks.
- A long label or value wraps within its own half of the panel.
- `explain()` on the view registers only the panel, the cross and LOCKED. The graph gets its card from `explain_inspector`.
