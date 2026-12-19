# Comments of labs/i4sim/include/i4sim/simulation/view.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/simulation/view.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// What the i4sim view shows, as plain data: shared by the headless controller, which
````

Before: `#include <kinetra/simulation/math.h>`

## Line 3

````cpp
// changes it, and the drawing code, which reads it.
````

Before: `#include <kinetra/simulation/math.h>`

## Line 12

````cpp
/// Camera zoom range in pixels per millimeter: from a whole hall to a single mover.
````

Before: `inline constexpr kinetra::ZoomLimits zoom_limits{0.005f, 10};`

## Line 15

````cpp
/// A debug layer of the world view. Every layer but HEATMAP, CONTACT SHAPES and AIDS starts
````

Before: `enum class Layer : std::uint8_t {`

## Line 16

````cpp
/// selected (ViewLayers()); layers are drawn only in debug mode. PATHS, FORCES, AIDS and
````

Before: `enum class Layer : std::uint8_t {`

## Line 17

````cpp
/// BORDERS consist of parts, which are layers of their own: a part is drawn only while it and
````

Before: `enum class Layer : std::uint8_t {`

## Line 18

````cpp
/// its layer are selected (parent_layer).
````

Before: `enum class Layer : std::uint8_t {`

## Line 20

````cpp
/// Cell outlines of the route grid.
````

Before: `grid,`

## Line 22

````cpp
/// Free cells tinted by their heatmap weight.
````

Before: `heatmap,`

## Line 24

````cpp
/// Each mover's remaining route, and its retreat and passing targets.
````

Before: `paths,`

## Line 26

````cpp
/// What changes each mover's velocity: its steering components and their result.
````

Before: `forces,`

## Line 28

````cpp
/// Walls, and the junction and corridor zones with their exit reservations.
````

Before: `borders,`

## Line 30

````cpp
/// The radius within which a mover predicts conflicts.
````

Before: `detection,`

## Line 32

````cpp
/// Outline of each mover's collision box.
````

Before: `contact_shapes,`

## Line 34

````cpp
/// Part of PATHS: the line along each mover's remaining route.
````

Before: `routes,`

## Line 36

````cpp
/// Part of PATHS: the arrow to a mover's corridor retreat target.
````

Before: `retreat_targets,`

## Line 38

````cpp
/// Part of PATHS: the arrow to a mover's predictive passing target.
````

Before: `passing_targets,`

## Line 40

````cpp
/// Part of FORCES: the steering component toward the next route point.
````

Before: `seek_force,`

## Line 42

````cpp
/// Part of FORCES: the steering component away from other movers.
````

Before: `collision_force,`

## Line 44

````cpp
/// Part of FORCES: the steering component away from walls.
````

Before: `border_force,`

## Line 46

````cpp
/// Part of FORCES: the steering component of predictive avoidance.
````

Before: `predictive_force,`

## Line 48

````cpp
/// The arrow of each mover's velocity, as long as its share of the top speed.
````

Before: `velocity,`

## Line 50

````cpp
/// Part of FORCES: the arrow of the acceleration that is applied after all components,
````

Before: `result_force,`

## Line 51

````cpp
/// the limit and the borders.
````

Before: `result_force,`

## Line 53

````cpp
/// Part of BORDERS: the wall segments.
````

Before: `walls,`

## Line 55

````cpp
/// Part of BORDERS: the junction and corridor zones with their exit reservations.
````

Before: `traffic_zones,`

## Line 57

````cpp
/// The motion aids of the selected mover, or of every mover with `all_movers`: what its
````

Before: `aids,`

## Line 58

````cpp
/// steering took into account in the last tick (Simulation::motion().aids()).
````

Before: `aids,`

## Line 60

````cpp
/// Part of AIDS: the line to the neighbor behind a predicted encounter, both movers where
````

Before: `encounter,`

## Line 61

````cpp
/// they are predicted to touch, and the time until then.
````

Before: `encounter,`

## Line 63

````cpp
/// Part of AIDS: the arrow of the velocity the mover wants, as long as its share of the
````

Before: `wanted,`

## Line 64

````cpp
/// top speed.
````

Before: `wanted,`

## Line 66

````cpp
/// Part of AIDS: where the mover was drawn in the last seconds.
````

Before: `trail,`

## Line 68

````cpp
/// Part of AIDS: the square in which steering takes movers, the distance within which it
````

Before: `sensing,`

## Line 69

````cpp
/// takes borders, and a mark on every mover and border it took.
````

Before: `sensing,`

## Line 71

````cpp
/// Part of AIDS: the aids of every mover instead of the selected one's.
````

Before: `all_movers,`

## Line 74

````cpp
/// Number of Layer values.
````

Before: `inline constexpr std::size_t layer_count = 24;`

## Line 77

````cpp
/// The layer that `layer` is a part of, or `layer` itself for a top-level layer.
````

Before: `constexpr Layer parent_layer(Layer layer) {`

## Line 104

````cpp
/// Which debug layers are selected: a set of Layer values.
````

Before: `class ViewLayers {`

## Line 107

````cpp
/// What a session starts with: every layer and part selected except HEATMAP and CONTACT
````

Before: `ViewLayers() {`

## Line 108

````cpp
/// SHAPES, whose tint and outlines cover the routes and forces a first look is about, and
````

Before: `ViewLayers() {`

## Line 109

````cpp
/// AIDS, which explains one mover, with its part ALL MOVERS.
````

Before: `ViewLayers() {`

## Line 117

````cpp
/// No layer selected: what the world view draws outside debug mode.
````

Before: `static ViewLayers none() {`

## Line 123

````cpp
/// Whether `layer` is selected.
````

Before: `bool selected(Layer layer) const { return selected_.test(index(layer)); }`

## Line 125

````cpp
/// Selects `layer` when it is not, and the other way around.
````

Before: `void toggle(Layer layer) { selected_.flip(index(layer)); }`

## Line 127

````cpp
/// Whether the world view draws `layer`: it is selected, and so is the layer it is a part
````

Before: `bool shows(Layer layer) const { return selected(layer) && selected(parent_layer(layer)); }`

## Line 128

````cpp
/// of. Turning a layer off hides its parts but keeps their selection.
````

Before: `bool shows(Layer layer) const { return selected(layer) && selected(parent_layer(layer)); }`

## Line 135

````cpp
// namespace i4sim
````
