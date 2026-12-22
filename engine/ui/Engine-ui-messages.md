# Showing statistics, messages and errors

A running game has things to say: how fast it runs, that a file was saved, that something went wrong. Each kind needs its own place and its own voice. A number must be there without shouting, a message must go away by itself, and an error must stay until someone has read it.

## Table of contents

- [Which one to use](#which-one-to-use)
- [Status strip](#status-strip)
- [Message card](#message-card)
- [Lines of text over the world](#lines-of-text-over-the-world)
- [Error panel](#error-panel)
- [Limits](#limits)

[UI kit](Engine-ui) · [Documentation index](Home)

## Which one to use

| You want to show | Use | It goes away |
| --- | --- | --- |
| Numbers that keep running | The status strip | Never |
| Something that just happened | The message card | By itself, after 4 seconds |
| An error | The error panel | When the player closes it |
| A plain line, without a panel | Text over the world | When you stop drawing it |

*Takeaway:* the strip, the card and the error panel share one calm look, in the colors of the theme. Prefer them to plain lines of text.

## Status strip

The strip is one panel at the bottom left with counters, such as `Throughput 201 / 200`. You give it rows of items, each with a name, a value and, if you like, a colored dot for a state such as "Running". Every row starts a new line. When a line gets wider than allowed, it wraps, so a phone shows more lines instead of smaller letters.

It works in two steps, in [status_strip.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/status_strip.h). `status_strip_layout` computes where everything goes, without a window. `draw_status_strip` draws that. Between the two you can use the places yourself, for example to hang an explain card over each item.

Some numbers only mean something next to a goal: 48 ticks per second is fine if you asked for 48 and poor if you asked for 60. Such an item can carry a *meter*, a thin bar under its value. Set `StatusItem::meter` to the share that was reached. The bar is empty at zero or below, and full from one on. An item without a `meter` gets no bar, and the bar never makes the strip higher or wider.

A name and a value that do not fit beside each other are shortened with `...`; the name keeps at least half of the room. `StatusPlace::value` is the room left beside the name as it is drawn, so the meter lies under the value also when the name was cut.

## Message card

A message such as "Saved" with a line of detail appears at the top center, with an exclamation mark in a circle. It stays for 3 seconds and then fades in 1. In [calm mode](Engine-ui-theme#calm-mode) it disappears without fading.

You keep the moment at which the message came. Each frame, `message_opacity(age, motion)` says how visible it still is, `message_card_layout` where it goes, and `draw_message_card` draws it.

## Lines of text over the world

The simplest way to say something is a line of text over the picture. [hud_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/hud_text.h) holds one style for it: yellow numbers on the lowest lines of the window, and red errors directly above them.

`draw_line` draws one line, counted from the bottom. `draw_error` wraps a long message to the width of the window and returns how many lines it took, so you know where the next text can go. If the message needs more lines than you allow, it ends in `...`.

For statistics and errors the strip and the error panel are the better choice: they have a background, so they stay readable over any picture.

## Error panel

An error has to be read whole, so it does not fade like a message. It gets a panel at the bottom of the window ([error_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/error_view.h)), as in the launcher's menu. The panel looks like the message card: the same exclamation mark in a circle, the title "Error", and the message in the theme's text color. It is as high as the message needs, up to the whole window. A longer message scrolls with the wheel, so no part of it is out of reach.

You keep the message and how far it is scrolled. In every frame `error_panel::update` tells you three things: the new scroll position, whether the pointer is on the panel, and whether the player clicked the cross. While the pointer is on it, keep clicks away from what lies below. When the cross was clicked, remove your message.

If something at the bottom must stay in reach, such as a row of buttons, name that rectangle in every call. The panel then sits above it, unless the message is too long for that.

## Limits

- An empty message draws nothing, and so does a window too small for a title bar and one line.
- Wrapping throws `std::invalid_argument` for a width that is not positive. A word longer than a line is cut between two letters.
- The lines of text over the world have fixed colors, outside the theme.
