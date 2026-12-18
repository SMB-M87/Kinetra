# Comments of include/kinetra/view/ui/explain.h

Raw material, not published: the comments removed from `include/kinetra/view/ui/explain.h` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the UI kit shows, for explain mode (SMB-M87/Kinetra-Lab#701): every widget call
````

Before: `#include <kinetra/view/actions.h>`

## Line 3

````cpp
// registers its rectangle and the id of the card that explains it, and the cards themselves
````

Before: `#include <kinetra/view/actions.h>`

## Line 4

````cpp
// come from card blocks in the docs (tools/make_cards.py). Headless, so a test reads what a
````

Before: `#include <kinetra/view/actions.h>`

## Line 5

````cpp
// frame drew without a window. Explain mode, which looks up the card under the pointer, and
````

Before: `#include <kinetra/view/actions.h>`

## Line 6

````cpp
// the check that every element has a card are in runtime/ui/explain_mode.h.
````

Before: `#include <kinetra/view/actions.h>`

## Line 21

````cpp
/// One thing on screen and the card that explains it. `card` is an id such as
````

Before: `struct ExplainEntry {`

## Line 22

````cpp
/// `demo.layer.velocity` (`<lab>.<kind>.<name>`); empty means the caller gave none, which the
````

Before: `struct ExplainEntry {`

## Line 23

````cpp
/// check for unexplained elements reports.
````

Before: `struct ExplainEntry {`

## Line 24

````cpp
///
````

Before: `struct ExplainEntry {`

## Line 25

````cpp
/// A widget is a rectangle `rect` in logical screen pixels. A world object (`world` true) is a
````

Before: `struct ExplainEntry {`

## Line 26

````cpp
/// convex shape in world units instead: the registry's world_points() from `first`, `count` of
````

Before: `struct ExplainEntry {`

## Line 27

````cpp
/// them, in either winding, grown by `radius`; its `rect` is empty. It is looked up through the
````

Before: `struct ExplainEntry {`

## Line 28

````cpp
/// camera the frame was drawn with, so it is hit wherever the camera moved it.
````

Before: `struct ExplainEntry {`

## Line 39

````cpp
/// What one frame drew, in drawing order: a later entry lies on top of an earlier one.
````

Before: `class ExplainRegistry {`

## Line 42

````cpp
/// Records that `rect` shows what card `card` explains; an empty `card` records an element
````

Before: `void add(Rect rect, std::string_view card) {`

## Line 43

````cpp
/// without one.
````

Before: `void add(Rect rect, std::string_view card) {`

## Line 47

````cpp
/// Records a world object: the convex polygon `core` in world units, in either winding
````

Before: `void add_world(std::span<const Vec2> core, float radius, std::string_view card) {`

## Line 48

````cpp
/// (convex_shape() of simulation/geometry.h gives it counterclockwise), grown by `radius`
````

Before: `void add_world(std::span<const Vec2> core, float radius, std::string_view card) {`

## Line 49

````cpp
/// (a circle is its center with its radius). An empty `core` records nothing.
````

Before: `void add_world(std::span<const Vec2> core, float radius, std::string_view card) {`

## Line 56

````cpp
/// Every entry, bottom-most first.
````

Before: `const std::vector<ExplainEntry> &entries() const { return entries_; }`

## Line 58

````cpp
/// The core points of every world entry, which ExplainEntry::first and count index.
````

Before: `const std::vector<Vec2> &world_points() const { return world_points_; }`

## Line 60

````cpp
/// The core points of world entry `entry`; empty for a widget.
````

Before: `std::span<const Vec2> core(const ExplainEntry &entry) const {`

## Line 66

````cpp
/// Forgets every entry, for the next frame.
````

Before: `void clear() {`

## Line 77

````cpp
/// What a card says about one concept, written as a card block in a cards file and compiled in
````

Before: `struct ExplainCard {`

## Line 78

````cpp
/// by `tools/make_cards.py` (format: the wiki page Documentation, "Card blocks"). `source` is the
````

Before: `struct ExplainCard {`

## Line 79

````cpp
/// page and heading the block stands under, such as `labs/demo/docs/cards.md#layers`, so a card
````

Before: `struct ExplainCard {`

## Line 80

````cpp
/// links back to its docs.
````

Before: `struct ExplainCard {`

## Line 92

````cpp
/// Every card of an application, looked up by id. `make_cards.py` has already refused a
````

Before: `class CardCatalog {`

## Line 93

````cpp
/// duplicate id; should one reach the catalog anyway, the first card with that id wins.
````

Before: `class CardCatalog {`

## Line 99

````cpp
/// The card with id `id`, or null when there is none.
````

Before: `const ExplainCard *find(std::string_view id) const {`

## Line 105

````cpp
/// Whether a card with id `id` exists.
````

Before: `bool contains(std::string_view id) const { return find(id) != nullptr; }`

## Line 107

````cpp
/// Every card, in the order the generated source lists them (sorted by id).
````

Before: `const std::vector<ExplainCard> &cards() const { return cards_; }`

## Line 114

````cpp
// namespace kinetra::ui
````
