import { createServer } from 'node:http';
import { readFile } from 'node:fs/promises';
import { extname, join, resolve, sep } from 'node:path';
import { chromium } from 'playwright';

const root = resolve(process.argv[2] ?? 'build-web');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = createServer(async (request, response) => {
  const path = join(root, decodeURIComponent(new URL(request.url, 'http://x').pathname));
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

const runs = [
  {
    mode: 'session',
    query: '',
    expect: [
      'kinetra-web-smoke: ok session',
      'kinetra-web-smoke: history ok session',
      'kinetra-web-smoke: session asks to exit',
    ],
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

const browser = await chromium.launch({
  args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--autoplay-policy=document-user-activation-required'],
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
  const missing = run.expect.filter((line) => !lines.some((seen) => seen.startsWith(line)));
  let audio = '';
  if (run.audio) {
    const cdp = await page.context().newCDPSession(page);
    const withoutGesture = async (expression) =>
      (await cdp.send('Runtime.evaluate', { expression, returnByValue: true, userGesture: false })).result.value;
    const state = () => withoutGesture(`Module.SDL2?.audioContext?.state ?? 'no AudioContext'`);
    const turn = async (visibility) => {
      await withoutGesture(`
        Object.defineProperty(document, 'visibilityState', { configurable: true, value: '${visibility}' });
        Object.defineProperty(document, 'hidden', { configurable: true, value: ${visibility === 'hidden'} });
        document.dispatchEvent(new Event('visibilitychange'));`);
      await page.waitForTimeout(500);
      return state();
    };
    const before = await state();
    await turn('hidden');
    const early = await turn('visible');
    await page.keyboard.press('Space');
    await page.waitForTimeout(500);
    const after = await state();
    const hidden = await turn('hidden');
    const shown = await turn('visible');
    audio = `, audio ${before} then ${after} after a key, ${hidden} while hidden, ${shown} when shown again`;
    if (before !== 'suspended' || early !== 'suspended')
      missing.push(`a suspended AudioContext before a key, not ${before} and ${early} after hiding and showing the page`);
    if (after !== 'running') missing.push('a running AudioContext after a key');
    if (hidden !== 'suspended') missing.push('a suspended AudioContext while the page is hidden');
    if (shown !== 'running') missing.push('a running AudioContext when the page is shown again');
  }
  const version = await page.evaluate(() => {
    const gl = document.getElementById('canvas').getContext('webgl2');
    return gl ? gl.getParameter(gl.VERSION) : 'no WebGL 2 context';
  });
  const ok = missing.length === 0 && errors.length === 0 && !lines.some((seen) => seen.includes('FAIL'));
  console.log(`${ok ? 'PASS' : 'FAIL'} ${run.mode} (${version}${audio})`);
  for (const line of lines) console.log(`  ${line}`);
  for (const line of errors) console.log(`  error: ${line}`);
  for (const line of missing) console.log(`  missing: ${line}`);
  failed ||= !ok;
  await page.close();
}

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
      buffer: { width: document.getElementById('canvas').width, height: document.getElementById('canvas').height },
      expected: { width: Math.round(rect.width * devicePixelRatio), height: Math.round(rect.height * devicePixelRatio) },
      scrolls: scroller.scrollHeight > scroller.clientHeight || scroller.scrollWidth > scroller.clientWidth,
    };
  });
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

const standIn = ({ width, height }) => {
  class StandInViewport extends EventTarget {
    constructor() {
      super();
      Object.assign(this, { offsetLeft: 0, offsetTop: 0, width, height, scale: 1 });
    }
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
  await page.addInitScript(standIn, { width: 412, height: 839 });
  await page.goto(base);
  await page.waitForTimeout(500);
  for (const fit of smallerViewports) {
    await page.setViewportSize({ width: fit.layout[0], height: fit.layout[1] });
    if (fit.visual) await page.evaluate((visual) => window.visualViewport.set(...visual), fit.visual);
    await page.waitForTimeout(200);
    const m = await measure(page);
    const problems = fitProblems({ mobile: true }, m);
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
failed = !(await viewCheck(browser)) || failed;
failed = !(await visibilityCheck(browser)) || failed;
failed = !(await hiddenTabCheck()) || failed;
await browser.close();
server.close();
process.exit(failed ? 1 : 0);

async function visibilityCheck(browser) {
  const page = await browser.newPage();
  const problems = [];
  page.on('pageerror', (error) => problems.push(`error: ${error.message}`));
  await page.addInitScript(() => {
    window.showAs = (...states) => {
      for (const state of states) {
        Object.defineProperty(document, 'visibilityState', { configurable: true, value: state });
        Object.defineProperty(document, 'hidden', { configurable: true, value: state === 'hidden' });
        document.dispatchEvent(new Event('visibilitychange'));
      }
    };
    document.addEventListener('DOMContentLoaded', () => {
      window.soundAtFirstTurn = Boolean(window.Module?.SDL2?.audioContext);
      window.showAs('hidden', 'visible');
    });
  });
  await page.goto(base);
  const clock = () =>
    page.evaluate(() => {
      const context = Module.SDL2?.audioContext;
      return { state: context?.state ?? 'no AudioContext', time: context?.currentTime ?? 0 };
    });
  const advances = async () => {
    const from = await clock();
    await page.waitForTimeout(400);
    const to = await clock();
    return to.state === 'running' && to.time > from.time;
  };
  const opened = await page
    .waitForFunction(() => Module.SDL2?.audioContext, null, { timeout: 10000 })
    .then(() => true, () => false);
  if (await page.evaluate(() => window.soundAtFirstTurn)) problems.push('the page had sound before its first turn');
  if (!opened) problems.push('no sound after the page was hidden and shown before it had any');
  await page.keyboard.press('Space');
  await page.waitForTimeout(400);
  if (!(await advances())) problems.push('a key did not start the sound');
  await page.evaluate(() => window.showAs('hidden', 'visible'));
  await page.waitForTimeout(400);
  if (!(await advances())) problems.push('the sound stays off after the page was hidden and shown at once');
  await page.evaluate(() => window.showAs('hidden', 'visible', 'hidden'));
  await page.waitForTimeout(400);
  if (await advances()) problems.push('the sound goes on after the page was hidden, shown and hidden at once');
  console.log(`${problems.length ? 'FAIL' : 'PASS'} visibility: turns before the first sound and turns at once`);
  for (const problem of problems) console.log(`  ${problem}`);
  await page.close();
  return problems.length === 0;
}

async function hiddenTabCheck() {
  const full = await chromium.launch({
    channel: 'chromium',
    args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--autoplay-policy=document-user-activation-required'],
  });
  const problems = [];
  const pause = (ms) => new Promise((done) => setTimeout(done, ms));
  try {
    const cdp = await full.newBrowserCDPSession();
    const { browserContextId } = await cdp.send('Target.createBrowserContext');
    const { targetId } = await cdp.send('Target.createTarget', { url: base, browserContextId });
    const { sessionId } = await cdp.send('Target.attachToTarget', { targetId, flatten: false });
    const waiting = new Map();
    cdp.on('Target.receivedMessageFromTarget', ({ message }) => {
      const reply = JSON.parse(message);
      waiting.get(reply.id)?.(reply);
      waiting.delete(reply.id);
    });
    let last = 0;
    const send = (method, params) =>
      new Promise((done) => {
        waiting.set(++last, done);
        cdp.send('Target.sendMessageToTarget', { sessionId, message: JSON.stringify({ id: last, method, params }) });
      });
    const evaluate = async (expression) =>
      (await send('Runtime.evaluate', { expression, returnByValue: true, userGesture: false })).result?.result?.value;
    const read = () =>
      evaluate(`({ tab: document.visibilityState, frames: window.kinetraFrames,
                   sound: Module.SDL2.audioContext.state, time: Module.SDL2.audioContext.currentTime })`);
    const over = async (ms) => {
      await pause(400);
      const from = await read();
      await pause(ms);
      const to = await read();
      return { tab: to.tab, sound: to.sound, at: to.time, frames: to.frames - from.frames, time: to.time - from.time };
    };
    const deadline = Date.now() + 30000;
    while (!(await evaluate(`Boolean(window.Module?.SDL2?.audioContext)`)) && Date.now() < deadline) await pause(100);
    await evaluate(`window.kinetraFrames = 0;
      (function count() { ++window.kinetraFrames; requestAnimationFrame(count); })();`);
    await send('Input.dispatchKeyEvent', { type: 'keyDown', key: 'a', code: 'KeyA', windowsVirtualKeyCode: 65 });
    await send('Input.dispatchKeyEvent', { type: 'keyUp', key: 'a', code: 'KeyA', windowsVirtualKeyCode: 65 });
    let shown = await over(500);
    if (shown.tab !== 'visible' || shown.sound !== 'running' || shown.time <= 0)
      problems.push(`no running sound in the shown tab: ${JSON.stringify(shown)}`);
    const { targetId: other } = await cdp.send('Target.createTarget', { url: 'about:blank', browserContextId });
    for (const round of ['first', 'second']) {
      await cdp.send('Target.activateTarget', { targetId: other });
      const hidden = await over(500);
      if (hidden.tab !== 'hidden' || hidden.frames !== 0)
        problems.push(`${round} time: the tab was not hidden, so this proves nothing: ${JSON.stringify(hidden)}`);
      if (hidden.sound !== 'suspended' || hidden.time !== 0)
        problems.push(`${round} time: the sound goes on in the hidden tab: ${JSON.stringify(hidden)}`);
      await cdp.send('Target.activateTarget', { targetId });
      shown = await over(500);
      if (shown.tab !== 'visible' || shown.sound !== 'running' || shown.time <= 0 || shown.at <= hidden.at)
        problems.push(`${round} time: the sound does not go on in the tab shown again: ${JSON.stringify(shown)}`);
    }
  } catch (error) {
    problems.push(`error: ${error.message}`);
  }
  await full.close();
  console.log(`${problems.length ? 'FAIL' : 'PASS'} hidden tab: another tab in front pauses the sound, twice`);
  for (const problem of problems) console.log(`  ${problem}`);
  return problems.length === 0;
}

async function viewCheck(browser) {
  const page = await browser.newPage();
  const lines = [];
  const errors = [];
  page.on('console', (message) => (message.type() === 'error' ? errors : lines).push(message.text()));
  page.on('pageerror', (error) => errors.push(error.message));
  await page.goto(`${base}?arg=--view`);
  const views = () => lines.filter((line) => line.startsWith('kinetra-web-smoke: view ')).map((line) => line.split(' ')[2]);
  const until = async (test) => {
    const deadline = Date.now() + 10000;
    while (!test() && Date.now() < deadline && errors.length === 0) await page.waitForTimeout(20);
    return test();
  };
  const problems = [];
  if (!(await until(() => views().length > 0))) problems.push('the view page did not start');
  await page.evaluate(() => {
    for (const place of ['afterbegin', 'beforeend'])
      document.body.insertAdjacentHTML(place, '<button>somewhere to go</button>');
  });
  const focused = () => page.evaluate(() => document.activeElement?.tagName ?? 'nothing');
  const before = await focused();
  const expected = ['2D'];
  for (const next of ['2.5D', '3D', '2D', '2.5D']) {
    expected.push(next);
    await page.keyboard.press('Tab');
    if (!(await until(() => views().length >= expected.length))) problems.push(`TAB did not go to ${next}`);
    const now = await focused();
    if (now !== before) problems.push(`TAB moved the page's focus from ${before} to ${now}`);
  }
  if (views().join() !== expected.join()) problems.push(`views ${views().join()}, expected ${expected.join()}`);
  problems.push(...errors.map((error) => `error: ${error}`));
  console.log(`${problems.length ? 'FAIL' : 'PASS'} view: TAB goes ${views().join(', ')} and the focus stays on ${before}`);
  for (const problem of problems) console.log(`  ${problem}`);
  await page.close();
  return problems.length === 0;
}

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
  const stick = { x: ready[4], y: ready[5] };
  const radius = ready[7];
  const place = { x: ready[9], y: ready[10] };
  const density = ready[15], panel = ready[17];
  if (ready[12] !== 412 || ready[13] !== 915)
    problems.push(`viewport ${ready[12]}x${ready[13]} in window units, expected the 412x915 CSS pixels`);
  if (density !== 1) problems.push(`density ${density} on the web, expected 1: devicePixelRatio is in the drawable`);
  if (Math.abs(panel - Math.min(1.5, 412 / 300, 915 / 420)) > 0.001)
    problems.push(`debug panel scale ${panel}, expected the fit to 412x915 CSS pixels`);
  const cdp = await context.newCDPSession(page);
  const touch = (type, points) =>
    cdp.send('Input.dispatchTouchEvent', {
      type,
      touchPoints: points.map(([id, at]) => ({ id, x: at.x, y: at.y, radiusX: 8, radiusY: 8, force: 1 })),
    });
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
  const step = async (name, type, points, expect) => {
    const before = lines.length;
    const events = await page.evaluate(() => window.kinetraTouch.events.length);
    await touch(type, points);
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
  if (Math.max(...latencies) > 3 * Math.max(frame, 16.7)) problems.push(`a touch waited more than three frames (${quick})`);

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
