// Runs the browser smoke test of the web build (tests/web_smoke.cpp) in headless Chromium:
// serves the build directory, opens the page once through run_session() and once through
// run_launcher(), and fails unless each prints its `ok` line without a console error. The
// session page also checks that a key resumes the AudioContext its first sound made suspended.
// Then the page's fit (#474): on an emulated phone in portrait and landscape, with the browser's
// bars shown and hidden (a shorter and a taller viewport), the canvas lies inside the visual
// viewport, centered, and the page does not scroll; at desktop sizes it fills the window.
// A stand-in visualViewport smaller than the layout viewport, as a real phone's is, must be
// covered exactly, also scrolled; without visualViewport the canvas fills the window.
//
//   node tools/web_smoke.mjs build-web
//
// Needs the `playwright` package and its Chromium; WebGL 2 runs on SwiftShader.
import { createServer } from 'node:http';
import { readFile } from 'node:fs/promises';
import { extname, join, resolve, sep } from 'node:path';
import { chromium } from 'playwright';

const root = resolve(process.argv[2] ?? 'build-web');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = createServer(async (request, response) => {
  const path = join(root, decodeURIComponent(new URL(request.url, 'http://x').pathname));
  // Only files inside the build directory.
  if (path !== root && !path.startsWith(root + sep)) {
    response.writeHead(404).end();
    return;
  }
  try {
    const body = await readFile(path);
    response.writeHead(200, { 'Content-Type': types[extname(path)] ?? 'application/octet-stream' });
    response.end(body);
  } catch {
    response.writeHead(404).end();
  }
});
await new Promise((done) => server.listen(0, '127.0.0.1', done));
const base = `http://127.0.0.1:${server.address().port}/kinetra_web_smoke.html`;

// What each page must print; the launcher also destroys its session when the loop ends.
const runs = [
  {
    mode: 'session',
    query: '',
    expect: ['kinetra-web-smoke: ok session', 'kinetra-web-smoke: session asks to exit'],
    audio: true,
  },
  {
    mode: 'launcher',
    query: '?arg=--launcher',
    expect: [
      'kinetra-web-smoke: ok launcher',
      'kinetra-web-smoke: launcher asks to exit',
      'kinetra-web-smoke: launcher session destroyed',
    ],
  },
];

// The autoplay policy of a desktop browser: audio waits for a gesture.
const browser = await chromium.launch({
  args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--autoplay-policy=user-gesture-required'],
});
let failed = false;
for (const run of runs) {
  const page = await browser.newPage();
  const lines = [];
  const errors = [];
  page.on('console', (message) => {
    (message.type() === 'error' ? errors : lines).push(message.text());
  });
  page.on('pageerror', (error) => errors.push(error.message));
  await page.goto(base + run.query);
  const deadline = Date.now() + 30000;
  const finished = () =>
    run.expect.every((line) => lines.some((seen) => seen.startsWith(line))) ||
    lines.some((seen) => seen.includes('FAIL')) ||
    errors.length > 0;
  while (!finished() && Date.now() < deadline) await page.waitForTimeout(100);
  const version = await page.evaluate(() => {
    const gl = document.getElementById('canvas').getContext('webgl2');
    return gl ? gl.getParameter(gl.VERSION) : 'no WebGL 2 context';
  });
  const missing = run.expect.filter((line) => !lines.some((seen) => seen.startsWith(line)));
  let audio = '';
  if (run.audio) {
    const state = () => page.evaluate(() => Module.SDL2?.audioContext?.state ?? 'no AudioContext');
    const before = await state();
    await page.keyboard.press('Space');
    await page.waitForTimeout(500);
    const after = await state();
    audio = `, audio ${before} then ${after} after a key`;
    if (after !== 'running') missing.push('a running AudioContext after a key');
  }
  const ok = missing.length === 0 && errors.length === 0 && !lines.some((seen) => seen.includes('FAIL'));
  console.log(`${ok ? 'PASS' : 'FAIL'} ${run.mode} (${version}${audio})`);
  for (const line of lines) console.log(`  ${line}`);
  for (const line of errors) console.log(`  error: ${line}`);
  for (const line of missing) console.log(`  missing: ${line}`);
  failed ||= !ok;
  await page.close();
}

