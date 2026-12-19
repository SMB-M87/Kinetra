# Comments of labs/dotio/tests/explored_tests.cpp

Raw material, not published: the comments removed from `labs/dotio/tests/explored_tests.cpp` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````cpp
// What the minimap knows (#489): the explored cells of a life, by district, and the runs it
````

Before: `#include "dotio/application.h"`

## Line 2

````cpp
// draws, headless.
````

Before: `#include "dotio/application.h"`

## Line 18

````cpp
/// A checkerboard of walls in absolute cells, so every cell's wall is known by its parity.
````

Before: `bool checker(int row, int column) {`

## Line 29

````cpp
/// One frame of a running application in a window of `width` x `height` pixels.
````

Before: `void frame(dotio::Application &application, float width = 1920, float height = 1080) {`

## Line 37

````cpp
/// The player's absolute cell.
````

Before: `std::pair<int, int> player_cell(dotio::Application &application) {`

## Line 47

````cpp
// namespace
````

Before: `TEST_CASE("an explored map holds the marked cells across district borders with their walls asked once") {`

## Line 58

````cpp
// Rows -3..2 and columns 30..33 touch four districts: rows -1 and 0, columns 0 and 1.
````

Before: `const Range range{-3, 30, 2, 33};`

## Line 77

````cpp
// Marking again inside held districts asks nothing and keeps the count of districts.
````

Before: `asked.clear();`

## Line 95

````cpp
// Walls in columns 30 to 33, floor elsewhere: a run of floor, of wall and of floor in a row.
````

Before: `const auto wall = [](int, int column) { return column >= 30 && column <= 33; };`

## Line 107

````cpp
// Cut to the range asked.
````

Before: `CHECK(runs(map, {1, 31, 1, 34}) == std::vector<Run>{{1, 31, 3, true}, {1, 34, 1, false}});`

## Line 118

````cpp
// 1920 x 1080 at 100 legacy pixels a cell: 10 columns and 6 rows on each side.
````

Before: `CHECK(dotio::Application::explored_half({1920, 1080}) == dotio::math::GridEntry{6, 10});`

## Line 131

````cpp
// The zoom does not change what is seen: only the window's size does.
````

Before: `kinetra::Camera2D zoomed;`

## Line 138

````cpp
// A streaming shift moves the window, not the cells: the same absolute cells stay seen.
````

Before: `auto &player = world.get_player();`

## Line 145

````cpp
// Walls may push the player out by a cell; the two views still do not overlap.
````

Before: `CHECK(moved_column >= column + 39);`

## Line 151

````cpp
// A death starts a new life with nothing seen but its first view.
````

Before: `world.reset();`
