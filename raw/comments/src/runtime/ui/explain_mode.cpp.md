# Comments of src/runtime/ui/explain_mode.cpp

Raw material, not published: the comments removed from `src/runtime/ui/explain_mode.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 16

````cpp
/// Squared distance from `point` to the segment from `a` to `b`.
````

Before: `float segment_distance_squared(Vec2 point, Vec2 a, Vec2 b) {`

## Line 28

````cpp
/// Whether `point` lies in the convex polygon `core` grown by `radius`, edges included, whichever
````

Before: `bool contains(std::span<const Vec2> core, float radius, Vec2 point) {`

## Line 29

````cpp
/// way its points wind. One point is a circle, two a capsule.
````

Before: `bool contains(std::span<const Vec2> core, float radius, Vec2 point) {`

## Line 49

````cpp
// namespace
````

Before: `bool explains_point(const ExplainRegistry &registry, const ExplainEntry &entry, Vec2 pointer,`

## Line 82

````cpp
// a blank line between paragraphs
````

Before: `body += text;`

## Line 114

````cpp
/// Draws explain mode's indicator for this frame, on top of what is drawn so far.
````

Before: `void draw_indicator(Frame &frame, const ExplainIndicator &indicator) {`

## Line 130

````cpp
/// The card part of explain_mode(): finds and draws the card under `pointer`, its nearest
````

Before: `ExplainShown show_card(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 131

````cpp
/// corner `card_offset` panel pixels from the pointer.
````

Before: `ExplainShown show_card(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 145

````cpp
// Beside the pointer, below and to the right; flipped to the other side where the screen
````

Before: `const std::string body = card_body(*card);`

## Line 146

````cpp
// ends, and kept on screen where even that does not fit.
````

Before: `const std::string body = card_body(*card);`

## Line 150

````cpp
// A card taller than the screen is cut to it; the card widget leaves out the lines that do
````

Before: `const float height = std::min(card_height(frame, width, card->title, body), camera.viewport.y);`

## Line 151

````cpp
// not fit.
````

Before: `const float height = std::min(card_height(frame, width, card->title, body), camera.viewport.y);`

## Line 165

````cpp
// namespace
````

Before: `ExplainShown explain_mode(Frame &frame, ExplainModeState &state, const CardCatalog &catalog,`

## Line 179

````cpp
// The card moves by the badge's size, so it never covers the badge (SMB-M87/Kinetra-Lab#938).
````

Before: `const float card_offset = explain_card_offset + (indicator.mark.size.x > 0 ? explain_mark_size : 0.f);`

## Line 206

````cpp
// namespace kinetra::ui
````
