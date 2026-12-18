# Comments of labs/i4sim/src/blueprint/blueprint.cpp

Raw material, not published: the comments removed from `labs/i4sim/src/blueprint/blueprint.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 18

````cpp
// keeps std::min and std::max usable
````

Before: `#endif`

## Line 70

````cpp
// namespace
````

Before: `MoverSpec mover_spec(Model m) {`

## Line 99

````cpp
/// Upper bounds of a blueprint: file size in bytes, and movers or producers per kind.
````

Before: `constexpr std::uintmax_t largest_blueprint_file = std::uintmax_t{8} * 1024 * 1024;`

## Line 103

````cpp
/// Reads the scalar properties and checks that the floor makes a valid grid.
````

Before: `Blueprint read_floor(const Json &root) {`

## Line 113

````cpp
// Constructed for its validation only: it rejects a floor the route grid cannot hold.
````

Before: `kinetra::WeightedGrid validate_grid(b.dimension, b.cell_size);`

## Line 115

````cpp
// The time cap was a tick cap before the physical time step; a file that still has one
````

Before: `if (root.contains("tickcap"))`

## Line 116

````cpp
// would otherwise run without a cap.
````

Before: `if (root.contains("tickcap"))`

## Line 135

````cpp
/// Adds movers and producers to a blueprint, each under its model-qualified ID
````

Before: `class UnitReader {`

## Line 136

````cpp
/// ("APM4220_1"), which must be unique across both kinds.
````

Before: `class UnitReader {`

## Line 141

````cpp
/// `position` is the mover's top-left corner; its footprint must lie on the floor.
````

Before: `void add_mover(const std::string &id, Model model, Vec2 position) {`

## Line 148

````cpp
/// `position` is the producer's center and `processing` the top-left corner of its
````

Before: `void add_producer(const std::string &id, Model model, Vec2 position, Vec2 processing, bool rectangular) {`

## Line 149

````cpp
/// processing place.
````

Before: `void add_producer(const std::string &id, Model model, Vec2 position, Vec2 processing, bool rectangular) {`

## Line 153

````cpp
// The reference's H layout draws stations outside the navigable envelope; only their
````

Before: `if (std::abs(position.x) > blueprint_.dimension.x * 2 ||`

## Line 154

````cpp
// processing areas must be accessible inside the factory.
````

Before: `if (std::abs(position.x) > blueprint_.dimension.x * 2 ||`

## Line 161

````cpp
/// Expands a `moverGroups` entry: movers of one model in rows and columns that fill
````

Before: `void add_mover_group(const Json &group) {`

## Line 162

````cpp
/// the group's rectangle, numbered from the group's `id`.
````

Before: `void add_mover_group(const Json &group) {`

## Line 170

````cpp
// C# initializes size on its first insertion: the first row/column is
````

Before: `bool first = true;`

## Line 171

````cpp
// entered even if the group is narrower than one mover.
````

Before: `bool first = true;`

## Line 179

````cpp
/// Expands a `producerGroups` entry: producers of one model on a grid of the larger
````

Before: `void add_producer_group(const Json &group) {`

## Line 180

````cpp
/// cell side, each with the group's processing offset.
````

Before: `void add_producer_group(const Json &group) {`

## Line 222

````cpp
// namespace
````

Before: `void check_blueprint(const Blueprint &b) {`

## Line 292

````cpp
/// Path of the running executable, independent of the working directory and of
````

Before: `std::filesystem::path executable_path() {`

## Line 293

````cpp
/// argv[0]/PATH. Throws std::runtime_error (Windows) or std::filesystem::filesystem_error
````

Before: `std::filesystem::path executable_path() {`

## Line 294

````cpp
/// (Linux) when the system cannot report it.
````

Before: `std::filesystem::path executable_path() {`

## Line 297

````cpp
// GetModuleFileNameW truncates silently; retry with a larger buffer until it fits.
````

Before: `std::wstring buffer(MAX_PATH, L'\0');`

## Line 314

````cpp
// namespace
````

Before: `#endif`

## Line 339

````cpp
// A web page has no executable on disk: the build embeds the catalog at this path of
````

Before: `return "/i4sim-blueprints";`

## Line 340

````cpp
// Emscripten's in-memory file system (kinetra_i4sim_bundle_blueprints).
````

Before: `return "/i4sim-blueprints";`

## Line 346

````cpp
// namespace i4sim
````
