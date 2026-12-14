// Real touch controls, independent storage and a fixed clock. Fast forward only
// the wait between visits and the open track before each station approach.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { distanceOf, minute } from './rides.js';

export async function rideSaves(browser, url, engine) {
  const context = await browser.newContext({
    viewport: { width: 820, height: 1180 },
    isMobile: true,
    hasTouch: true,
    acceptDownloads: true,
  });
  const key = 'DreamRail.Rides.v1',
    now = 1_800_000_000_000,
    errors = [];
  await context.addInitScript((start) => {
    Date.now = () => Number(localStorage.getItem('testNow') ?? start);
  }, now);
  const p = await context.newPage();
  p.on('pageerror', (e) => errors.push(e.message));
  p.setDefaultTimeout(18000);
  const tap = async (selector) => {
    if (process.env.TRACE_TOUCH) console.log(engine, selector);
    await p.locator(selector).first().tap();
  };
  const home = (name) => tap('[data-ride="' + name + '"]');
  const archives = (name) => tap('#jp-archive [data-j="' + name + '"]');
  const control = (name) => tap('[data-action="' + name + '"]');
  const read = () => p.evaluate((k) => JSON.parse(localStorage.getItem(k)), key);
  const ready = () => p.locator('[data-ride="drive"]').waitFor();
  const away = async (minutes) => {
    await p.goto('about:blank');
    // Change time only after the first page is gone.
    const clock = now + minutes * minute;
    await p.addInitScript((v) => {
      if (location.protocol !== 'about:')
        localStorage.setItem('testNow', String(Math.max(+localStorage.getItem('testNow'), v)));
    }, clock);
    await p.goto(url);
    await ready();
  };
  async function finish(destination) {
    const s = await read(),
      metres = distanceOf(s.route) * 1000;
    await p.evaluate(
      ({ key, metres }) => {
        const data = JSON.parse(localStorage.getItem(key)),
          l = data.lines.find((x) => x.id === data.route);
        l.trip = { position: metres - 7, speed: 7, view: 1, full: false, train: data.train, running: true };
        localStorage.setItem(key, JSON.stringify(data));
      },
      { key, metres },
    );
    await p.reload();
    await home('drive');
    await p.locator('#rr-prize').waitFor({ timeout: 30000 });
    assert.equal(await p.locator('#rr-prize h2').textContent(), destination);
    await control('japan');
    const after = await read();
    assert.equal(after.cash, s.cash + 100);
    assert.equal(after.passive, 0);
  }
  async function saves() {
    await home('settings');
    await home('saves');
    await p.locator('#jp-archive').waitFor();
  }
  async function load(data) {
    await p.locator('#jp-archive input[type=file]').setInputFiles({
      name: 'DreamRail-Rides.json',
      mimeType: 'application/json',
      buffer: Buffer.from(data),
    });
  }
  try {
    await p.goto(url);
    await ready();
    // The map has no continuous animation loop. The wallet must still
    // collect in place, without a gesture, departure or page reload.
    await p.evaluate((stamp) => localStorage.setItem('testNow', String(stamp)), now + minute);
    await p.waitForFunction((k) => JSON.parse(localStorage.getItem(k))?.passive === 1, key);
    assert.equal((await read()).cash, 1);
    await away(27.5);
    assert.equal((await read()).cash, 27);
    await away(28);
    assert.equal((await read()).cash, 28);
    await away(1200);
    await away(3000);
    const full = await read();
    assert.equal(full.cash, 100);
    assert.equal(full.passive, 100);
    assert.equal(await p.locator('#rr-actions button').count(), 1);
    await home('money');
    assert.match(await p.locator('#rr-modal').innerText(), /Full/);
    await home('close');
    await finish('Yokohama');
    await away(4200);
    assert.equal((await read()).cash, 300);
    await finish('Tokyo');
    // A fresh map can build a track and play its chime without fetching
    // any sound recordings or starting the simulator.
    const requests = [];
    const record = (r) => requests.push(r.url());
    p.on('request', record);
    await p.reload();
    await home('tracks');
    await home('preview:3');
    await home('build:3');
    const built = await read();
    p.off('request', record);
    assert.deepEqual(
      requests.filter((url) => /\.mp3$|core\.wasm$/.test(url)),
      [],
    );
    assert.equal(built.lines[1].paid, 200);
    assert.equal(built.cash, 200);
    assert.deepEqual(
      built.lines.map((l) => l.id),
      [1, 3],
    );
    assert.equal(built.route, 3);
    await p.reload();
    await home('lines');
    await home('route:1');
    await home('selectRoute');
    await home('lines');
    await home('route:3');
    await home('selectRoute');
    await away(4300);
    await finish('Chiba');
    await away(4500);
    await finish('Tokyo');
    await home('trains');
    await home('train:C11');
    await home('buy:C11');
    const bought = await read();
    assert.equal(bought.train, 'C11');
    assert.equal(bought.cash, 200);
    await p.locator('#assembly-tour').waitFor();
    assert.match(await p.locator('.works-name').innerText(), /C11/);
    // Let the last shot end naturally. The works are not a new line,
    // a test run, a ride checkpoint or a second payment.
    await p.locator('#assembly-tour input').evaluate((input) => {
      input.value = (+input.max - 1.5).toString();
      input.dispatchEvent(new Event('input'));
    });
    assert.equal(await p.locator('.works-playback strong').innerText(), 'Ready to ride');
    await tap('[data-take="toggle"]');
    await p.locator('#assembly-tour').waitFor({ state: 'hidden', timeout: 7000 });
    assert.deepEqual(await read(), bought);
    await home('drive');
    await p.locator('#loading').waitFor({ state: 'hidden' });
    await p.locator('.rr-go').tap();
    await p.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 6);
    await control('japan');
    const checkpoint = (await read()).lines[1].trip;
    assert.ok(checkpoint.position > 0 && checkpoint.running);
    await home('lines');
    await home('route:1');
    await home('selectRoute');
    await home('drive');
    await p.locator('#loading').waitFor({ state: 'hidden' });
    await control('japan');
    assert.equal((await read()).lines[0].trip.train, 'C11');
    assert.deepEqual((await read()).lines[1].trip, checkpoint);
    await home('lines');
    await home('route:3');
    await home('selectRoute');
    await home('trains');
    await home('train:E233');
    assert.ok(await p.locator('#assembly-tour').isHidden());
    assert.deepEqual((await read()).trains, ['E233', 'C11']);
    await home('drive');
    await p.locator('#loading').waitFor({ state: 'hidden' });
    await control('japan');
    const switched = await read();
    assert.equal(switched.lines[1].trip.train, 'E233');
    assert.ok(switched.lines[1].trip.position >= checkpoint.position);
    await saves();
    await archives('pin');
    await p.locator('#jp-archive .jp-backup').filter({ hasText: 'Pinned' }).waitFor();
    const downloading = p.waitForEvent('download');
    await archives('download');
    const file = await readFile(await (await downloading).path(), 'utf8');
    assert.deepEqual(JSON.parse(JSON.parse(file).data), switched);
    await archives('restart');
    await archives('confirmLoad');
    await p.locator('#jp-archive').waitFor({ state: 'hidden' });
    assert.equal((await read()).lines.length, 1);
    await saves();
    await load(file.replace('C11', 'E5'));
    await p.waitForFunction(() =>
      /could not be read/i.test(document.querySelector('#jp-archive [role=status]')?.innerText),
    );
    assert.equal((await read()).lines.length, 1);
    await load(file);
    await archives('confirmLoad');
    await p.locator('#jp-archive').waitFor({ state: 'hidden' });
    assert.deepEqual(await read(), switched);
    await p.reload();
    await ready();
    assert.deepEqual(await read(), switched);
    assert.deepEqual(errors, []);
    console.log(
      engine,
      'capped return income, station construction, two lines, C11, train swaps and file recovery passed',
    );
  } catch (e) {
    await p
      .screenshot({ path: 'BuildLocal/' + engine + 'RidesSaveFailure.jpg', quality: 90 })
      .catch(() => {});
    console.log(
      (
        await p
          .locator('body')
          .innerText()
          .catch(() => '')
      ).slice(-320),
    );
    throw e;
  } finally {
    await context.close();
  }
}
