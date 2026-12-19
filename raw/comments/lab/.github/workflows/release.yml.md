# Comments of .github/workflows/release.yml

Raw material, not published: the comments removed from `.github/workflows/release.yml` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````yaml
# Builds a ready-to-run Windows zip (launcher, applications, SDL2.dll, i4sim blueprints,
````

Before: `name: Release`

## Line 2

````yaml
# licenses) and publishes it with a version, so trying Kinetra-Lab needs no compiler. Next to
````

Before: `name: Release`

## Line 3

````yaml
# it, the web page: the launcher built with Emscripten, attached to a version's release as
````

Before: `name: Release`

## Line 4

````yaml
# Kinetra-Lab-web.zip; the site on GitHub Pages shows main's newest merge instead
````

Before: `name: Release`

## Line 5

````yaml
# (SMB-M87/Kinetra-Lab#1013), and a version calls site.yml to bring its notes into the progress
````

Before: `name: Release`

## Line 6

````yaml
# page (jobs web, web-asset and site). See tools/release/README.md.
````

Before: `name: Release`

## Line 7

````yaml
#
````

Before: `name: Release`

## Line 8

````yaml
# - A tag v* publishes the zip in the version's release, with its text and its discussion.
````

Before: `name: Release`

## Line 9

````yaml
#   Nothing else publishes: a release is a version, with its text and its zip (the user's
````

Before: `name: Release`

## Line 10

````yaml
#   decision of 2026-12-05; before it, every push to main refreshed a pre-release
````

Before: `name: Release`

## Line 11

````yaml
#   "main-build"). A tag whose patch number is not 0, a preview such as v0.2.1, is
````

Before: `name: Release`

## Line 12

````yaml
#   published as a pre-release (the user's decision of 2026-12-09). The version's videos go to its draft "Video vX.Y.Z" (tour.yml and
````

Before: `name: Release`

## Line 13

````yaml
#   shorts.yml), out of the public's sight until the user posts them.
````

Before: `name: Release`

## Line 14

````yaml
# - A push to main only proves that the zip still builds, so that a version's tag is not the
````

Before: `name: Release`

## Line 15

````yaml
#   first to find out. The "changes" job skips that build when nothing that goes into the
````

Before: `name: Release`

## Line 16

````yaml
#   zip changed in the push: tools/release/needs_build.sh, the decision CI uses too (only
````

Before: `name: Release`

## Line 17

````yaml
#   Markdown, docs/, .agents/ or the issue forms in Lab, apart from README.md, docs/media/ and the
````

Before: `name: Release`

## Line 18

````yaml
#   blueprints, and in a moved Kinetra range also .claude/, .codex/config.toml, .github/ or
````

Before: `name: Release`

## Line 19

````yaml
#   tools/, apart from its README.md and docs/media/).
````

Before: `name: Release`

## Line 20

````yaml
# - workflow_dispatch builds the zip of the chosen branch. Like a push to main it keeps the
````

Before: `name: Release`

## Line 21

````yaml
#   zip as an artifact of the run and publishes nothing; run on a tag v*, it publishes that
````

Before: `name: Release`

## Line 22

````yaml
#   version's zip again. Its input `tag` builds and publishes the web page of that version
````

Before: `name: Release`

## Line 23

````yaml
#   tag with this workflow, for a tag whose own workflow had no web job yet; the zip jobs
````

Before: `name: Release`

## Line 24

````yaml
#   ignore it. The tag must contain the web build (SMB-M87/Kinetra-Lab#483).
````

Before: `name: Release`

## Line 25

````yaml
#
````

Before: `name: Release`

## Line 26

````yaml
# - Every zip gets a build provenance attestation, which ties it to the commit and the run that
````

Before: `name: Release`

## Line 27

````yaml
#   built it; a version's release text ends with GitHub's list of its pull requests, grouped by
````

Before: `name: Release`

## Line 28

````yaml
#   label (../release.yml, labels by labeler.yml).
````

