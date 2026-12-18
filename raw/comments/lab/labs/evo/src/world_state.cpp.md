# Comments of labs/evo/src/world_state.cpp

Raw material, not published: the comments removed from `labs/evo/src/world_state.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// A world stored whole and restored: World::store() and World::restored(). The file is text,
````

Before: `#include "evo/world.h"`

## Line 2

````cpp
// a key word and its values per line, in the order store() writes them.
````

Before: `#include "evo/world.h"`

## Line 23

````cpp
/// Version 3 adds the tally's fires lit by hand, version 4 marks the food the hand scattered,
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 24

````cpp
/// version 5 adds the genes of each body (evo/genes.h) and the random stream they drift from,
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 25

````cpp
/// and of each temperament when they are not the defaults; version 6 a world of minds (#651):
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 26

````cpp
/// a line `brain` with the kind and layout of its brains in place of `senses`, and after each
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 27

````cpp
/// creature's learned brain its mind's state. A world is written in the lowest version that
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 28

````cpp
/// holds it, so a world of reflex brains as it was before minds. A world of minds written
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 29

````cpp
/// before attention (#651 step 2) has no attention slots in its layout, fewer genes per
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 30

````cpp
/// mind and only the units in a mind's state; it reads with every attention gene zero. A mind
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 31

````cpp
/// that reward has touched (#651 step 3) appends its critic, traces, reward and surprise to its
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 32

````cpp
/// state; one that it has not is written as before, and a shorter state reads with them zero.
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 33

````cpp
/// Version 7 is a world of bodies (Movement::body, #652): as 6, with each creature's angular
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 34

````cpp
/// velocity after its facing. A world that glides is written as before; a world read from an
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 35

````cpp
/// earlier version moves as its rules say, its angular velocities zero.
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 36

````cpp
/// Version 8 is a world of Ecology::flow (#653): as 7, with a line `kinds` of its movement and
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 37

````cpp
/// ecology after `shape` (a creature's angular velocity only under bodies), each creature's
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 38

````cpp
/// grains at the end of its line, the plant layer after the chronicle (plant_lines()) and the
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 39

````cpp
/// plants' random stream last. A world of pieces is written as before.
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 40

````cpp
/// Version 9 is a world a hand touched with a tool beyond FOOD and FIRE (#694): as 8, with the
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 41

````cpp
/// line `kinds` for every ecology, pieces too, and after the tally a keyed line `hand` of the
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 42

````cpp
/// hand's counts above zero, such as `hand stones 4` or `hand hunters 3` (each_hand_count()). A later tool
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 43

````cpp
/// adds a key, not a version; a count whose key is missing reads as zero. A world without those counts is
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 44

````cpp
/// written as before. The line also holds the one piece of the world's state a tool leaves: `drought_ticks
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 45

````cpp
/// n`, the ticks a running drought has left, only while one runs; and by night, `night_first n
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 46

````cpp
/// night_pack m`, tonight's pack (m zero when no room was left for it), so the pack is told from the hunters
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 47

````cpp
/// the hand released.
````

Before: `constexpr int original_version = 2, hand_fire_version = 3, hand_food_version = 4, genes_version = 5,`

## Line 50

````cpp
/// More of anything than a world holds; a file that claims more is refused before memory is.
````

Before: `constexpr std::uint64_t most_items = 1'000'000;`

## Line 53

````cpp
/// A cell of the open terrain lies within its coordinate limit.
````

Before: `constexpr std::int64_t most_cell = 1'000'000;`

## Line 55

````cpp
/// More grains than a body or a cell holds, and more quanta than a compartment of the books.
````

Before: `constexpr std::uint64_t most_grains = 0x7fffffffu;`

## Line 59

````cpp
/// Writes one line: a key word, then its values with a space before each.
````

Before: `class Row {`

## Line 80

````cpp
/// A double as the sixteen hexadecimal digits of its bits.
````

Before: `Row &time(double value) {`

## Line 91

````cpp
/// Floats run together as one word, eight digits each.
````

Before: `template <class Floats> Row &reals(const Floats &values) {`

## Line 107

````cpp
/// Reads one line that starts with a key word, value by value; refuses what does not fit and
````

Before: `class Line {`

## Line 108

