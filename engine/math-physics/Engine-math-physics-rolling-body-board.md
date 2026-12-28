# How the board of a rolling body meets the ground

A board that comes down across the lip of a ramp has one axle on either side of it. If only its wheels collided, the lip would pass between the axles, and the board would hang in the concrete with a wheel on each side of the wall. So the underside of the board collides as well. This page tells what shape collides, how it is stopped at any speed, how the body behaves while it lies on its board, and what still passes through.

## Table of contents

- [Two bars above the wheels](#two-bars-above-the-wheels)
- [Stopping a bar at any speed](#stopping-a-bar-at-any-speed)
- [Lying and sliding on the board](#lying-and-sliding-on-the-board)
- [Balance on the board](#balance-on-the-board)
- [Reading the board's contact](#reading-the-boards-contact)
- [Invariants and contracts](#invariants-and-contracts)
- [Limits](#limits)

[A body on four wheels](Engine-math-physics-rolling-body) · [Helping it keep its balance](Engine-math-physics-rolling-body-help) · [Math and physics](Engine-math-physics) · [Documentation index](Home)

## Two bars above the wheels

The underside is not one plate. It is two rounded bars, one along each side, from the front axle to the rear one, each straight above the wheels of its side. One bar under the middle would leave the sides of the board in the concrete on a slanted lip, and it would land on the very rail a board is meant to slide along. With two bars a rail passes between them.

The bars lie above the axle line, not on it. The wheels roll over edges all the time, and a board at the height of the axles would scrape every one of them. `RollingSettings::board_height` is the height of the underside above the axle line: 0.052 meters by default, which leaves 2.5 centimeters between the top of a wheel and its bar. Set it to where your program draws the underside. It must be above zero.

## Stopping a bar at any speed

A bar is thin, and so is a rail or the top of a wall. At 12 meters per second and 60 steps a second a body moves 20 centimeters in a step, far more than either is thick. Looking only at where the bar ends up would let it jump over.

So the body looks along the way. It follows each bar from the start of the step to the end and looks every quarter of a wheel radius of travel. A bar is rounded by 0.3 of a wheel radius and may come 0.15 of a radius into a solid, so nothing, however thin, fits between two looks. Where a bar would first come in deeper than that, the step is cut short there, and a contact holds the bar for the rest of it. The wheels are stopped the same way; the shorter of the two cuts counts.

A solid a bar already touches at the start of the step is left out of this search: the contact holds it there.

**A bar that is inside a solid** is pushed out across the bar, over the edge between where it enters the solid and where it leaves, or straight out of the face of a wall. The nearest face is not used, since on a thin lip or wall that face is the side, and the board would be pushed along the wall instead of onto it.

**The cost stays small.** A solid is asked for its distance only when a bar can be near it, so a body that rides on plain ground pays almost nothing for its board.

## Lying and sliding on the board

A bar that lies flat on something touches at both ends of the part that lies. With one point in the middle, a body across a wall would rock on it and never come to rest. With two it lies still, with its whole weight on the board.

A board on an edge slides as trucks do on a rail. The friction is `slide_grip`, along the way the contact point slides, so there is no setting of its own. This needs no `slide` control: that control is for the [slide of an axle along an edge](Engine-math-physics-rolling-body#in-the-air-and-along-an-edge). While an axle slides that way, the bars do not collide at all, so a slide on a rail is what it was.

## Balance on the board

A body that rests on its board has no wheel down, and without help it would tip sideways off a ledge. `balance_help` therefore also acts here: with no axle held and the board on a surface that is less than 60 degrees from the body's own up, it keeps the body upright sideways and follows `lean`, within the same limit in newton meters. The other two kinds of [help](Engine-math-physics-rolling-body-help) do not act on the board: `landing_help` waits until the body touches nothing.

## Reading the board's contact

`state().board_contact` is empty, or a `RollingContact` when the underside lay on something during the step. It names one solid: the first in the scene's order when the board touches several. The point and the normal are the mean of where the bars touch that solid, and `load` is the whole push on the board, in newtons.

```cpp
const kinetra::RollingState &now = board.state();
const bool on_board = now.board_contact.has_value() && now.wheels_touching() == 0;
const bool in_air = now.wheels_touching() == 0 && !now.sliding() && !now.board_contact && !now.weight_contact;
```

A body on its wheels on plain ground, or over the crest of a bank, reports no board contact.

## Invariants and contracts

- The board never passes a wall or a rail between its axles, whatever the speed, the heading or the length of the step.
- `board_contact` is part of the stored state and of its `fingerprint`. `restored` refuses a board contact that is not finite or whose load is below zero.
- A state may start with its board in a solid. The first step moves the body out the way a body on its wheels leaves, by meters if it must, and takes the height gained from its speed.
- The board adds no energy: a ride in a pipe gains no height from it.

## Limits

- Only the part between the axles collides. The nose, the tail and the trucks pass through things.
- A thin wall that runs along the board, between the left and the right wheels and between the two bars, still passes.
- A solid thinner than the 2.5 centimeters between a wheel and its bar can get between the two. The body then stands still while it reports speed. In a test this happened in 2 of 3000 drops onto a plate of 0.6 centimeters.
- A body still hangs up on a lip as often as it would without a board. It lies on the lip instead of in it.
- The board makes a step 7 to 8% longer, in the mean and in the median. That was measured in a native release build, over the steps that eight riders rehearse in the reference park of Skatepark in Kinetra-Lab, each step taken once with the board and once without.
