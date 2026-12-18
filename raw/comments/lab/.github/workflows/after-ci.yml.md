# Comments of .github/workflows/after-ci.yml

Raw material, not published: the comments removed from `.github/workflows/after-ci.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Runs when CI's run of a push to main completed (SMB-M87/Kinetra-Lab#531): first appends that
````

Before: `name: After CI`

## Line 2

````yaml
# run's experiment point to the branch bench-data, then publishes the Pages site through
````

Before: `name: After CI`

## Line 3

````yaml
# site.yml, which so brings the run's coverage report and the point just appended. Only a run of
````

Before: `name: After CI`

## Line 4

````yaml
# a push to main in this repository: a pull request's or a fork's never reaches the branch or
````

Before: `name: After CI`

## Line 5

````yaml
# the site. See tools/bench/history/README.md and tools/progress/README.md.
````

Before: `name: After CI`

## Line 6

````yaml
#
````

Before: `name: After CI`

## Line 7

````yaml
# - bench-data is the only job in the repository's workflows that writes the experiment
````

Before: `name: After CI`

## Line 8

````yaml
#   history, and the only one here with contents: write. It lives here, not in site.yml, because
````

Before: `name: After CI`

## Line 9

````yaml
#   release.yml calls site.yml with contents: read, and GitHub refuses a called workflow whose
````

Before: `name: After CI`

## Line 10

````yaml
#   jobs ask for more than the caller grants, whatever their if.
````

Before: `name: After CI`

## Line 11

````yaml
# - It appends whether Pages is on or not, so the history starts at the merge.
````

Before: `name: After CI`

## Line 12

````yaml
# - The point is data from another job: only the one named artifact is downloaded, into a new,
````

Before: `name: After CI`

## Line 13

````yaml
#   empty folder, and only its one JSON file is read; append_point.py from main checks every
````

Before: `name: After CI`

## Line 14

````yaml
#   field and writes the line anew, and nothing from the artifact runs.
````

Before: `name: After CI`

## Line 15

````yaml
# - Two runs that append at once each retry on a refused push, with the other's point fetched;
````

Before: `name: After CI`

## Line 16

````yaml
#   no concurrency group, whose waiting run a newer one would replace and so lose a point.
````

Before: `name: After CI`

## Line 17

````yaml
# - site runs also when bench-data failed or found no point: the coverage report still comes.
````

Before: `name: After CI`

## Line 18

````yaml
# - windows-watch (#504, every job since SMB-M87/Kinetra#429) turns a red run of main into one
````

Before: `name: After CI`

## Line 19

````yaml
#   issue, "CI red on main", and closes it at the next green one: it catches a break of main that
````

Before: `name: After CI`

## Line 20

````yaml
#   the pull requests' runs did not show, such as one only the sanitizers, fuzzer, coverage or
````

Before: `name: After CI`

## Line 21

````yaml
#   soak tests find, or a compiler MSYS2 updated after the last pull request. It writes only
````

Before: `name: After CI`

## Line 22

````yaml
#   issues, reads the run's jobs and main's earlier runs through the API, and runs the script
````

Before: `name: After CI`

## Line 23

````yaml
#   from main, nothing from the run.
````

Before: `name: After CI`

## Line 24

````yaml
#   See tools/ci/README.md.
````

Before: `name: After CI`

## Line 46

````yaml
# The run's artifact.
````

Before: `actions: read`

## Line 87

````yaml
# The first point: a branch that shares no history with main. Should it exist
````

Before: `git worktree add --quiet --orphan -b "bench-data-$attempt" "$data"`

## Line 88

````yaml
# after all, the push below is refused and the next attempt fetches it.
````

Before: `git worktree add --quiet --orphan -b "bench-data-$attempt" "$data"`

## Line 113

````yaml
# One at a time, none replaced: two runs at once could each open an issue, and a waiting
````

Before: `concurrency:`

## Line 114

````yaml
# run that a newer one replaced would skip a decision.
````

Before: `concurrency:`

## Line 118

````yaml
# Its only write is issues; the reads are the run's jobs, main's earlier runs and the
````

Before: `permissions:`

## Line 119

````yaml
# range of commits between them.
````

Before: `permissions:`

## Line 145

````yaml
# site.yml reads main's coverage report from CI's artifacts.
````

Before: `actions: read`
