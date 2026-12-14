// Exercise the actual map and its event handlers. Each frame supplies a burst
// of motion events like a fast wheel, a high-rate mouse or a two-finger drag.
import assert from 'node:assert/strict';
import { once } from 'node:events';
import { spawn } from 'node:child_process';
import { writeFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes, winterLine } from './routes.js';

const tablet = process.env.TOUCH === 'tablet';
const touch = tablet || !!process.env.TOUCH;
const frames = Number(process.env.FRAMES || 80);
const engine = process.env.BROWSER === 'webkit' ? webkit : chromium;
const slowdown = Number(process.env.CPU_SLOWDOWN || 1);
assert.ok(Number.isFinite(slowdown) && slowdown >= 1, 'CPU_SLOWDOWN must be at least 1');
assert.ok(slowdown === 1 || engine === chromium, 'CPU throttling requires Chrome');
const prefix =
  'BuildLocal/' +
  (process.env.LABEL || 'map') +
  '-' +
  engine.name() +
  (tablet ? '-tablet' : touch ? '-phone' : '-desktop');
const server = process.env.SITE
  ? null
  : spawn('python3', ['Scripts/web_server.py', 'serve', '0'], { stdio: ['ignore', 'pipe', 'inherit'] });
const browser = await launch(engine);
function railway(whole) {
  const s = {
    kind: 'kaitrain2.Rides',
    version: 1,
    cash: 500,
    passive: 0,
    stamp: Date.now(),
    train: 'E233',
    trains: ['E233'],
    route: 1,
    lines: [{ id: 1, rides: 5, reverse: true }],
    sky: 0,
    full: false,
    testing: { enabled: true, trains: [] },
  };
  const towns = new Set(['Tokyo', 'Yokohama']);
  const tracks = new Set([1]);
  while (whole && tracks.size < routes.length) {
    const r = routes.find(
      (r) => !tracks.has(r.id) && (r.id === winterLine || towns.has(r.a) || towns.has(r.b)),
    );
    if (!r) throw new Error('Disconnected route');
    towns.add(r.a);
    towns.add(r.b);
    tracks.add(r.id);
    s.lines.push({ id: r.id, rides: 0, reverse: false, paid: 0 });
  }
  return s;
}
async function run(url, whole) {
  const page = await browser.newPage({
    viewport: tablet
      ? { width: 1180, height: 820 }
      : touch
        ? { width: 390, height: 844 }
        : { width: 1920, height: 1080 },
    isMobile: touch,
    hasTouch: touch,
    deviceScaleFactor: tablet ? 2 : touch ? 3 : 1,
    reducedMotion: 'reduce',
  });
  const errors = [];
  if (slowdown > 1) {
    const session = await page.context().newCDPSession(page);
    await session.send('Emulation.setCPUThrottlingRate', { rate: slowdown });
  }
  page.on('pageerror', (e) => errors.push(e.message));
  await page.addInitScript((s) => {
    localStorage['kaitrain2.Rides.v1'] = JSON.stringify(s);
    const watch = new MutationObserver(() => {
      if (!document.querySelector('#loading[hidden]') || !document.querySelector('[data-ride=drive]')) return;
      window.mapReady = performance.now();
      watch.disconnect();
    });
    watch.observe(document, { subtree: true, attributes: true });
    const ctx = CanvasRenderingContext2D.prototype;
    const request = window.requestAnimationFrame.bind(window);
    window.mapFrames = 0;
    window.paintTimes = [];
    window.requestAnimationFrame = (fn) => {
      window.mapFrames++;
      // Time only callbacks that draw the map. GPU work can continue
      // afterwards, so also record the interval between displayed frames.
      return request((time) => {
        const before = window.mapCounter;
        const start = performance.now();
        fn(time);
        if (window.mapCounter !== before) window.paintTimes.push(performance.now() - start);
      });
    };
    // Count the ocean background once per repaint, even if a pinch
    // moves Tokyo and its label entirely off the screen.
    const prev = ctx.fillRect;
    window.mapCounter = 0;
    ctx.fillRect = function (x, y, ...args) {
      if (this.canvas.id === 'rr-map' && x === 0 && y === 0) window.mapCounter++;
      return prev.call(this, x, y, ...args);
    };
  }, railway(whole));
  await page.goto(url);
  await page.waitForFunction(() => window.mapReady > 0);
  assert.equal(await page.locator('[data-ride=lines]').count(), +whole);
  if (whole) await page.locator('[data-ride=focus]').click();
  await page.evaluate(async () => {
    await Promise.all([...document.images].map((i) => i.decode()));
    await document.fonts.ready;
  });
  await page.waitForTimeout(350);
  const start = await page.evaluate(async () => {
    const frames = window.mapFrames;
    await new Promise((done) => setTimeout(done, 350));
    const entries = performance.getEntriesByType('resource');
    const bytes = entries.reduce((n, r) => n + r.decodedBodySize, 0);
    return {
      idleFrames: window.mapFrames - frames,
      mapMs: Math.round(window.mapReady),
      requests: entries.length,
      bytes,
      assets: entries.map((r) => [new URL(r.name).pathname, r.decodedBodySize, Math.round(r.responseEnd)]),
    };
  });
  const { assets, ...info } = start;
  assert.ok(start.idleFrames < 3, 'Game loop continued on an idle map');
  console.log(whole ? 'Japan' : 'Tokyo', info);
  const mode = whole ? 'japan' : 'tokyo';
  await page.screenshot({ path: prefix + '-' + mode + '.png' });
  const r = await page.locator('#rr-map').boundingBox();
  const x = Math.round(r.x + r.width * 0.55),
    y = Math.round(r.y + r.height * 0.5);
  const records = [];
  for (const gesture of touch ? ['pan', 'zoom', 'pinch'] : ['pan', 'zoom']) {
    await page.mouse.move(x, y);
    if (gesture === 'pan') await page.mouse.down();
    const record = await page.evaluate(
      async ({ x, y, frames, gesture }) => {
        const c = document.querySelector('#rr-map');
        const next = () => new Promise(requestAnimationFrame);
        const times = [],
          cpu = [];
        // Use the same two touch pointers on both engines. Synthetic
        // pointers have no browser capture, so target the canvas directly.
        function fingers(type, angle) {
          const span = 64 + 26 * Math.sin(angle);
          for (const sign of [-1, 1])
            c.dispatchEvent(
              new PointerEvent(type, {
                pointerId: 10 + sign,
                pointerType: 'touch',
                bubbles: true,
                clientX: x + span * sign,
                clientY: y + 12 * Math.sin(2 * angle),
              }),
            );
        }
        if (gesture === 'pinch') {
          c.setPointerCapture = () => {};
          fingers('pointerdown', 0);
        }
        let stamp = await next();
        const first = window.mapCounter;
        window.paintTimes.length = 0;
        for (let i = 0; i < frames; i++) {
          const begin = performance.now();
          for (let step = 1; step <= 3; step++) {
            const a = ((i + step / 3) * Math.PI * 4) / frames;
            if (gesture === 'pan')
              c.dispatchEvent(
                new PointerEvent('pointermove', {
                  bubbles: true,
                  pointerId: 1,
                  pointerType: 'mouse',
                  buttons: 1,
                  clientX: x + 70 * Math.sin(a),
                  clientY: y + 33 * Math.sin(a * 2),
                }),
              );
            else if (gesture === 'pinch') fingers('pointermove', a);
            else
              c.dispatchEvent(
                new WheelEvent('wheel', {
                  clientX: x,
                  clientY: y,
                  cancelable: true,
                  deltaY: -8 * Math.cos(a),
                }),
              );
          }
          cpu.push(performance.now() - begin);
          const now = await next();
          times.push(now - stamp);
          stamp = now;
        }
        if (gesture === 'pinch') {
          fingers('pointerup', 0);
          delete c.setPointerCapture;
        }
        await next();
        const stats = (numbers) => {
          numbers.sort((a, b) => a - b);
          const at = (q) => +numbers[Math.min(numbers.length - 1, Math.floor(numbers.length * q))].toFixed(2);
          return { p50: at(0.5), p95: at(0.95), max: at(1), over25: numbers.filter((t) => t > 25).length };
        };
        return {
          gesture,
          frames,
          interval: stats(times),
          dispatch: stats(cpu),
          paint: stats(window.paintTimes),
          draws: window.mapCounter - first,
        };
      },
      { x, y, frames, gesture },
    );
    if (gesture === 'pan') await page.mouse.up();
    assert.ok(record.draws > 0 && record.draws <= frames, 'Expected at most one redraw per frame');
    records.push(record);
    console.log(mode, JSON.stringify(record));
  }
  assert.deepEqual(errors, []);
  await page.close();
  return { mode, start, records };
}
try {
  const url =
    process.env.SITE ||
    (await once(server.stdout, 'data'))[0].toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
  const report = { browser: browser.version(), slowdown, runs: [] };
  for (const whole of [false, true]) report.runs.push(await run(url, whole));
  await writeFile(prefix + '.json', JSON.stringify(report, null, 2));
} finally {
  await browser.close();
  server?.kill();
}
