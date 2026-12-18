# Comments of tools/web_smoke.mjs

Raw material, not published: the comments removed from `tools/web_smoke.mjs` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 1

````js
// Runs the browser smoke test of the web build (tests/web_smoke.cpp) in headless Chromium:
````

Before: `import { createServer } from 'node:http';`

## Line 2

````js
// serves the build directory, opens the page once through run_session() and once through
````

Before: `import { createServer } from 'node:http';`

## Line 3

````js
// run_launcher(), and fails unless each prints its `ok` line without a console error. The
````

Before: `import { createServer } from 'node:http';`

## Line 4

````js
// session page also checks that a key resumes the AudioContext its first sound made suspended.
````

Before: `import { createServer } from 'node:http';`

## Line 5

````js
// Then the page's fit (#474): on an emulated phone in portrait and landscape, with the browser's
````

Before: `import { createServer } from 'node:http';`

## Line 6

````js
// bars shown and hidden (a shorter and a taller viewport), the canvas lies inside the visual
````

Before: `import { createServer } from 'node:http';`

## Line 7

````js
// viewport, centered, and the page does not scroll; at desktop sizes it fills the window.
````

Before: `import { createServer } from 'node:http';`

## Line 8

````js
// A stand-in visualViewport smaller than the layout viewport, as a real phone's is, must be
````

Before: `import { createServer } from 'node:http';`

## Line 9

````js
// covered exactly, also scrolled; without visualViewport the canvas fills the window.
````

Before: `import { createServer } from 'node:http';`

## Line 10

````js
// Last, two fingers at once on the touch page (#478): a tap beside a held stick and beside a
````

Before: `import { createServer } from 'node:http';`

## Line 11

````js
// held button, the time from the page's touch event to the frame that read it, no emulated
````

Before: `import { createServer } from 'node:http';`

## Line 12

````js
// mouse events and no browser gestures; and the same under a CPU four times slower.
````

Before: `import { createServer } from 'node:http';`

## Line 13

````js
//
````

Before: `import { createServer } from 'node:http';`

## Line 14

````js
//   node tools/web_smoke.mjs build-web
````

Before: `import { createServer } from 'node:http';`

## Line 15

````js
//
````

Before: `import { createServer } from 'node:http';`

## Line 16

````js
// Needs the `playwright` package and its Chromium; WebGL 2 runs on SwiftShader.
````

Before: `import { createServer } from 'node:http';`

## Line 26

````js
// Only files inside the build directory.
````

Before: `if (path !== root && !path.startsWith(root + sep)) {`

## Line 42

````js
// What each page must print; the launcher also destroys its session when the loop ends.
````

Before: `const runs = [`

## Line 61

````js
// The autoplay policy of a desktop browser: audio waits for a gesture.
````

Before: `const browser = await chromium.launch({`

## Line 105

````js
// The phone profile of Playwright's Pixel 7 at 412x915 CSS pixels; the bars take 76 of them.
````

Before: `const fits = [`

## Line 128

````js
// SDL's drawing buffer in device pixels against the canvas's size on screen.
````

Before: `buffer: { width: document.getElementById('canvas').width, height: document.getElementById('canvas').height },`

## Line 134

````js
// Half a CSS pixel of slack for rounding of fractional viewports.
````

Before: `const near = (a, b) => Math.abs(a - b) <= 0.5;`

## Line 158

````js
// Resizing an open page, as the bars and a turn of the phone do.
````

Before: `for (const fit of fits.filter((candidate) => candidate.mobile === mobile)) {`

## Line 172

````js
// Chromium's emulation resizes the layout and the visual viewport together, so the cases above
````

Before: `const standIn = ({ width, height }) => {`

## Line 173

````js
// cannot show a visual viewport smaller than the layout viewport, which is what a real phone has
````

Before: `const standIn = ({ width, height }) => {`

## Line 174

````js
// with its bars or keyboard shown. Here the page gets a stand-in `visualViewport` before its
````

Before: `const standIn = ({ width, height }) => {`

## Line 175

````js
// script runs, set to such a smaller (and scrolled) rectangle; the canvas must follow it. Without
````

Before: `const standIn = ({ width, height }) => {`

## Line 176

````js
// visualViewport at all (an older browser) the canvas must still fill the window.
````