// The phone profile of Playwright's Pixel 7 at 412x915 CSS pixels; the bars take 76 of them.
const fits = [
  { name: 'phone portrait, bars shown', mobile: true, width: 412, height: 839 },
  { name: 'phone portrait, bars hidden', mobile: true, width: 412, height: 915 },
  { name: 'phone landscape, bars shown', mobile: true, width: 915, height: 336 },
  { name: 'phone landscape, bars hidden', mobile: true, width: 915, height: 412 },
  { name: 'desktop 1280x720', mobile: false, width: 1280, height: 720 },
  { name: 'desktop 1920x1080', mobile: false, width: 1920, height: 1080 },
];
const measure = (page) =>
  page.evaluate(() => {
    const rect = document.getElementById('canvas').getBoundingClientRect();
    const viewport = window.visualViewport;
    const scroller = document.scrollingElement;
    return {
      canvas: { left: rect.left, top: rect.top, right: rect.right, bottom: rect.bottom },
      viewport: {
        left: viewport.offsetLeft,
        top: viewport.offsetTop,
        right: viewport.offsetLeft + viewport.width,
        bottom: viewport.offsetTop + viewport.height,
      },
      window: { width: window.innerWidth, height: window.innerHeight },
      // SDL's drawing buffer in device pixels against the canvas's size on screen.
      buffer: { width: document.getElementById('canvas').width, height: document.getElementById('canvas').height },
      expected: { width: Math.round(rect.width * devicePixelRatio), height: Math.round(rect.height * devicePixelRatio) },
      scrolls: scroller.scrollHeight > scroller.clientHeight || scroller.scrollWidth > scroller.clientWidth,
    };
  });
// Half a CSS pixel of slack for rounding of fractional viewports.
const near = (a, b) => Math.abs(a - b) <= 0.5;
const fitProblems = (fit, m) => {
  const { canvas: c, viewport: v } = m;
  const problems = [];
  if (c.left < v.left - 0.5 || c.top < v.top - 0.5 || c.right > v.right + 0.5 || c.bottom > v.bottom + 0.5)
    problems.push('canvas outside the visual viewport');
  if (!near(c.left - v.left, v.right - c.right) || !near(c.top - v.top, v.bottom - c.bottom))
    problems.push('canvas not centered');
  if (m.scrolls) problems.push('the page scrolls');
  if (Math.abs(m.buffer.width - m.expected.width) > 1 || Math.abs(m.buffer.height - m.expected.height) > 1)
    problems.push(`drawing buffer ${m.buffer.width}x${m.buffer.height}, expected ${m.expected.width}x${m.expected.height}`);
  if (!fit.mobile && !(near(c.left, 0) && near(c.top, 0) && near(c.right, m.window.width) && near(c.bottom, m.window.height)))
    problems.push('canvas does not fill the window');
  return problems;
};
for (const mobile of [true, false]) {
  const first = fits.find((fit) => fit.mobile === mobile);
  const context = await browser.newContext({
    viewport: { width: first.width, height: first.height },
    ...(mobile ? { isMobile: true, hasTouch: true, deviceScaleFactor: 2.625 } : {}),
  });
  const page = await context.newPage();
  await page.goto(base);
  // Resizing an open page, as the bars and a turn of the phone do.
  for (const fit of fits.filter((candidate) => candidate.mobile === mobile)) {
    await page.setViewportSize({ width: fit.width, height: fit.height });
    await page.waitForTimeout(200);
    const m = await measure(page);
    const problems = fitProblems(fit, m);
    const box = (r) => `${r.left},${r.top} to ${r.right},${r.bottom}`;
    console.log(`${problems.length ? 'FAIL' : 'PASS'} fit ${fit.name} (canvas ${box(m.canvas)}, visual viewport ${box(m.viewport)})`);
    for (const problem of problems) console.log(`  ${problem}`);
    failed ||= problems.length > 0;
  }
  await context.close();
}

