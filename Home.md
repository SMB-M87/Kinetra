# Kinetra documentation

Kinetra is a small game engine in C++, mainly for 2D. It moves bodies, also [a board on wheels in 3D](Engine-math-physics-rolling-body), finds their way around obstacles, and can open a window to draw them in: flat from above (2D), [at an angle (2.5D) or in perspective (3D)](Engine-ui-camera-views). The games themselves are in a second repository, Kinetra-Lab, and this wiki explains the engine and how it is made.

## Table of contents

- [Map](#map)
- [Your way in](#your-way-in)
- [Engine](#engine)
- [Way of working](#way-of-working)
- [Tools and tests](#tools-and-tests)
- [Planned work](#planned-work)
- [Applications](#applications)
- [Decisions](#decisions)

[Project overview](Project-overview)

## Map

```mermaid
flowchart LR
    Home --> Engine["Engine: how it works,<br/>part by part"]
    Home --> Work["Way of working:<br/>from idea to release"]
    Home --> Tools["Tools and tests:<br/>how it is checked"]
    Engine -->|built and checked with| Tools
    Work -->|runs| Tools
```

*Takeaway:* three themes, each with a section in the sidebar.

## Your way in

1. **See it.** The games run in your browser: [Kinetra-Lab](https://smb-m87.github.io/Kinetra-Lab/).
2. **Understand it.** The [architecture](Engine-architecture) shows the parts and follows one frame.
3. **Build it.** One command builds and tests everything: [development](Work-development#one-build-and-test-run).
4. **Change it.** [Your first change](Work#your-first-change) goes from an issue to a pull request.

## Engine

What the engine can do and how: simulation, physics, navigation, the window, the menu. [Engine](Engine) introduces the parts and says which page to open, the one of a part when you change it or the guide of a mechanism when you use it.

## Way of working

One person and a changing number of AI agents build this. [Way of working](Work) has a reading order: who does what, how an idea becomes a merged change, what must be green first, and how a version is released. Agents start at the [agent guide](Work-agent-guide) and the [skills](Skills). Found a vulnerability? Read the [security policy](SECURITY).

## Tools and tests

[Testing](Tools-testing) helps you choose what to test and run. [The core test suites](Tools-tests) is the map of the tests. [Tools](Tools) explains the scripts that check, generate, publish and merge. When a run goes wrong, [finding out what a run did](Work-workbench) helps.

## Planned work

The [issues](https://github.com/SMB-M87/Kinetra/issues) hold everything that is still to be done: `now` is in progress, `next` can be picked up, `later` and `idea` wait. The [roadmap](https://github.com/users/SMB-M87/projects/8) shows them by version.

## Applications

The games, the program that starts them and their tests have [a wiki of their own](https://github.com/SMB-M87/Kinetra-Lab/wiki/Home).

## Decisions

A rule that holds today is on these pages. Why it was chosen is in the pull request that chose it, which becomes a [design document](https://github.com/SMB-M87/Kinetra/wiki/Design-documents) in this wiki after the merge.
