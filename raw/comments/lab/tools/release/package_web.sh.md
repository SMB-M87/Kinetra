# Comments of tools/release/package_web.sh

Raw material, not published: the comments removed from `tools/release/package_web.sh` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 2

````bash
# Packages a web build (the "web" CMake preset) into the site GitHub Pages serves: the
````

Before: `set -euo pipefail`

## Line 3

````bash
# launcher's page as index.html, kinetra.js and kinetra.wasm, and what makes it installable
````

Before: `set -euo pipefail`

## Line 4

````bash
# (a manifest, a service worker and icons, from tools/release/web/), with the licenses. See
````

Before: `set -euo pipefail`

## Line 5

````bash
# tools/release/README.md.
````

Before: `set -euo pipefail`

## Line 6

````bash
#
````

Before: `set -euo pipefail`

## Line 7

````bash
# Usage: tools/release/package_web.sh <build-dir> <site-dir> [version]
````

Before: `set -euo pipefail`

## Line 8

````bash
#
````

Before: `set -euo pipefail`

## Line 9

````bash
# The version names the service worker's cache, so each version replaces the last one's
````

Before: `set -euo pipefail`

## Line 10

````bash
# files on a phone; it defaults to the commit.
````

Before: `set -euo pipefail`

## Line 30

````bash
# sed, not head: under pipefail, head exiting first would fail the pipeline.
````

Before: `json_license="$(find "$build/_deps" -maxdepth 2 -path '*nlohmann_json*' -name 'LICENSE*' | sed -n 1p)"`

## Line 46

````bash
# The page: Kinetra's shell as built, with the site's tags at the end of its head and the
````

Before: `python3 - "$build/kinetra.html" "$web/head.html" "$site/index.html" <<'PY'`

## Line 47

````bash
# program's name as its title.
````

Before: `python3 - "$build/kinetra.html" "$web/head.html" "$site/index.html" <<'PY'`

## Line 61

````bash
# SDL2 comes from Emscripten's port, built in its cache.
````

Before: `sdl_license="$(find "${EM_CACHE:-${EMSDK:-/nonexistent}/upstream/emscripten/cache}" -maxdepth 4 -path '*sdl2*' -name LICENSE.txt 2>/dev/null | sed -n 1p || true)"`
