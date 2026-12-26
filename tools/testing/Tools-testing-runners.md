# How CI's machines are set up

When CI is slow or red for no reason in the code, the cause is usually in the machine: a package server that hangs, a missing graphics driver, a cache that is not there. This page is for whoever repairs or changes that part. To know what CI *checks*, read [what CI checks](Tools-testing-ci).

## Table of contents

- [Linux](#linux)
- [Windows](#windows)
- [The web and Lab](#the-web-and-lab)
- [Caches](#caches)
- [Runs that cancel each other](#runs-that-cancel-each-other)
- [Time limits](#time-limits)

[Testing and verification](Tools-testing) · [Documentation index](Home)

## Linux

The job runs in an Ubuntu 24.04 LTS container and installs the [development packages](Work-development#dependencies-and-options), plus Git, two packages for Python, and Mosquitto with its tools for the [network tests](Engine-network#changing-and-testing-the-library). A run takes about two minutes.

The packages come from Ubuntu's mirror inside Azure, where GitHub's machines are. The public server was once so slow that a run was still downloading after an hour. The mirror gets 90 seconds to deliver the lists and the packages; then the step falls back to the sources of the image. So a mirror that hangs costs two minutes and not the run. If one of the lists fails to download the step does not go on with half of them.

clang-format comes from PyPI at a fixed version, `CLANG_FORMAT_VERSION`. The same version stands in Lab's workflow and in the [cloud setup](Tools-session). Change them together, or the machines will disagree about what formatted means.

## Windows

The job uses MSYS2, which brings Linux-like tools to Windows. It runs two environments: UCRT64 with GCC and its library, and CLANG64 with Clang and its library. Each installs CMake, Ninja, ccache, SDL2 and Mesa, and prints the versions it got. MSYS2's SDL2 is really `sdl2-compat`, which runs SDL2 programs on SDL3.

GitHub's Windows machines have no graphics driver for OpenGL 3.3. So the job copies Mesa's `opengl32.dll`, a software version, next to the test programs, where Windows looks before it looks in its own folders. The preset `windows-native` then selects the same software renderer that Linux uses (`GALLIUM_DRIVER=llvmpipe`). SDL opens real windows on the machine's desktop. On your own Windows machine the same presets use your graphics card.

On Linux the `ci` preset sets `SDL_VIDEODRIVER=offscreen` and `LIBGL_ALWAYS_SOFTWARE=1`, which does the same without windows.

**Four tests run at a time** in CI's presets for Linux and Windows, because the machines have four cores (`jobs` in the test presets). The tests that open the runtime's window are the exception on Windows: they read which window has the keyboard, and windows on one desktop take it from each other. So those [run alone](Tools-cmake).

ccache on Windows is a Windows program, so its paths are written the Windows way, with forward slashes.

## The web and Lab

**The `web` job** uses one fixed version of Emscripten (`EMSDK_VERSION`), because another version produces other code and another download size. It keeps the installed toolkit in a cache per version, also when a later step fails. The size of the download is in the job's summary.

**The `lab` job** installs what the `linux` job installs plus what Lab adds. When Lab starts to need another package, add it here; the error while configuring names it. [A script](Tools-lab#which-lab-to-build-against) picks which commit of Lab to build. Without a cache the build takes about three and a half minutes. Both repositories are public, so the workflow's own token can read Lab, also for a pull request from a fork.

## Caches

Every job compiles through ccache, which remembers what it compiled before. A pull request reads the newest cache of `main` but never writes one. Only the run on `main` after a merge does.

*Why:* GitHub shows a cache made by a pull request to that pull request only. And all caches together may take 10 GB, so those of pull requests would push out the one that everybody uses.

## Runs that cancel each other

When you push again, the run of your previous push is cancelled, since nobody needs its answer. On `main` that must not happen: every merge deserves its own result. The same holds for the branch of a [merge train](Work-workflow-lab#merge-trains), where each step gets its own result. So each run after a push to one of these branches has a group of its own. One shared group would not be enough, even without cancelling, because GitHub keeps only one run waiting and a third merge would replace the second. The test `test_ci_concurrency.py` guards this.

The job `checks` runs even when a run was cancelled, and then fails. It has to: GitHub counts a required job that was skipped as passed.

## Time limits

Every job, and every step that installs something, has a limit well above its usual time. A download that hangs or a test that never ends fails within minutes, and you can run the job again.

One step has no limit of its own: the installation of the packages after they were downloaded. Stopping it halfway could leave the package manager broken.
