# Comments of tools/cloud_setup.sh

Raw material, not published: the comments removed from `tools/cloud_setup.sh` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Prepares a cloud session on Ubuntu to build, test and format-check Kinetra as CI
````

Before: `set -uo pipefail`

## Line 3

````bash
# does: the Debian and Ubuntu packages of https://github.com/SMB-M87/Kinetra/wiki/Work-development#dependencies-and-options and
````

Before: `set -uo pipefail`

## Line 4

````bash
# CI's clang-format version. A cloud environment's setup script runs it with --cloud to
````

Before: `set -uo pipefail`

## Line 5

````bash
# install them once per container image; .claude/settings.json runs it as a SessionStart
````

Before: `set -uo pipefail`

## Line 6

````bash
# hook, and Kinetra-Lab's tools/cloud_setup.sh with Lab's own package, to check that they
````

Before: `set -uo pipefail`

## Line 7

````bash
# are there. See https://github.com/SMB-M87/Kinetra/wiki/Tools#cloud_setupsh.
````

Before: `set -uo pipefail`

## Line 8

````bash
#
````

Before: `set -uo pipefail`

## Line 9

````bash
# Usage: tools/cloud_setup.sh [--cloud] [extra apt package...]
````

Before: `set -uo pipefail`

## Line 10

````bash
#   With --cloud: installs only the missing tools and packages, and exits 1 on failure.
````

Before: `set -uo pipefail`

## Line 11

````bash
#   In a Claude Code cloud session (CLAUDE_CODE_REMOTE=true) without --cloud: installs
````

Before: `set -uo pipefail`

## Line 12

````bash
#   nothing, names what is missing with the command that installs it, and exits 0 so the
````

Before: `set -uo pipefail`

## Line 13

````bash
#   hook delivers the line. Elsewhere: does nothing. Prints one status line when active.
````

Before: `set -uo pipefail`

## Line 14

````bash
#   The output of apt and uv goes to the log it names.
````

Before: `set -uo pipefail`

## Line 25

````bash
# The Debian and Ubuntu package set of https://github.com/SMB-M87/Kinetra/wiki/Work-development, which CI's Ubuntu run installs
````

Before: `packages=(build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev`

## Line 26

````bash
# too (with git and ca-certificates, which a cloud session already has). Change all three
````

Before: `packages=(build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev`

## Line 27

````bash
# together.
````

Before: `packages=(build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev`

## Line 30

````bash
# Match CLANG_FORMAT_VERSION in both CI workflows. CI and cloud sessions install the same
````

Before: `clang_format_version=23.1.5`

## Line 31

````bash
# PyPI release so formatting is consistent across environments.
````

Before: `clang_format_version=23.1.5`

## Line 56

````bash
# dpkg left halfway, by the hook's limit or a VM reclaimed during an install, would make
````

Before: `configured=true`

## Line 57

````bash
# every later install fail until it is configured. When configuring fails too, apt cannot
````

Before: `configured=true`

## Line 58

````bash
# install either, so the line names dpkg rather than apt.
````

Before: `configured=true`

## Line 68

````bash
# A failed index update stops nothing, and that is wanted here: the cloud image also
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 69

````bash
# lists sources outside Ubuntu's archive (download.docker.com), while every package
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 70

````bash
# this script installs is in the archive. apt-get update exits 0 when an index does
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 71

````bash
# not download, and 100 when a source is refused (an expired or missing key); either
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 72

````bash
# way the other indexes are current, so the install still runs and decides, and the
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 73

````bash
# update's failure goes into the line. CI's Ubuntu step can fail on it instead
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 74

````bash
# (APT::Update::Error-Mode=any), because its container lists only Ubuntu's sources and
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 75

````bash
# falls back to the image's.
````

Before: `update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"`

## Line 85

````bash
# Only the downloads get a time limit: a stalled mirror would otherwise hold the
````

Before: `if timeout -k 10 300 "${as_root[@]}" apt-get install -y -q --no-install-recommends \`

## Line 86

````bash
# session's start until the hook's own limit, while stopping dpkg halfway would break
````

Before: `if timeout -k 10 300 "${as_root[@]}" apt-get install -y -q --no-install-recommends \`

## Line 87

````bash
# the next run.
````

Before: `if timeout -k 10 300 "${as_root[@]}" apt-get install -y -q --no-install-recommends \`

## Line 102

````bash
# Sets $found to the version line of the clang-format at $1, or of the one PATH finds.
````

Before: `version_of() {`

## Line 118

````bash
# A resumed session may have the pinned version in uv's directory while the hook's PATH
````

Before: `version_of "$bin/clang-format"`

## Line 119

````bash
# finds Ubuntu's first; install only when uv's own copy is missing or another version.
````

Before: `version_of "$bin/clang-format"`

## Line 136

````bash
# Ubuntu's clang-format in /usr/bin must not win over the pinned one.
````

Before: `if [[ "$found" != *"$wanted"* && -n "${CLAUDE_ENV_FILE:-}" ]]; then`

## Line 152

````bash
# Joins the arguments with "; ".
````

Before: `join() {`

## Line 161

````bash
# The hook installs nothing, so it writes no log to point at.
````

Before: `log_note=""`