// Chromium's emulation resizes the layout and the visual viewport together, so the cases above
// cannot show a visual viewport smaller than the layout viewport, which is what a real phone has
// with its bars or keyboard shown. Here the page gets a stand-in `visualViewport` before its
// script runs, set to such a smaller (and scrolled) rectangle; the canvas must follow it. Without
// visualViewport at all (an older browser) the canvas must still fill the window.
const standIn = ({ width, height }) => {
  class StandInViewport extends EventTarget {
    constructor() {
      super();
      Object.assign(this, { offsetLeft: 0, offsetTop: 0, width, height, scale: 1 });
    }
    // As a browser does: `resize` when the size changes, `scroll` when the offset does.
    set(width, height, offsetLeft, offsetTop) {
      const resized = width !== this.width || height !== this.height;
      const scrolled = offsetLeft !== this.offsetLeft || offsetTop !== this.offsetTop;
      Object.assign(this, { width, height, offsetLeft, offsetTop });
      if (resized) this.dispatchEvent(new Event('resize'));
      if (scrolled) this.dispatchEvent(new Event('scroll'));
    }
  }
  const viewport = new StandInViewport();
  Object.defineProperty(window, 'visualViewport', { configurable: true, get: () => viewport });
};
const smallerViewports = [
  { name: 'phone portrait, opened with bars shown', layout: [412, 915] },
  { name: 'phone portrait, bars hidden', layout: [412, 915], visual: [412, 915, 0, 0] },
  { name: 'phone portrait, bars shown again', layout: [412, 915], visual: [412, 839, 0, 0] },
  { name: 'phone portrait, keyboard shown and scrolled', layout: [412, 915], visual: [412, 500, 0, 200] },
  { name: 'phone portrait, keyboard shown, scrolled further', layout: [412, 915], visual: [412, 500, 0, 300] },
  { name: 'phone landscape, bars shown', layout: [915, 412], visual: [915, 336, 0, 0] },
];
{
  const context = await browser.newContext({
    viewport: { width: 412, height: 915 },
    isMobile: true,
    hasTouch: true,
    deviceScaleFactor: 2.625,
  });
  const page = await context.newPage();
  // The page opens with the bars shown: 76 CSS pixels shorter than the layout viewport.
  await page.addInitScript(standIn, { width: 412, height: 839 });
  await page.goto(base);
  await page.waitForTimeout(500);
  for (const fit of smallerViewports) {
    await page.setViewportSize({ width: fit.layout[0], height: fit.layout[1] });
    if (fit.visual) await page.evaluate((visual) => window.visualViewport.set(...visual), fit.visual);
    await page.waitForTimeout(200);
    const m = await measure(page);
    const problems = fitProblems({ mobile: true }, m);
    // Inside and centered also holds for a smaller canvas; the view must use all of it.
    const { canvas: c, viewport: v } = m;
    if (!(near(c.left, v.left) && near(c.top, v.top) && near(c.right, v.right) && near(c.bottom, v.bottom)))
      problems.push('canvas does not cover the visual viewport');
    const box = (r) => `${r.left},${r.top} to ${r.right},${r.bottom}`;
    console.log(`${problems.length ? 'FAIL' : 'PASS'} fit smaller visual viewport, ${fit.name} (canvas ${box(c)}, visual viewport ${box(v)})`);
    for (const problem of problems) console.log(`  ${problem}`);
    failed ||= problems.length > 0;
  }
  await context.close();
}
{
  const context = await browser.newContext({ viewport: { width: 1280, height: 720 } });
  const page = await context.newPage();
  await page.addInitScript(() => Object.defineProperty(window, 'visualViewport', { configurable: true, value: undefined }));
  await page.goto(base);
  await page.waitForTimeout(500);
  const rect = await page.evaluate(() => {
    const r = document.getElementById('canvas').getBoundingClientRect();
    return { left: r.left, top: r.top, right: r.right, bottom: r.bottom };
  });
  const ok = near(rect.left, 0) && near(rect.top, 0) && near(rect.right, 1280) && near(rect.bottom, 720);
  console.log(`${ok ? 'PASS' : 'FAIL'} fit without visualViewport (canvas ${rect.left},${rect.top} to ${rect.right},${rect.bottom}, window 1280x720)`);
  failed ||= !ok;
  await context.close();
}
await browser.close();
server.close();
process.exit(failed ? 1 : 0);
