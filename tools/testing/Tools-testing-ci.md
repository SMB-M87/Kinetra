# What CI checks on a pull request

Your machine is one machine. A change can work there and fail with another compiler, on Windows or in a browser. So every pull request is built and tested again on fresh computers at GitHub, *continuous integration* or CI. This page lists what is checked and what a red result means.

## Table of contents

- [Five jobs and one answer](#five-jobs-and-one-answer)
- [Changes that need no build](#changes-that-need-no-build)
- [Linux: the reference](#linux-the-reference)
- [Windows, the web and Lab](#windows-the-web-and-lab)
- [What each step fails on](#what-each-step-fails-on)
- [After a failure](#after-a-failure)

[Testing and verification](Tools-testing) · [Documentation index](Home)

## Five jobs and one answer

```mermaid
flowchart LR
    Ev["pull request into main or a stack,<br/>push to main or integration/*"] --> Ch{"only Markdown,<br/>docs/ or .agents/?"}
    Ch -->|yes| D["changes: comments<br/>and documentation"]
    Ch -->|"no, or in doubt"| Builds["linux, windows twice,<br/>web, lab"]
    D --> K["checks"]
    Builds --> K
    T["pull request into<br/>integration/*"] --> L["changes: comments<br/>and documentation"]
    L --> KT["checks (train step)"]
```

*Takeaway:* a change to the documentation or a step of a merge train costs one short job, nearly everything else runs every build, and `checks` is green only when the path that was taken succeeded.

The workflow is [ci.yml](https://github.com/SMB-M87/Kinetra/blob/main/.github/workflows/ci.yml). GitHub requires one name before it lets a pull request merge into `main`: `CI / checks`. Keep the workflow's name `CI` and the job's name `checks`, or that rule waits for something that never comes. Why there is one required check instead of six is on [the gate](Work-gate#why-one-required-check).

`main` runs the same jobs again after each merge, and so does the branch of a merge train, where the last job is called `checks (train)`.

## Changes that need no build

The first job, `changes`, looks at which files a pull request touches. If they are all Markdown, or under `docs/` or `.agents/`, it runs the documentation check itself and the builds are skipped. The [table of targeted tests](Tools-verify-impact) is the exception, because a test reads it.

A mistake here would let code through without tests, so every doubt means "build":

- A file that is moved or renamed counts under its old name too. Renaming a source to `.md` does not hide it.
- The job uses the filter from your own branch, so it first tries that filter on a list of files that must be built. A broken filter cannot skip anything.
- Only a clear "nothing to build" skips. A missing starting point or a crash means a full run.

The check that the code holds no comments runs in this job every time, and so does a check of the workflows when they changed.

A pull request into a branch `integration/*` skips the builds whatever it changes, because they run on that branch right after the merge. It gets the same light checks, and its gate is called `checks (train step)`. The train's own pull request into `main` can skip them too: then the job `train` waits for the branch's run and passes on its result ([merge trains](Work-workflow-lab#merge-trains)). The merge tool reads the names of all three gates, so change them together.

## Linux: the reference

The `linux` job runs in Ubuntu 24.04 LTS with the compiler, CMake and SDL2 that come with it. If Linux compilers disagree about a warning, this one is right. It also runs everything that does not depend on the system: formatting, documentation, generated files, the tests of the tools.

It then builds Kinetra several times: without a window library at all, in full with every warning as an error, and with the smaller OpenGL that browsers and phones use. The graphics tests draw on a software version of OpenGL. That proves that the right things are drawn. It does not prove that it is fast or feels right on a real screen.

## Windows, the web and Lab

- **`windows` runs twice,** with GCC and with Clang, each with its own standard library. If one fails the other still finishes, since it may show another fault.
- **`web` compiles to WebAssembly,** runs the tests that need no window under Node, and opens the result in a browser with the [smoke test](Tools-web-smoke).
- **`lab` builds Kinetra-Lab against your change and runs its quick tests.** It catches a function you renamed and Lab still uses, and a game that builds but *behaves* differently. Lab's long tests are left out, so what only they see shows when Lab moves to the new Kinetra ([the Lab check](Work-workflow-lab#the-lab-check)).

How these machines are set up is on [a page of its own](Tools-testing-runners).

## What each step fails on

The general steps:

| Step | Job | Fails when |
| --- | --- | --- |
| actionlint | `changes` | A workflow has a syntax, expression or type error |
| `check_comments.py` | `changes` | The code holds a comment |
| `check_docs.py` | `linux`, or `changes` | A link, an issue form or the size budget is wrong ([details](Tools-check-docs)) |
| `clang-format --dry-run --Werror` | `linux` | A file is not formatted |
| `check_test_input.py` | `linux` | A test makes its own `Input` |
| unittest in `tools/tests` | `linux` | A test of the Python tools fails |
| `make_icon.py`, `make_font.py`, `make_cards.py` with `--check` | `linux` | A generated file does not match its source |

The builds, each started with `cmake --workflow --preset <name>`:

| Preset | Job | Proves |
| --- | --- | --- |
| `headless` | `linux` | The simulation needs neither SDL2 nor OpenGL |
| `ci` | `linux` | No warnings, and every test passes, graphics included |
| `gles3` | `linux` | The graphics tests pass on OpenGL ES 3.0, which browsers and Android use |
| `windows-headless`, `windows-native` | `windows` | The same as `headless` and `ci`, on Windows |
| `web` | `web` | The tests without a window give the same results as WebAssembly, except those labelled `soak` or `slow` |

Three more things run beside the presets. The [external consumer](Tools-tests#external-consumer), on Linux and Windows, proves that a project outside this repository can use Kinetra. And on Windows one graphics test runs *without* the software OpenGL and has to fail. If it passed, the other graphics tests might not have used it either. On Linux the [suite against a real Mosquitto](Engine-network#changing-and-testing-the-library) runs once more, and there it fails when Mosquitto is missing instead of being skipped.

## After a failure

A failed test writes down what it knows: its seed, the last lines of its log, the state it was in. The `linux` and `windows` jobs keep that folder, so you can read why it failed without running it again ([evidence of a failed test](Work-workbench#evidence-of-a-failed-test)).

If the failure came from a slow server or a machine that hung, run the failed job again. Every job has a time limit, so a hang turns red by itself.

Lab's CI has more, such as clang-tidy, and on `main` sanitizers, fuzzing, coverage and slow tests ([Lab's CI](https://github.com/SMB-M87/Kinetra-Lab/wiki/Tools-ci)). The other workflows are on [the automation](Work-automation).
