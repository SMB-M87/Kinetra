# Comments of labs/i4sim/include/i4sim/presentation/detail/world_view.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/presentation/detail/world_view.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````cpp
// Drawing of the factory floor: everything of an i4sim frame that is placed in the world.
````

Before: `#include "i4sim/simulation/simulation.h"`

## Line 17

````cpp
/// Clear color of a frame that shows a factory.
````

Before: `inline constexpr kinetra::Color world_background{0.045f, 0.055f, 0.07f};`

## Line 20

````cpp
// Every set of colors below is told apart under normal, protan, deutan and tritan vision
````

Before: `namespace force_color {`

## Line 21

````cpp
// (kinetra::find_clash, labs/shared/tests/palette_tests.cpp, SMB-M87/Kinetra-Lab#501).
````

Before: `namespace force_color {`

## Line 23

````cpp
/// The arrows on a mover: the steering components of the FORCES layer and their result,
````

Before: `namespace force_color {`

## Line 24

````cpp
/// white as in every lab, and the VELOCITY layer. The components take the theme's
````

Before: `namespace force_color {`

## Line 25

````cpp
/// categories (Okabe-Ito hues), each near its old hue: seek green, collision vermilion,
````

Before: `namespace force_color {`

## Line 26

````cpp
/// border orange, predictive purple, velocity sky blue.
````

Before: `namespace force_color {`

## Line 31

````cpp
/// Every arrow color: seek, collision, border, predictive, result, then velocity.
````

Before: `inline constexpr std::array all{seek, collision, border, predictive, result, velocity};`

## Line 33

````cpp
// namespace force_color
````

Before: `namespace aid_color {`

## Line 35

````cpp
/// The parts of AIDS: the encounter green, the wanted velocity lavender, the trail light gray
````

Before: `namespace aid_color {`

## Line 36

````cpp
/// and what steering took cream. They are drawn from the same mover as the arrows of
````

Before: `namespace aid_color {`

## Line 37

````cpp
/// force_color and target_color, so the three sets are told apart together; Demo's encounter
````

Before: `namespace aid_color {`

## Line 38

````cpp
/// pink, teal and pale amber clashed with them.
````

Before: `namespace aid_color {`

## Line 42

````cpp
/// Every AIDS color: encounter, wanted, trail, then sensing.
````

Before: `inline constexpr std::array all{encounter, wanted, trail, sensing};`

## Line 44

````cpp
// namespace aid_color
````

Before: `namespace mover_color {`

## Line 46

````cpp
/// A mover's body: gray, red while held or in contact, and the selected mover's yellow.
````

Before: `namespace mover_color {`

## Line 49

````cpp
/// Every mover color: normal, alert, then selection.
````

Before: `inline constexpr std::array all{normal, alert, selection};`

## Line 51

````cpp
// namespace mover_color
````

Before: `namespace producer_color {`

## Line 53

````cpp
/// A producer by model: the robots have their brand colors, the manual station is pale blue,
````

Before: `namespace producer_color {`

## Line 54

````cpp
/// and a blocked producer of any model turns salmon, apart from the route that ends at it.
````

Before: `namespace producer_color {`

## Line 58

````cpp
/// Every producer color: kuka, staubli, viper, manual, then blocked.
````

Before: `inline constexpr std::array all{kuka, staubli, viper, manual, blocked};`

## Line 60

````cpp
// namespace producer_color
````

Before: `namespace traffic_color {`

## Line 62

````cpp
/// The TRAFFIC ZONES: a junction, a corridor and the exit space either reserved.
````

Before: `namespace traffic_color {`

## Line 65

````cpp
/// Every traffic color: junction, corridor, then exit reservation.
````

Before: `inline constexpr std::array all{junction, corridor, exit_reservation};`

## Line 67

````cpp
// namespace traffic_color
````

Before: `namespace target_color {`

## Line 69

````cpp
/// Where a mover goes: its route blue, the target it retreats to mauve and the one it passes
````

Before: `namespace target_color {`

## Line 70

````cpp
/// by purple. Drawn from the same mover as force_color and aid_color and told apart with them
````

Before: `namespace target_color {`

## Line 71

````cpp
/// and its body; a route runs through, and a target can lie in, the traffic zones, so they are
````

Before: `namespace target_color {`

## Line 72