Before: `const standIn = ({ width, height }) => {`

## Line 183

````js
// As a browser does: `resize` when the size changes, `scroll` when the offset does.
````

Before: `set(width, height, offsetLeft, offsetTop) {`

## Line 211

````js
// The page opens with the bars shown: 76 CSS pixels shorter than the layout viewport.
````

Before: `await page.addInitScript(standIn, { width: 412, height: 839 });`

## Line 221

````js
// Inside and centered also holds for a smaller canvas; the view must use all of it.
````

Before: `const { canvas: c, viewport: v } = m;`

## Line 252

````js
// Two fingers at once on the touch page (`--touch`, tests/web_smoke.cpp), through Chromium's
````

Before: `async function touchCheck(browser) {`

## Line 253

````js
// touch emulation on an emulated phone: a thumb holds the move stick while the other taps, then
````

Before: `async function touchCheck(browser) {`

## Line 254

````js
// holds PLACE while a third taps. Each touch must act in a frame soon after the page got it
````

Before: `async function touchCheck(browser) {`

## Line 255

````js
// (the printing frame's time less the time the DOM event reached the page, one clock); how long
````

Before: `async function touchCheck(browser) {`

## Line 256

````js
// the browser took to deliver it (the event's timeStamp to then) is reported, not checked. No
````

Before: `async function touchCheck(browser) {`

## Line 257

````js
// emulated mouse event may reach the page, and the canvas must cancel touchstart and touchmove,
````

Before: `async function touchCheck(browser) {`

## Line 258

````js
// so no browser gesture (zoom, pull-to-refresh, long-press menu) starts. Then the same tap
````

Before: `async function touchCheck(browser) {`

## Line 259

````js
// beside a held stick under CPU throttling, for a slower phone's numbers. Chromium's touchEnd
````

Before: `async function touchCheck(browser) {`

## Line 260

````js
// lifts the points it lists; the others stay down.
````

Before: `async function touchCheck(browser) {`

## Line 274

````js
// In the bubble phase on the window: after the canvas's own handlers.
````

Before: `for (const type of ['touchstart', 'touchmove', 'touchend']) {`

## Line 306

````js
// "kinetra-web-smoke: touch ready stick X Y radius R place X Y viewport W H"
````

Before: `const stick = { x: ready[4], y: ready[5] };`

## Line 316

````js
// Each touch prints one line; the next line after it is its frame.
````

Before: `const parse = (line) => {`

## Line 328

````js
// A step's frame is the first one printed at or after the time its DOM event reached the
````

Before: `const step = async (name, type, points, expect) => {`

## Line 329

````js
// page: a line printed earlier (the frame where the last step's lifted fingers left) is not
````

Before: `const step = async (name, type, points, expect) => {`

## Line 330

````js
// this touch's.
````

Before: `const step = async (name, type, points, expect) => {`

## Line 335

````js
// Its own event: the first one after the dispatch of the DOM type it makes, so an event of
````

Before: `const domType = { touchStart: 'touchstart', touchMove: 'touchmove', touchEnd: 'touchend', touchCancel: 'touchcancel' }[type];`

## Line 336

````js
// another type the browser sent meanwhile (a touchmove of a point that stays) is passed over.
````

Before: `const domType = { touchStart: 'touchstart', touchMove: 'touchmove', touchEnd: 'touchend', touchCancel: 'touchcancel' }[type];`

## Line 350

````js
// The page prints a frame's time to 0.1 ms and the browser may coarsen its clock by as much:
````

Before: `const printed = () =>`

## Line 351

````js
// a frame up to 0.2 ms before the handler's time can still be the one after it.
````

Before: `const printed = () =>`

## Line 372

````js
// A first tap makes touch the device, so the controls show.
````

Before: `await step('first tap', 'touchStart', [[1, middle]], () => null);`

## Line 395

````js
// A touch acts in the next frame: allow three frames for a busy CI machine.
````

Before: `if (Math.max(...latencies) > 3 * Math.max(frame, 16.7)) problems.push('a touch waited more than three frames (${quick})');`

## Line 398

````js
// The tap beside a held stick on a slower phone: the CPU four times slower.
````

Before: `await cdp.send('Emulation.setCPUThrottlingRate', { rate: 4 });`
