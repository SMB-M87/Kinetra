# Comments of labs/evo/src/world.cpp

Raw material, not published: the comments removed from `labs/evo/src/world.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 21

````cpp
/// Thickness of the wall shapes outside the meadow; only their inner face is ever sensed.
````

Before: `constexpr float wall_thickness = 1;`

## Line 23

````cpp
/// Tries for a free point before the last draw is taken as it is.
````

Before: `constexpr int placement_tries = 64;`

## Line 25

````cpp
/// The mutation stream's seed is the world's plus this, so the two streams differ.
````

Before: `constexpr std::uint32_t mutation_stream = 0x9e3779b9u;`

## Line 27

````cpp
/// Exploration has its own stream so learning draws do not shift placement or mutation.
````

Before: `constexpr std::uint32_t exploration_stream = 0x45564f58u;`

## Line 31

````cpp
/// Steps of a child's diligence: a stream of their own, so a brain mutates the same with or
````

Before: `constexpr std::uint32_t trait_stream = 0x574f524bu;`

## Line 32

````cpp
/// without them.
````

Before: `constexpr std::uint32_t trait_stream = 0x574f524bu;`

## Line 35

````cpp
/// Opposite gaps make a route through the whole maze, with no sealed rooms. Each rectangle
````

Before: `constexpr std::array<kinetra::Aabb, 4> maze_layout{{`

## Line 36

````cpp
/// is expressed as a share of the habitat's half extents.
````

Before: `constexpr std::array<kinetra::Aabb, 4> maze_layout{{`

## Line 43

````cpp
/// Keeps the passages and the fallback spawn at the center clear at any supported size.
````

Before: `constexpr float maze_radius_share = .125f;`

## Line 45

````cpp
/// The middle stretch of the boundary makes a broad target for creatures that roam.
````

Before: `constexpr float gate_height_share = .60f;`

## Line 47

````cpp
/// A quarter of the starting food appears beyond the open gate.
````

Before: `constexpr int rift_food_share = 4;`

## Line 49

````cpp
/// A patch fits a maze's narrowest lane, .30 of the half width between the outer wall and the
````

Before: `constexpr float maze_patch_width_share = .15f, maze_patch_height_share = .325f;`

## Line 50

````cpp
/// first maze wall, and the gap at a maze wall's end, .65 of the half height: half of each.
````

Before: `constexpr float maze_patch_width_share = .15f, maze_patch_height_share = .325f;`

## Line 52

````cpp
/// The patch regime (with_patches): smell as far as sight, and hearing over 40 units of a
````

Before: `constexpr int regime_patches = 3;`

## Line 53

````cpp
/// default meadow 64 wide. Measured on 2026-12-05 over seeds 1 to 8 and 30 minutes: with these
````

Before: `constexpr int regime_patches = 3;`

## Line 54

````cpp
/// values nearly every piece is eaten and founders walk in rarely; with two patches and smell
````

Before: `constexpr int regime_patches = 3;`

## Line 55

````cpp
/// at half a sense range, three of every fourteen pieces stayed and founders walked in some
````

Before: `constexpr int regime_patches = 3;`

## Line 56

````cpp
/// 350 times, and hearing gained no more there.
````

Before: `constexpr int regime_patches = 3;`

## Line 60

````cpp
/// Passes of World::part() a tick takes at most. Each takes 60 % of a pair's depth, as
````

Before: `constexpr int part_passes = 4;`

## Line 61

````cpp
/// Kinetra's contacts do: a hundred creatures pressed toward one point overlapped by up to
````

Before: `constexpr int part_passes = 4;`

## Line 62

````cpp
/// 0.37 of a body's width after one pass, and by 0.058 after four.
````

Before: `constexpr int part_passes = 4;`

## Line 65

````cpp
/// The bounds of a point, as the indices of places hold it.
````

Before: `kinetra::Aabb point_bounds(kinetra::Vec2 point) {`

## Line 70

````cpp
/// A piece of food eaten this tick, in World::food_now_.
````

Before: `constexpr std::size_t gone = std::numeric_limits<std::size_t>::max();`

## Line 73

````cpp
/// The box around a convex shape: its core points, widened by its radius.
````

Before: `kinetra::Aabb shape_bounds(const kinetra::ConvexShape &shape) {`

## Line 83

````cpp
/// The half side of the square each_near() looks in for `reach`: a point at a distance just
````

Before: `float widened(float reach) {`

## Line 84

````cpp
/// below `reach` lies inside the exact square, and the margin keeps it inside when the
````

Before: `float widened(float reach) {`

## Line 85

````cpp
/// square's corners round inward. part() and index_places() list neighbors against it.
````

Before: `float widened(float reach) {`

## Line 90

````cpp
/// How far a creature senses others, to their centers, when the largest body alive has
````

Before: `float sense_within(const WorldSettings &settings, float largest) {`

## Line 91

````cpp
/// `largest` radius: the farther of seeing and hearing in its radii, and the width of two such
````

Before: `float sense_within(const WorldSettings &settings, float largest) {`

## Line 92

````cpp
/// bodies more, since sense() measures from surface to surface.
````

Before: `float sense_within(const WorldSettings &settings, float largest) {`

## Line 98

````cpp
/// Calls `visit` with the index of each point within `reach` of `center`, and maybe of some
````

Before: `template <class Grid, class Visit>`

## Line 99

````cpp
/// farther ones, in ascending order: with `grid`, the points it holds in the square around
````

Before: `template <class Grid, class Visit>`

## Line 100

````cpp
/// `center`, widened by a margin for rounding, and without it every index below `count`. The
````

Before: `template <class Grid, class Visit>`

## Line 101

````cpp
/// caller tests the distance itself, so both ways visit the same matches in the same order.
````

Before: `template <class Grid, class Visit>`

## Line 116

````cpp
/// A creature as a body for parting: controlled, round, without bounce or friction.
````

Before: `kinetra::Body parting_body(const Creature &creature, float radius) {`

## Line 139

````cpp
// namespace
````

Before: `std::string_view habitat_name(Habitat habitat) {`

## Line 178

````cpp
// 1 / (1.f / n) may fall just below n (59.999996 for 60), so the whole numbers on either
````

Before: `const int below = static_cast<int>(per_second);`

## Line 179

````cpp
// side are tried: the one whose tick is exactly tick_seconds.
````

Before: `const int below = static_cast<int>(per_second);`

## Line 188

````cpp
/// The checks of validate() for a world of Ecology::flow.
````

Before: `void validate_flow(const WorldSettings &s) {`

## Line 193

````cpp
// The open world's squares hold whole blocks of cells.
````

Before: `const float per_square = OpenTerrain::tile_size / f.cell_size;`

## Line 227

````cpp
/// Grains of `per_mass` for a body of `mass` (FlowSettings::body_grains, birth_grains),
````

Before: `std::int32_t grains_of(float per_mass, float mass) {`

## Line 228

````cpp
/// truncated to whole grains and at most a billion.
````

Before: `std::int32_t grains_of(float per_mass, float mass) {`

## Line 234

````cpp
// namespace
````

Before: `void validate(const WorldSettings &s) {`

## Line 289

````cpp
// What the later crafts make stands in the camp's light, so a camp that fits holds it.
````

Before: `if (s.settling &&`

## Line 355

````cpp
// The brains of one world are of one kind: a reflex founder becomes the mind that decides as it does.
````

Before: `for (auto &founder : founders_)`

## Line 384

````cpp
// Rocks keep a creature's width from each other and from the walls, so a creature put
````

Before: `const int rock_count = walls_.empty() && !open_ ? settings_.rocks : 0;`

## Line 385

````cpp
// back at one surface is never inside another. A rock that finds no such place is left out.
````

Before: `const int rock_count = walls_.empty() && !open_ ? settings_.rocks : 0;`

## Line 408

````cpp
// Each patch starts a share of its life further on than the one before, so they wilt in
````

Before: `for (int patch = 0; patch < settings_.food_patches; ++patch) {`

## Line 409

````cpp
// turn and not all at once. In 64 bits, because the product can pass an int.
````

Before: `for (int patch = 0; patch < settings_.food_patches; ++patch) {`

## Line 415

````cpp
// The open world has plants on every square it reveals, from the first ones on.
````

Before: `plants_.emplace(settings_.flow, OpenTerrain::tile_size, ticks_per_second(settings_),`

## Line 420

````cpp
// The plants reach over the rift's second biome from the start; it bears fruit behind
````

Before: `auto box = bounds_;`

## Line 421

````cpp
// its gate until the gate opens.
````

Before: `auto box = bounds_;`

## Line 430

````cpp
// The food at the start is the fruit of the plants sown there.
````

Before: `const auto fits = [this](kinetra::Vec2 point) { return fruit_fits(point); };`

## Line 485

````cpp
// Replace the former eastern boundary with the portions on either side of the opening.
````

Before: `constexpr std::size_t boundary_sides = 4;`

## Line 494

````cpp
// Under flow, the plants beyond the gate have borne their fruit there already.
````

Before: `if (plants_)`

## Line 497

````cpp
// Make space in a full food supply as well, so discovery always has a reward.
````

Before: `const auto limit = static_cast<std::size_t>(settings_.food_limit);`

## Line 513

````cpp
// A walled world has no ground outside its bounds.
````

Before: `const auto inside = bounds_.expanded({-margin, -margin});`

## Line 574

````cpp
// Refuses a mind in a world of reflex brains before anything is drawn.
````

Before: `static_cast<void>(kind_of_world(founder.brain));`

## Line 576

````cpp
// The same inputs as pack_size(), so the click does what the preview said.
````

Before: `const int pack = pack_size(center, founder);`

## Line 627

````cpp
// A rock keeps to its own square, so a cell's ground does not depend on its neighbors.
````

Before: `const auto ground = [this](kinetra::Vec2 center) { return clear(center, 0); };`

## Line 649

````cpp
// The founders of `role` in turn: the n-th of them, counted in the order given.
````

Before: `const auto of_role = static_cast<std::size_t>(std::count_if(`

## Line 665

````cpp
// It faces the middle of the meadow; straight along +X when it stands there.
````

Before: `const auto inward = kinetra::normalized(-creature.position);`

## Line 669

````cpp
// A founder arrives from outside the books.
````

Before: `if (plants_) {`

## Line 723

````cpp
// A piece of wood or stone has no smell: a creature sees it, as far as its other senses reach.
````

Before: `if (const auto target = settle_target(creature, settings_.sense.radii * settings_.creature_radius))`

## Line 726

````cpp
// The nearest point it smells, by distance and then by index, as a pass in index order
````

Before: `const bool hunter = creature.role == Role::hunter;`

## Line 727

````cpp
// that keeps each point nearer than the nearest so far finds it.
````

Before: `const bool hunter = creature.role == Role::hunter;`

## Line 734

````cpp
// A hunter smells no grazer that stands in the light of a fire or by a hut.
````

Before: `if (away < nearest && (!hunter || (creatures_[index].role == Role::grazer && !sheltered(point)))) {`

## Line 747

````cpp
// Most creatures smell something close by: look within a cell first, and twice as far
````

Before: `const auto *grid = hunter ? &places->creatures : &places->food;`

## Line 748

````cpp
// each time nothing lies within the distance looked. A point found nearer than that
````

Before: `const auto *grid = hunter ? &places->creatures : &places->food;`

## Line 749

````cpp
// distance is the answer, as every point at most as near lies inside the square looked
````

Before: `const auto *grid = hunter ? &places->creatures : &places->food;`

## Line 750

````cpp
// in; otherwise the search starts again over the wider square.
````

Before: `const auto *grid = hunter ? &places->creatures : &places->food;`

## Line 770

````cpp
// Every body within the farther of seeing and hearing; sense() tells the two apart.
````

Before: `const float within = sense_within(settings_, places ? places->largest : largest_radius());`

## Line 782

````cpp
// The listed neighbors hold every creature within `within`, in index order, as a
````

Before: `const auto self = static_cast<std::size_t>(&creature - creatures_.data());`

## Line 783

````cpp
// lookup would find them (index_places()).
````

Before: `const auto self = static_cast<std::size_t>(&creature - creatures_.data());`

## Line 800

````cpp
// A shape holds room for 128 points, over a kilobyte, so the obstacles near are written
````

Before: `std::vector<kinetra::ConvexShape> own_obstacles;`

## Line 801

````cpp
// into shapes kept from the creature before instead of into new ones (#649); sense() reads
````

Before: `std::vector<kinetra::ConvexShape> own_obstacles;`

## Line 802

````cpp
// only a shape's first `count` points.
````

Before: `std::vector<kinetra::ConvexShape> own_obstacles;`

## Line 826

````cpp
// sense() passes over an obstacle whose surface lies a sight or more from the body's,
````

Before: `const float beyond = (1 + settings_.sense.radii) * radius_of(creature);`

## Line 827

````cpp
// so beyond a sight and a body's radius from its center; the rest keep their order.
````

Before: `const float beyond = (1 + settings_.sense.radii) * radius_of(creature);`

## Line 850

````cpp
// A camp's building sites lie inside its firelight.
````

Before: `const float build = settings_.fire_glow;`

## Line 864

````cpp
// Only the grazer that settles changes its load: it is left out of the count while
````

Before: `count_carried();`

## Line 865

````cpp
// it settles, read as it stands, and counted again with what it then carries.
````

Before: `count_carried();`

## Line 876

````cpp
// Only a mind attends to the objects near (#651): a world of reflex brains looks for none.
````

Before: `const bool minds = settings_.brain_kind == BrainKind::mind;`

## Line 892

````cpp
// The count holds only while no load changes: until the creatures move.
````

Before: `carried_counted_ = false;`

## Line 901

````cpp
// Around its own policy, try a nearby move. Calls have no reward here.
````

Before: `creature.action.forward = std::clamp(`

## Line 909

````cpp
// Reward learning comes last, from what each creature does now (#651 step 3).
````

Before: `if (rewarded)`

## Line 935

````cpp
// senses_near() takes the creatures nearer than sense_within() to one, in index order:
````

Before: `places_.largest = largest_radius();`

## Line 936

````cpp
// each of them lies within the square a lookup would look in, so the lists hold them all
````

Before: `places_.largest = largest_radius();`

## Line 937

````cpp
// (#649). The cells stay a little larger than that square, as neighbors_within() needs;
````

Before: `places_.largest = largest_radius();`

## Line 938

````cpp
// the reach is the largest body's, as the creatures alive at this decision have them.
````

Before: `places_.largest = largest_radius();`

## Line 962

````cpp
// Learning changes brains only, so the places indexed at this decision still hold.
````

Before: `const float sight = (settings_.sense.radii + 2) * settings_.creature_radius;`

## Line 989

````cpp
// A body pushes forward and sideways by its own strength (BodyScale), up to its own top speed.
````

Before: `const auto scale = scale_of(creature.body);`

## Line 1004

````cpp
// Its largest push and its top speed, as a glider has them; its drag forward is the one
````

Before: `const float push = settings_.max_acceleration * scale.forward,`

## Line 1005

````cpp
// over the other (scale.forward_drag is forward / speed), so full thrust ends there.
````

Before: `const float push = settings_.max_acceleration * scale.forward,`

## Line 1015

````cpp
// Left asks for a centripetal acceleration of left * push, a turn of that over the speed,
````

Before: `const float slow = push / (settings_.turn_rate * scale.turn_rate);`

## Line 1016

````cpp
// which Kinetra clamps to the turn rate. Below the speed at which the full push needs the
````

Before: `const float slow = push / (settings_.turn_rate * scale.turn_rate);`

## Line 1017

````cpp
// full turn rate at rest, the turn is left times that rate instead: a slow body turns on
````

Before: `const float slow = push / (settings_.turn_rate * scale.turn_rate);`

## Line 1018

````cpp
// the spot as far as it is asked to, continuously, and never by 0 / 0.
````

Before: `const float slow = push / (settings_.turn_rate * scale.turn_rate);`

## Line 1034

````cpp
// The closest two bodies can touch from is twice the largest radius alive; the lists and
````

Before: `parting.touch = 2 * largest_radius();`

## Line 1035

````cpp
// the cells of parted_ grow with it from where they stand for bodies of size 1 (#650).
````

Before: `parting.touch = 2 * largest_radius();`

## Line 1037

````cpp
// A touch of a unit, two bodies of size 1, is listed as far as before; a longer one as
````

Before: `parting.listed = parting.touch > 1 ? parting_listed * parting.touch : parting_listed;`

## Line 1038

````cpp
// many times farther, in cells kept above the lists' reach as neighbors_within() needs.
````

Before: `parting.listed = parting.touch > 1 ? parting_listed * parting.touch : parting_listed;`

## Line 1046

````cpp
// The first pass takes every pair once, the lower index first, in index order, each as
````

Before: `parting.active.resize(creatures_.size());`

## Line 1047

````cpp
// it stands after the pushes before it. A later pass takes only the pairs with a creature
````

Before: `parting.active.resize(creatures_.size());`

## Line 1048

````cpp
// that touched another in the pass before: only those can have been pushed into another.
````

Before: `parting.active.resize(creatures_.size());`

## Line 1053

````cpp
// The index can list every pair that close at once, without a lookup per creature
````

Before: `parted_.neighbors_within(parting.listed, near_starts_, near_at_tick_);`

## Line 1054

````cpp
// (#649): of the creatures up to `parting.listed` from one where the index holds them,
````

Before: `parted_.neighbors_within(parting.listed, near_starts_, near_at_tick_);`

## Line 1055

````cpp
// those inside its lookup's square are the ones the lookup finds, in the same order, as
````

Before: `parted_.neighbors_within(parting.listed, near_starts_, near_at_tick_);`

## Line 1056

````cpp
// long as that square, widened by how far the creature was pushed from where the index
````

Before: `parted_.neighbors_within(parting.listed, near_starts_, near_at_tick_);`

## Line 1057

````cpp
// holds it, stays within `parting.listed` (part_lists_hold()). Once pushes carry it beyond
````

Before: `parted_.neighbors_within(parting.listed, near_starts_, near_at_tick_);`

## Line 1058

````cpp
// that, a lookup takes over.
````

Before: `parted_.neighbors_within(parting.listed, near_starts_, near_at_tick_);`

## Line 1078

````cpp
// A pair of two active creatures is taken from the lower of them.
````

Before: `if (second == first || caught_[second] || (parting.active[second] && second < first))`

## Line 1082

````cpp
// Most pairs found are apart; collide() decides the rest.
````

Before: `const float radius = radius_of(one), other_radius = radius_of(other);`

## Line 1103

````cpp
// The creatures the index holds in the square around `first` as it stands now, widened
````

Before: `each_near(&parted_, found_at_tick_, creatures_.size(), creatures_[first].position,`

## Line 1104

````cpp
// for rounding as each_near() widens it, in index order.
````

Before: `each_near(&parted_, found_at_tick_, creatures_.size(), creatures_[first].position,`

## Line 1115

````cpp
// Only the creatures with a neighbor listed are looked at while the lists hold; a creature
````

Before: `std::size_t next = 0;`

## Line 1116

````cpp
// without one finds nobody to take. The lists stop holding only when a push grows
````

Before: `std::size_t next = 0;`

## Line 1117

````cpp
// `pushed`, and then every creature from the one after the last taken on is looked up,
````

Before: `std::size_t next = 0;`

## Line 1118

````cpp
// as each would have been at its turn.
````

Before: `std::size_t next = 0;`

## Line 1126

````cpp
// The square each_near() would look in, as part_by_lookup() widens it.
````

Before: `const float wide = widened(parting.touch + 2 * parting.pushed);`

## Line 1148

````cpp
// Sweep one axis at a time: sliding along one wall must still respect the next
````

Before: `const auto across = clear_maze_step(creature.position, {step.x, 0}, radius);`

## Line 1149

````cpp
// wall. A square envelope gives the round creature room at each corner.
````

Before: `const auto across = clear_maze_step(creature.position, {step.x, 0}, radius);`

## Line 1159

````cpp
// Rocks and walls stop a creature: it is put back at their surface and keeps only the
````

Before: `const auto stop_at_rock = [&](const Neighbor &rock) {`

## Line 1160

````cpp
// part of its velocity along it.
````

Before: `const auto stop_at_rock = [&](const Neighbor &rock) {`

## Line 1179

````cpp
// A rock stops only a creature that overlaps it, and moves only that one: with none in
````

Before: `bool rock_near = false;`

## Line 1180

````cpp
// reach as the creature stands, every rock leaves it where it is.
````

Before: `bool rock_near = false;`

## Line 1190

````cpp
// Staying against the wall, even with repeated acceleration, is one impact.
````

Before: `if (creature.position.x < high.x - radius)`

## Line 1208

````cpp
// A body faces its heading, which only its turn changes (move_body()).
````

Before: `if (settings_.movement == Movement::glide)`

## Line 1218

````cpp
// The rule is a pass over food_ in order that eats each piece in touch and fills its
````

Before: `std::vector<std::size_t> touching;`

## Line 1219

````cpp
// place with the last piece, which it then looks at first. The pieces in touch are found
````

Before: `std::vector<std::size_t> touching;`

## Line 1220

````cpp
// instead among those that lay near at the tick's start (no piece is added during the
````

Before: `std::vector<std::size_t> touching;`

## Line 1221

````cpp
// moves), by where each lies now, and eaten in the order that pass would eat them.
````

Before: `std::vector<std::size_t> touching;`

## Line 1228

````cpp
// Highest place first, so the next to eat is at the back.
````

Before: `std::ranges::sort(touching, std::greater{});`

## Line 1231

````cpp
// The lowest place in touch; every lower one is out of touch, or already eaten.
````

Before: `const auto piece = touching.back();`

## Line 1237

````cpp
// The body keeps the piece's grains up to what it holds; the rest is dung.
````

Before: `const auto room = std::max(`

## Line 1255

````cpp
// The last piece, now in the eaten one's place, is looked at next.
````

Before: `if (const auto moved = std::ranges::find(touching, last); moved != touching.end()) {`

## Line 1268

````cpp
// A grazer touches the hunter within their two radii, at most its own and the largest
````

Before: `const float radius = radius_of(hunter);`

## Line 1269

````cpp
// radius of the tick (#650). It stands at most moved_most_ from where the tick found it, so
````

Before: `const float radius = radius_of(hunter);`

## Line 1270

````cpp
// one in touch now stood within the widest touch and that distance of the hunter then; the
````

Before: `const float radius = radius_of(hunter);`

## Line 1271

````cpp
// rest keep their order.
````

Before: `const float radius = radius_of(hunter);`

## Line 1285

````cpp
// A larger grazer feeds its hunter more, in proportion to its mass.
````

Before: `hunter.energy =`

## Line 1294

````cpp
// The hunter takes its share of what the grazer holds; the rest stays in the grazer's body
````

Before: `const auto &flow = settings_.flow;`

## Line 1295

````cpp
// and goes with it into the litter as it leaves the world (breed_and_die).
````

Before: `const auto &flow = settings_.flow;`

## Line 1304

````cpp
// Grains likewise, up to what the hunter's body holds; the rest of its share is dung.
````

Before: `const auto share = static_cast<std::int32_t>(`

## Line 1331

````cpp
// A body breeds, and pays for a child, in proportion to its mass.
````

Before: `const float mass = scale_of(creatures_[index].body).mass;`

## Line 1333

````cpp
// A hunter of the night has no children.
````

Before: `if (caught_[index] || night_hunter(creatures_[index]) ||`

## Line 1338

````cpp
// Under flow a child's body needs its grains too, which its parent must hold.
````

Before: `const auto grains = plants_ ? grains_of(settings_.flow.birth_grains, mass) : 0;`

## Line 1350

````cpp
// The child leaves the way its parent came from, so the two part at once.
````

Before: `Creature child;`

## Line 1360

````cpp
// How fast it changes it has from its parent, adapted first (Schwefel's order), so
````

Before: `child.mutation = adapted(parent.mutation, genome_, settings_.mutation_adaptation);`

## Line 1361

````cpp
// that its brain, body and temperament change by its own rates. At factors of 1 every
````

Before: `child.mutation = adapted(parent.mutation, genome_, settings_.mutation_adaptation);`

## Line 1362

````cpp
// product below is the setting itself, exactly.
````

Before: `child.mutation = adapted(parent.mutation, genome_, settings_.mutation_adaptation);`

## Line 1373

````cpp
// What its parent knows it is taught; what its parent carries stays with the parent.
````

Before: `child.know_how = parent.know_how;`

## Line 1375

````cpp
// How much it works it has from its parent too, a little changed.
````

Before: `child.temperament.diligence = parent.temperament.diligence;`

## Line 1382

````cpp
// Its body is its parent's, its genes drifted from a stream of their own.
````

Before: `child.body = drifted(parent.body, genome_, settings_.body_drift * child.mutation.strength);`

## Line 1384

````cpp
// And its temperament, drifted from the same stream after its body.
````

Before: `const float diligence = child.temperament.diligence;`

## Line 1392

````cpp
// The caught leave first, in place and in order; children, appended last, are never
````

Before: `std::size_t kept = 0;`

## Line 1393

````cpp
// among them.
````

Before: `std::size_t kept = 0;`

## Line 1425

````cpp
// Outside a drought the sum is the one it always was, so recorded runs keep their numbers.
````

Before: `const float rate =`

## Line 1433

````cpp
// Redistribute abandoned food when it would otherwise keep new land barren. The
````

Before: `for (std::size_t piece = 0; piece < food_.size(); ++piece)`

## Line 1434

````cpp
// hand's food stays where the user put it (#627).
````

Before: `for (std::size_t piece = 0; piece < food_.size(); ++piece)`

## Line 1450

````cpp
// The squares a creature sees into: its sight, as decide() reveals it, at the default size.
````

Before: `const float sight = (1 + settings_.sense.radii) * settings_.creature_radius;`

## Line 1470

````cpp
// The pieces keep their order, as the food's index of places expects nothing else.
````

Before: `std::size_t kept = 0;`

## Line 1510

````cpp
// A piece whose place lies in a kiln's smoke does not grow; its place is drawn all the same.
````

Before: `const auto grow = [&](kinetra::Vec2 point) {`

## Line 1526

````cpp
// A wilted patch leaves its pieces behind and sprouts somewhere else.
````

Before: `if (++patch.grown >= settings_.patch_pieces)`

## Line 1536

````cpp
// Drawn in the square around the disc until a point falls inside it, which about four of
````

Before: `const kinetra::Vec2 reach{radius, radius};`

## Line 1537

````cpp
// five do; free_point() keeps it out of a rock or wall the disc touches.
````

Before: `const kinetra::Vec2 reach{radius, radius};`

## Line 1550

````cpp
// One clock per role; a role without founders is never rescued.
````

Before: `for (const auto role : {Role::grazer, Role::hunter}) {`

## Line 1600

````cpp
// A grazer caught earlier in this tick does nothing more.
````

Before: `if (caught_[index])`

## Line 1615

````cpp
// One lesson per decision, even if the same short move reaches several meals.
````

Before: `creature.learned.learn(creature.felt, creature.action, settings_.experience_rate, creature.mind,`

## Line 1625

````cpp
// A body burns by Kleiber's law at rest and at its own top speed (BodyScale).
````

Before: `const auto scale = scale_of(creature.body);`

## Line 1629

````cpp
// By a fire a creature rests at a share of the cost.
````

Before: `const float rest =`

## Line 1633

````cpp
// A hunter of the night pays nothing: it leaves at dawn whatever it caught.
````

Before: `if (!night_hunter(creature))`

## Line 1644

````cpp
// Parting can push a body onto a square no one revealed yet: its plants must be there
````

Before: `if (plants_ && open_) {`

## Line 1645

````cpp
// before a death or a meal is booked on it.
````

Before: `if (plants_ && open_) {`

## Line 1700

````cpp
// A tribe whose last grazer a hunter caught in this tick died in the night: told once.
````

Before: `for (const auto &death : deaths_) {`

## Line 1723

````cpp
// Dawn: the pack leaves, as a death of its own cause, so an observer sees it go; a hunter
````

Before: `std::erase_if(creatures_, [&](const Creature &creature) {`

## Line 1724

````cpp
// the hand released stays.
````

Before: `std::erase_if(creatures_, [&](const Creature &creature) {`

## Line 1736

````cpp
// Nightfall: each living tribe is told whether a fire of its own burns; then a pack walks
````

Before: `++tally_.nights;`

## Line 1737

````cpp
// in, each hunter on a side of the meadow it draws, within the edge.
````

Before: `++tally_.nights;`

## Line 1749

````cpp
// The pack: as set, or one draw for each grazer living, so it grows with the family.
````

Before: `int pack = settings_.night.pack;`

## Line 1853

````cpp
// namespace evo
````
