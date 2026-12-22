# Explain mode: cards that tell what you see

A simulation shows many things that a newcomer cannot name: a colored line, a ring around a body, a button with three letters. Click the question mark in the toolbar, rest the pointer on something, and a card beside it tells what it is, why it is there and what you could try. The game keeps running meanwhile. This page explains how to give your own controls and objects such a card, and how the mode finds the right one.

## Table of contents

- [Adding an explanation](#adding-an-explanation)
- [How it finds the card](#how-it-finds-the-card)
- [It only watches](#it-only-watches)
- [Where the card stands](#where-the-card-stands)
- [The help button beside its neighbors](#the-help-button-beside-its-neighbors)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## Adding an explanation

1. **Write the card.** Cards live in a documentation page of the application, as [card blocks](Work-documentation#card-blocks). Each has an id such as `demo.layer.velocity`, a title, and three short texts: *what*, *why* and *try*.
2. **Generate the catalog.** [make_cards.py](Tools#make_cardspy) turns the blocks into a header with a `CardCatalog`. It refuses two cards with the same id. Never edit that header by hand.
3. **Attach it.** Give the id to the widget as its last argument. For something in the world, call `ui::explain(frame, shape, id)` where you draw it, with its shape in world coordinates. The [inspector with its graph](Engine-launcher-overlays-inspector#where-it-stands) and the [on-screen controls](Engine-runtime-touch-controls#keeping-other-things-clear) have a call that places the cards for you.
4. **Switch it on.** Call `explain_mode` last in the frame, after all widgets and objects, and draw a `help_button` somewhere. Keep one `ExplainModeState` per screen.
5. **Test it.** Run every scene for a few frames and require that `unexplained(frame.explained(), catalog)` is empty. It lists everything that was drawn without a card.

## How it finds the card

```mermaid
flowchart LR
    Docs["Card blocks in a page"] -->|make_cards.py| Catalog["Card catalog"]
    Widgets["Widgets"] -->|rectangle and id| List["What was drawn this frame"]
    World["Objects in the world"] -->|shape and id| List
    List --> Mode["Explain mode:<br/>topmost under the pointer"]
    Catalog --> Mode
    Mode --> Card["The card beside the pointer"]
```

*Takeaway:* the list is made anew in every frame, in the order of drawing, so the card always belongs to the topmost thing you see under the pointer. In a tilted view the nearest object in the world wins, whichever was drawn last.

An object in the world is looked up through the camera with which it was drawn, so its card is found wherever the camera has moved it. In a [tilted view](Engine-ui-camera-views-drawing#names-above-a-solid), give `explain_mode` the `SceneCamera`, and `ui::explain` the height of a thing that stands up from the floor. The list itself is the `ExplainRegistry` in [explain.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/explain.h); the mode is in [explain_mode.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/explain_mode.h).

The card appears after the pointer has rested for 0.4 seconds. Moving from one thing to another with the *same* card, such as two agents, does not start the wait again. Something without a card in the catalog shows nothing.

## It only watches

Explain mode never takes a click, a key or a turn of the wheel. Everything still works while it is on, and nothing in the simulation knows about it. It has no key of its own; only the `?` button switches it.

So that you do not forget it is on, a thin border runs around the window and a small `?` follows the pointer. A finger has no resting pointer, so after a touch only the border and the lit button show it.

## Where the card stands

Normally the card stands to the lower right of the pointer, and on the other side near the edge of the window. On a phone that is not enough: a card about the joystick would lie on top of the joystick.

Therefore `explain_mode` accepts a list of rectangles to avoid, such as those of the [on-screen controls](Engine-runtime-touch-controls#keeping-other-things-clear). The card then takes the spot nearest to its usual place that covers none of them. If no spot is free it takes the one that covers the least.

## The help button beside its neighbors

The `?` in the toolbar is small, and SETTINGS lies next to it. For a finger, the area that answers is [larger than the drawn button](Engine-ui-sizing#touch-targets), and those areas overlap. Pass the drawn rectangles of the neighbors to `help_button` as its `rivals`; a press between them then goes to one button only. The settings panel gives the right rectangles for this with [`toolbar_targets()`](Engine-launcher-overlays-toolbar#small-buttons-and-one-finger).

## Limits

- A card belongs to an id. Several things may share one card, and then count as the same thing.
- If a double id does reach the catalog, the first card wins.
- A card taller than the window is cut off, so keep the texts short.
- The pointer outside the window is over nothing.
