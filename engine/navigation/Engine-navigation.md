# Navigation: how a mover gets from here to there

How does a mover get from here to there without walking through walls or into others? That is really four questions: which way around the walls, how to keep to that way, how to dodge the others, and what to do when it gets stuck. The engine has an answer to each, and a game picks the ones it needs. None of it opens a window, so it works the same in a test as on the screen.

## Table of contents

- [One mover on its way](#one-mover-on-its-way)
- [Planning and following](#planning-and-following)
- [Seek and avoid steering](#seek-and-avoid-steering)
- [Reciprocal local avoidance](#reciprocal-local-avoidance)
- [Predictive passing](#predictive-passing)
- [Stall detection](#stall-detection)
- [Limits of avoidance](#limits-of-avoidance)
- [Application policies](#application-policies)
- [Moving the origin](#moving-the-origin)
- [Same input, same result](#same-input-same-result)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [Finding a route](Engine-navigation-planning) · [Following a route](Engine-navigation-following) · [Smoothing a route](Engine-navigation-smoothing) · [Weighted grid](Engine-navigation-grids) · [Steering to a target](Engine-navigation-steering) · [Bounded escape](Engine-navigation-escape) · [Why the escape has these rules](Engine-navigation-escape-faults) · [Priority and tangent steering](Engine-navigation-priority) · [Reciprocal avoidance](Engine-navigation-avoidance) · [Guaranteed avoidance](Engine-navigation-guarantee) · [Passing head-on](Engine-navigation-passing) · [Noticing a stuck mover](Engine-navigation-stalls) · [Who goes first](Engine-navigation-traffic) · [Crowds and flocks](Engine-navigation-crowds) · [Moving the origin and saving](Engine-navigation-state)

## One mover on its way

Click somewhere in a game, and a mover sets off. This is what happens in each step:

```mermaid
flowchart LR
    Goal["The game<br/>chooses a goal"] --> Plan["Plan: points<br/>around the walls"]
    Plan --> Follow["Follow: which point<br/>do I aim at now?"]
    Follow --> Steer["Steer: how hard<br/>do I push, and where?"]
    Others["The others<br/>nearby"] --> Steer
    Steer --> Move["The game<br/>moves the body"]
    Move --> Follow
    Move --> Stuck{"Stuck?"}
    Stuck -->|yes| Help["Who goes first?<br/>Or plan again"]
    Help --> Follow
```

*Takeaway:* planning looks far and happens now and then; steering looks a second ahead and happens in every step.

The two complement each other. A route knows the walls, but not that somebody is about to cross. Steering sees that one, but walks into every dead end. You nearly always need both.

## Planning and following

**Finding the way.** There are two planners. `Navigation` takes a photograph of round and square bodies anywhere in the world and [plans between them](Engine-navigation-planning). `WeightedGrid` is for worlds that are made of cells, such as a maze. There a cell can have a price, and you can [search for a place](Engine-navigation-grids) without knowing where it is. If walls cut such a world into [separate parts](Engine-navigation-grids-areas), you can rule out a goal without planning.

**Keeping to it.** A `RouteFollower` remembers [one trip](Engine-navigation-following): the goal, the points still ahead, and when to plan again. If the corners of a route look stiff, you can [smooth it](Engine-navigation-smoothing) in between, without telling the follower.

**Many with the same goal.** Then a route for each is a waste. [One field](Engine-navigation-crowds) tells everybody which way is down to the exit.

## Seek and avoid steering

Steering answers one question per step: which acceleration now? The engine has several ways, because dodging in an open field is something else than dodging in a corridor.

| Way of steering | Good for | Who uses it |
| --- | --- | --- |
| [Plain steering](Engine-navigation-steering) | A few movers, room to spare | Demo |
| [Bounded escape](Engine-navigation-escape) | Narrow places, parked bodies, walls | i4sim |
| [Priority steering](Engine-navigation-priority) | Boxes on a floor with straight walls | i4sim |
| [Reciprocal avoidance](Engine-navigation-avoidance) | Crowds in which everybody dodges | Demo, i4sim |
| [Guaranteed avoidance](Engine-navigation-guarantee) | When a touch is not allowed | Demo, i4sim |

Begin with plain steering. Go to reciprocal avoidance when movers dodge each other clumsily, and switch on the guarantee when they must never touch. That is one setting. The others are for special floors.

Birds that fly together and places in a formation are on the page about [crowds](Engine-navigation-crowds).

## Reciprocal local avoidance

In reciprocal avoidance each of two movers takes half of the dodge, as people do in a hallway. It works when everybody plays along, and it is the usual choice for a crowd. [Reciprocal avoidance](Engine-navigation-avoidance) explains it. [Guaranteed avoidance](Engine-navigation-guarantee) adds a rule: never drive so fast that you could not stop in time.

## Predictive passing

Two movers head-on in one lane do better with an agreement than with a dodge. The engine can plan [who passes on which side](Engine-navigation-passing), and guards the agreement until both are through.

## Stall detection

Sometimes it goes wrong anyway. The engine [notices when a mover is stuck](Engine-navigation-stalls), and names the cause: somebody parked, somebody head-on, a push from a neighbor, a dance back and forth. It can also measure how much time is lost to waiting in a whole run.

What to do about it is a choice of the game. There are three rules for [who goes first](Engine-navigation-traffic): right of way for the one that is stuck, a parked mover that drives aside, and a gate that lets movers through a junction one by one. Often a new route is enough.

## Limits of avoidance

Keep two things in mind before you build on this.

**Avoidance does not promise that movers never touch.** Only the [guaranteed mode](Engine-navigation-guarantee) does, and only under its conditions. The others do their best, and in a dense crowd that may not be enough.

**Nothing here promises that everybody arrives.** Movers that are kept apart can still stand still, all of them. Preventing deadlock and waiting forever is the game's work, with the tools above.

And everything here is for movers that can go in any direction at once. A vehicle that must drive a curve to turn needs its own steering.

## Application policies

The engine offers the mechanism and the game makes the rules. These always belong to the game:

- where a mover goes, and when it gives up;
- how often a route is planned again, and what counts as arrived;
- which walls and neighbors are passed to the engine;
- who has priority, and which place may be blocked.

This is also why so many settings have no default. A good value for a mover of 120 mm on a factory floor is nonsense for an archer in a maze.

## Moving the origin

A world without an end has to shift its origin now and then, because numbers far from zero become coarse. [Moving the origin and saving](Engine-navigation-state) tells which parts shift along, which forget what they knew, and what is kept in a saved game.

## Same input, same result

All of this gives the same result for the same input. The parts remember only what they must, and none is thread-safe on its own. The tests for each are listed with those of [Simulation](Engine-simulation-tests), the library that this belongs to.
