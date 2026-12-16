// Drive real trains on the packaged site through the same buttons used on a phone.
import { chromium, webkit } from 'playwright-core';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import assert from 'node:assert/strict';
import { launch } from './launch.mjs';
import { rideSaves } from './ride-saves-test.mjs';
import { renameTest } from './legacy-test.mjs';
import { interruptedDeparture } from './recovery-test.mjs';
import { rideLayout } from './ride-layout-test.mjs';
import { lensTest } from './lens-test.mjs';
import { showroomTest } from './showroom-test.mjs';
import { modelLinks } from './model-links-test.mjs';
import { rideSpeeds } from './ride-speed-test.mjs';
import { rideCurves } from './ride-bends-test.mjs';
import { purchases } from './purchase-test.mjs';
import { weatherChecks } from './weather-test.mjs';
import { backgroundChecks } from './background-test.mjs';
const key = 'kaitrain2.Rides.v1';
const company = 'kaitrain2.Japan.v1';

async function journeys(browser, url, engine, full) {
  const context = await browser.newContext({
    viewport: { width: 390, height: 844 },
    isMobile: true,
    hasTouch: true,
    deviceScaleFactor: 2,
    acceptDownloads: true,
  });
  const page = await context.newPage(),
    errors = [];
  const requests = new Set();
  page.on('request', (r) => requests.add(new URL(r.url()).pathname.split('/').pop()));
  page.setDefaultTimeout(18000);
  page.on('pageerror', (e) => {
    errors.push(e.message);
    console.error(e.stack);
  });
  page.on('console', (m) => {
    if (m.type() === 'error' || /INVALID_|OUT_OF_MEMORY/.test(m.text())) errors.push(m.text().slice(0, 120));
  });
  const tap = async (selector) => {
    if (process.env.TRACE_TOUCH) console.log(engine, selector);
    await page.locator(selector).first().tap();
  };
  const home = (name) => tap('[data-ride="' + name + '"]');
  const drive = (name, i) =>
    tap('[data-action="' + name + '"]' + (i == null ? '' : '[data-value="' + i + '"]'));
  const read = () => page.evaluate((k) => JSON.parse(localStorage.getItem(k)), key);
  const shot = async (name) => {
    await page.waitForTimeout(250);
    await page.screenshot({ path: 'BuildLocal/' + engine + 'Rides' + name + '.jpg', quality: 91 });
  };
  try {
    await page.goto(url);
    await page.locator('[data-ride=drive]').waitFor();
    await shot('First');
    const fresh = await read();
    assert.equal(fresh.lines.length, 1);
    assert.deepEqual(fresh.trains, ['E233']);
    for (const file of [
      'core.wasm',
      'scene.js',
      'route-profile.js',
      'route-stations.js',
      'wayside.js',
      'elevation.js',
      'JapanRelief.bin',
      'Highlands.bin',
      'Peaks.bin',
      'japan.js',
      'three.module.min.js',
      'Daylight.bin',
    ])
      assert.ok(!requests.has(file), 'Loaded before driving: ' + file);
    assert.equal(fresh.cash, 0);
    assert.equal(await page.locator('#rr-actions button').count(), 1);
    assert.ok(await page.locator('#rr-tools').isHidden());
    assert.match(await page.locator('#rr-actions').innerText(), /Yokohama/);
    // Hold one actual map texture while checking that progress is tied
    // to finished work and that the old ticket cannot receive input.
    let release;
    const hold = new Promise((done) => (release = done));
    await page.route(
      '**/asphalt_02_nor_gl_1k.jpg',
      async (r) => {
        await hold;
        await r.continue();
      },
      { times: 1 },
    );
    await home('drive');
    try {
      await page.waitForFunction(() => document.querySelector('#loading progress')?.value > 0.55);
      assert.equal(await page.locator('#rides').evaluate((el) => el.inert), true);
      const stops = await page.locator('.rr-loading-stops span').allTextContents();
      assert.deepEqual(stops, ['Tokyo東京', 'Yokohama横浜']);
      assert.equal(await page.locator('.rr-boarding strong').innerText(), 'E233 Shonan');
      await shot('Boarding');
    } finally {
      release();
    }
    await page.locator('#loading').waitFor({ state: 'hidden' });
    assert.equal(await page.locator('.rr-boarding').count(), 0);
    await shot('Ready');
    const departure = (await read()).lines[0].trip.sky;
    assert.ok(requests.has('hikari.mp3') && requests.has('metal.mp3'));
    assert.equal(requests.has('cicadas.mp3'), departure === 0 || departure === 1);
    assert.equal(requests.has('evening.mp3'), departure === 1 || departure === 2);
    assert.equal(requests.has('rain.mp3'), departure === 3);
    assert.ok(requests.has('core.wasm') && requests.has('scene.js'));
    for (const file of ['route-profile.js', 'route-stations.js', 'wayside.js'])
      assert.ok(requests.has(file), file);
    for (const file of ['route-chubu.js', 'approach-west.js', 'wayside-kit.js'])
      assert.ok(!requests.has(file), file);
    for (const file of ['JapanRelief.bin', 'Highlands.bin', 'Peaks.bin']) assert.ok(requests.has(file), file);
    assert.ok(!requests.has('Seto.bin'));
    for (const name of ['Midori.png', 'Hinode.png', 'Fixtures.png', 'Aobane.png'])
      assert.ok(!requests.has(name), 'Unused station artwork ' + name);
    await drive('journeyPower', 1);
    await page.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 10);
    await shot('Moving');
    const inset = page.locator('#rr-inset');
    const width = (await inset.boundingBox()).width;
    await tap('#rr-inset');
    assert.ok((await inset.boundingBox()).width > width * 1.4);
    const mark = () => inset.locator('i').evaluate((i) => i.style.transform);
    const before = await mark();
    const kph = Number(await page.locator('#kph').innerText());
    await page.waitForFunction(
      (initial) => Number(document.querySelector('#kph')?.textContent) > initial + 2,
      kph,
    );
    assert.notEqual(await mark(), before);
    await shot('Map');
    await tap('#rr-inset');
    assert.equal((await inset.boundingBox()).width, width);
    await drive('journeyPower', 0);
    await drive('japan');
    const braking = (await read()).lines[0].trip;
    assert.equal(braking.running, false);
    assert.ok(braking.speed > 0);
    await page.reload();
    await home('drive');
    await page.locator('#loading').waitFor({ state: 'hidden' });
    await page.waitForFunction(() => document.querySelector('#kph')?.textContent === '0');
    await page.waitForTimeout(850);
    assert.equal(await page.locator('#kph').textContent(), '0');
    await drive('japan');
    const stopped = await read();
    assert.ok(stopped.lines[0].trip.position > 0 && stopped.cash < 100);
    await page.reload();
    await home('drive');
    await page.locator('#loading').waitFor({ state: 'hidden' });
    await drive('journeyPower', 1);
    const camera = page.locator('#rr-bottom');
    const spot = await page.locator('[data-action="views"]').boundingBox();
    for (const [name, view] of [
      ['Outside', 3],
      ['Fly', 6],
      ['Driver', 1],
    ]) {
      await page.touchscreen.tap(spot.x + spot.width / 2, spot.y + spot.height / 2);
      await page.locator('#rr-bottom[data-camera="' + name + '"]').waitFor();
      assert.equal(await page.locator('.rr-shade').count(), 0);
      const saved = (await read()).lines[0].trip;
      assert.equal(saved.view, view);
      assert.equal(saved.running, true);
      await shot(name);
    }
    for (const key of ['2', '4', '5', 'e']) await page.keyboard.press(key);
    assert.equal(await camera.getAttribute('data-camera'), 'Driver');
    await page.keyboard.press('v');
    assert.equal(await camera.getAttribute('data-camera'), 'Outside');
    await page.keyboard.press('1');
    await drive('more');
    assert.equal(await page.locator('[data-action="leave"]').count(), 0);
    const at = await page.locator('#kph').textContent();
    const parked = await mark();
    await page.waitForTimeout(160);
    const pausedDraws = await page.evaluate(async () => {
      const gl = document.querySelector('#world').getContext('webgl2');
      const draw = gl.drawElements;
      let count = 0;
      gl.drawElements = function (...args) {
        count++;
        return draw.apply(this, args);
      };
      try {
        await new Promise((done) => setTimeout(done, 340));
        return count;
      } finally {
        gl.drawElements = draw;
      }
    });
    assert.equal(pausedDraws, 0, 'Rendering continued while paused');
    assert.equal(await page.locator('#kph').textContent(), at);
    assert.equal(await mark(), parked);
    await drive('mapVisibility');
    assert.equal(await inset.count(), 0);
    await drive('mapVisibility');
    assert.equal(await inset.count(), 1);
    await drive('dismiss');
    const skies = ['Sunny', 'Sunset', 'Night', 'Rain', 'Fog', 'Snow'];
    const initial = (await read()).lines[0].trip.sky;
    assert.equal(await page.locator('.rr-sky').getAttribute('aria-label'), 'Weather, ' + skies[initial]);
    await drive('weather');
    await page.keyboard.press('Escape');
    assert.equal(await page.locator('.rr-shade').count(), 0);
    for (let i = 0; i < skies.length; ++i) {
      await drive('weather');
      const tiles = page.locator('.rr-skies button');
      assert.equal(await tiles.count(), skies.length);
      assert.equal(await tiles.nth(i === 0 ? initial : i - 1).getAttribute('aria-pressed'), 'true');
      if (i === 1) {
        await page.waitForFunction(() =>
          [...document.querySelectorAll('.rr-skies img')].every((el) => el.naturalWidth > 0),
        );
        await shot('Skies');
      }
      await drive('sky', i);
      assert.equal(await page.locator('.rr-sky').getAttribute('aria-label'), 'Weather, ' + skies[i]);
      const weather = await read();
      assert.equal(weather.sky, i);
      assert.equal(weather.lines[0].trip.sky, i);
      assert.ok(weather.lines[0].trip.running);
      await page.waitForTimeout(180);
    }
    for (const name of ['cicadas', 'evening', 'rain'])
      assert.ok(requests.has(name + '.mp3'), 'Missing weather recording ' + name);
    await shot('Snow');
    await drive('japan');
    await page.reload();
    await home('drive');
    await page.locator('#loading').waitFor({ state: 'hidden' });
    assert.equal(await page.locator('.rr-sky').getAttribute('aria-label'), 'Weather, Snow');
    await drive('weather');
    await drive('sky', 0);
    for (let i = 0; i < 4; i++) {
      const end = i % 2 ? 'Tokyo' : 'Yokohama';
      if (!full) {
        // Resume the real controller on the final approach for the short CI run.
        await drive('japan');
        await page.evaluate((k) => {
          const d = JSON.parse(localStorage.getItem(k)),
            t = d.lines[0].trip;
          Object.assign(t, { position: 1268, speed: 11, running: true });
          localStorage.setItem(k, JSON.stringify(d));
        }, key);
        await page.reload();
        await home('drive');
      }
      // Read the save in the same frame as the receipt. A station minute
      // can tick over while the browser captures the arrival screenshot.
      await page.evaluate((key) => {
        window.arrivalSave = null;
        const receipt = new MutationObserver(() => {
          if (!document.getElementById('rr-prize')) return;
          window.arrivalSave = JSON.parse(localStorage.getItem(key));
          receipt.disconnect();
        });
        receipt.observe(document.getElementById('transport'), { childList: true });
      }, key);
      await page.locator('#rr-prize').waitFor({ timeout: full ? 160000 : 30000 });
      assert.equal(await inset.count(), 0);
      await shot('Arrival' + i);
      assert.equal(await page.locator('[data-action="explore"]').count(), 0);
      assert.deepEqual(
        (await page.locator('#rr-prize button').allTextContents()).map((s) => s.trim()),
        ['Back to map', 'Drive back'],
      );
      assert.equal(await page.locator('#rr-prize h2').textContent(), end);
      const after = await page.evaluate(() => window.arrivalSave);
      assert.equal(after.lines[0].rides, i + 1);
      assert.equal(after.lines[0].reverse, i % 2 === 0);
      assert.ok(!after.lines[0].trip);
      assert.equal(after.passive, 0);
      assert.ok(after.cash >= (i + 1) * 100 && after.cash < (i + 1) * 115);
      console.log(engine, 'arrived', end, after.cash);
      if (i === 3) break;
      await drive('continue');
      await page.locator('#loading').waitFor({ state: 'hidden' });
      const nextSky = (await read()).lines[0].trip.sky;
      assert.notEqual(nextSky, after.sky);
      assert.equal(await page.locator('.rr-sky').getAttribute('aria-label'), 'Weather, ' + skies[nextSky]);
      assert.ok((await inset.getAttribute('aria-label')).includes(end + ' to '));
      await drive('journeyPower', 1);
    }
    await drive('japan');
    await home('trains');
    const shelf = await page.locator('.rr-model').first().boundingBox();
    assert.ok(shelf.height > 120, 'Train cards must not collapse when the gallery scrolls');
    await shot('Shop');
    assert.equal(await page.locator('[data-ride="train:N700S"] .rr-rating').innerText(), '300 km/h');
    assert.equal(await page.locator('[data-ride="train:N700S"] .rr-cars').innerText(), '16 cars');
    const balance = await read();
    await home('train:N700S');
    assert.match(await page.locator('.rr-detail').innerText(), /16 cars/);
    await shot('Buy');
    await home('buy:N700S');
    // A minute of station income can arrive during the shop screenshot.
    const bought = await read();
    assert.equal(bought.cash - balance.cash, bought.passive - balance.passive - 400);
    const tour = page.locator('#assembly-tour');
    await tour.waitFor();
    assert.match(await tour.locator('.works-name').innerText(), /N700S/);
    assert.equal((await read()).train, 'N700S');
    await tap('[data-take="toggle"]');
    await shot('Assembly');
    await tap('[data-take="finish"]');
    await tour.waitFor({ state: 'hidden' });
    await page.locator('[data-ride="drive"]').waitFor();
    assert.equal((await read()).lines[0].rides, 4);
    assert.equal((await read()).lines[0].trip, undefined);
    await home('tracks');
    await shot('Track');
    assert.equal(await page.locator('[data-ride="build:2"]').count(), 0);
    assert.ok(await page.locator('[data-ride="earn"]').isVisible());
    await home('home');
    await page.reload();
    await page.locator('#rr-cash').waitFor();
    assert.equal((await read()).train, 'N700S');
    await home('drive');
    await page.locator('#loading').waitFor({ state: 'hidden' });
    await drive('journeyPower', 1);
    await page.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 2);
    await shot('N700S');
    await drive('japan');
    assert.equal(await page.evaluate((k) => localStorage.getItem(k), company), null);
    assert.deepEqual(errors, []);
    console.log(engine, 'first train, weather, live map, two round trips, assembly and N700S passed');
    await rideSpeeds(page, engine);
    await rideCurves(page, engine);
    await weatherChecks(page, engine);
    await backgroundChecks(page, engine);
    assert.deepEqual(errors, []);
  } catch (e) {
    await shot('Error').catch(() => {});
    console.log(
      (
        await page
          .locator('body')
          .innerText()
          .catch(() => '')
      ).slice(-380),
    );
    throw e;
  } finally {
    await context.close();
  }
}

const server = process.env.SITE
  ? null
  : spawn('python3', ['Scripts/web_server.py', 'serve', '0'], { stdio: ['ignore', 'pipe', 'inherit'] });
try {
  const site =
    process.env.SITE ||
    (await once(server.stdout, 'data'))[0].toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
  for (const engine of [chromium, webkit]) {
    if (process.env.BROWSER && process.env.BROWSER !== engine.name()) continue;
    const b = await launch(engine);
    try {
      if (process.env.ASSEMBLY_ONLY) {
        await purchases(b, site, engine.name());
        continue;
      }
      if (!process.env.SAVES_ONLY) {
        await modelLinks(b, site, engine.name());
        await showroomTest(b, site, engine.name());
        await lensTest(b, site, engine.name());
        await rideLayout(b, site, engine.name());
        await journeys(b, site, engine.name(), !!process.env.COMPLETE_RIDES);
      }
      if (!process.env.RIDES_ONLY) {
        await renameTest(b, site, engine.name());
        await rideSaves(b, site, engine.name());
        await interruptedDeparture(b, site, engine.name());
      }
    } finally {
      await b.close();
    }
  }
} finally {
  server?.kill();
}
