# Comments of labs/demo/src/world/scenarios.cpp

Raw material, not published: the comments removed from `labs/demo/src/world/scenarios.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 28

````cpp
// Slanted platforms redirect the falling shapes into different contacts.
````

Before: `auto left = box_body({-8, 1}, {5, 0.5f}, Motion::fixed);`

## Line 50

````cpp
/// Two stops per agent: its home and the home mirrored by `mirror`. Mirrors swap the rows of a
````

Before: `template <typename Mirror>`

## Line 51

````cpp
/// group, so the agent in front, which arrives first, holds at the far end, out of the way.
````

Before: `template <typename Mirror>`

## Line 60

````cpp
/// Maze cells: 11 columns and 7 rows of 4 units fill the authored field.
````

Before: `constexpr int maze_columns = 11, maze_rows = 7;`

## Line 68

````cpp
/// A labyrinth from a constant seed, so the layout stays fixed: a depth-first maze, which
````

Before: `SceneLayout maze() {`

## Line 69

````cpp
/// links every cell by one path, plus openings that add loops, so agents meet from both
````

Before: `SceneLayout maze() {`

## Line 70

````cpp
/// sides and a blocked corridor has a way around. Walls in one line merge into one box.
````

Before: `SceneLayout maze() {`

## Line 72

````cpp
// east[c][r]: wall between (c, r) and (c + 1, r); north[c][r]: between (c, r) and (c, r + 1).
````

Before: `std::array<std::array<bool, maze_rows>, maze_columns> east{}, north{}, visited{};`

## Line 74

````cpp
// The maze counts columns and rows in `int`: a neighbor step may leave the grid before its
````

Before: `const auto at = [](auto &cells, int c, int r) -> bool & {`

## Line 75

````cpp
// bounds check.
````

Before: `const auto at = [](auto &cells, int c, int r) -> bool & {`

## Line 119

````cpp
// Each run of walls overlaps its neighbors' thickness, so corners close.
````

Before: `const Vec2 center = (from + to) * 0.5f;`

## Line 148

````cpp
// Six agents between cells far apart, three starting on each side, so their routes cross
````

Before: `const std::array<std::pair<Vec2, Vec2>, 6> trips{`

## Line 149

````cpp
// the maze and meet in it. Each route is at most 56 units, which an agent walks well
````

Before: `const std::array<std::pair<Vec2, Vec2>, 6> trips{`

## Line 150

````cpp
// within its 20 seconds of commanded travel.
````

Before: `const std::array<std::pair<Vec2, Vec2>, 6> trips{`

## Line 178

````cpp
/// Two groups of six swap ends through a corridor 7 units wide and 28 long.
````

Before: `SceneLayout corridor() {`

## Line 193

````cpp
/// Two streets 9 units wide cross between four blocks; one group per street drives across.
````

Before: `SceneLayout crossing() {`

## Line 215

````cpp
/// Sixteen agents on a circle each cross to the opposite point, so all meet in the middle.
````

Before: `SceneLayout circle() {`

## Line 226

````cpp
/// Sixteen agents leave a room through one exit 2.4 units wide, and come back.
````

Before: `SceneLayout bottleneck() {`

## Line 239

````cpp
/// Forty agents travel to random points between five pillars, each on its own.
````

Before: `SceneLayout chaos() {`

## Line 253

````cpp
/// Forty agents cross between six pillars to one rally point and back home (#247, step 11):
````

Before: `SceneLayout rally() {`

## Line 254

````cpp
/// each holds a slot of its own in a block around the point, so the crowd shares one
````

Before: `SceneLayout rally() {`

## Line 255

````cpp
/// destination, the case Demo's flow fields are for.
````

Before: `SceneLayout rally() {`

## Line 263

````cpp
// Agent i's home and slot lie in the same column and row of their blocks.
````

Before: `std::vector<std::vector<Vec2>> stops;`

## Line 274

````cpp
/// Points of the closed curve `point` at `count` even steps of its parameter, from `start`.
````

Before: `template <typename Curve> std::vector<Vec2> sampled(Curve point, int count, float start = 0) {`

## Line 282

````cpp
/// Places the agents where the layout's follow script first sends them.
````

Before: `void home_at_slots(SceneLayout &layout, std::size_t agents) {`

## Line 289

````cpp
/// Two arrow formations of six travel one oval in opposite directions, meet head-on twice
````

Before: `SceneLayout fleet() {`

## Line 290

````cpp
/// per lap and pass two pillars on the way.
````

Before: `SceneLayout fleet() {`

## Line 296

````cpp
// Started half a lap on, the second fleet meets the first at the top and the bottom.
````

Before: `Lure second{std::move(reversed), 2.5f, 0};`

## Line 312

````cpp
/// Thirty agents swarm around one lure on a figure eight, whose crossing holds a pillar.
````

Before: `SceneLayout swarm() {`

## Line 317

````cpp
// Starting a quarter turn in puts the lure at the right end of the eight, clear of the pillar.
````

Before: `const auto eight =`

## Line 323

````cpp
// A sunflower spiral packs the slots evenly, about 1.06 units apart.
````

Before: `slots.push_back({0, kinetra::rotated({0.6f * std::sqrt(float(i)), 0}, 2.3999632f * float(i))});`

## Line 330

````cpp
// namespace
````

Before: `SceneLayout builtin_layout(Scenario scenario) {`

## Line 367

````cpp
// The script first: a plan that does not fit the homes throws before anything is built.
````

Before: `std::optional<Showcase> showcase;`

## Line 371

````cpp
// The frame lies outside the playable rectangle, leaving its full width for routing.
````

Before: `std::vector walls{`

## Line 392

````cpp
// The agents join the arranged movers, each on the body built for its home.
````

Before: `for (std::size_t i = 0; i < layout.homes.size(); ++i)`

## Line 396

````cpp
// The showcase sends the agents on their first legs at once, even before the first
````

Before: `if (showcase)`

## Line 397

````cpp
// camera update.
````

Before: `if (showcase)`

## Line 401

````cpp
// namespace demo
````
