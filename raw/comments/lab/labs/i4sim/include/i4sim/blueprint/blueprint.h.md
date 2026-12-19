# Comments of labs/i4sim/include/i4sim/blueprint/blueprint.h

Raw material, not published: the comments removed from `labs/i4sim/include/i4sim/blueprint/blueprint.h` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 11

````cpp
/// The unit models of the original factory: the seven mover types (`APM...`), then the
````

Before: `enum class Model {`

## Line 12

````cpp
/// four producers. Blueprints name a model without regard to case (model_name gives the
````

Before: `enum class Model {`

## Line 13

````cpp
/// spelling of the original, such as `APM4220` or `Kuka`). The order is fixed: models before
````

Before: `enum class Model {`

## Line 14

````cpp
/// `kuka` are movers, the others producers.
````

Before: `enum class Model {`

## Line 28

````cpp
/// One step of a product recipe; `supports` says which producer performs it.
````

Before: `enum class Interaction {`

## Line 37

````cpp
/// Physical data of a mover model.
````

Before: `struct MoverSpec {`

## Line 39

````cpp
/// Width and height of the footprint, in millimeters.
````

Before: `Vec2 dimension;`

## Line 41

````cpp
/// Payload from the original model table; the simulation does not use it.
````

Before: `float payload;`

## Line 44

````cpp
/// The footprint and payload of mover model `model`. Throws std::out_of_range for a
````

Before: `MoverSpec mover_spec(Model model);`

## Line 45

````cpp
/// producer model.
````

Before: `MoverSpec mover_spec(Model model);`

## Line 47

````cpp
/// Whether a producer of `model` performs `interaction`; false for every mover model.
````

Before: `bool supports(Model model, Interaction interaction);`

## Line 49

````cpp
/// The model's name as blueprints write it, such as "APM4220" or "Kuka".
````

Before: `std::string model_name(Model model);`

## Line 51

````cpp
/// One mover of a blueprint.
````

Before: `struct MoverDefinition {`

## Line 53

````cpp
/// Unique among all units of the blueprint: the model name, an underscore and the
````

Before: `std::string id;`

## Line 54

````cpp
/// blueprint's own id, such as "APM4220_1".
````

Before: `std::string id;`

## Line 57

````cpp
/// Top-left corner of the footprint at the start, in millimeters; also the mover's
````

Before: `Vec2 position;`

## Line 58

````cpp
/// parking place.
````

Before: `Vec2 position;`

## Line 61

````cpp
/// One producer of a blueprint.
````

Before: `struct ProducerDefinition {`

## Line 63

````cpp
/// Unique among all units, formed like a mover's id.
````

Before: `std::string id;`

## Line 66

````cpp
/// Center of the producer's symbol, and top-left corner of the square where a mover
````

Before: `Vec2 position, processing_position;`

## Line 67

````cpp
/// stands while the producer works on its product; both in millimeters.
````

Before: `Vec2 position, processing_position;`

## Line 69

````cpp
/// Drawn as a square instead of a circle.
````

Before: `bool rectangular{};`

## Line 72

````cpp
/// A rectangle of the floor that movers may not enter.
````

Before: `struct Zone {`

## Line 75

````cpp
/// Top-left corner and size, in millimeters.
````

Before: `Vec2 position, dimension;`

## Line 78

````cpp
/// A validated factory layout. Coordinates are millimeters from the floor's top-left
````

Before: `struct Blueprint {`

## Line 79

````cpp
/// corner, with Y down.
````

Before: `struct Blueprint {`

## Line 81

````cpp
/// Shown as the scene's name; never empty.
````

Before: `std::string name;`

## Line 83

````cpp
/// Simulated seconds after which a simulation of this blueprint finishes: it ends with
````

Before: `double time_cap{std::numeric_limits<double>::infinity()};`

## Line 84

````cpp
/// the tick whose step reaches them. Unlimited by default.
````

Before: `double time_cap{std::numeric_limits<double>::infinity()};`

## Line 86

````cpp
/// Size of the floor, and of one cell of its route grid.
````

Before: `Vec2 dimension, cell_size;`

## Line 88

````cpp
/// Where the floor's top-left corner lies in the world, in millimeters. The simulation runs
````

Before: `Vec2 origin{};`

## Line 89

````cpp
/// in floor coordinates, from (0, 0) to `dimension`, whatever the origin, and only what
````

Before: `Vec2 origin{};`

## Line 90

````cpp
/// shows a floor in the world adds it: a floor far from the world's origin simulates as
````

Before: `Vec2 origin{};`

## Line 91

````cpp
/// precisely as one at it, and moving a floor changes no tick (#381, design D8 of #244).
````

Before: `Vec2 origin{};`

## Line 92

````cpp
/// (0, 0) for every blueprint file, which holds no such field.
````

Before: `Vec2 origin{};`

## Line 94

````cpp
/// Side of the square a processing place reserves: the largest mover that may use it.
````

Before: `float mover_max_extent{};`

## Line 96

