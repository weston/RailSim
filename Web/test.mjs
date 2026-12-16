// Runs the public distribution on an isolated loopback port with a fresh browser profile.
import { campaignTest } from './campaign-test.mjs';
import { comfortTest, paceTest } from './comfort-test.mjs';
import { soundChecks } from './sound-test.mjs';
import { textureChecks } from './texture-test.mjs';
import { stopInputTest } from './stopping-test.mjs';
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';

const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
  stdio: ['ignore', 'pipe', 'inherit'],
});
let browser;
try {
  const [line] = await once(server.stdout, 'data');
  const url = line.toString().match(/http:\/\/127.0.0.1:\d+\//)[0] + '?mode=tycoon';
  const safariEngine = process.env.BROWSER === 'webkit';
  const prefix = 'BuildLocal/' + (safariEngine ? 'WebKit' : 'Chrome');
  browser = await launch(safariEngine ? webkit : chromium);
  await textureChecks(browser);
  const page = await browser.newPage({ viewport: { width: 1360, height: 820 } });
  page.setDefaultTimeout(30000);
  const errors = [];
  page.on('pageerror', (e) => {
    errors.push(e.message);
    console.error(e);
  });
  page.on('console', (message) => {
    if (message.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(message.text())) {
      errors.push(message.text());
      console.error(message.text().slice(0, 280));
    }
  });
  page.on('response', (response) => {
    if (response.status() >= 400) errors.push(response.url());
  });
  const action = (name, n) =>
    page.locator('[data-action="' + name + '"]' + (n === undefined ? '' : '[data-value="' + n + '"]'));
  const click = (name, n) => action(name, n).click();
  const shot = async (name) => {
    await page.waitForTimeout(220);
    await page.screenshot({ path: prefix + name + '.jpg', quality: 92 });
  };
  const ready = () => page.waitForSelector('#loading', { state: 'hidden' });
  const start = Date.now();
  await page.goto(url);
  await ready();
  console.log('Startup to Japan map:', Date.now() - start, 'ms');
  await soundChecks(page);
  await comfortTest(page);
  await stopInputTest(browser, url);
  await campaignTest(page, shot);
  await paceTest(page);
  await page.locator('[data-j="fleet"]').first().click();
  await page.locator('[data-j="midori"]').click();
  await page.waitForSelector('#cash');
  await shot('Company');
  assert.equal(await page.textContent('#cash'), '¥185,000');
  await click('rate', 0);
  await click('gallery');
  await shot('Trains');
  let total = 0;
  for (let i = 0; i < 6; i++) {
    await click('group', i);
    const cards = page.locator('.card');
    total += await cards.count();
    await page.waitForFunction(() =>
      [...document.querySelectorAll('.card img')].every((img) => img.naturalWidth),
    );
  }
  assert.equal(total, 70);
  await click('group', 1);
  await click('select', 20);
  await shot('Steam');
  assert.match(await page.innerText('.preview'), /D51/);
  assert.equal(await page.locator('input,textarea').count(), 0);
  await click('cancel');
  assert.match(await page.innerText('.showcase'), /E5/);
  await click('gallery');
  await click('select', 3);
  await click('finish');
  await click('purchase');
  await click('purchase');
  assert.match(await page.textContent('.service'), /N700S/);
  await click('rate', 3);
  await page.waitForFunction(() => document.querySelector('#sales').textContent !== '¥0');
  await click('rate', 0);
  console.log('Gallery, model confirmation, line purchase and passenger income passed');
  await shot('Service');
  await click('ride', 0);
  await click('sound');
  assert.equal(await page.evaluate(() => localStorage.getItem('kaitrain2.muted')), 'true');
  await click('sound');
  assert.equal(await page.evaluate(() => localStorage.getItem('kaitrain2.muted')), 'false');
  await shot('Seat');
  await click('view', 1);
  await shot('Cab');
  await click('view', 3);
  await shot('Chase');
  await click('options');
  assert.equal(await action('dragDirection', 0).getAttribute('aria-pressed'), 'true');
  await click('dragDirection', 1);
  await page.getByRole('button', { name: 'Done' }).click();
  await click('manage');
  await click('gallery');
  await click('group', 5);
  await click('select', 45);
  await click('finish');
  await click('rate', 3);
  await page.waitForSelector('.buy:enabled');
  await click('purchase');
  await page.waitForFunction(() => / [1-9]\d* t today/.test(document.querySelector('#carried').textContent));
  await click('rate', 0);
  await shot('Freight');
  await page.reload();
  await ready();
  await page.locator('[data-j="fleet"]').first().click();
  await page.locator('[data-j="midori"]').click();
  await page.waitForSelector('#cash');
  assert.equal(await page.locator('.service').count(), 2);
  assert.match(await page.innerText('#panel'), /EH500/);
  assert.equal(await page.locator('#notice:visible').count(), 0);
  await click('options');
  assert.equal(await action('dragDirection', 1).getAttribute('aria-pressed'), 'true');
  await click('dragDirection', 0);
  await page.getByRole('button', { name: 'Done' }).click();
  console.log('Freight operation, camera handoff and autosave reload passed');
  await click('test');
  await click('gallery');
  await click('group', 0);
  await click('select', 0);
  await click('finish');
  await click('action');
  await action('view', 1).waitFor();
  await click('view', 1);
  assert.match(await page.textContent('#hint'), /↑\s+Power\s+↓\s+Brake/);
  const fps = await page.evaluate(async () => {
    const intervals = [];
    let last = await new Promise(requestAnimationFrame);
    while (intervals.length < 60) {
      const now = await new Promise(requestAnimationFrame);
      intervals.push(now - last);
      last = now;
    }
    intervals.sort((a, b) => a - b);
    return [intervals[29], intervals[56]].map((v) => v.toFixed(1));
  });
  console.log('Cab frame intervals at 1360×820, median and p95 in ms:', fps);
  await page.keyboard.down('ArrowUp');
  await page.waitForFunction(() => Number(document.querySelector('#kph').textContent) > 5);
  await page.keyboard.up('ArrowUp');
  await page.keyboard.down('ArrowDown');
  await page.waitForFunction(() => document.querySelector('#kph').textContent === '0');
  await page.keyboard.up('ArrowDown');
  await click('auto');
  await page.waitForFunction(() => Number(document.querySelector('#kph').textContent) > 5);
  await click('home');
  await click('manage');
  await click('rate', 0);
  await page.setViewportSize({ width: 390, height: 844 });
  await shot('Phone');
  await click('gallery');
  await shot('SmallGallery');
  assert.equal(
    await page.evaluate(
      () => document.querySelector('.cards').scrollWidth <= document.querySelector('.cards').clientWidth + 1,
    ),
    true,
  );
  await click('back');
  await click('drive', 1);
  await shot('PhoneCab');
  await click('manage');
  await click('options');
  await click('quality');
  await page.getByRole('button', { name: 'Done' }).click();
  await page.evaluate(() => localStorage.setItem('kaitrain2.Midori.company-v2', 'broken save'));
  await page.reload();
  await ready();
  await page.locator('[data-j="fleet"]').first().click();
  await page.locator('[data-j="midori"]').click();
  await page.waitForSelector('#cash');
  await page.waitForSelector('#notice:visible');
  await click('purchase');
  assert.equal(await page.evaluate(() => localStorage.getItem('kaitrain2.Midori.company-v2')), 'broken save');
  assert.deepEqual(errors, []);
  console.log('Boarding, acceleration, braking, Auto and narrow viewport passed');
  // Validate the shipped Wasm interface independently of UI frame timing.
  const result = await page.evaluate(async () => {
    const core = await (await import('./core.mjs')).default();
    const check = (ok, msg) => {
      if (!ok) throw Error(msg);
    };
    check(!core.restore('bad data'), 'Invalid company accepted');
    check(core.command('factory', 0), 'Cannot open picker');
    check(!core.command('describe', 0) && !core.command('cycle', 1), 'Editor controls still active');
    let triangles = 0;
    const roster = core.catalogue();
    for (const [i, model] of roster.models.entries()) {
      check(core.command('select', i), 'Unknown model');
      const cars = core.assemble(0);
      check(cars.length === model.cars, 'Wrong count for ' + model.code);
      if (roster.families[model.family] !== 'Steam') {
        const { wiper, sweep } = cars[0];
        check(wiper?.length === 13 && sweep.reach > 0, 'Missing sweep for ' + model.code);
        check(sweep.top > sweep.bottom && Number.isFinite(sweep.offset), 'Invalid glass on ' + model.code);
        check(sweep.rake > 0 === ['0', '200'].includes(model.code), 'Wrong V screen on ' + model.code);
        check(
          sweep.parkRight === ['700', 'RailStar', '800', '923', 'E4', 'Max16'].includes(model.code),
          'Wrong wiper park on ' + model.code,
        );
        const shape = (pose) =>
          pose.map((part) => [part.id, part.vertices.length, part.indices.length]).join();
        const start = shape(wiper[0]);
        check(
          start.length && wiper.every((pose) => shape(pose) === start),
          'Unmatched sweep on ' + model.code,
        );
      }
      if (
        ['103', '201', '205', 'G1000','G1140', 'OM400', 'KiHa40', 'E233', 'Chuo', 'E235', '323'].includes(model.code)
      ) {
        const { sign, wiper, sweep } = cars[0];
        check(sign && sign.destination.width > 0.5 && sign.number.width > 0.25, 'Missing route board');
        check(wiper?.length === 13 && sweep.offset > sweep.reach, 'Invalid local wiper linkage');
      }
      if (model.code === 'D51') {
        const parts = cars[0].parts;
        const drivers = parts.slice(1, 5);
        check(
          drivers[0] === drivers[2] &&
            drivers[2] === drivers[3] &&
            new Set([drivers[0], drivers[1], parts[0]]).size === 3,
          'D51 needs a pilot, a heavier main driver and one shared coupled wheel mesh',
        );
      }
      if (['GSE', 'VSE', 'LSE'].includes(model.code)) {
        const { wiper, sweep } = cars[0];
        check(wiper?.length === 13 && sweep.upright && !sweep.pair, 'Missing upper cab sweep');
        check(sweep.bottom > 3.4 && sweep.top > 4 && sweep.tip > 0, 'Observation window wiper mismatch');
      }
      const seats = cars.reduce((sum, c) => sum + (c.seats?.length ?? 0) / 4, 0);
      check(model.freight ? !seats : seats > 0, 'Invalid seating on ' + model.code);
      if (model.code === 'N700S') check(seats === model.capacity, 'Unmatched N700S capacity');
      for (const c of cars)
        if (c.seats)
          check(
            c.seats.length % 4 === 0 && c.seats.every(Number.isFinite),
            'Invalid seat anchor on ' + model.code,
          );
      let frames = 0;
      for (const car of cars) {
        frames += 1 + car.parts.length;
        for (const part of [car.body, car.windows, car.pantograph, ...car.parts].filter(Boolean).flat()) {
          check(part.vertices.length % 8 === 0 && part.indices.length % 3 === 0, 'Invalid buffers');
          triangles += part.indices.length / 3;
        }
      }
      const pose = core.pose(0);
      check(
        pose.length === frames * 16 + 3 && pose.every(Number.isFinite),
        'Invalid transforms for ' + model.code,
      );
      check(core.samples(48000, true).every(Number.isFinite), 'Invalid audio');
    }
    return triangles;
  });
  assert(result > 10000);
  console.log(
    `All ${total} browser assemblies, moving parts and audio blocks passed.`,
    result,
    'triangles in total',
  );
} finally {
  await browser?.close();
  server.kill();
}
