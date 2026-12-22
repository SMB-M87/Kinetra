# Why the bounded escape has its rules

The bounded escape has many rules, and some look odd until you know what happened without them. Each one answers a fault that was seen in i4sim, a simulation of movers on a factory floor, or in small encounters taken from it. Before you simplify a rule, read here which fault comes back.

## Table of contents

- [Shivering and time steps](#shivering-and-time-steps)
- [Standing for no reason](#standing-for-no-reason)
- [Walls and narrow corridors](#walls-and-narrow-corridors)
- [Goals too close together](#goals-too-close-together)
- [Neighbors that drive away](#neighbors-that-drive-away)
- [The same result in any order](#the-same-result-in-any-order)
- [An idea that did not work](#an-idea-that-did-not-work)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

The rules themselves are on [the bounded escape](Engine-navigation-escape). The movers in these cases are boxes of 113 to 155 mm, and "too close" means closer than a clearance of 2 mm. Every case was tried at 200 up to 1,600 steps per second, because the first fault was that the outcome depended on that number.

## Shivering and time steps

**Why cut the escape at the edge.** At 200 steps per second one update could change a mover's speed by 120 mm/s, while it was approaching at only 30 to 60. Each update shot far past the edge, and the next one shot back. Of all the time movers spent waiting, more than half was this shivering. At 1,600 steps per second it nearly vanished.

**Why cut the pull toward the target as well.** With only the escape limited, the pull toward the target did the overshooting. The mover ran half a step inside the edge, a little further for each larger step, and its path at 200 steps per second lay up to 100 mm from the one at 1,600. With both cut the difference is about 3 mm at most.

**Why keep the part along the edge.** When the whole acceleration was cut, a mover beside a neighbor could no longer speed up or turn. It kept whatever speed it happened to arrive with, and that depended on the step.

**Why neighbors take half each.** Two movers inside each other's clearance each corrected as if the other would do nothing. Together they overshot, saw a free way, and turned back: a dance with a period of two updates. In three such meetings they turned back 121 to 1,255 times. With half each they do not turn back at all, and pass in roughly half the time.

## Standing for no reason

**Why slide when already too close.** A mover lay flat against a wall between two neighbors, one of them 0.05 mm away. Any update that had to stop at an edge behind it came out as zero, so it stood for seconds. Sliding along the face frees it within 12 ms.

**Why take the side of the target there.** The side the plain escape would choose pointed into the wall.

**Why drive around at full speed.** Slow movers look where they want to go. Once the mover was just fast enough to look where it *was* going, the obstacle disappeared from view, and it crept along at that speed. Two movers head-on, 2 mm apart, needed 2.4 to 3.2 s, depending on the step. Now it is 1.63 s at every step.

**Why an obstacle behind the target does not count.** A mover had its next point 15 mm ahead and a parked one 62 mm ahead. It judged the way blocked, found every side closed, and backed off into the goal of a third. Both stood for 500 s.

## Walls and narrow corridors

**Why `steer` is told about walls.** Without them a mover chose a side that ran into one and stood there. Two movers in a corridor of 240 mm each turned to its own wall and stayed for 18 s. Giving walls as ordinary obstacles does not work: a mover may drive flush along a wall, and would then count as too close to it all the time.

**Why the one that can back off does.** In a crossing of narrow arms one mover backed off into the very arm the other was heading for. The other parked in its mouth, and the first was shut in for good, while the other could simply have reversed.

**Why the back-off is not cut at the edge.** Limited like the rest, it was only a brake. Both movers crept to a stop, dropped below the speed that counts as moving, and then both backed off.

## Goals too close together

**Why stand and not slide.** A mover whose goal lay just inside the clearance of a parked neighbor slid along that neighbor, away from its goal. Even its leftover speed did harm: it drifted for 11 s, until it was pushed into an arm that became a dead end.

**Why it may be told the goals of others.** Two movers, each on the edge of the other's goal, stood for 500 s. Told each other's goals, the smaller one steps aside, and both arrive within 2.3 s.

**Why it does not simply guess those goals.** A neighbor that stands is just as often parked *on* its goal. Stepping aside for that one only takes the mover away from its own.

**Why it finishes the step aside.** A step that ended as soon as the way seemed free ended halfway, and both stood again. It also has to go slowly enough to stop where the lane ends: at full speed it ran on into the next obstacle, and had to flee from that.

**Why a point along the way is different.** A mover stood for 5 s beside a parked one, because the next point of its route lay within that one's clearance. The rule for a final goal was correct, but this was not a final goal. Dropping the rule for all points is no solution: at the end of a trip it is needed.

## Neighbors that drive away

A mover wanted to go left, while its neighbor drove away to the right. The escape said: away from it, at full speed. That sent the mover across its own way, and a second neighbor pushed it after the first. i4sim has an emergency stop that cancels a move that comes too close, and this situation caused more than half of its stops in one run.

Hence the rule: do not flee from a neighbor that is leaving, and do not accelerate toward it. It holds only inside the clearance. Outside it, the nearest face says nothing about two movers that pass each other, and the rule made them turn back again.

## The same result in any order

In a crowd, reversing the list of neighbors changed the arrival time of the same mover from 5.80 to 6.89 s. The rules handle obstacles one by one, and in a quarter of the crowded test scenes that was enough to change the outcome. Now the escape sorts them by position first.

## An idea that did not work

An earlier attempt turned the wanted velocity onto the edge of the first obstacle and stopped there, without the escape. It ignored the second neighbor, and steered movers into the corner between the two, where they stood. It is gone. The bounded escape keeps the escape's answer, and checks each update against every obstacle.

The cases live on as tests in [convergence_tests.cpp](https://github.com/SMB-M87/Kinetra/blob/main/tests/convergence_tests.cpp).