````cpp
/// says which value of which line it was.
````

Before: `class Line {`

## Line 148

````cpp
/// Floats that Row::reals() wrote as one word into `values`.
````

Before: `template <class Floats> void reals(Floats &values) {`

## Line 156

````cpp
/// The next word as it stands; names it for a refusal by the caller.
````

Before: `std::string word() {`

## Line 176

````cpp
/// Every count of a tally in a fixed order; a count added to Tally without a place here does
````

Before: `template <class Counts, class Visit> void each_count(Counts &tally, bool with_hand_fires, Visit visit) {`

## Line 177

````cpp
/// not compile.
````

Before: `template <class Counts, class Visit> void each_count(Counts &tally, bool with_hand_fires, Visit visit) {`

## Line 178

````cpp
/// The counts of the hand's later tools are on the line `hand` instead (each_hand_count()).
````

Before: `template <class Counts, class Visit> void each_count(Counts &tally, bool with_hand_fires, Visit visit) {`

## Line 184

````cpp
// The night's counts are not stored (#1048): the night follows from the tick, and its
````

Before: `static_cast<void>(nights);`

## Line 185

````cpp
// counts start again with a world that is loaded.
````

Before: `static_cast<void>(nights);`

## Line 201

````cpp
/// The counts of the line `hand` with their keys, in the order they are written. A tool of
````

Before: `template <class Counts, class Visit> void each_hand_count(Counts &tally, Visit visit) {`

## Line 202

````cpp
/// the hand adds its count here, under a key of its own.
````

Before: `template <class Counts, class Visit> void each_hand_count(Counts &tally, Visit visit) {`

## Line 209

````cpp
/// The key of the running drought's ticks on the line `hand`, which is the world's state and
````

Before: `constexpr std::string_view drought_key = "drought_ticks";`

## Line 210

````cpp
/// no count of the tally.
````

Before: `constexpr std::string_view drought_key = "drought_ticks";`

## Line 213

````cpp
/// The keys of tonight's pack on the line `hand`: the id of its first hunter and how many it
````

Before: `constexpr std::string_view night_first_key = "night_first", night_pack_key = "night_pack";`

## Line 214

````cpp
/// has. Written by night in a world the hand touched, an empty pack too, where a hunter the hand
````

Before: `constexpr std::string_view night_first_key = "night_first", night_pack_key = "night_pack";`

## Line 215

````cpp
/// released may be out with it; without them every hunter out by night is the pack's.
````

Before: `constexpr std::string_view night_first_key = "night_first", night_pack_key = "night_pack";`

## Line 218

````cpp
/// Whether any count of the line `hand` is above zero, so the world needs version 9.
````

Before: `bool with_hand_counts(const Tally &tally) {`

## Line 229

````cpp
/// The kind of a stored world's brains and the genes each holds: fewer than today's mind has,
````

Before: `struct Held {`

## Line 230

````cpp
/// for a mind of #651's step 1, leave its attention genes zero.
````

Before: `struct Held {`

## Line 234

````cpp
/// Whether each creature holds an angular velocity (version 7, or 8 under bodies).
````

Before: `bool bodies{};`

## Line 236

````cpp
/// Whether each creature holds its grains (version 8).
````

Before: `bool grains{};`

## Line 240

````cpp
/// `genes` as a brain of `held`'s kind, its missing genes zero.
````

Before: `Brain brain_from(const Held &held, std::vector<float> genes) {`

## Line 252

````cpp
/// The numbers of a mind's state in a life, in their stored order: the units, then the
````

Before: `constexpr std::size_t seen_end = hidden_count + objects::slots * objects::count,`

## Line 253

````cpp
/// objects it saw at its last decision, which learning in its life reads (#651 step 2), then
````

Before: `constexpr std::size_t seen_end = hidden_count + objects::slots * objects::count,`

## Line 254

````cpp
/// what reward made of it: the critic, the traces, the reward collected and the last surprise
````

Before: `constexpr std::size_t seen_end = hidden_count + objects::slots * objects::count,`

## Line 255

````cpp
/// (#651 step 3).
````

Before: `constexpr std::size_t seen_end = hidden_count + objects::slots * objects::count,`

## Line 260

