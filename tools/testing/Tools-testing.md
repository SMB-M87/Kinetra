# Choosing what to test after a change

After a change you want to know two things: does the new part work, and did anything else break? Running every test for every change would answer both, and take far too long. So this project has cheap tests that run always, expensive ones that run when they matter, and a rule for which is when. This page explains that rule and the kinds of tests behind it.

## Table of contents

- [Test kinds](#test-kinds)
- [Verification levels](#verification-levels)
- [Choosing targeted tests](#choosing-targeted-tests)
- [Rules for tests](#rules-for-tests)
- [Continuous integration](#continuous-integration)
- [Reporting](#reporting)
- [Open points](#open-points)

[Project overview](Project-overview) · [Documentation index](Home) · [Agent rules](Work-agent-guide)

Subpages: [Writing a test](Tools-testing-writing) · [What CI checks](Tools-testing-ci) · [How CI's machines are set up](Tools-testing-runners)

## Test kinds

```mermaid
flowchart BT
    Unit["Contract tests<br/>headless, milliseconds, every build"]
    Scenario["Scenario tests<br/>seeded runs, golden summaries"] --> Unit
    Integration["Integration<br/>Lab against the engine checkout"] --> Scenario
    Graphics["Graphics tests<br/>real OpenGL context, opt-in"] --> Integration
    Manual["Smoke and playtest<br/>launcher, Demo, Dotio, i4sim"] --> Graphics
```

*Takeaway:* the bottom runs on every build and catches most mistakes. Each step up is slower and runs only when the change can affect it.

- **Contract tests** check one function or type: does it do what its [module page](Engine) promises, also with strange input? They are in `tests/*_tests.cpp`, and in Lab with each game.
- **Scenario tests** play a whole simulation from a fixed seed and look at the outcome: did everyone arrive, did nobody pass through a wall? Some compare with a stored summary, a *golden* one.
- **The consumer test** is a small separate project that uses Kinetra from outside. It fails when a public header or a build target stops working for others.
- **Graphics tests** open a real drawing context, and carry the label `graphics`. You switch them on with `KINETRA_TEST_GRAPHICS=ON`.
- **A playtest** is a person at a screen. Only that tells whether a game feels right and runs smoothly on a real graphics card.

## Verification levels

A change gets the lowest level that covers *every* file in it. One file that needs more lifts the whole change. Look at the difference with the branch your pull request goes to, and add what you have not committed yet. In a stack of pull requests, include what the steps below yours can affect. When each level applies is in the [agent guide](Work-agent-guide#verification-by-impact); this is what you run.

### Docs

```sh
python3 tools/check_docs.py                    # in Kinetra
python3 external/Kinetra/tools/check_docs.py   # in Kinetra-Lab
```

No build. It checks links, headings, issue forms and the size budget ([details](Tools-check-docs)).

### Targeted

Build and run only the tests of what you changed. The `dev` build folder is made once, with `cmake --preset dev`, and used again after that.

```sh
cmake --build --preset dev --target <test targets>
ctest --preset dev -R '<module regex>'
```

### Full

Full means the targeted tests of every area you changed, and then all of [CI](Tools-testing-ci). You do not run the whole suite yourself. CI does it on every push, with the same presets, so a full run on your machine is only for reproducing a failure there. Do run the targeted builds before you push, or CI becomes a slow compiler.

When you changed the runtime, the launcher or something drawn, the graphics tests of that area are a quick extra look:

```sh
cmake --preset graphics && cmake --build --preset graphics --target <targets>
ctest --preset graphics -L graphics -R '<regex>'
```

The change is *verified* when CI is green. Until then you report it as pushed. On a [train step](Work-workflow-lab#merge-trains) CI builds nothing, so there your local run is the evidence: write its commands and results in *Verification*. When it depends on feel, speed or a real graphics driver, the pull request asks the user for a playtest, which follows after the merge. Screenshots and captures are made only when the user [asks for them](Work-agent-guide#repository-documentation).

Lab has a few levels and commands of its own ([verification in Lab](https://github.com/SMB-M87/Kinetra-Lab/wiki/Work-agent-guide#verification-in-lab)).

## Choosing targeted tests

Which targets and which expression go with your file is in one table, [Verification by impact](Tools-verify-impact), and a test keeps it complete. Runtime and launcher behavior is always Full, but their tests without a window still give quick feedback in the `dev` build. The build target is named after the source file and the test name after its prefix, and these sometimes differ; the [test map](Tools-tests#test-map) shows both.

## Rules for tests

A test shows what the code does, not how; it gives the same result every time; and you have seen it fail before you trust it. [Writing a test](Tools-testing-writing) has the first example, the details of doctest and every rule with its reason.

## Continuous integration

Every pull request is built and tested on Linux, on Windows with two compilers, in a browser and together with Lab. [What CI checks](Tools-testing-ci) lists each job and what a red one means. [How CI's machines are set up](Tools-testing-runners) is for whoever repairs CI itself.

## Reporting

For each check, report the command, the result (passed, failed or not run), and the reason for anything not run. For a graphics run, also say what drew it: a desktop, Xvfb, or SDL offscreen with software Mesa. Software drawing proves nothing about desktop feel or speed.

## Open points

- Under WSL2 the graphics suite `kinetra_engine_graphics` failed at a check with a simulated mouse wheel. The cause was probably `sdl2-compat`, which the runtime now allows for, but nobody has run it there since. It needs a run of `cmake --workflow --preset graphics` under WSL2 by the user.
