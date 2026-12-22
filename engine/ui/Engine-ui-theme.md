# Theme, calm mode and colors of the interface

Every button, panel and text in Kinetra takes its looks from one place. Change that one value and the launcher, the settings panel and a game's own screens change together. The same value says how much may move, so a player who gets dizzy from shaking screens can switch all of it off at once.

## Table of contents

- [One value is the whole look](#one-value-is-the-whole-look)
- [Which theme is on](#which-theme-is-on)
- [Calm mode](#calm-mode)
- [Colors for every vision](#colors-for-every-vision)

[UI kit](Engine-ui) · [Documentation index](Home)

## One value is the whole look

A `Theme` ([theme.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/ui/theme.h)) is a plain value: colors, sizes, text styles, the font and the icons. No widget contains a color or a size of its own. A new look is therefore a new theme, and no widget has to change. To alter a part, copy the theme and set that part. An application may also bring a completely different one, with a pixel font and pixel icons.

Colors are named after what they are *for*, not after how they look:

- **Surfaces:** `surface`, `title_bar`, `border`, `rule` (the line between rows), `band` (the row under the pointer) and `section` (behind a heading).
- **Text:** `text`, `bright` for headings and what lies under the pointer, `dim` for what cannot be used.
- **Controls:** `button`, `accent` for the control under the pointer, `value`, and `on` for a mark that is on.
- **Meaning:** `warning`, `danger`, and eight `categories` for things a legend tells apart. Give a category to one concept, the same in every application.

Sizes are the `Metrics`: corner radius, border width, padding, the gap between things, the height of a row and the shadow. They are in *panel pixels*, which a frame multiplies by its scale. Text has four roles: `body`, `small` for hints and units, `heading`, and `title` for the largest text on a screen.

`default_theme()` is the look called Calm: blue-grey panels, slightly see-through, with softly rounded corners and a shadow. Watch out for one trap. An empty `Theme{}` is not the default look: its metrics have square corners and lower rows.

## Which theme is on

The window holds the theme an application draws in, set with `Runtime::set_theme()`. Kinetra's own panels, such as settings, the debug menu, the inspector and the launcher, ask `ui::overlay_theme(runtime)` which one to use. At present that is always the window's, so one screen has one look. That function in [draw.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/runtime/ui/draw.h) is the only place that decides it.

When the [launcher](Engine-launcher-overlays-loop#sounds-themes-and-the-window-title) starts an application that brought its own theme, it sets it, and puts its own back afterwards.

## Calm mode

Some players get sick from a shaking picture, and flashes can be dangerous. Calm mode takes both away. It is one switch in `Accessibility` ([accessibility.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/accessibility.h)), which the application keeps for the whole run and shows as a row in the [settings panel](Engine-launcher-overlays-settings#rows-every-application-shares).

The switch works through the theme. `theme_for(settings)` gives the theme with its `Motion` part replaced by `calm_motion`:

| Part of `Motion` | Governs | Under calm mode |
| --- | --- | --- |
| `shake_scale` | How far the screen shakes | 0: not at all |
| `flashes` | Whether a hit or a pickup may flash | No: a steady mark instead |
| `transition_scale` | How long a fade or slide takes | 0: it ends at once |
| `particle_scale` | How many particles an effect emits | 0: none |

*Takeaway:* effects ask the theme how much they may move, so a new effect obeys calm mode without knowing about it.

Draw with `theme_for(your settings)`, never with `default_theme()` directly, or your screen ignores the switch. Movement of the game itself, trails and the speed of the simulation stay as they are, because they carry the content. How each effect replaces its movement by something steady is in [motion and feedback](Engine-ui-motion).

## Colors for every vision

Not everyone sees all colors apart. To some players a red enemy beside a green friend looks the same. Kinetra does not offer a color-blind setting. It chooses every set of colors that carries meaning so that it works for everyone, and tests it.

The test is `find_clash(colors)` in [color_vision.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/view/color_vision.h). It works out how each color looks with each of the three kinds of color blindness, measures how far every pair then lies apart, and returns the closest pair if that is too close. No result means every pair stays distinct. Use it on your own enemy states, legends and arrows; Dotio's enemies and the theme's own categories are checked this way.

How it measures:

- `simulate(color, vision)` computes the color as a protan, deutan or tritan sees it, with the model of Machado, Oliveira and Fernandes (2009) at full strength. A set that passes the hardest case passes the milder ones.
- Distances are measured in OKLab, a color space in which equal steps look about equally large. Black and white are 1 apart there; a difference you can just see is about 0.02.
- The minimum is `distinct_distance`, 0.07. The Okabe-Ito colors, a well-known safe set, are at least 0.074 apart, so a set that passes is about as safe as that one.

`mix_perceptual(from, to, share)` mixes two colors in the same space. A heat map made with it gets lighter evenly, for every kind of vision. A small mark such as a swatch in a legend needs more: the tests ask for four times the minimum distance to its panel.
