// Runs the browser smoke test of the web build (tests/web_smoke.cpp) in headless Chromium:
// serves the build directory, opens the page once through run_session() and once through
// run_launcher(), and fails unless each prints its `ok` line without a console error. The
// session page also checks that a key resumes the AudioContext its first sound made suspended.
// Then the page's fit (#474): on an emulated phone in portrait and landscape, with the browser's
// bars shown and hidden (a shorter and a taller viewport), the canvas lies inside the visual
// viewport, centered, and the page does not scroll; at desktop sizes it fills the window.
// A stand-in visualViewport smaller than the layout viewport, as a real phone's is, must be
// covered exactly, also scrolled; without visualViewport the canvas fills the window.
// Last, two fingers at once on the touch page (#478): a tap beside a held stick and beside a
// held button, the time from the page's touch event to the frame that read it, no emulated
// mouse events and no browser gestures; and the same under a CPU four times slower.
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
failed ||= !(await touchCheck(browser));
await browser.close();
server.close();
process.exit(failed ? 1 : 0);

// Two fingers at once on the touch page (`--touch`, tests/web_smoke.cpp), through Chromium's
// touch emulation on an emulated phone: a thumb holds the move stick while the other taps, then
// holds PLACE while a third taps. Each touch must act in a frame soon after the page got it
// (the printing frame's time less the time the DOM event reached the page, one clock); how long
// the browser took to deliver it (the event's timeStamp to then) is reported, not checked. No
// emulated mouse event may reach the page, and the canvas must cancel touchstart and touchmove,
// so no browser gesture (zoom, pull-to-refresh, long-press menu) starts. Then the same tap
// beside a held stick under CPU throttling, for a slower phone's numbers. Chromium's touchEnd
// lifts the points it lists; the others stay down.
async function touchCheck(browser) {
  const context = await browser.newContext({
    viewport: { width: 412, height: 915 },
    isMobile: true,
    hasTouch: true,
    deviceScaleFactor: 2.625,
  });
  const page = await context.newPage();
  await page.addInitScript(() => {
    const seen = { mouse: [], uncancelled: [], events: [], frames: [] };
    window.kinetraTouch = seen;
    for (const type of ['mousedown', 'mouseup', 'click', 'contextmenu'])
      window.addEventListener(type, () => seen.mouse.push(type), true);
    // In the bubble phase on the window: after the canvas's own handlers.
    for (const type of ['touchstart', 'touchmove', 'touchend']) {
      window.addEventListener(type, (event) => {
        const ids = [...event.changedTouches].map((touch) => touch.identifier);
        seen.events.push({ type, ids, created: event.timeStamp, at: performance.now() });
        if (type !== 'touchend' && event.cancelable && !event.defaultPrevented) seen.uncancelled.push(type);
      });
    }
    const frame = (at) => {
      seen.frames.push(at);
      requestAnimationFrame(frame);
    };
    requestAnimationFrame(frame);
  });
  const lines = [];
  const errors = [];
  page.on('console', (message) => (message.type() === 'error' ? errors : lines).push(message.text()));
  page.on('pageerror', (error) => errors.push(error.message));
  await page.goto(`${base}?arg=--touch`);
  const problems = [];
  const until = async (test, ms = 5000) => {
    const deadline = Date.now() + ms;
    while (!test() && Date.now() < deadline && errors.length === 0) await page.waitForTimeout(20);
    return test();
  };
  if (!(await until(() => lines.some((line) => line.includes('touch ready'))))) {
    console.log('FAIL touch: the touch page did not start');
    for (const line of [...lines, ...errors]) console.log(`  ${line}`);
    await context.close();
    return false;
  }
  const ready = lines.find((line) => line.includes('touch ready')).split(' ').map(Number);
  // "kinetra-web-smoke: touch ready stick X Y radius R place X Y viewport W H"
  const stick = { x: ready[4], y: ready[5] };
  const radius = ready[7];
  const place = { x: ready[9], y: ready[10] };
  const cdp = await context.newCDPSession(page);
  const touch = (type, points) =>
    cdp.send('Input.dispatchTouchEvent', {
      type,
      touchPoints: points.map(([id, at]) => ({ id, x: at.x, y: at.y, radiusX: 8, radiusY: 8, force: 1 })),
    });
  // Each touch prints one line; the next line after it is its frame.
  const parse = (line) => {
    const word = line.split(' ');
    return {
      at: Number(word[2]),
      fingers: Number(word[4]),
      move: { x: Number(word[6]), y: Number(word[7]) },
      place: word[9] === '1',
      tap: word[11] === 'none' ? null : { x: Number(word[11]), y: Number(word[12]) },
    };
  };
  const latencies = [], deliveries = [];
  // A step's frame is the first one printed at or after the time its DOM event reached the
  // page: a line printed earlier (the frame where the last step's lifted fingers left) is not
  // this touch's.
  const step = async (name, type, points, expect) => {
    const before = lines.length;
    const events = await page.evaluate(() => window.kinetraTouch.events.length);
    await touch(type, points);
    // Its own event: the first one after the dispatch of the DOM type it makes, so an event of
    // another type the browser sent meanwhile (a touchmove of a point that stays) is passed over.
    const domType = { touchStart: 'touchstart', touchMove: 'touchmove', touchEnd: 'touchend', touchCancel: 'touchcancel' }[type];
    let event = null;
    const arrived = async () =>
      (event = await page.evaluate(
        ([from, wanted]) => window.kinetraTouch.events.slice(from).find((seen) => seen.type === wanted) ?? null,
        [events, domType],
      ));
    const deadline = Date.now() + 2000;
    while (!(await arrived()) && Date.now() < deadline) await page.waitForTimeout(10);
    if (!event) {
      problems.push(`${name}: the page got no touch event`);
      return null;
    }
    // The page prints a frame's time to 0.1 ms and the browser may coarsen its clock by as much:
    // a frame up to 0.2 ms before the handler's time can still be the one after it.
    const printed = () =>
      lines.slice(before).find((line) => /^kinetra-web-smoke: touch \d/.test(line) && parse(line).at >= event.at - 0.2);
    if (!(await until(printed, 2000))) {
      const recent = await page.evaluate((from) => window.kinetraTouch.events.slice(from), events);
      problems.push(`${name}: no frame read the touch; its event ${JSON.stringify(event)}`);
      for (const seen of recent) problems.push(`  event ${JSON.stringify(seen)}`);
      for (const line of lines.slice(Math.max(0, before - 2))) problems.push(`  page ${line}`);
      return null;
    }
    const read = parse(printed());
    latencies.push(read.at - event.at);
    deliveries.push(event.at - event.created);
    const why = expect(read);
    if (why) problems.push(`${name}: ${why} (${printed()})`);
    return read;
  };
  const near = (a, b) => Math.abs(a.x - b.x) <= 1 && Math.abs(a.y - b.y) <= 1;
  const middle = { x: 206, y: 300 }, other = { x: 260, y: 420 }, third = { x: 150, y: 200 };
  const held = { x: stick.x + radius, y: stick.y };

  // A first tap makes touch the device, so the controls show.
  await step('first tap', 'touchStart', [[1, middle]], () => null);
  await step('first tap up', 'touchEnd', [], (r) => (r.tap && near(r.tap, middle) ? null : 'no tap'));
  await step('thumb on the stick', 'touchStart', [[2, held]], (r) => (r.move.x > 0.9 ? null : 'the stick does not move'));
  await step('second thumb down', 'touchStart', [[2, held], [3, other]], (r) =>
    r.fingers === 2 && r.move.x > 0.9 ? null : 'not two fingers with the stick held');
  await step('second thumb up', 'touchEnd', [[3, other]], (r) =>
    r.tap && near(r.tap, other) && r.move.x > 0.9 ? null : 'no tap beside the held stick');
  await step('thumb on PLACE', 'touchStart', [[2, held], [4, place]], (r) =>
    r.place && r.move.x > 0.9 ? null : 'PLACE and the stick not both held');
  await step('a third finger down', 'touchStart', [[2, held], [4, place], [5, third]], () => null);
  await step('the third finger up', 'touchEnd', [[5, third]], (r) =>
    r.tap && near(r.tap, third) && r.place && r.move.x > 0.9 ? null : 'no tap beside PLACE and the stick');
  await step('all up', 'touchEnd', [], (r) => (r.fingers === 0 || !r.place ? null : 'PLACE still held'));
  await page.waitForTimeout(300);
  const seen = await page.evaluate(() => window.kinetraTouch);
  if (seen.mouse.length) problems.push(`emulated mouse events reached the page: ${seen.mouse.join(', ')}`);
  if (seen.uncancelled.length) problems.push(`not cancelled: ${[...new Set(seen.uncancelled)].join(', ')}`);
  const median = (values) => [...values].sort((a, b) => a - b)[Math.floor(values.length / 2)] ?? NaN;
  const intervals = (frames) => frames.slice(1).map((at, i) => at - frames[i]);
  const frame = median(intervals(seen.frames.slice(-60)));
  const summary = (values) => `median ${median(values).toFixed(1)} ms, max ${Math.max(...values).toFixed(1)} ms`;
  const quick = `${summary(latencies)}; browser's delivery ${summary(deliveries)}`;
  // A touch acts in the next frame: allow three frames for a busy CI machine.
  if (Math.max(...latencies) > 3 * Math.max(frame, 16.7)) problems.push(`a touch waited more than three frames (${quick})`);

  // The tap beside a held stick on a slower phone: the CPU four times slower.
  await cdp.send('Emulation.setCPUThrottlingRate', { rate: 4 });
  latencies.length = deliveries.length = 0;
  const framesBefore = (await page.evaluate(() => window.kinetraTouch.frames.length));
  await step('slow: thumb on the stick', 'touchStart', [[6, held]], () => null);
  for (let i = 0; i < 10; ++i) {
    await step(`slow: tap ${i} down`, 'touchStart', [[6, held], [7, middle]], () => null);
    await step(`slow: tap ${i} up`, 'touchEnd', [[7, middle]], (r) => (r.tap ? null : 'no tap beside the held stick'));
  }
  await step('slow: all up', 'touchEnd', [], () => null);
  const slowFrames = (await page.evaluate(() => window.kinetraTouch.frames)).slice(framesBefore);
  const slow = `${summary(latencies)}; browser's delivery ${summary(deliveries)}; frame ${median(intervals(slowFrames)).toFixed(1)} ms`;
  await cdp.send('Emulation.setCPUThrottlingRate', { rate: 1 });

  problems.push(...errors.map((error) => `error: ${error}`));
  const ok = problems.length === 0;
  console.log(`${ok ? 'PASS' : 'FAIL'} touch with two fingers (page to frame ${quick}; frame ${frame.toFixed(1)} ms)`);
  console.log(`  CPU 4x slower: page to frame ${slow}`);
  for (const problem of problems) console.log(`  ${problem}`);
  await context.close();
  return ok;
}
