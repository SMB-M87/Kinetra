# Finding smooth lines in the squares of a grid

Count how often each square of a field is walked on, and the paths appear by themselves. Drawn on a map they are blocks: about four squares wide, with holes and ragged edges. This page describes a function that turns such squares into smooth lines, joined where they meet. It also tells how calm those lines stay while the numbers change, and where the function falls short.

## Table of contents

- [From squares to a line](#from-squares-to-a-line)
- [What you get back](#what-you-get-back)
- [Strong and weak parts](#strong-and-weak-parts)
- [What is left out](#what-is-left-out)
- [When a value changes](#when-a-value-changes)
- [Cost](#cost)
- [Invariants and contracts](#invariants-and-contracts)
- [Known limits](#known-limits)

[Dividing a world into cells and chunks](Engine-simulation-cells) · [Simulation](Engine-simulation) · [Documentation index](Home)

## From squares to a line

Here is a worn strip. A dot is a square without a value:

```text
...........1............
...1..11..111..11...1...
.3333333333333.33333333.
13333333.33333333333331.
..11...111....1..111....
```

You want one line here, along the two rows of threes. The two missing squares should not break it, and the bumps at the edges should not grow side lines.

`ridge_lines(squares, settings)` in [ridge_lines.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/ridge_lines.h) gives exactly that. It works in four steps:

1. **Keep** the squares whose value is at least `threshold`, and fill single missing squares and small holes.
2. **Peel** squares off the edge, layer by layer, until lines one square wide are left. A square whose removal would break the ground in two stays, so a strip gives one line and a ring a closed one. High squares go last, so the line follows the high part of a strip, also when that lies to one side.
3. **Clean up**: drop short side branches, and make one meeting of several that lie close together.
4. **Smooth**: move each point to the middle of the values around it, then round off the steps.

You pass a list with only the squares that have a value, in any order. The empty part of a large world costs nothing. For a value in *every* square there is the [cell grid](Engine-simulation-cells#an-amount-in-every-cell).

## What you get back

Each `RidgeLine` is a row of points, about one square apart. A point has a position in the world and a value: the highest value close to it, smoothed along the line. The function knows no color and no width. A viewer can draw the line wider where the value is higher.

- **Lines run from meeting to meeting.** Where three lines meet, all three have the same point there, equal to the last bit. `start_joined` and `end_joined` tell whether an end lies at such a meeting.
- **A ring** has `closed` set, and its first point is not repeated at the end.
- **A loose square, or a patch about as wide as it is long,** gives a line of a single point. It has no direction, so decide for yourself whether to draw a dot.
- **An end stops early,** about half the width of the strip before the strip does. A round end as wide as the strip then reaches the edge.

## Strong and weak parts

Suppose a busy path should be a full line and a faint one a dotted line. **Call the function once, with the lower of your two thresholds,** and look at the value of each point to choose how to draw it. With two calls the strong and the weak part would be separate lines that do not join.

## What is left out

Ragged edges would give a comb of little twigs. So a side branch is dropped when it is short for the ground it leaves. The limit is `shortest_branch` plus 1.5 times the depth of the ground at the crossing, where the depth is the distance to the edge. On flat ground, without a high part, it is `shortest_branch` plus twice the depth. A wide strip therefore needs a longer branch than a narrow one, and `shortest_branch = 0` still drops some.

The end of a road is not a twig. When only one long line reaches a crossing, the longest short branch there stays if it reaches past the corners of the ground.

`bridged_gap` and `largest_filled_hole` set what counts as a gap to fill. Leave the gap at one square unless your strips lie far apart: with two, neighboring strips melt into one line on ground that nobody used.

## When a value changes

The values of a running simulation change all the time, and a map that jumps is unpleasant to look at. Far from a changed square the lines stay the same to the bit. In random networks of about 1,500 squares, 99 of 100 changes of one square reached no farther than 12 squares.

**That is a measurement and not a limit.** The farthest change there reached 43 squares, and on strips of 300 squares with two lanes beside each other one reached 212. When a strip breaks or closes, a whole line can also appear or vanish. So fade lines in and out when you draw them.

## Cost

The time follows the number of squares, not the size of the world. In a Release build it is around one microsecond per square: about 18 milliseconds for 22,000 squares. That is too much for every frame, so call it only when the values have changed enough to see.

## Invariants and contracts

- The same squares give the same lines, to the bit, in any order and on every compiler. A recorded [fingerprint](Engine-simulation-determinism) guards it.
- Square (0, 0) begins at `origin`. Its middle lies half a `cell_size` further along both axes.
- The threshold must be above zero. It has no usable default, so you always set it.
- A square given twice, a value that is not finite, or a square 2^23 or more from the origin throws `std::invalid_argument`, also when its value is below the threshold.
- Each setting has a highest value, such as `max_bridged_gap`. `validate(settings)` checks them without computing any lines.

## Known limits

- **Wide strips with ragged edges.** From about 12 squares wide, low ground beside a high part can get a line of its own. Short wide patches can get more than one line as well. The function is made for strips of about four squares.
- **Sharp angles.** Two flat strips that cross at 45 degrees get two meetings instead of one. Two thin arms of about 10 squares that meet at a sharp angle can both be dropped.
- **Two lanes on the same ground** are tied together by one short link, which can jump along them when a square changes.
- **A thin slanted line,** one square wide, that goes one down for every two across stays broken at a missing square. Gaps are filled only straight and along the diagonals.