````cpp
/// Whether reward has touched `mind`: whether any number of its reward part is not zero.
````

Before: `bool rewarded(const MindState &mind) {`

## Line 267

````cpp
/// A mind's state as a list of numbers in a fixed order, the units first, then the objects it
````

Before: `void put_mind(Row &row, const MindState &mind, const Objects &seen) {`

## Line 268

````cpp
/// saw, then the reward part only when reward has touched it, so that a world without reward
````

Before: `void put_mind(Row &row, const MindState &mind, const Objects &seen) {`

## Line 269

````cpp
/// writes as #651's step 2 did; a later part of the mind appends to it (#651).
````

Before: `void put_mind(Row &row, const MindState &mind, const Objects &seen) {`

## Line 283

````cpp
/// The state that put_mind() wrote into `mind` and `seen`: a list shorter than today's leaves
````

Before: `void mind_of(Line &line, MindState &mind, Objects &seen) {`

## Line 284

````cpp
/// the rest at rest and zero, a mind of step 1 without the objects it saw, of step 2 without a
````

Before: `void mind_of(Line &line, MindState &mind, Objects &seen) {`

## Line 285

````cpp
/// critic and traces.
````

Before: `void mind_of(Line &line, MindState &mind, Objects &seen) {`

## Line 312

````cpp
/// The genes beside a brain that put_genes() wrote: fewer than the list has leave the rest at
````

Before: `LineGenes genes_of(Line &line) {`

## Line 313

````cpp
/// their defaults, so a later gene needs no new version.
````

Before: `LineGenes genes_of(Line &line) {`

## Line 328

````cpp
// The bindings below name every member of a structure: one added later without a place in
````

Before: `void put(std::ostream &out, const Founder &founder, bool with_genes) {`

## Line 329

````cpp
// the file does not compile.
````

Before: `void put(std::ostream &out, const Founder &founder, bool with_genes) {`

## Line 361

````cpp
// The listener's last caller is inspection state. It is filled again at the next decision.
````

Before: `const auto &[position, velocity, facing, angular_velocity, felt, action, energy, age, brain, learned,`

## Line 362

````cpp
// A body's grains are always zero in a world of pieces, which does not write them (#653).
````

Before: `const auto &[position, velocity, facing, angular_velocity, felt, action, energy, age, brain, learned,`

## Line 386

````cpp
// A creature that learned nothing in its life has the brain it was born with.
````

Before: `if (learned.genome() == brain.genome())`

## Line 417

````cpp
// A world never writes a facing of zero (a founder faces inward or along x, a child away
````

Before: `if (creature.facing == kinetra::Vec2{})`

## Line 418

````cpp
// from its parent, and a turn keeps it one); a body could not turn it.
````

Before: `if (creature.facing == kinetra::Vec2{})`

## Line 536

````cpp
/// The number of items that the line `key` announces.
````

Before: `std::size_t count_of(std::istream &in, std::string_view key) {`

## Line 553

````cpp
/// Every number of a ledger in a fixed order: `whole` for each count, `real` for each double;
````

Before: `template <class Books, class Whole, class Real> void each_number(Books &ledger, Whole whole, Real real) {`

## Line 554

````cpp
/// a number added to Ledger without a place here does not compile.
````

Before: `template <class Books, class Whole, class Real> void each_number(Books &ledger, Whole whole, Real real) {`

## Line 594

````cpp
/// The grids of a block in their stored order, each with the key of its line.
````

Before: `template <class Block, class Visit> void each_grid(Block &block, Visit visit) {`

## Line 605

````cpp
/// Writes a grid's cells in row-major order on one line, a run of equal cells as `value*count`.
````

Before: `template <class Grid> void put_grid(std::ostream &out, std::string_view key, const Grid &grid) {`

## Line 621

````cpp
/// Reads the line `key` that put_grid() wrote into `grid`, refusing a cell outside 0 to `most`
````

Before: `template <class Grid> void grid_of(std::istream &in, std::string_view key, Grid &grid, std::int64_t most) {`

## Line 622

````cpp
/// or a count of cells other than the grid's.
````

Before: `template <class Grid> void grid_of(std::istream &in, std::string_view key, Grid &grid, std::int64_t most) {`

## Line 652

