# Comments of tools/web/web_store.mjs

Raw material, not published: the comments removed from `tools/web/web_store.mjs` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````js
// The browser storage check of Lab's web build (tools/web/README.md): serves the build folder
````

Before: `import { createServer } from 'node:http';`

## Line 2

````js
// and opens the page of the storage check (kinetra_lab_web_store_check.html, built by the `web`
````

Before: `import { createServer } from 'node:http';`

## Line 3

````js
// preset) in headless Chromium twice in one browser profile: first to write a document into
````

Before: `import { createServer } from 'node:http';`

## Line 4

````js
// the run's store, then, as a new load of the page, to read it back from localStorage. The
````

Before: `import { createServer } from 'node:http';`

## Line 5

````js
// second load also fills the storage until a write is refused, reports the room it measured,
````

Before: `import { createServer } from 'node:http';`

## Line 6

````js
// and removes what it wrote. A third load exports both entries as one bundle, which the browser
````

Before: `import { createServer } from 'node:http';`

## Line 7

````js
// downloads, and removes them; a fourth takes the bundle back through the page's file picker
````

Before: `import { createServer } from 'node:http';`

## Line 8

````js
// (IMPORT of #475, step 5) and must find both entries. A key of another script on the page must
````

Before: `import { createServer } from 'node:http';`

## Line 9

````js
// stay untouched. Then the scenes check (#919) opens its own page
````

Before: `import { createServer } from 'node:http';`

## Line 10

````js
// (kinetra_lab_web_scenes_check.html) in the same profile: a load takes a scene file of Demo through
````

Before: `import { createServer } from 'node:http';`

## Line 11

````js
// MY DATA's IMPORT, and a new load must find it listed under MY SCENES and running. Last, the
````

Before: `import { createServer } from 'node:http';`

## Line 12

````js
// same page plays a Dotio round to a NEW RECORD (`record`), and a new load must compare a shorter
````

Before: `import { createServer } from 'node:http';`

## Line 13

````js
// round with that record (`best`, #476).
````

Before: `import { createServer } from 'node:http';`

## Line 14

````js
//
````

Before: `import { createServer } from 'node:http';`

## Line 15

````js
//   node tools/web/web_store.mjs build-web     (from the repository's root, for Demo's example scene)
````

Before: `import { createServer } from 'node:http';`

## Line 16

````js
//
````

Before: `import { createServer } from 'node:http';`

## Line 17

````js
// Needs the `playwright` package and its Chromium. Writes a line to the file in
````

Before: `import { createServer } from 'node:http';`

## Line 18

````js
// $GITHUB_STEP_SUMMARY when that is set.
````

Before: `import { createServer } from 'node:http';`

## Line 29

````js
// An empty page of the same origin, to set a key before the check's page runs.
````

Before: `if (request.url === '/') {`

## Line 35

````js
// Only files inside the served directory.
````

Before: `if (!path.startsWith(root + sep)) {`

## Line 58

````js
// Loads the page with `step`, runs `then` on it, and waits for its last line: ok, FAIL, or the
````

Before: `async function run(step, then = async () => {}, check = 'store') {`

## Line 59

````js
// deadline.
````

Before: `async function run(step, then = async () => {}, check = 'store') {`

## Line 60

````js
// `check` names the page and its lines: `store` or `scenes`.
````

Before: `async function run(step, then = async () => {}, check = 'store') {`

## Line 77

````js
// The read's room, before the next steps clear the lines.
````

Before: `const room = lines.find((line) => line.startsWith('store check: room'))?.replace('store check: ', '') ?? 'not measured';`

## Line 79

````js
// The export's download, then the same file through the picker: a click first, so the browser
````

Before: `const downloaded = page.waitForEvent('download', { timeout: 60000 }).catch(() => null);`

## Line 80

````js
// lets the page open its picker.
````

Before: `const downloaded = page.waitForEvent('download', { timeout: 60000 }).catch(() => null);`

## Line 93

````js
// A scene file of Demo, named as the scenes page expects, through IMPORT; then a new load lists it.
````

Before: `const scene = JSON.parse(await readFile(resolve('labs/demo/tests/data/two-groups.json'), 'utf8'));`