````cpp
/// World units per millimeter of the simulation's own lengths: every mover footprint of
````

Before: `float length_scale{1};`

## Line 97

````cpp
/// `mover_spec`, clearance, gap, margin and tolerance, and the lengths and speeds it passes
````

Before: `float length_scale{1};`

## Line 98

````cpp
/// to Kinetra, are multiplied by it. 1 for every blueprint file, which holds no such field.
````

Before: `float length_scale{1};`

## Line 99

````cpp
/// A floor whose coordinates are all multiplied by a power of two, with this scale and the
````

Before: `float length_scale{1};`

## Line 100

````cpp
/// motion settings' speed and acceleration multiplied alike, runs the same factory bit for
````

Before: `float length_scale{1};`

## Line 101

````cpp
/// bit (power-of-two scaling, #243).
````

Before: `float length_scale{1};`

## Line 103

````cpp
/// Products a producer may have assigned at once, in 1..100000.
````

Before: `unsigned producer_max_queue{};`

## Line 105

````cpp
/// Single units and expanded groups, in file order: units before groups.
````

Before: `std::vector<MoverDefinition> movers;`

## Line 108

````cpp
/// The forbidden zones.
````

Before: `std::vector<Zone> zones;`

## Line 111

````cpp
/// Reads and validates the blueprint at `path`, and expands its mover and producer groups.
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 112

````cpp
///
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 113

````cpp
/// Newtonsoft-compatible case-insensitive property names. Positions of movers and
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 114

````cpp
/// processing areas are top-left; producer positions are centers, all in millimeters.
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 115

````cpp
/// A `scenario` section is ignored here (see load_scenario). Limits: 8 MiB per file and
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 116

````cpp
/// 10000 movers and producers each. Throws std::runtime_error with the path and the
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 117

````cpp
/// validation detail; never partially loads.
````

Before: `Blueprint load_blueprint(const std::filesystem::path &path);`

## Line 119

````cpp
/// Throws std::runtime_error unless `blueprint`, already expanded, keeps the limits load_blueprint
````

Before: `void check_blueprint(const Blueprint &blueprint);`

## Line 120

````cpp
/// checks: the floor, the time cap, the queue limit, the counts, each unit's model, footprint
````

Before: `void check_blueprint(const Blueprint &blueprint);`

## Line 121

````cpp
/// and unique ID, and each zone inside the floor. For a blueprint that does not come from a
````

Before: `void check_blueprint(const Blueprint &blueprint);`

## Line 122

````cpp
/// file, such as one read back from a stored state.
````

Before: `void check_blueprint(const Blueprint &blueprint);`

## Line 124

````cpp
/// The `.json` files directly in `directory`, sorted by path; subdirectories are not
````

Before: `std::vector<std::filesystem::path> discover_blueprints(const std::filesystem::path &directory);`

## Line 125

````cpp
/// searched. The extension matches without regard to case. Throws
````

Before: `std::vector<std::filesystem::path> discover_blueprints(const std::filesystem::path &directory);`

## Line 126

````cpp
/// std::filesystem::filesystem_error when the directory cannot be read.
````

Before: `std::vector<std::filesystem::path> discover_blueprints(const std::filesystem::path &directory);`

## Line 128

````cpp
/// A card of i4sim's catalog: a file to load, the card's name (the file's stem), what it says, and
````

Before: `struct CatalogCard {`

## Line 129

````cpp
/// whether it is a showcase scene.
````

Before: `struct CatalogCard {`

## Line 135

````cpp
/// The cards of the catalog in `directory`: the showcase scenes of its `showcase` subdirectory
````

Before: `std::vector<CatalogCard> catalog_cards(const std::filesystem::path &directory);`

## Line 136

````cpp
/// first, what a new viewer should see first, then the blueprints directly in it, each group in
````

Before: `std::vector<CatalogCard> catalog_cards(const std::filesystem::path &directory);`

## Line 137

````cpp
/// discover_blueprints()' order. Throws what discover_blueprints() throws; empty for a catalog
````

Before: `std::vector<CatalogCard> catalog_cards(const std::filesystem::path &directory);`

## Line 138

````cpp
/// without files.
````

Before: `std::vector<CatalogCard> catalog_cards(const std::filesystem::path &directory);`

## Line 140

````cpp
/// The `i4sim-blueprints` directory beside the running executable, where CMake copies
````

Before: `std::filesystem::path default_blueprint_directory();`

## Line 141

````cpp
/// the bundled catalog. Linux resolves the executable through /proc/self/exe, Windows
````

Before: `std::filesystem::path default_blueprint_directory();`

## Line 142

````cpp
/// through GetModuleFileNameW. A web build returns `/i4sim-blueprints`, where the catalog
````

Before: `std::filesystem::path default_blueprint_directory();`

## Line 143

````cpp
/// is embedded in Emscripten's in-memory file system.
````

Before: `std::filesystem::path default_blueprint_directory();`

## Line 145

````cpp
// namespace i4sim
````