````cpp
/// The plant layer of a world of flow: its blocks, the ledger, the fruit budget's state and the
````

Before: `void put_plants(std::ostream &out, const PlantsState &state) {`

## Line 653

````cpp
/// counts of sleeps and wakes. The star and the weathering of a second follow from the ticks,
````

Before: `void put_plants(std::ostream &out, const PlantsState &state) {`

## Line 654

````cpp
/// and the marks are set again before the next update.
````

Before: `void put_plants(std::ostream &out, const PlantsState &state) {`

## Line 679

````cpp
/// The plant layer that put_plants() wrote, of an open world with squares of `square_size`
````

Before: `PlantsState plants_of(std::istream &in, float square_size, float cell_size) {`

## Line 680

````cpp
/// (else enclosed) and cells of `cell_size`.
````

Before: `PlantsState plants_of(std::istream &in, float square_size, float cell_size) {`

## Line 736

````cpp
// namespace
````

Before: `void World::store(std::ostream &out) const {`

## Line 740

````cpp
// Keep existing snapshots byte for byte when they have no hand-lit fires to record.
````

Before: `const bool with_hand_food =`

## Line 744

````cpp
// A world whose bodies are all today's, with a body stream that never drew, is written
````

Before: `const auto plain = [](const auto &holder) {`

## Line 745

````cpp
// as it was before bodies had genes.
````

Before: `const auto plain = [](const auto &holder) {`

## Line 814

````cpp
// The open terrain is its seed and the squares revealed; a cell gives its square again.
````

Before: `const auto cells = open_ ? open_->revealed() : std::vector<kinetra::GridCell>{};`

## Line 865

````cpp
// A stream is written as the standard prescribes for its engine, whichever library holds
````

Before: `for (const auto *stream : {&placement_, &mutation_, &exploration_, &tool_choice_, &discovery_, &trait_})`

## Line 866

````cpp
// it: the same on every platform.
````

Before: `for (const auto *stream : {&placement_, &mutation_, &exploration_, &tool_choice_, &discovery_, &trait_})`

## Line 905

````cpp
// A mind of step 1 has no attention slots and reads with its attention zero.
````

Before: `const auto slots = layout.whole();`

## Line 906

````cpp
// A count beyond std::size_t (32 bits on WebAssembly) fits no mind.
````

Before: `const auto slots = layout.whole();`

## Line 919

````cpp
// The world's own shape replaces that of the rules it lives on under.
````

Before: `auto settings = rules;`

## Line 935

````cpp
// A world before version 8 is of pieces; version 8 names its movement and the ecology
````

Before: `settings.ecology = Ecology::pieces;`

## Line 936

````cpp
// flow, version 9 its movement and either ecology.
````

Before: `settings.ecology = Ecology::pieces;`

## Line 1071

````cpp
// A world of reflex brains lives on as minds when the rules ask for them: each brain
````

Before: `if (settings.brain_kind == BrainKind::mind && held.kind == BrainKind::reflex) {`

## Line 1072

````cpp
// becomes the mind that decides as it does, at rest.
````

Before: `if (settings.brain_kind == BrainKind::mind && held.kind == BrainKind::reflex) {`

## Line 1082

````cpp
// A world of bodies goes on as bodies, whatever the rules say (the program refuses an
````

Before: `if (held.bodies)`

## Line 1083

````cpp
// explicit `--movement glide` for it).
````

Before: `if (held.bodies)`

## Line 1088

````cpp
// A world stored before bodies had genes never drew from their stream.
````

Before: `world.genome_.seed(seed + genome_stream);`

## Line 1126

````cpp
// As the constructor makes the terrain, from the rules the world lives on under.
````

Before: `world.open_.emplace(seed, 2 * settings.creature_radius,`

## Line 1145

````cpp
// Tonight's pack: as the line `hand` names it, or else every hunter out by night.
````

Before: `if (night_pack) {`

## Line 1164

````cpp
// Every square revealed has its block, and no block lies on a square not revealed.
````

Before: `if (world.open_->size() != plants->squares.size())`

## Line 1180

````cpp
// The books must hold what the cells, the food and the bodies hold, and balance.
````

Before: `std::vector<float> energies;`

## Line 1200

````cpp
// namespace evo
````
