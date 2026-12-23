# Drawing shapes and reading frames back

Drawing means telling the graphics card which triangles go where, thousands of times per frame. Kinetra hides that behind a few shapes: a circle, a box, a line, a polygon, an image and text. This page explains how to use them, how a whole element can fade, how one frame is drawn inside another, and how a program gets a finished picture back.

## Table of contents

- [Shapes](#shapes)
- [Text](#text)
- [Images](#images)
- [Making a picture without a window](#making-a-picture-without-a-window)
- [Fading a whole element](#fading-a-whole-element)
- [A frame inside a frame](#a-frame-inside-a-frame)
- [Reading a frame back](#reading-a-frame-back)
- [Limits](#limits)

[Runtime and rendering](Engine-runtime) · [Documentation index](Home)

## Shapes

```cpp
runtime.begin({0.035f, 0.045f, 0.07f, 1});
runtime.renderer().circle(ball.position, ball.radius, orange);
runtime.end();
```

Everything between `begin` and `end` belongs to one frame. `begin` clears the window with a background color; `end` shows the result. You give positions and sizes in world units, and the runtime's [camera](Engine-ui-camera#the-camera) turns them into pixels.

The [renderer](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/renderer.h) knows `circle`, `ellipse` and `ellipse_outline`, `box` (which can be turned), `line`, `polygon` and `image`. An ellipse shows a round thing that turns over, such as a coin: make one radius `radius * std::abs(std::cos(turn))`. Seen exactly from its side it stays a line one pixel wide, so the coin never disappears halfway. `faded_polygon` fades out toward its edge, which makes the shadow below a panel. For a body from the simulation there is `draw_body` in [body_view.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/body_view.h): it draws the right shape at the right place, and `draw_heading` adds a line that shows which way it is turned.

These shapes are flat and seen from straight above. To tilt the view and give shapes a height, draw them [in a scene](Engine-ui-camera-views-drawing); there `draw_body` can [make a body stand up](Engine-ui-camera-views-solids#bodies-of-the-simulation).

Later drawing covers earlier drawing, except between the solids of such a scene. Shapes are collected and sent to the graphics card in groups, because that is much faster than one by one. An image or a piece of text ends a group, so the order stays exactly that of your calls.

Two things are your own task. Draw only what the camera can see: the renderer does not sort out what lies outside the window. And a polygon must be convex, without dents, because the renderer does not check it.

## Text

Use the functions of the [UI kit](Engine-ui-drawing#text-by-its-role) for text. Below them the renderer has `glyphs`, which draws letters from one picture that is compiled into the program.

That picture stores no letters but distances: for every point, how far it is from the edge of a letter. The shader draws everything on the inside and makes the edge one pixel soft, at any size. An outline is the same trick with a second distance.

If the driver does not accept this shader, `text_available()` is false and all text falls back to the simple [dot font](Engine-ui-drawing#when-the-font-cannot-be-used). `force_text_fallback(true)` switches to it on purpose, so you can check that your screen stays readable.

## Images

An `RgbaImage` is a picture in memory: rows from the top left, four bytes per pixel. It cannot be changed after it is made. Kinetra reads no image files; loading a PNG is up to the application.

The renderer copies an image to the graphics card when it is first drawn and uses that copy again as long as you keep drawing the same image. It stores the colors already multiplied by their transparency, which prevents dark edges around see-through pictures.

## Making a picture without a window

A card in a menu can show a small map of a level. Nobody has to draw that map by hand: the program knows where the walls are. A `PixelCanvas` ([pixel_canvas.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/pixel_canvas.h)) lets it fill in the pixels itself, without a window or a graphics card, so a test can check the result too:

```cpp
kinetra::PixelCanvas canvas(384, 216, background);
canvas.rectangle({{40, 30}, {120, 60}}, wall);
canvas.outline({{0, 0}, {384, 216}}, 2, border);
canvas.circle({250, 100}, 12, station);
const auto picture = std::make_shared<const kinetra::RgbaImage>(canvas.width(), canvas.height(), canvas.pixels());
```

Places and sizes are in pixels from the top left. What lies outside the canvas is cut off, and an outline runs along the inside of its rectangle. A shape replaces what was there, its transparency included; nothing is mixed.

Every pixel is either filled or not, without soft edges, and the picture is the same with every compiler. Edges are rounded to whole pixels, and the center and radius of a circle to half pixels. So a thin thing can vanish: give a rectangle sides of at least one pixel and a circle a radius of at least one. An outline is always at least one pixel wide, unless you ask for a width of zero or less.

## Fading a whole element

To make a panel half transparent, with its text and its pictures, wrap its drawing:

```cpp
const ScopedOpacity faded(runtime.renderer(), 0.5f);
draw_panel_and_everything_in_it();
```

Everything drawn while `faded` exists gets half its opacity. Scopes inside each other multiply. One effect may surprise you: each shape fades by itself, so where two of them overlap you see the lower one through the upper one. Fading the element as one picture would avoid that, but costs far more.

## A frame inside a frame

The launcher shows a small running preview of a game on its card. The game draws its whole frame, with its own `begin` and `end`, and knows nothing about the card.

`Runtime::draw_into(rect, camera, draw)` makes this work. While `draw` runs, the given camera is the camera, its `begin` clears only the rectangle, and its `end` does not show anything yet. Afterwards the outer frame goes on as if nothing had happened, also when the inner one threw an exception. A `draw_into` inside another one throws `std::logic_error`.

## Reading a frame back

A test wants to know whether a pixel is red. A capture tool wants to save the picture. Both ask the reader:

```cpp
runtime.reader().read_back(true);
draw_one_frame(runtime);
const FramePixels &frame = runtime.reader().frame();
```

From then on every `end` copies the frame into memory before it is shown. `pixel(x, y)` gives one pixel, counted from the top left. The size is in the real pixels of the drawing, so on a sharp monitor it is larger than the window's own size.

It is off by default, because every copy has to wait for the graphics card. A game that wants pictures all the time asks for the [last seconds of frames](Engine-runtime-history) instead, which come later and smaller but without a wait.

Why copy *before* the frame is shown? Afterwards the content of the buffer is no longer guaranteed. By reading what was just drawn, a test without a screen and a program in a window get the same pixels.

## Limits

- A shape with a value that is not finite or a size that is not positive throws `std::invalid_argument`, as does a polygon with fewer than three points.
- So does an image larger than the graphics card allows, or one whose number of bytes does not match its size.
- A `PixelCanvas` throws `std::invalid_argument` for a width or height that is not above zero, and for a place, size or color that is not finite. A circle without a radius draws nothing.
- `begin` checks the camera and throws for a zoom that is not above zero.
- `frame()` throws `std::logic_error` when nothing has been read yet. The next `end` overwrites what it returned.
- Without a screen the drawing surface keeps the size with which the window opened, so after growing the window there, the new part is undefined.
