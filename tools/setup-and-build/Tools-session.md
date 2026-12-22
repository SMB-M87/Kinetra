# Preparing a cloud session for an agent

An agent works in a fresh computer in the cloud. The first minutes decide a lot: are the build packages there, and does the agent know which file to open? Two scripts take care of that before the agent does anything. A person on a cloud machine can use them too.

## Table of contents

- [Installing what the build needs](#installing-what-the-build-needs)
- [Why one installs and the other only looks](#why-one-installs-and-the-other-only-looks)
- [When a mirror is slow](#when-a-mirror-is-slow)
- [The map of the repository](#the-map-of-the-repository)

[Tools](Tools) · [Documentation index](Home)

## Installing what the build needs

The cloud image starts without SDL2 and without ccache, with an older clang-format than CI uses, and in Kinetra-Lab without the copy of Kinetra. [cloud_setup.sh](https://github.com/SMB-M87/Kinetra/blob/main/tools/cloud_setup.sh) brings such an Ubuntu machine to the point where it builds, tests and checks formatting as CI does. It has two modes: with `--cloud` it installs, without it only looks.

| Who calls it | Command | Does |
| --- | --- | --- |
| The setup script of a cloud environment, once per image | `bash tools/cloud_setup.sh --cloud nlohmann-json3-dev` | Installs |
| Kinetra, at every session start | `tools/cloud_setup.sh` | Looks |
| Kinetra-Lab, at every session start | Lab's own `tools/cloud_setup.sh`, which first loads `external/Kinetra` when it is missing | Looks |
| Codex Cloud, or another Ubuntu machine with a setup phase | `bash tools/cloud_setup.sh --cloud` | Installs |

`nlohmann-json3-dev` is a package only Lab needs. Naming it in the environment lets one environment serve both repositories. On Codex Cloud, put the folder that `uv tool dir --bin` prints first on `PATH` when Ubuntu's own clang-format would be found before it.

Installing means the [development packages](Work-development#dependencies-and-options) from Ubuntu, and clang-format from PyPI at the version CI pins. PyPI, because a cloud environment may reach it by default and may not reach LLVM's own package server. If something fails, it exits 1 and names its log.

## Why one installs and the other only looks

The result of a setup script is kept with the image, so its cost is paid once. The start of a session comes again and again, also when a session resumes. Looking takes about 0.1 seconds. Installing takes at least 8, and with a slow mirror many minutes.

So the hook at the session's start installs nothing. It prints one line that says what is there and what is missing, with the command that installs it, and always exits 0. That line lands in the agent's context, so the agent knows at once. The one thing it does set right is `PATH`: when the right clang-format is installed but Ubuntu's would be found first, the right one goes in front for this session. Outside a cloud session the script does nothing.

Sessions with several repositories load no hooks from a repository. They rely on the environment's setup script alone.

## When a mirror is slow

A server that hangs must not hold a session's start. Updating the package list gets two minutes and downloading gets five. The installation itself has no limit, because stopping Ubuntu's package manager halfway leaves it broken for the next run.

A failed update does not stop the script. The cloud image lists a source that is refused, and every package we need comes from Ubuntu's own archive, so the installation still runs and decides. When the package manager was left half finished earlier, the script first repairs it with `dpkg --configure -a`. If that fails too, it says so and leaves it there.

The set of packages is written in three places that must stay the same: this script, the [development guide](Work-development#dependencies-and-options) and CI. The clang-format version is in this script (`clang_format_version`) and in both CI workflows (`CLANG_FORMAT_VERSION`). `bash tools/tests/check_cloud_setup.sh` tests every case above with pretend package managers, and CI runs it with the other [tests of the tools](Tools-tests#tests-of-the-tools).

## The map of the repository

An agent that searches the whole repository for the right file reads thousands of lines, and pays for them on every call after that. So it starts from a map: `docs/agent-map.md`, one line per document, module README, header, tool and skill, saying what it is for. For a header the line holds its main names. The wiki's pages are on it as well, each with its first sentence.

[agent_map.py](https://github.com/SMB-M87/Kinetra/blob/main/tools/agent_map.py) writes the map, and invents nothing. A page's line is its first sentence, a tool's comes from its help text, a skill's from its `description`. That is one more reason to begin every page with a sentence that says what it is about.

```sh
python3 tools/agent_map.py                     # write docs/agent-map.md
python3 external/Kinetra/tools/agent_map.py    # in Kinetra-Lab, for Lab's own map
```

It lists only files that Git tracks, so `git add` a new file before you write the map again. Third-party code is left out.

Neither repository commits its map. A committed map would be out of date in every open pull request as soon as `main` moves, and two pull requests that touch a README would conflict on it. Instead it is written at the start of each session, so it always fits the checkout at hand. `--check` reports whether a map that is committed is out of date.
