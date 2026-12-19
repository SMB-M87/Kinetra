# Comments of labs/demo/include/demo/world/flow_fields.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/flow_fields.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 17

````cpp
/// What a travelling agent asks the flow fields: where it is and where it goes.
````

Before: `struct FlowTraveller {`

## Line 22

````cpp
/// A field an agent steers along: the field, and where its raster lies in the simulation's
````

Before: `struct FlowGuide {`

## Line 23

````cpp
/// coordinates (a position is turned into the field's own by subtracting `origin`).
````

Before: `struct FlowGuide {`

## Line 27

````cpp
/// The group's anchor goal, the field's sources and how near the anchor the field ends:
````

Before: `kinetra::Vec2 anchor{};`

## Line 28

````cpp
/// the radius plus the farthest of the group's goals from the anchor, the edge of the group.
````

Before: `kinetra::Vec2 anchor{};`

## Line 32

````cpp
/// The raster's cell, in world units.
````

Before: `float cell{};`

## Line 35

````cpp
/// The unit direction of descent at `position`, in the simulation's coordinates; zero
````

Before: `kinetra::Vec2 direction(kinetra::Vec2 position) const { return field->direction(position - origin); }`

## Line 36

````cpp
/// where the field has none (kinetra::DistanceField::direction()).
````

Before: `kinetra::Vec2 direction(kinetra::Vec2 position) const { return field->direction(position - origin); }`

## Line 38

````cpp
/// Whether `position` lies within `reach` of the anchor, at the edge of the group: the agent
````

Before: `bool reached(kinetra::Vec2 position) const;`

## Line 39

````cpp
/// leaves the field there for a route of its own, so the agents spread over the ways in.
````

Before: `bool reached(kinetra::Vec2 position) const;`

## Line 41

````cpp
/// Whether `position` lies within a cell of one of the field's sources, the bottom of the
````

Before: `bool bottom(kinetra::Vec2 position) const;`

## Line 42

````cpp
/// field: an agent there plans a route of its own at once, the safety net (settled with
````

Before: `bool bottom(kinetra::Vec2 position) const;`

## Line 43

````cpp
/// the coordinator on 2026-12-05).
````

Before: `bool bottom(kinetra::Vec2 position) const;`

## Line 47

````cpp
/// Demo's flow fields for crowds heading to one place (#247, step 11): one
````

Before: `class FlowFields {`

## Line 48

````cpp
/// kinetra::DistanceField serves every agent of a destination group instead of a route each.
````

Before: `class FlowFields {`

## Line 49

````cpp
///
````

Before: `class FlowFields {`

## Line 50

````cpp
/// The fields march over a raster of the navigation's grid points: a kinetra::WeightedGrid of
````

Before: `class FlowFields {`

## Line 51

````cpp
/// cells one resolution wide around each grid point (TerrainStreamer::corridor_grid()), a cell
````

Before: `class FlowFields {`

## Line 52

````cpp
/// blocked where the agents' clearance envelope covers its point (Navigation::clear() of the
````

Before: `class FlowFields {`

## Line 53

````cpp
/// point with itself). Destination groups form around anchors (settled with the coordinator and
````

Before: `class FlowFields {`

## Line 54

````cpp
/// the user on 2026-12-05): the first traveller, in the agents' order, without a field anchors
````

Before: `class FlowFields {`

## Line 55

````cpp
/// one, which takes every later traveller without a field whose goal lies within `radius` of the
````

Before: `class FlowFields {`

## Line 56

````cpp
/// anchor's goal; a group of at least `agents` travellers gets one field that marches from all
````

Before: `class FlowFields {`

## Line 57

````cpp
/// its goals at once (kinetra::DistanceField of several goals). The field ends at the edge of
````

Before: `class FlowFields {`

## Line 58

````cpp
/// the group, `radius` beyond its goal farthest from the anchor: there each agent leaves it for
````

Before: `class FlowFields {`

## Line 59

````cpp
/// a route of its own, so the crowd spreads over the ways in. A kept field keeps its group:
````

Before: `class FlowFields {`

## Line 60

````cpp
/// every traveller without a field whose goal lies within `radius` of its anchor, so a field
````

Before: `class FlowFields {`

## Line 61

````cpp
/// lasts while its crowd arrives, and goes when none of its travellers is left. A radius of
````

Before: `class FlowFields {`

## Line 62

````cpp
/// zero groups equal goals alone, one field per goal shared, the design's D7. Every field and
````

Before: `class FlowFields {`

## Line 63

````cpp
/// the raster are built anew when the navigation changes. Deterministic: the same navigation
````

Before: `class FlowFields {`

## Line 64

````cpp
/// and travellers give the same fields, bit for bit.
````

Before: `class FlowFields {`

## Line 67

````cpp
/// Rebuilds what `travellers` need, parallel to them: for each, the guide of its group's
````

Before: `std::size_t update(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid, kinetra::Aabb area,`

## Line 68

````cpp
/// field, or none. `navigation` with its corridor raster `grid` and the rectangle `area`
````

Before: `std::size_t update(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid, kinetra::Aabb area,`

## Line 69

````cpp
/// it was rebuilt for, and `revision`, which changes whenever the navigation does.
````

Before: `std::size_t update(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid, kinetra::Aabb area,`

## Line 70

````cpp
/// Returns the fields built in this call. Throws std::invalid_argument for an `agents`
````

Before: `std::size_t update(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid, kinetra::Aabb area,`

## Line 71

````cpp
/// below 2 or a negative or nonfinite `radius`.
````

Before: `std::size_t update(const kinetra::Navigation &navigation, kinetra::CorridorGrid grid, kinetra::Aabb area,`

## Line 75

````cpp
/// The fields kept, for drawing and tests.
````

Before: `std::size_t size() const { return fields_.size(); }`

## Line 77

````cpp
/// Drops every field and the raster.
````

Before: `void clear();`

## Line 87

````cpp
/// The raster of the navigation, built at the first field it needs.
````

Before: `std::optional<kinetra::WeightedGrid> raster_;`

## Line 94

````cpp
// namespace demo
````
