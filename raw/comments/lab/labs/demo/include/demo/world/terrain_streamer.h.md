# Comments of labs/demo/include/demo/world/terrain_streamer.h

Raw material, not published: the comments removed from `labs/demo/include/demo/world/terrain_streamer.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 19

````cpp
/// The terrain of a simulation and the routes over it: the seeded chunks around the player, the
````

Before: `class TerrainStreamer {`

## Line 20

````cpp
/// terrain bodies loaded into the world with an index of their bounds and their handles, the
````

Before: `class TerrainStreamer {`

## Line 21

````cpp
/// navigation over the area around the player's view, and a preview of the terrain around a
````

Before: `class TerrainStreamer {`

## Line 22

````cpp
/// ghost camera for drawing. Authored layouts arrange() fixed obstacles instead.
````

Before: `class TerrainStreamer {`

## Line 23

````cpp
///
````

Before: `class TerrainStreamer {`

## Line 24

````cpp
/// The streamer keeps the world's terrain in step with loaded() by removal and insertion
````

Before: `class TerrainStreamer {`

## Line 25

````cpp
/// (place()): a body it loads again keeps its handle, one it no longer loads leaves the world,
````

Before: `class TerrainStreamer {`

## Line 26

````cpp
/// and a new one is inserted. A chunk's body is the same body as long as the chunk stays
````

Before: `class TerrainStreamer {`

## Line 27

````cpp
/// resident, since a seed and a coordinate determine the chunk. Distances are world units. A
````

Before: `class TerrainStreamer {`

## Line 28

````cpp
/// value type: a copy is an independent streamer, which holds the handles of the terrain in
````

Before: `class TerrainStreamer {`

## Line 29

````cpp
/// a copy of its store.
````

Before: `class TerrainStreamer {`

## Line 30

````cpp
///
````

Before: `class TerrainStreamer {`

## Line 31

````cpp
/// **Two frames.** The chunks, the preview and every coordinate of terrain() and preview()
````

Before: `class TerrainStreamer {`

## Line 32

````cpp
/// are in world coordinates, which seed and place the terrain. Everything else the streamer
````

Before: `class TerrainStreamer {`

## Line 33

````cpp
/// takes and gives (the areas, loaded(), the navigation, the bodies it puts into the world)
````

Before: `class TerrainStreamer {`

## Line 34

````cpp
/// is in the simulation's coordinates: world coordinates minus origin(), the corner of a
````

Before: `class TerrainStreamer {`

## Line 35

````cpp
/// chunk. A chunk's body enters the simulation as local() of it, its world position minus
````

Before: `class TerrainStreamer {`

## Line 36

````cpp
/// that corner, which does not round for a body near the origin. The origin is the world's
````

Before: `class TerrainStreamer {`

## Line 37

````cpp
/// until the simulation moves it (set_origin(), rebase()).
````

Before: `class TerrainStreamer {`

## Line 40

````cpp
/// Terrain from `seed`; nothing is loaded until update() and load().
````

Before: `explicit TerrainStreamer(std::uint32_t seed, float length_scale = 1)`

## Line 41

````cpp
/// A streamer whose navigation has a resolution of 1 unit and a radius of 0.85, and whose
````

Before: `explicit TerrainStreamer(std::uint32_t seed, float length_scale = 1)`

## Line 42

````cpp
/// index a cell of 4, each times `length_scale`, the simulation's; the generated terrain
````

Before: `explicit TerrainStreamer(std::uint32_t seed, float length_scale = 1)`

## Line 43

````cpp
/// is not scaled.
````

Before: `explicit TerrainStreamer(std::uint32_t seed, float length_scale = 1)`

## Line 48

````cpp
/// The terrain chunks that physics uses, around the player.
````

Before: `const Terrain &terrain() const { return terrain_; }`

## Line 50

````cpp
/// Terrain sampled around a ghost camera, for drawing only.
````

Before: `const Terrain &preview() const { return preview_; }`

## Line 52

````cpp
/// The route planner over the area around the player's active view.
````

Before: `const kinetra::Navigation &navigation() const { return navigation_; }`

## Line 54

````cpp
/// The corridor raster of navigation() for kinetra::smooth_path()'s funnel: a cell of the
````

Before: `kinetra::Aabb navigation_area() const { return navigation_area_; }`

## Line 55

````cpp
/// navigation's resolution around each of its grid points, the corner of the first half a
````

Before: `kinetra::Aabb navigation_area() const { return navigation_area_; }`

## Line 56

````cpp
/// resolution before the area it was last rebuilt for (#247).
````

Before: `kinetra::Aabb navigation_area() const { return navigation_area_; }`

## Line 57

````cpp
/// The area navigation() was last rebuilt for.
````

Before: `kinetra::Aabb navigation_area() const { return navigation_area_; }`

## Line 59

````cpp
/// Counts the rebuilds of navigation(): equal values mean the same navigation, so a
````

Before: `std::uint64_t navigation_revision() const { return navigation_revision_; }`

## Line 60

````cpp
/// result computed from it, as a flow field, can be kept until it changes.
````

Before: `std::uint64_t navigation_revision() const { return navigation_revision_; }`

## Line 66

````cpp
/// The chunk whose corner is the simulation's origin.
````

Before: `Terrain::Coordinate origin_chunk() const { return origin_; }`

## Line 68

````cpp
/// The corner of origin_chunk() in world coordinates: the simulation's origin.
````

Before: `kinetra::Vec2 origin() const { return terrain_.area(origin_).min; }`

## Line 70

````cpp
/// `body`, a body of terrain() or preview(), in the simulation's coordinates.
````

Before: `kinetra::Body local(kinetra::Body body) const;`

## Line 72

````cpp
/// Whether `body`, in the simulation's coordinates, overlaps generated terrain, loaded or
````

Before: `bool blocked(const kinetra::Body &body) const;`

## Line 73

````cpp
/// not (Terrain::blocked() at its world position).
````

Before: `bool blocked(const kinetra::Body &body) const;`

## Line 75

````cpp
/// The terrain bodies that load() or arrange() last loaded, in chunk order: by chunk
````

Before: `std::span<const kinetra::Body> loaded() const { return loaded_; }`

## Line 76

````cpp
/// coordinate, then in their chunk's order; an arranged layout in its own order. The
````

Before: `std::span<const kinetra::Body> loaded() const { return loaded_; }`

## Line 77

````cpp
/// world holds them in an order of its own.
````

Before: `std::span<const kinetra::Body> loaded() const { return loaded_; }`

## Line 79

````cpp
/// The world handle of each body of loaded(), at the same index; a default handle for a
````

Before: `std::span<const kinetra::BodyHandle> handles() const { return handles_; }`

## Line 80

````cpp
/// body that place() has not put into the world yet.
````

Before: `std::span<const kinetra::BodyHandle> handles() const { return handles_; }`

## Line 82

````cpp
/// Indices into loaded() of the bodies whose bounds may overlap `area`.
````

Before: `std::vector<std::size_t> loaded_near(kinetra::Aabb area) const { return index_.query(area); }`

## Line 85

````cpp
/// Samples the preview around `view`.
````

Before: `void sample_preview(kinetra::Aabb view) { preview_.update(world(view), 0); }`

## Line 87

````cpp
/// Keeps the chunks that overlap `retained` and generates the missing ones. Returns
````

Before: `bool update(kinetra::Aabb retained) { return terrain_.update(world(retained), 0); }`

## Line 88

````cpp
/// whether a chunk was added or removed. Throws what Terrain::update() throws.
````

Before: `bool update(kinetra::Aabb retained) { return terrain_.update(world(retained), 0); }`

## Line 90

````cpp
/// Loads the chunks' bodies within `retained` and puts them into `bodies` (place()).
````

Before: `void load(kinetra::Aabb retained, kinetra::Aabb active_view, BodyStore &bodies);`

## Line 91

````cpp
/// Rebuilds the index and the navigation around `active_view` plus a margin for wander
````

Before: `void load(kinetra::Aabb retained, kinetra::Aabb active_view, BodyStore &bodies);`

## Line 92

````cpp
/// goals. The caller invalidates every route.
````

Before: `void load(kinetra::Aabb retained, kinetra::Aabb active_view, BodyStore &bodies);`

## Line 94

````cpp
/// Makes `obstacles` the loaded terrain, with the navigation over `navigation_area`.
````

Before: `void arrange(std::vector<kinetra::Body> obstacles, kinetra::Aabb navigation_area);`

## Line 95

````cpp
/// Throws what Navigation::rebuild throws for an invalid area, before changing anything.
````

Before: `void arrange(std::vector<kinetra::Body> obstacles, kinetra::Aabb navigation_area);`

## Line 96

````cpp
/// The obstacles enter the world at the next place(), which removes the terrain loaded
````

Before: `void arrange(std::vector<kinetra::Body> obstacles, kinetra::Aabb navigation_area);`

## Line 97

````cpp
/// before.
````

Before: `void arrange(std::vector<kinetra::Body> obstacles, kinetra::Aabb navigation_area);`

## Line 99

````cpp
/// Brings the terrain of `bodies` in step with loaded(): removes, in the order they were
````

Before: `void place(BodyStore &bodies);`

## Line 100

````cpp
/// loaded, the bodies placed before that are no longer loaded and that `bodies` still
````

Before: `void place(BodyStore &bodies);`

## Line 101

````cpp
/// holds, then inserts, in loaded() order, the loaded bodies not placed yet.
````

Before: `void place(BodyStore &bodies);`

## Line 103

````cpp
/// Makes the corner of `origin` the simulation's origin without moving anything, for an
````

Before: `void set_origin(Terrain::Coordinate origin) { origin_ = origin; }`

## Line 104

````cpp
/// arrangement that is laid out relative to it (Simulation::arrange()).
````

Before: `void set_origin(Terrain::Coordinate origin) { origin_ = origin; }`

## Line 106

````cpp
/// Moves the simulation's origin to the corner of `origin`: every loaded chunk body,
````

Before: `void rebase(Terrain::Coordinate origin, BodyStore &bodies);`

## Line 107

````cpp
/// here and in `bodies`, becomes local() of its chunk's body again, and an arranged
````

Before: `void rebase(Terrain::Coordinate origin, BodyStore &bodies);`

## Line 108

````cpp
/// obstacle moves by the difference of the two corners. The index follows; the navigation
````

Before: `void rebase(Terrain::Coordinate origin, BodyStore &bodies);`

## Line 109

````cpp
/// is the caller's to rebuild (load()), since it covers an area of the caller's.
````

Before: `void rebase(Terrain::Coordinate origin, BodyStore &bodies);`

## Line 113

````cpp
/// A loaded chunk body: its chunk and its index there.
````

Before: `using Source = std::pair<Terrain::Coordinate, std::size_t>;`

## Line 118

````cpp
/// The chunk whose corner is the simulation's origin.
````

Before: `Terrain::Coordinate origin_{};`

## Line 121

````cpp
/// The navigation's resolution, and the area it was last rebuilt for.
````

Before: `float resolution_;`

## Line 125

````cpp
/// The loaded terrain bodies, and an index of their bounds: index i is loaded_[i].
````

Before: `std::vector<kinetra::Body> loaded_;`

## Line 128

````cpp
/// Per loaded body: where in the chunks it comes from, none for an arranged obstacle,
````

Before: `std::vector<std::optional<Source>> sources_;`

## Line 129

````cpp
/// and its handle (handles()).
````

Before: `std::vector<std::optional<Source>> sources_;`

## Line 132

````cpp
/// The handles of bodies placed before and no longer loaded, which place() removes.
````

Before: `std::vector<kinetra::BodyHandle> dropped_;`

## Line 135

````cpp
/// `area`, in the simulation's coordinates, in world coordinates; unchanged at the
````

Before: `kinetra::Aabb world(kinetra::Aabb area) const;`

## Line 136

````cpp
/// world's origin.
````

Before: `kinetra::Aabb world(kinetra::Aabb area) const;`

## Line 138

````cpp
/// Rebuilds index_ from loaded_.
````

Before: `void index_loaded();`

## Line 141

````cpp
// namespace demo
````
