# Comments of tools/bench/compare_with_main.sh

Raw material, not published: the comments removed from `tools/bench/compare_with_main.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Compares this checkout with origin/main on an experiment: builds kinetra_bench from both in
````

Before: `set -euo pipefail`

## Line 3

````bash
# Release, runs the experiment with each, and pairs the two outputs with `kinetra_bench compare`,
````

Before: `set -euo pipefail`

## Line 4

````bash
# each variant of main's output against the same variant of this checkout's. Prints report.md and
````

Before: `set -euo pipefail`

## Line 5

````bash
# exits with compare's status: 0 every variant better or equivalent, 1 one worse, 3 one
````

Before: `set -euo pipefail`

## Line 6

````bash
# inconclusive, 2 invalid input or a failed build or run.
````

Before: `set -euo pipefail`

## Line 7

````bash
#
````

Before: `set -euo pipefail`

## Line 8

````bash
# Usage: tools/bench/compare_with_main.sh EXPERIMENT [--base REF] [--output DIR] [-- RUN OPTIONS]
````

Before: `set -euo pipefail`

## Line 9

````bash
#
````

Before: `set -euo pipefail`

## Line 10

````bash
#   --base REF    the build to compare with, instead of origin/main (fetched first); any commit
````

Before: `set -euo pipefail`

## Line 11

````bash
#                 or branch, also HEAD for an A/A comparison of this commit with itself
````

Before: `set -euo pipefail`

## Line 12

````bash
#   --output DIR  where the outputs go, instead of build-compare/<experiment>: DIR/baseline,
````

Before: `set -euo pipefail`

## Line 13

````bash
#                 DIR/candidate, and comparison.csv and report.md in DIR
````

Before: `set -euo pipefail`

## Line 14

````bash
#   RUN OPTIONS   passed to both runs, such as --jobs 1 or --scenario 3840x2400
````

Before: `set -euo pipefail`

## Line 15

````bash
#
````

Before: `set -euo pipefail`

## Line 16

````bash
# The base is checked out as a Git worktree in build-compare/base and built there with the
````

Before: `set -euo pipefail`

## Line 17

````bash
# release preset; later calls reuse it. This checkout is built with the release preset too, so
````

Before: `set -euo pipefail`

## Line 18

````bash
# the candidate includes uncommitted changes. Both builds run this checkout's experiment file, so
````

Before: `set -euo pipefail`

## Line 19

````bash
# both outputs ran the same experiment. The base must have `compare`'s run.json: a commit from
````

Before: `set -euo pipefail`

## Line 20

````bash
# before the comparison cannot be the base.
````

Before: `set -euo pipefail`

## Line 79

````bash
# A run exits with 1 or 3 when the experiment has a baseline and a variant is worse or
````

Before: `run() {`

## Line 80

````bash
# inconclusive against it; only 2 is a failure here.
````

Before: `run() {`
