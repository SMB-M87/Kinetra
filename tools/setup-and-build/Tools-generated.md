# The generated icon, font and cards

Some files in the repository were written by a program: the icon, the letters the engine draws with, and the explanations a game shows on screen. They are committed like any other file, so you can build Kinetra without Python. This page says what each generator makes, from what, and what to do when a check says a file is out of date.

## Table of contents

- [Commit the result, check it in CI](#commit-the-result-check-it-in-ci)
- [The icon](#the-icon)
- [The font](#the-font)
- [What the font settings mean](#what-the-font-settings-mean)
- [The explain cards](#the-explain-cards)

[Tools](Tools) · [Documentation index](Home)

## Commit the result, check it in CI

```mermaid
flowchart LR
    In["the script's constants,<br/>the font file, the card pages"] --> Gen["make_icon.py, make_font.py,<br/>make_cards.py"]
    Gen --> Out[committed files]
    Out --> Check["CI: does a fresh run<br/>give the same?"]
    Out --> Build["the build"]
```

*Takeaway:* nothing is generated while you build, and the check keeps the files and their sources in step.

Each generator works the same way. Run it without options to write its files, and with `--check` to compare them with a fresh run; the check exits 1 when they differ. CI runs all three checks. So when you change a constant or a source, run the script and commit what it wrote. Never edit a generated file by hand.

## The icon

[make_icon.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/make_icon.py) draws the Kinetra icon from a few shapes: a rounded frame, thick lines, circles. It works out for each point how far it lies from the edge of a shape, and averages sixteen points per pixel, which keeps the edges smooth even at 16 pixels.

It writes three files. `resources/kinetra.ico` is the icon of a Windows program ([how a program gets it](Tools-cmake#an-icon-for-a-windows-program)), `resources/kinetra-icon.png` is the picture itself, and `src/runtime/window_icon.inc` is the icon of the window. Its check compares pixels and not bytes, because two versions of the compression library may pack the same picture differently.

## The font

Text has to stay sharp at every size. Storing each letter as a picture at one size gives blurred letters at any other. So the engine stores for each point how far it is from the edge of the letter, a *signed distance field*. The graphics card can draw a sharp edge from that at many sizes, and an outline or a soft border as well.

[make_font.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/make_font.py) makes this field from the [UI font](Resources-fonts). It writes the measures of each letter and the kerning (`include/kinetra/runtime/detail/font_metrics.inc`) and the picture with all letters, the atlas (`src/runtime/font_atlas.inc`). A run takes about a second. Run it again after you change the font or a constant, and commit both files. The result is text, the same byte for byte on every machine, so its check compares it exactly.

The script reads the TrueType file with a small reader of its own, which knows what this font needs. A variable font, or one with CFF outlines, is refused with a message. One limit to know when you replace the font: the kerning of all scripts in the file is taken together, so a font with different kerning per script would get the values added up.

## What the font settings mean

The constants at the top of the script decide what comes out:

- **The characters:** printable ASCII, Latin-1, and the typographic marks the UI uses. A character outside this set draws as a missing glyph.
- **32 pixels per em** in the atlas: text stays sharp up to about two and a half times that size.
- **A spread of 4 pixels:** how far from an edge the distance is still known. It is the widest outline and the softest edge that can be drawn.
- **Padding between letters,** so that a letter never picks up a piece of its neighbor.
- **Flatness:** how far a straight line may lie from the curve it replaces.
- **The smallest kerning kept, 2% of an em.** That is less than a pixel in a title of 32 pixels. It keeps about 2,600 of the font's 6,550 pairs.

## The explain cards

A game can explain itself: rest the pointer on something and a card says what it is, why it behaves so and what to try. Each card is written once, as a small block in a Markdown file ([how to write one](Work-documentation-cards)). [make_cards.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/make_cards.py) checks every block and writes them into a C++ header, so the text and the screen can never say different things. Because the cards are compiled in, the web build needs no extra files.

```sh
python3 tools/make_cards.py          # Kinetra's own cards
python3 tools/make_cards.py --check  # does the committed header still match?
# an application: its own pages, header, namespace and function
python3 external/Kinetra/tools/make_cards.py --root . --out labs/demo/src/cards.h \
    --namespace demo --function demo_cards labs/demo/docs/cards.md
```

A block that breaks a rule, or a name used twice, stops the script with the file and line. A block inside a fence of four backticks is an example and is skipped.

Kinetra's own cards are in `tools/cards/*.md`, for the rows it puts in a [settings panel](Engine-launcher-overlays-settings#explaining-the-rows) itself. They end up in `kinetra_cards.h`, and a game adds them to its own catalog. All other cards you see are Lab's.
