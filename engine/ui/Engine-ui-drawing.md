# Drawing panels and text

Before there are buttons there have to be frames and letters. This page is about the layer below the widgets: how a panel with rounded corners and a shadow gets on the screen, and how text is measured and drawn so that it stays sharp at every size.

## Table of contents

- [Frames](#frames)
- [Text by its role](#text-by-its-role)
- [The font](#the-font)
- [When the font cannot be used](#when-the-font-cannot-be-used)
- [Icons](#icons)
- [Names for code outside Kinetra](#names-for-code-outside-kinetra)

[UI kit](Engine-ui) · [Documentation index](Home)

## Frames

A panel is a rectangle with a fill, a border, rounded corners and a shadow. `draw_frame` in [draw.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/draw.h) draws one from a `FrameStyle`. You rarely fill in that style yourself: `panel_frame(theme)` gives the look of a panel and `control_frame(theme, lit)` that of a button, brighter under the pointer.

Everything is placed on whole pixels, so edges are never blurred. The border runs around the fill instead of under it, so a see-through panel does not show its border through its middle. A fill inside a frame, such as a title bar, needs a slightly smaller corner to follow the inside of the border; `inner_radius(theme)` gives it.

Larger pieces are made from these: `draw_titled_panel` for a panel with a title bar, `draw_sign_button` for a small square button, `draw_text_button`, and `draw_icon_button`. The file [draw.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/runtime/ui/draw.cpp) is the only place where a theme turns into triangles. That is a rule worth keeping: a new look then changes the theme and at most this one file.

## Text by its role

Ask for text by what it is, not by its size:

```cpp
ui::draw_text(runtime, theme, ui::TextRole::heading, "SOUND", origin, scale);
```

The theme fills in the size and the color. The origin is the top left corner of the capital letters. Tails such as that of a *g*, and accents, stick out below and above it.

Letters differ in width, so **never count characters** to see whether a text fits. Measure it: `text_width(theme, role, text)` gives the width in panel pixels. `wrap_text` cuts a text into lines, and `fitting_prefix` gives the longest beginning that fits.

A name that a player typed can be longer than its place. `clipped_name(theme, role, name, width)` in [cards.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/cards.h) returns it unchanged when it fits, and otherwise cuts it at a letter and ends it in `...`. `clipped_lines` does the same for a text of several lines, wrapped by word. Both only measure, so they work without a window. In a place too narrow for even the dots, the dots remain.

## The font

The normal font is Nunito. Drawing letters as pictures would make them blurry when enlarged. Instead the picture stores, for every point, the *distance* to the edge of the letter, and the graphics card draws the edge from that. One picture then gives sharp letters at every size. How the shader does it is in [drawing on the renderer](Engine-runtime-drawing#text).

The font covers English and Western European characters, plus `– — ‘ ’ “ ” … €`. Anything else shows as a question mark. Text is UTF-8, and broken bytes never cause a crash: each counts as one unknown character. The picture and the table of widths are made by [make_font.py](Tools#make_fontpy) from [the font files](Resources-fonts); do not edit them by hand.

The function below the roles is `draw_text(runtime, text, origin, scale, color, effects)` in [bitmap_text.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/bitmap_text.h). Its effects can put an outline around the letters, for text over a busy background, or a shadow behind them.

## When the font cannot be used

There is a second font inside the code: small letters of 5 by 7 dots. It serves as a look of its own for a pixel style, and as a safety net. If the graphics driver refuses the shader of the normal font, text is drawn with these dots, so an error message can still be read.

The dots have other widths. For text aligned to the right or centered, measure with `drawn_text_width`, which measures what will really be drawn. Wrapping keeps measuring the normal font, so in the safety net a line can run past its panel. That is accepted: it only has to stay readable. The [picture cards](Engine-launcher-overlays-menu#picture-cards) do better: they measure their name, summary and hint in the font that is drawn. Only the long text of the larger card can still run out.

The dot font has capitals, digits and all punctuation of ASCII. Small letters show as capitals and accented letters as blanks.

## Icons

An icon is also 5 by 7 dots, and part of the theme. There are twelve: the arrows of a fold, check boxes, radio marks, a cross, a question mark, a gear, and pause, play and step. `draw_icon` draws one.

## Names for code outside Kinetra

[overlay_style.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/overlay_style.h) offers panel and button functions, such as `overlay::draw_panel`, for code that does not use the kit. They draw the same frames in the same theme. Its color constants, however, are those of the default theme, whatever theme is on. In new code use the kit.
