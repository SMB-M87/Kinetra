# Dividing work in a fleet and finding deadlocks

With one vehicle the only question is how to get there. With twenty, two new ones appear: who takes which job, and what if four of them wait for each other in a circle? This page describes one function for each. Both know nothing about vehicles; they work on plain numbers.

## Table of contents

- [Who takes which job](#who-takes-which-job)
- [Who waits for whom](#who-waits-for-whom)
- [What both have in common](#what-both-have-in-common)

[Simulation](Engine-simulation) · [Documentation index](Home)

## Who takes which job

Give every vehicle its nearest job and you can end up with a bad result. Say vehicle A is 1 meter from job X and 2 from job Y, and vehicle B is 2 meters from X and 9 from Y. If A takes its nearest job, X, then B has to drive 9 and together they drive 10. If A takes Y instead, they drive 2 + 2 = 4.

`min_cost_assignment(rows, columns, costs)` in [assignment.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/assignment.h) finds the division with the lowest total. You give it a table with one row per vehicle, one column per job, and in each cell what that pair would cost. The unit is up to you: meters, seconds, anything. The method is the *Hungarian algorithm*.

- **There may be more jobs than vehicles, or the other way around.** Who is left over gets `Assignment::none`.
- **Some pairs may be impossible**, for example because no route exists. Put `excluded_pair` in that cell. Do not use a very large number instead: added to real costs it can swallow them by rounding, or still be chosen.
- **As many pairs as possible come first**, and the lowest cost second. So nobody is left idle just because the work is far away.

When several divisions are equally good, you always get the same one, but which one is not promised. With costs that add up exactly, such as whole numbers, the answer is exactly the best. Otherwise the total can be off by the rounding of the sums.

A table whose size does not match, and a cost that is NaN or negative infinity, throw `std::invalid_argument`. The [planning design](https://github.com/SMB-M87/Kinetra-Lab/wiki/2026-12-04-optimization-planning-assignment#work-and-parking-as-assignments) tells how jobs and parking places become such a table.

## Who waits for whom

Four vehicles arrive at a crossing at once. Each waits for the one to its right. Nobody does anything wrong, and nobody will ever move again. That is a *deadlock*.

```mermaid
flowchart LR
    A["A"] -->|waits for| B["B"]
    B -->|waits for| C["C"]
    C -->|waits for| D["D"]
    D -->|waits for| A
    E["E"] -->|waits for| A
```

*Takeaway:* A, B, C and D are stuck. E is only waiting; it is free again as soon as they are.

You cannot see this from the vehicles themselves, because each looks like one that is patiently waiting. You see it in the arrows: they form a circle. `WaitForGraph` in [graph.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/simulation/graph.h) collects the arrows. In every tick you call `reset`, tell it who waits for whom with `add_wait`, and ask for the `cycles()`. Each group it returns is a deadlock, found in the very tick in which the circle closes.

**It only finds; it does not solve.** When something counts as waiting is your rule, and so is what happens next. Let one of the group plan another route or back up, and the circle is gone in the next tick's arrows.

Underneath lies `strongly_connected_components`, which finds the groups in any graph with one-way arrows in which everyone can reach everyone. It handles a chain of a million without running out of stack, because it does not call itself. The groups are numbered so that an arrow between two groups always points to the lower number.

An arrow to or from someone who does not exist throws `std::invalid_argument`, and so does an agent that waits for itself.

## What both have in common

The result depends only on what you put in, not on the order in which you found it out. Adding the same waits in another order, or twice, gives the same groups in the same order: members ascending, groups by their lowest member. The assignment uses only adding, subtracting and comparing, so it is the same on every platform. That matters because a simulation that cannot be [repeated exactly](Engine-simulation-determinism) cannot be debugged either.

For planning *around* each other, before anyone has to wait, see [planning in space and time](Engine-simulation-reservations). For two agents that meet in a corridor, see [passing](Engine-navigation#predictive-passing).
