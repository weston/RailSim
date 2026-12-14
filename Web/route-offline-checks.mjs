// Restore real tickets created with an earlier build. Start a fresh browser
// context each time and use the unmodified controls in the standalone file.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { resolve } from 'node:path';
import { pathToFileURL } from 'node:url';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';
import { highlight } from './route-frames.mjs';

const { BEFORE_BUILD = 'BuildLocal/Before', ROUTES, BROWSER } = process.env;
const file = (name) => pathToFileURL(resolve(BEFORE_BUILD, name));
const { default: start } = await import(file('core.mjs'));
const { Rides, rideKm, endpoints } = await import(file('rides.js'));
const { conditions } = await import(file('weather.js'));
const { routes } = await import(file('routes.js'));
const core = await start({ wasmBinary: await readFile(file('core.wasm')) });
const { models } = core.catalogue();
const fleet = new Rides(models);
fleet.unlimited = true;
while (fleet.offers.length) assert.ok(fleet.build(fleet.offers[0].id));
for (const { code } of models) if (!fleet.s.trains.includes(code)) assert.ok(fleet.buyTrain(code));
assert.equal(fleet.s.lines.length, routes.length);

const key = 'DreamRail.Rides.v1';
const ids = ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
const original = fleet.save();
const url = pathToFileURL('BuildLocal/DreamRail.html').href;
const mobile = BROWSER === 'webkit';
const browser = await launch(mobile ? webkit : chromium);
const restored = new Set();
try {
  for (const id of ids) {
    for (const reverse of [false, true]) {
      const book = new Rides(models);
      const code = models[(id + (reverse ? 23 : 0)) % models.length].code;
      assert.ok(book.read(original) && book.chooseLine(id) && book.chooseTrain(code));
      if (book.line.reverse !== reverse) assert.ok(book.swap());
      const trip = book.start(() => 0);
      const view = reverse ? 3 : 1;
      const percent = highlight(id, reverse);
      trip.sky = book.s.sky = (id + Number(reverse)) % conditions.length;
      const position = rideKm(id, trip) * 10 * percent;
      assert.ok(book.update(trip, { view, position, speed: 0, auto: false }));

      // WebKit's offline emulation blocks file navigation too. Reject
      // network requests explicitly on both engines.
      const page = await browser.newPage({
        offline: !mobile,
        viewport: mobile ? { width: 390, height: 844 } : { width: 1280, height: 720 },
        isMobile: mobile,
        hasTouch: mobile,
        deviceScaleFactor: mobile ? 3 : 1,
      });
      const errors = [];
      page.on('pageerror', (e) => errors.push(e.message));
      page.on('request', (r) => {
        if (/^https?:/.test(r.url())) errors.push(r.url());
      });
      await page.route(/^https?:/, (r) => r.abort());
      await page.addInitScript(([key, save]) => localStorage.setItem(key, save), [key, book.save()]);
      const press = (selector) => page.locator(selector)[mobile ? 'tap' : 'click']();
      await page.goto(url);
      await press('[data-ride="drive"]');
      await page.locator('.rr-go').waitFor();
      assert.deepEqual(await page.locator('.rr-journey b').allTextContents(), endpoints(book.line));
      assert.equal(
        await page.locator('#rr-bottom').getAttribute('data-camera'),
        reverse ? 'Outside' : 'Driver',
      );
      assert.equal(
        await page.locator('#rr-top .rr-sky').getAttribute('aria-label'),
        'Weather, ' + conditions[trip.sky].name,
      );
      const at = await page.locator('#rr-track').evaluate((el) => parseFloat(el.style.width));
      assert.ok(Math.abs(at - percent) < 0.001, [id, reverse, at, percent].join(' '));
      await press('.rr-go');
      await page.waitForFunction(
        (initial) => parseFloat(document.querySelector('#rr-track')?.style.width) > initial + 0.001,
        at,
      );
      await press('#rr-top [data-action="japan"]');
      await page.locator('[data-ride="drive"]').waitFor();
      // The previous build can still read the updated position and ticket.
      assert.ok(book.read(await page.evaluate((k) => localStorage.getItem(k), key)));
      assert.equal(book.line.id, id);
      assert.equal(book.line.reverse, reverse);
      assert.equal(book.s.train, code);
      assert.equal(book.line.trip.metres, trip.metres);
      assert.ok(book.line.trip.position > position);
      assert.deepEqual(errors, []);
      restored.add(code);
      await page.close();
      console.log(id, reverse ? 'back' : 'out', code, percent);
    }
  }
  if (!ROUTES) assert.equal(restored.size, models.length);
  console.log(
    browser.browserType().name(),
    ids.length * 2,
    'offline resumes,',
    restored.size,
    'formations and no network requests',
  );
} finally {
  await browser.close();
}