Before: `name: Release`

## Line 29

````yaml
#
````

Before: `name: Release`

## Line 30

````yaml
# Ubuntu 24.04 cross-builds the zip with MinGW-w64 (the "windows" preset). The build links
````

Before: `name: Release`

## Line 31

````yaml
# the GCC runtime statically and checks that the executables need only SDL2.dll and
````

Before: `name: Release`

## Line 32

````yaml
# Windows system DLLs. The pull request's CI tests the applications, including on Windows.
````

Before: `name: Release`

## Line 33

````yaml
#
````

Before: `name: Release`

## Line 50

````yaml
# The runs of one tag wait for each other, because they write the same release. A run for a
````

Before: `concurrency:`

## Line 51

````yaml
# branch publishes nothing and stands alone, by its commit: a run that waited behind another
````

Before: `concurrency:`

## Line 52

````yaml
# would be dropped when a third arrives, and its push would never be built.
````

Before: `concurrency:`

## Line 62

````yaml
# Only for a push to main: compares the pushed commit with main as it was before the push.
````

Before: `changes:`

## Line 63

````yaml
# Any doubt (no commit before it, a failed decision) builds, because package runs unless
````

Before: `changes:`

## Line 64

````yaml
# this job succeeded and said "false".
````

Before: `changes:`

## Line 74

````yaml
# The decision needs commits and trees, not the old tour videos' contents.
````

Before: `fetch-depth: 0`

## Line 91

````yaml
# changes is skipped for a tag or workflow_dispatch; that, or a failed decision, builds.
````

Before: `if: ${{ !cancelled() && (needs.changes.result != 'success' || needs.changes.outputs.build != 'false') }}`

## Line 94

````yaml
# A run takes about two minutes; the limit leaves room for an install step that runs
````

Before: `timeout-minutes: 30`

## Line 95

````yaml
# out its 15 minutes and for a slow runner.
````

Before: `timeout-minutes: 30`

## Line 98

````yaml
# The attestation of the zip: a signed statement, in the public Sigstore log, of the commit
````

Before: `permissions:`

## Line 99

````yaml
# and the run that built it (tools/release/README.md#check-a-download).
````

Before: `permissions:`

## Line 114

````yaml
# Use the same Azure mirror and fallback as the pull request build.
````

Before: `sources=/etc/apt/sources.list.d/ubuntu.sources`

## Line 123

````yaml
# Bound only the index update and the downloads, so the fallback has time to run and
````

Before: `export packages`

## Line 124

````yaml
# dpkg can finish.
````

Before: `export packages`

## Line 166

````yaml
# Every zip, also a branch's, so that the artifact of a run can be checked as a version's
````

Before: `- name: Attest the zip's build provenance`

## Line 167

````yaml
# can: `gh attestation verify <zip> --repo SMB-M87/Kinetra-Lab`.
````

Before: `- name: Attest the zip's build provenance`

## Line 179

````yaml
# The web page (#483): the launcher built with Emscripten, packaged as the site GitHub Pages
````

Before: `web:`

## Line 180

````yaml
# serves (tools/release/package_web.sh) and smoke-tested in headless Chromium, as CI's web
````

Before: `web:`

## Line 181

````yaml
# job does; keep the SDK steps the same as there. On the triggers of the zip; only a version
````

Before: `web:`

## Line 182

````yaml
# attaches it to its release (web-asset, below), so for a branch it stays an artifact of the run.
````

Before: `web:`

## Line 195

````yaml
# The tag of workflow_dispatch's input `tag`, otherwise the commit of the run.
````

Before: `- uses: actions/checkout@v7`

## Line 239

````yaml
# The site, with the version (a tag's name, else the commit) naming its cache.
````

Before: `- name: Package the site`

## Line 263

````yaml
# The site as one zip: the version's release asset (web-asset), for a branch the site to try.
````

Before: `- name: Zip the site`

## Line 274

