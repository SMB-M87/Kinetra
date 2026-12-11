// Runs the browser smoke test of the web build (tests/web_smoke.cpp) in headless Chromium:
// serves the build directory, opens the page once through run_session() and once through
// run_launcher(), and fails unless each prints its `ok` line without a console error. The
// session page also checks that a key resumes the AudioContext its first sound made suspended.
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
await browser.close();
server.close();
process.exit(failed ? 1 : 0);
