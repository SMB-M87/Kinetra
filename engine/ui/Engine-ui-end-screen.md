# The end screen after a round

A round is over. The player wants to know what happened and how to go on. The end screen shows both on a card over the frozen picture: a title, some figures, perhaps a graph or a table, and one button. A game uses it for its result, a simulation for its report.

## Table of contents

- [What is on it](#what-is-on-it)
- [A table with a picture beside it](#a-table-with-a-picture-beside-it)
- [Showing it](#showing-it)
- [Why it does not react at once](#why-it-does-not-react-at-once)
- [Who gets the click](#who-gets-the-click)
- [More buttons beside the action](#more-buttons-beside-the-action)
- [A control in the title row](#a-control-in-the-title-row)
- [Drawing in the reserved places](#drawing-in-the-reserved-places)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## What is on it

```mermaid
flowchart TD
    Title["Title, with a badge such as NEW RECORD and room for a control of yours"] --> Subtitle["Subtitle"]
    Subtitle --> Figures["Figures: TIME 1:42, best 1:30"]
    Figures --> Series["Series: a graph, with a picture beside it"]
    Series --> Table["Table: rows of cells, with a picture beside it"]
    Table --> Notes["Notes: small lines of text"]
    Notes --> Action["The action: one button"]
    Action --> Hint["Hint: how to take it"]
```

*Takeaway:* from top to bottom; only the title and the action are always there, and the sections between them may come in any order and number.

You describe the card with an `EndScreen` ([end_screen.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/end_screen.h)). Every word on it is yours. Its sections are of four kinds:

- **`EndFigures`** is a row of numbers with a label. Each can have a line below it that compares, such as "best 1:30", colored for better or worse. On a narrow screen two stand beside each other instead of four.
- **`EndSeries`** is a graph of something over the run, such as health. A `marker` draws a line at one moment. A `view` keeps a frame free beside the graph, in which you draw a picture yourself, such as a replay of the last seconds.
- **`EndTable`** is a [table](#a-table-with-a-picture-beside-it), such as the steps of a run with the time of each.
- **`EndNotes`** is small text.

## A table with a picture beside it

A player of a long run wants to see how far it came: which steps, when, and which were never reached. An `EndTable` lists them as rows of text cells under a small label. A row that is `dim` is drawn in gray and without the colored bar at its left, for a step that was not reached.

The first column takes the room that is left, and the others are as wide as their widest cell and end at their right edge. So numbers always stay whole, and a name that does not fit is cut with "...".

Like a graph, a table can have a `view`: a frame in which you draw something yourself, such as [a family tree](Engine-ui-sizing#a-tree-in-rows). It stands to the right of the table, and below it on a narrow card. When the card is not high enough, the picture gives way first. It shrinks, at most to the height of a graph, then disappears and leaves the table the full width. With two tables, the later picture waits until the earlier one is whole.

## Showing it

Keep an `EndScreenState`, make a fresh one when the run ends, and call these in every frame:

```cpp
state.advance(real_seconds);
if (ui::end_screen(frame, area, screen, state))
    start_next_round();
```

It returns true when the player takes the action: with Space, Enter or the A button of a controller, by pressing the button, or by clicking anywhere else in the area. Escape and all other keys are left to you.

The rest of the screen gets dark, so the card stands out while you can still see how the run ended. Set `backdrop` to change how dark. The card fades in over a quarter of a second, or at once in [calm mode](Engine-ui-theme#calm-mode).

## Why it does not react at once

A player who dies is usually still pressing something. If the first key counted, the result would be gone before anyone saw it. So for the first half second nothing works. After that only a *fresh* press counts: a key, button or finger that was already down has to come up first. Calm mode does not shorten this lock, because it is a protection and not a decoration.

## Who gets the click

While the screen shows, a click in its area belongs to it, also during the lock. But widgets answer in the order in which you call them. A button that you call *before* the end screen still takes its click first, and would act on the frozen run behind it. So call none of your own widgets inside the area before it.

Some controls stay usable on top of the end screen, such as `?` and the toolbar. You call them after it, so it has to know about them, or a press on `?` would start the next round. Pass their rectangles, as they are drawn, in the last argument:

```cpp
const std::array above{help_rect, settings_rect};
if (ui::end_screen(frame, area, screen, state, above))
    start_next_round();
```

A press that belongs to one of them is left alone, even where it lies over the action button. The end screen decides this with `touch_hit`, so a finger just beside a small button counts as well ([touch targets](Engine-ui-sizing#touch-targets)). So name controls that use `touch_hit` themselves, as `help_button` and the toolbar do. A plain `ui::button` or `text_field` answers only where it is drawn, so a finger just beside it reaches neither of the two.

A whole panel on top covers its place with [`Frame::cover`](Engine-ui-frame#when-something-lies-on-top) instead; the end screen leaves clicks there alone.

## More buttons beside the action

A game may offer "Watch again" beside "Next round". The end screen still draws only the action, but it can make room. Give it an `EndRow` with the widths of your own buttons and the place of the action among them. All of them then stand centered as one row, and `end_screen_layout(...).row` gives the rectangles in which you draw yours.

The kit never shrinks a button. A row wider than the card runs over its right edge, so check your widths on a phone.

## A control in the title row

A player may want to type something for the next round, such as a seed. Set `title_control` to an `EndTitleControl` with the size of your control in pixels, its label included. The layout keeps `title_control` free to the right of the title, or on a row of its own below it when the title row is too narrow. With `refusal` set, it also keeps one line free below, `refusal`, to say why the typed text was not accepted. You draw both yourself.

Pass the control's rectangle in `above`, or a press on it starts the next round. The keys need a guard too: the end screen takes Enter and Space even while the player types. So ask the field first, and call `text_field` after the end screen:

```cpp
const bool typing = field.focused;
if (ui::end_screen(frame, area, screen, state, above) && !typing)
    start_next_round();
```

## Drawing in the reserved places

`end_screen_layout(frame, area, screen)` gives the place of every part. You need it for your own buttons and pictures, and a test needs it to click. Section number `i` has its picture in `views[i]`, and a table its rows and columns in `tables[i]`; `tables[i].table` is the table without its picture, which is what an explain card should cover. Draw the pictures after `end_screen()`, with the `opacity()` of the state so that they fade in along with the card.

On a small screen not everything may fit. The button and the hint keep the bottom of the card, and the rest is left out from the first part that does not fit, in this order: your control in the title row, its refusal line, the subtitle, the sections. Such a part has a rectangle without a size: draw in it only when it has one. On the smallest screens the hint goes too, but the button always stays.

## Limits

- A graph with fewer than two samples draws no line. Samples outside its limits are drawn at the edge.
- A picture beside a graph with a share or proportion that is not a positive number is left out; the rest of the card stays as it is.
- On a card narrower than `narrow_width`, 480 unless you set it, the picture stands above the graph instead of beside it, and below a table. The width is compared in *window* pixels and does not grow with the scale. On a [dense screen](Engine-ui-sizing#display-density) multiply it by `frame.scale()`, or the names of a table have too little room.
