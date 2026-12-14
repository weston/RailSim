// Compare the wait from Drive to Go in fresh browsers. Unlike the
// preloaded route profile this includes the first load of the 3D scene.
// BEFORE_ROOT is a separate checkout with its own staged BuildLocal/Web.
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';
import start from '../BuildLocal/Web/core.mjs';
import { Rides, endpoints } from './rides.js';
import { conditions } from './weather.js';
import { launch } from './launch.mjs';

const { BEFORE_ROOT, REPORT, DEVICE = 'phone', REPEATS = '4' } = process.env;
assert.ok(BEFORE_ROOT, 'Set BEFORE_ROOT to the original build checkout');
const repeats = Number(REPEATS);
assert.ok(Number.isInteger(repeats) && repeats >= 1);
const sizes = { desktop: [2560, 1440, 1], phone: [390, 844, 3], ipad: [1024, 768, 2] };
const [width, height, deviceScaleFactor] = sizes[DEVICE];
const mobile = DEVICE !== 'desktop';
const core = await start({ wasmBinary: await readFile('BuildLocal/Web/core.wasm') });
const { models } = core.catalogue();
const servers = [];
async function serve(cwd) {
  const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
    cwd,
    stdio: ['ignore', 'pipe', 'inherit'],
  });
  servers.push(server);
  const [line] = await once(server.stdout, 'data');
  return line.toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
}

async function measure(url, book) {
  const browser = await launch(mobile ? webkit : chromium);
  try {
    const page = await browser.newPage({
      viewport: { width, height },
      isMobile: mobile,
      hasTouch: mobile,
      deviceScaleFactor,
    });
    const errors = [];
    page.on('pageerror', (e) => errors.push(e.message));
    page.on('response', (r) => {
      if (r.status() >= 400) errors.push(r.url());
    });
    await page.addInitScript((save) => localStorage.setItem('DreamRail.Rides.v1', save), book.save());
    await page.goto(url);
    const drive = page.locator('[data-ride="drive"]').first();
    await drive.waitFor();
    const began = performance.now();
    if (mobile) await drive.tap();
    else await drive.click();
    await page.locator('#loading').waitFor({ state: 'hidden', timeout: 60000 });
    await page.locator('.rr-go').waitFor();
    const ms = Math.round(performance.now() - began);
    assert.deepEqual(await page.locator('.rr-journey b').allTextContents(), endpoints(book.line));
    assert.equal(await page.locator('#rr-bottom').getAttribute('data-camera'), 'Driver');
    const sky = await page.locator('#rr-top .rr-sky').getAttribute('aria-label');
    assert.equal(sky, 'Weather, ' + conditions[book.s.sky].name);
    assert.deepEqual(errors, []);
    return ms;
  } finally {
    await browser.close();
  }
}

try {
  const main = await serve(BEFORE_ROOT);
  const scenery = await serve('.');
  const results = [];
  // Pair the same ticket under each sky. Counterbalance browser order
  // within each sky, and rotate which sky is first on each pass.
  for (let pass = 0; pass < repeats; pass++) {
    for (let i = 0; i < conditions.length; i++) {
      const sky = (i + pass) % conditions.length;
      const book = new Rides(models);
      const trip = book.start(() => (sky + 0.5) / conditions.length);
      assert.equal(trip.sky, sky);
      assert.equal(trip.position, 0);
      const first = (pass + Math.floor(sky / 2)) % 2 === 0;
      const pair = { pass, sky: conditions[sky].name, first: first ? 'main' : 'scenery' };
      const order = first ? [main, scenery] : [scenery, main];
      for (const url of order) pair[url === main ? 'main' : 'scenery'] = await measure(url, book);
      results.push(pair);
      console.log(DEVICE, pass, pair.sky, pair.first, pair.main, pair.scenery);
    }
  }
  if (REPORT) await writeFile(REPORT, JSON.stringify({ device: DEVICE, results }, null, 2));
} finally {
  for (const server of servers) server.kill();
}