````yaml
# The version's web page as its release asset Kinetra-Lab-web.zip, which anyone can download
````

Before: `web-asset:`

## Line 275

````yaml
# and serve (tools/release/README.md#the-web-page). A tag attaches it once publish
````

Before: `web-asset:`

## Line 276

````yaml
# made the release; workflow_dispatch's input tag attaches it to that version's release, which
````

Before: `web-asset:`

## Line 277

````yaml
# must exist.
````

Before: `web-asset:`

## Line 296

````yaml
# Every version publishes the site again, previews too, so that the progress page counts from
````

Before: `site:`

## Line 297

````yaml
# the new tag: Pages holds one site, main's newest merge with the progress page
````

Before: `site:`

## Line 298

````yaml
# (SMB-M87/Kinetra-Lab#1013), and site.yml is the only workflow that deploys it.
````

Before: `site:`

## Line 304

````yaml
# site.yml reads main's coverage report from CI's artifacts.
````

Before: `actions: read`

## Line 310

````yaml
# Only a version publishes. For a branch the zip stays an artifact of the run.
````

Before: `publish:`

## Line 313

````yaml
# Explicit: the default success() also looks at changes, which is skipped for a tag.
````

Before: `if: ${{ !cancelled() && needs.package.result == 'success' && startsWith(github.ref, 'refs/tags/v') }}`

## Line 320

````yaml
# The runs of one tag write the same release: one at a time, so that only one of them
````

Before: `concurrency:`

## Line 321

````yaml
# opens the version's discussion.
````

Before: `concurrency:`

## Line 329

````yaml
# Only what writes the release's text: the script and the versions' pages.
````

Before: `- uses: actions/checkout@v7`

## Line 344

````yaml
# A text written after the tag is read from main, so that workflow_dispatch on the
````

Before: `if [[ ! -f $page ]] &&`

## Line 345

````yaml
# tag publishes it (tools/release/README.md#making-a-version).
````

Before: `if [[ ! -f $page ]] &&`

## Line 351

````yaml
# A failed call (no page on main, or a refusal, shown above) leaves no text behind.
````

Before: `rm -f main_text.md`

## Line 353

````yaml
# The version's own text (tools/release/README.md#versions); without one, GitHub's
````

Before: `own_text=true`

## Line 354

````yaml
# list of pull requests.
````

Before: `own_text=true`

## Line 360

````yaml
# A release that exists was made by an earlier run of this tag, by tour.yml before
````

Before: `kind=()`

## Line 361

````yaml
# v0.3.0, or by hand with the tag on GitHub's page: it gets the version's zip and
````

Before: `kind=()`

## Line 362

````yaml
# title, and the version's text. GitHub's list replaces only an empty text, so a text
````

Before: `kind=()`

## Line 363

````yaml
# written on the release's page by hand stays.
````

Before: `kind=()`

## Line 364

````yaml
# A patch number other than 0 is a preview: a pre-release, never the latest
````

Before: `kind=()`

## Line 365

````yaml
# official version (tools/release/README.md#previews).
````

Before: `kind=()`

## Line 384

````yaml
# The version's discussion (tools/release/README.md#versions). The tool is Kinetra's, at
````

Before: `- name: Find the Kinetra commit the tag records`

## Line 385

````yaml
# the commit the tag records; it warns and exits 0 whatever goes wrong, and the step may
````

Before: `- name: Find the Kinetra commit the tag records`

## Line 386

````yaml
# fail besides, so no release waits for its discussion.
````

Before: `- name: Find the Kinetra commit the tag records`

## Line 405

````yaml
# The discussion holds the release's text; one too long for it gets this text,
````

Before: `tools/release/release_text.sh "$tag" > short.md || echo "The text of $tag is in its release." > short.md`

## Line 406

````yaml
# without the list of pull requests, and a link to the release.
````

Before: `tools/release/release_text.sh "$tag" > short.md || echo "The text of $tag is in its release." > short.md`
