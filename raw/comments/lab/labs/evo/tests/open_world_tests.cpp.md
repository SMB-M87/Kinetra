# Comments of labs/evo/tests/open_world_tests.cpp

Raw material, not published: the comments removed from `labs/evo/tests/open_world_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````cpp
// namespace
````

Before: `TEST_CASE("the stored open world is the settling world of the graduates, where each school's tribe lives") {`

## Line 27

````cpp
// Read under today's rules: a change that cannot read the release's world fails here.
````

Before: `const auto world = evo::stored_open_world();`

## Line 45

````cpp
// Stored before bodies had genes (#650), every body is today's.
````

Before: `const auto plain = [](const auto &holder) { return holder.body == evo::Body{}; };`

## Line 50

````cpp
// The file is what a world writes: nothing in it was changed by hand.
````

Before: `std::ostringstream again;`

## Line 61

````cpp
// The file is a code as encode() writes it: nothing in it was changed by hand.
````

Before: `CHECK(evo::encode(hunter.brain, hunter.role, hunter.body, hunter.temperament, hunter.mutation) + '\n' ==`

## Line 66

````cpp
// A pack lands beside a living grazer, where there is ground.
````

Before: `const auto grazer = std::ranges::find(world.creatures(), evo::Role::grazer, &evo::Creature::role);`

## Line 126

````cpp
// Nothing under a point away from every camp, or one that is not finite.
````

Before: `CHECK_FALSE(world.camp_for_stone({100'000, 100'000}));`

## Line 131

````cpp
// The preview names the camp a click gives to, within the camp radius of its center.
````

Before: `const auto aimed = center + kinetra::Vec2{world.settings().camp_radius / 2, 0};`

## Line 138

````cpp
// Again, above what the camp asks for: the hand gives what it is told to.
````

Before: `REQUIRE(world.give_stone(center));`

## Line 145

````cpp
// A world of bodies and pieces: version 9 names both.
````

Before: `CHECK(text.find("\nkinds body pieces\n") != std::string::npos);`

## Line 159

````cpp
// The same touches give the same world.
````

Before: `auto twin = evo::stored_open_world();`

## Line 249

````cpp
// The open world moves food that lies far from every creature to where it is wanted once
````

Before: `auto world = evo::stored_open_world();`

## Line 250

````cpp
// the food is at its limit. Food from the hand is the user's, not the meadow's: it stays.
````

Before: `auto world = evo::stored_open_world();`

## Line 258

````cpp
// A point 400 units out from the middle of the world, the first of eight ways round that
````

Before: `std::optional<kinetra::Vec2> far;`

## Line 259

````cpp
// lies that far from every creature, so none reaches it in the ten seconds below.
````

Before: `std::optional<kinetra::Vec2> far;`

## Line 273

````cpp
// Scattered until the food is above its limit, which is when food moves.
````

Before: `std::ptrdiff_t scattered = 0;`

## Line 284

````cpp
// The pieces that went elsewhere were the meadow's own; the meadow kept growing food.
````

Before: `CHECK(world.tally().eaten > eaten);`