````cpp
/// told apart from traffic_color too.
````

Before: `namespace target_color {`

## Line 75

````cpp
/// Every target color: route, retreat, then passing.
````

Before: `inline constexpr std::array all{route, retreat, passing};`

## Line 77

````cpp
// namespace target_color
````

Before: `kinetra::Color heatmap_color(float share);`

## Line 79

````cpp
/// The HEATMAP's color of a free cell at `share` of the full weight, from 0 to 1: from the
````

Before: `kinetra::Color heatmap_color(float share);`

## Line 80

````cpp
/// floor's color to orange, mixed in OKLab so that its lightness rises evenly under every
````

Before: `kinetra::Color heatmap_color(float share);`

## Line 81

````cpp
/// color vision (kinetra::mix_perceptual).
````

Before: `kinetra::Color heatmap_color(float share);`

## Line 84

````cpp
/// World length of a debug arrow at its limit, in mover extents: the blueprint's largest mover
````

Before: `inline constexpr float arrow_reference_extents = 1;`

## Line 85

````cpp
/// extent, twice the half extent, so a full arrow reaches half a mover beyond the mover it
````

Before: `inline constexpr float arrow_reference_extents = 1;`

## Line 86

````cpp
/// starts in and no further than its nearest neighbors on a crowded floor.
````

Before: `inline constexpr float arrow_reference_extents = 1;`

## Line 88

````cpp
/// World length of a debug arrow at its limit on the floor of `simulation`, in millimeters: a
````

Before: `inline float arrow_reference(const Simulation &simulation) {`

## Line 89

````cpp
/// velocity at SPEED and a force at FORCE are this long, and half of either is half as long
````

Before: `inline float arrow_reference(const Simulation &simulation) {`

## Line 90

````cpp
/// (kinetra::arrow_vector).
````

Before: `inline float arrow_reference(const Simulation &simulation) {`

## Line 95

````cpp
/// The trail of a mover by its index, or null for none (FactoryController::trail()).
````

Before: `using MoverTrails = std::function<const kinetra::Trail *(std::size_t)>;`

## Line 98

````cpp
/// Draws the factory inside a frame that the caller began with Runtime::begin: the floor
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 99

````cpp
/// and its cells, the producers, the movers between their last two ticks, the layers that
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 100

````cpp
/// `layers` turns on, and a name label for every mover and producer.
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 101

````cpp
///
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 102

````cpp
/// `selected_mover` gets a marker; an index outside the fleet marks nothing. The AIDS layer
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 103

````cpp
/// draws what Simulation::motion().aids() recorded and, for TRAIL, the trails that `trails` gives; an
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 104

````cpp
/// empty `trails` draws none. Pass ViewLayers::none() to draw the plain factory. Reads the
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 105

````cpp
/// simulation only.
````

Before: `void draw_world(kinetra::Runtime &runtime, const Simulation &simulation, const ViewLayers &layers,`

## Line 109

````cpp
/// Registers with `frame`, for explain mode, the bodies draw_world() draws, in its order and
````

Before: `void explain_world(kinetra::ui::Frame &frame, const Simulation &simulation);`

## Line 110

````cpp
/// where it draws them: the floor, its forbidden cells, each producer with its processing
````

Before: `void explain_world(kinetra::ui::Frame &frame, const Simulation &simulation);`

## Line 111

````cpp
/// place, and each mover with the card of who chose its goal (labs/i4sim/docs/cards.md, "The
````

Before: `void explain_world(kinetra::ui::Frame &frame, const Simulation &simulation);`

## Line 112

````cpp
/// objects"). The debug layers are explained by their rows in the debug menu.
````

Before: `void explain_world(kinetra::ui::Frame &frame, const Simulation &simulation);`

## Line 115

````cpp
/// The color draw_world() draws `layer` in, for a swatch beside its debug-menu row. Empty
````

Before: `std::optional<kinetra::Color> layer_color(Layer layer);`

## Line 116

````cpp
/// for a layer drawn as a tint or in several colors: the heatmap, PATHS, FORCES, BORDERS and
````

Before: `std::optional<kinetra::Color> layer_color(Layer layer);`

## Line 117

````cpp
/// the traffic zones.
````

Before: `std::optional<kinetra::Color> layer_color(Layer layer);`

## Line 119

````cpp
// namespace i4sim
````
