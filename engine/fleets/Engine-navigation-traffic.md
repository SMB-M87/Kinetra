# Deciding which mover goes first

Steering keeps movers from bumping into each other, but it cannot decide a dispute. Two movers want the same place, or one is parked where the other must pass, or five want to cross the same junction. Somebody has to go first. The engine has a rule for each of these three cases.

## Table of contents

- [Three remedies](#three-remedies)
- [Right of way](#right-of-way)
- [Making way](#making-way)
- [Traffic gate](#traffic-gate)
- [What they share](#what-they-share)

[Navigation and steering](Engine-navigation) · [Documentation index](Home)

## Three remedies

| Rule | The problem | What it does |
| --- | --- | --- |
| Right of way | A neighbor keeps me from my goal | For a while, others treat me as a fixed body |
| Making way | A parked neighbor stands in my path | It drives aside, lets me pass, and comes back |
| Traffic gate | Many want through one narrow spot | One at a time, in the order they came |

The first two wait until the [stall detector](Engine-navigation-stalls) says a mover is stuck. The gate prevents trouble beforehand. None of them moves a body: they decide, and the game steers.

i4sim uses all three. A sensible order is to begin with [good avoidance](Engine-navigation-avoidance) and add a rule only when movers really get stuck.

## Right of way

A mover near its goal is pushed away by a neighbor whose route runs through that spot. Both are polite, so both dodge, and the one that belongs there never arrives. `RightOfWay` ends that. The stuck mover gets priority for a number of steps, the *window*.

What priority means is up to the game. i4sim shows the holder to the others as a fixed body. They then do all the dodging themselves. The holder still avoids them, so it does not become reckless.

Who gets it?

- A mover that is stuck *and* is being pushed back, or stands head-on against another.
- Of two that stand head-on, the first that has been stuck long enough. After its window it is the other's turn.
- Never both. While I hold the right of way against you, you cannot get one.

It ends when the window has passed, when the mover gets another goal, or when it is no longer watched, for instance because it arrived. A mover that is still being pushed then gets a new window at once.

**Head-on needs one thing more.** A neighbor that meets a "fixed body" nose to nose simply stops. `clearing_direction()` tells it where to go: sideways out of the lane, and an equal amount back. Back as well, since a step straight to the side more often ends against a third mover or a wall.

The window has no default. For i4sim it was measured: 480 ticks worked better than shorter windows. Ending it as soon as the mover made progress was even worse than having no rule at all.

## Making way

A mover is parked in a corridor, and another must get through. Dodging does not help. `MakeWay` asks the parked one to move for a moment.

```mermaid
flowchart TD
    Stuck["Mover is stuck<br/>behind a parked one"] --> Around{"Another route?"}
    Around -->|yes| Take["Take that"]
    Around -->|no| Refuge{"Can the parked one move,<br/>and does that help?"}
    Refuge -->|no| Retry["Try again later,<br/>a limited number of times"]
    Refuge -->|yes| Aside["It drives to the<br/>nearest refuge"]
    Aside --> Pass["The other passes"]
    Pass --> Home["It drives home"]
```

*Takeaway:* asking somebody to move is the second choice; a detour bothers nobody.

A refuge counts only if the parked mover can drive there and the other then really has a route. Of those the nearest wins.

The one who made way must get home again. So there is a deadline, `timeout_steps`: if the other still has not passed, the claim on the home place lapses. Without it one request that came to nothing would keep that place reserved forever. If its way is blocked it brakes, keeps its goal, and the engine keeps looking for a way home.

Each request ends with one outcome: `cleared`, `cancelled` (somebody got another goal or was held), `timed_out` or `obstructed`. This may come earlier than the actual return home.

The game does the real work here, by implementing `MakeWayWorld`. It tells where the movers are, which refuges exist and which routes are free, and it carries out the orders to drive, brake and return. Only the game knows who may be asked to move. Three rules for that implementation:

- Answer from the present situation. An order given earlier in the same step can matter to the next question.
- `assign` must take effect before it returns.
- Never call `MakeWay` from inside one of its own questions.

`retry_steps` and `max_searches` limit how often it searches in vain for one stall. Switch the rule off, and running trips still finish.

## Traffic gate

A junction where two movers do not fit needs a doorkeeper. `TrafficGate` guards one such place. In each step you tell it who wants to enter and who is inside. It answers who may go.

- **First come, first served.** Of those that ask in the same step, the lowest id goes first.
- **Permission stays.** Whoever may go keeps that until it is through or stops asking. There is no timer, because a mover that is already approaching may not be able to stop.
- **Whoever is inside counts first.** Nobody else enters while somebody is there, even if that one never asked.
- **Two inside is a conflict.** The gate then lets nobody in and reports `occupied_conflict`. Let those inside leave.

Sometimes a mover may not go yet, for example because the exit is full. Pass its id in `ineligible`. It keeps its place in the queue, and the next one may pass it. A permission that was already given stays valid. Until that mover is through, the game must keep the space behind the gate free for it.

The gate knows ids and nothing else: no places, no distances. The game decides where a zone begins, where it is safe to stop, and what happens if a mover breaks down inside. Withdraw a request only when the mover can still stop before the zone. Several gates in a row can also deadlock together, and the gate does not see that. [Decision 0012](https://github.com/SMB-M87/Kinetra/wiki/2026-11-18-decision-0012-traffic-admission) discusses these limits.

## What they share

All three give the same result for the same input, and none is thread-safe. Movers are known by their place in the list (the gate uses ids). If you renumber them, call `clear()`. The first two check their settings before they change anything.

The code: [right_of_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/right_of_way.h), [make_way.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/make_way.h) and [traffic.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/traffic.h). [Decision 0018](https://github.com/SMB-M87/Kinetra/wiki/2026-11-27-decision-0018-stall-remedies-in-the-engine) tells why these rules are in the engine. The measurements are in two designs: [stall remedies](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-27-stall-remedies-in-the-engine) and [head-on standstills](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-11-29-i4sim-head-on-standstills).
