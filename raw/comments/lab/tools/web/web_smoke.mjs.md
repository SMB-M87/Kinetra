# Comments of tools/web/web_smoke.mjs

Raw material, not published: the comments removed from `tools/web/web_smoke.mjs` at `ad1b0b31` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````js
// The browser smoke test of Lab's web page (tools/web/README.md): serves a directory with the
````

Before: `import { createServer } from 'node:http';`

## Line 2

````js
// launcher's page, opens it in headless Chromium once for the launcher and once for each lab,
````

Before: `import { createServer } from 'node:http';`

## Line 3

````js
// each with a frame limit, and fails unless each draws its frames and ends its loop without a
````

Before: `import { createServer } from 'node:http';`

## Line 4

````js
// console error. On the web the launcher's loop never returns to main() (Kinetra's
````

Before: `import { createServer } from 'node:http';`

## Line 5

````js
// detail::run_frames), so main() prints no frames line: the script counts the frames the
````

Before: `import { createServer } from 'node:http';`

## Line 6

````js
// page asks the browser for (requestAnimationFrame), and a loop that ended asks for no more.
````

Before: `import { createServer } from 'node:http';`

## Line 7

````js
// It also reports the longest frame, which for Evo's meadow is its school on the page's one
````

Before: `import { createServer } from 'node:http';`

## Line 8

````js
// thread (PREPARING EVO); `--variant evo` opens on Ada's line, which needs no school.
````

Before: `import { createServer } from 'node:http';`

## Line 9

````js
// With --site it also checks what makes the published page installable: the manifest, the
````

Before: `import { createServer } from 'node:http';`

## Line 10

````js
// service worker, and a second load that draws with the network off.
````

Before: `import { createServer } from 'node:http';`

## Line 11

````js
//
````

Before: `import { createServer } from 'node:http';`

## Line 12

````js
//   node tools/web/web_smoke.mjs build-web            # the build: kinetra.html
````

Before: `import { createServer } from 'node:http';`

## Line 13

````js
//   node tools/web/web_smoke.mjs dist/web --site      # the packaged site: index.html
````

Before: `import { createServer } from 'node:http';`

## Line 14

````js
//
````

Before: `import { createServer } from 'node:http';`

## Line 15

````js
// Needs the `playwright` package and its Chromium; WebGL 2 runs on SwiftShader. Writes a
````

Before: `import { createServer } from 'node:http';`

## Line 16

````js
// Markdown table of the runs to the file in $GITHUB_STEP_SUMMARY when that is set.
````

Before: `import { createServer } from 'node:http';`

## Line 36

````js
// Only files inside the served directory.
````

Before: `if (path !== root && !path.startsWith(root + sep)) {`

## Line 53

````js
// The launcher alone, then each lab as the launcher starts it, with the seeds of the native
````

Before: `const runs = [`

## Line 54

````js
// smoke tests (launcher/CMakeLists.txt).
````

Before: `const runs = [`

## Line 65

````js
// How long a loop asks for no frame before it counts as ended, in milliseconds.
````

Before: `const quiet = 1500;`

## Line 70

````js
// Counts the page's frames and times the longest, before the page's own scripts run.
````

Before: `await context.addInitScript(() => {`

## Line 90

````js
// Opens `url` and waits until its loop drew its frames and ended, an error, or the deadline.
````

Before: `async function run_page(url, timeout = 180000) {`

## Line 124

````js
// The time keys (SMB-M87/Kinetra-Lab#728) on a page that keeps running: Demo's Crossing, whose
````

Before: `async function key_check() {`

## Line 125

````js
// camera stands still while its agents walk through the middle of the view. Space must pause
````

Before: `async function key_check() {`

## Line 126

````js
// the drawn scene and play it again, so the keys reach the application. The page cannot scroll
````

Before: `async function key_check() {`

## Line 127

````js
// because the shell's html and body hide their overflow (resources/web/shell.html); the scroll
````

Before: `async function key_check() {`

## Line 128

````js
// check guards that style, not a handler of the key.
````

Before: `async function key_check() {`

## Line 142

````js
// The middle of the view, clear of the toolbar, the statistics, the hints and the touch controls.
````

Before: `const view = page.viewportSize();`

## Line 173

````js
// The launcher's cards (#937) in a 1920 x 1080 page, whose menu has the layout of
````

Before: `async function card_check() {`

## Line 174

````js
// docs/media/launcher.png: the application list shows every lab's still, and on Demo's page
````

Before: `async function card_check() {`

## Line 175

````js
// the overlay of the card under the pointer plays its scene. The rectangles are measured on
````

Before: `async function card_check() {`

## Line 176

````js
// that screenshot; a change of kinetra::MenuLayout moves them.
````

Before: `async function card_check() {`

## Line 178

````js
// A context's newPage() takes no options, so the size is set before the page loads.
````

Before: `const page = await context.newPage();`

## Line 191

````js
// Distinct colors in a rectangle of the page: a still has many, a card's flat fill one.
````

Before: `const colors = async (clip) => {`

## Line 207

````js
// The middle of each card's picture on the first page, DEMO to EVO.
````

Before: `const pictures = [130, 568, 1006, 1444].map((x) => ({ x: x + 40, y: 440, width: 260, height: 160 }));`

## Line 214

````js
// DEMO opens Demo's page on its last page; the pointer then rests on its first card, FLEET,
````

Before: `await page.mouse.move(303, 560);`

## Line 215

````js
// whose overlay plays the scene once its preview has drawn.
````

Before: `await page.mouse.move(303, 560);`

## Line 247

````js
// Installable: the manifest the page links, and a service worker that controls a reload.
````

Before: `const result = await run_page('${base}?${query(runs[2].args)}');`

## Line 262

````js
// Offline: everything the page needs comes from the worker's cache.
````

Before: `await context.setOffline(true);`
