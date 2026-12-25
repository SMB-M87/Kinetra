# Shadows of moving pieces far apart

Two riders at opposite ends of a park have only empty ground between them. One [shadow map](Engine-ui-camera-views-lit-shadows#how-it-works-two-pictures-from-the-sun) over both would spend nearly all its pixels on that ground, and a board lying on it would lose its shadow. This page shows how the map is divided so that this does not happen, how many riders that works for, and what you can still see go wrong.

## Table of contents

- [A part of the map for each group](#a-part-of-the-map-for-each-group)
- [How many groups fit](#how-many-groups-fit)
- [When the map stays whole](#when-the-map-stays-whole)
- [What still changes at a board that lies still](#what-still-changes-at-a-board-that-lies-still)
- [Invariants and contracts](#invariants-and-contracts)

[Shadows in a lit world](Engine-ui-camera-views-lit-shadows) · [Drawing a lit world with a sky](Engine-ui-camera-views-lit) · [Documentation index](Home)

## A part of the map for each group

Pieces that stand together, as the sun sees them, form a group, and each group gets a part of the moving map for itself. The empty ground between the groups gets nothing. However far apart eight riders are, their shadows are as sharp as when they stand side by side: less than a centimetre to a pixel.

| Groups | The moving map |
| --- | --- |
| 1 | Whole |
| 2 to 4 | 2 by 2 parts |
| 5 to 9 | 3 by 3 parts |
| 10 to 24 | 3 by 3 parts, of which some are split into four small ones |

*Takeaway:* up to 24 groups can each have a part, and a small part makes a shadow about twice as coarse as a large one.

**The small parts go to the groups that matter least from the eye:** far away, and not wide. A board 16 metres away keeps its full shadow that way while 23 others ride around. The group nearest the eye always keeps a large part, and so do the ones right next to it.

## How many groups fit

A large part gives way to four small ones, so every group that needs a large part leaves less room for the rest. Besides the groups at the eye, a group needs one when it is wider than half its distance to the eye.

| Groups that need a large part | Groups that fit |
| --- | --- |
| Up to 4 | 24 |
| 5 | 21 |
| 6 | 18 |
| 7 | 15 |
| 8 | 12 |
| 9 | 9 |

*Takeaway:* with many riders close to the eye, the map can be full at 12 groups.

When there are more, groups are joined until they fit. A joined group shares one part, with the ground between its members, so its shadows are coarser. The choice falls on the groups that look least important from the eye, and the one nearest the eye is among the last.

## When the map stays whole

The map is not divided when parts would not make it finer. Then distance counts again, and low boards far apart can lose their shadow. Two things cause that:

- **One very wide moving piece,** with up to nine groups. Among eight riders 30 metres apart, a piece of 20 metres does no harm, but one of 22 metres makes all their shadows coarse.
- **A crowd of wide pieces.** Take 64 moving pieces, spread over 40 × 40 m. If they are boards of 0.8 m, the one nearest the eye has a pixel under 9 mm in about 96% of the frames. If they are 1.3 m wide that is about 40%, and at 1.8 m, about the width of a rider with a board, the map is nearly always whole.

## What still changes at a board that lies still

A shadow can change while its own board does not move, because the others ride. Two such changes are left.

**The front edge can make a step** when the pixel of its part changes size. A map knows an edge only to about half a pixel, and a low sun stretches that over the ground. These are the largest steps measured from one frame to the next, with `moving_pixels` at 1024 and OpenGL in software, not on a graphics card:

| Scene | Sun at 45° | Sun at 34.8°, the default height |
| --- | --- | --- |
| Two riders who meet and part, seven others far away | 3.5 mm | 8.8 mm |
| 9 boards on 20 × 20 m | 10 mm | 13 mm |
| 40 boards on 20 × 20 m | 24 mm | 49 mm |

*Takeaway:* the edge is steady with a high sun and few riders together, and not with a low sun or in a crowd.

A lower sun makes it worse: the first scene gives 24 mm at 20°. The side edges move by about 3 mm at most, and by up to 16 mm among those 40 boards.

**Above the number of groups that fits, a shadow far from the eye comes and goes,** because each time other groups are joined. With 64 boards on 40 × 40 m that ride at 6 m/s, a board at rest 16 metres away has its full shadow in only about half of the frames, and gains or loses it three or four times a second. The board near the eye does not have this. Nothing in the settings prevents it: a larger map makes the shadows finer, but does not hold more groups.

## Invariants and contracts

- Dividing the moving map adds no draw calls and no triangles.
- A pixel of the map, or of a part, changes size only in steps: it doubles or halves, or changes by slightly more than that when a group goes from a large part to a small one or back. The middle moves by whole pixels. So the edge of a shadow does not crawl while something else moves. A far group that is joined to another can become coarser by several steps at once.
- The parts depend a little on the frame before. Joined groups stay joined a little longer, a group with a large part keeps it a little longer, and a whole map is divided only when that clearly helps. A rider at a limit therefore does not switch the parts back and forth, but the same scene can have slightly sharper or softer shadows after another history.
- One case has no such memory: at a few exact distances, boards in a close grid can switch the map between one part and nine on every frame.
- A moving map of fewer than 48 pixels has no small parts, so it holds nine groups at most.
- Moving pieces beyond the haze, or wider than it, do not count for the map. Do not rely on their shadow.
