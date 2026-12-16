import assert from 'node:assert/strict';
import { readdir } from 'node:fs/promises';

// Start the default game cold with network access disabled. This must work in
// both the cached Pages app and the standalone file.
export async function offlineRide(page, url) {
  await page.goto(url);
  const train = page.locator('.rr-portrait img');
  await train.evaluate((img) => img.decode());
  assert.ok(await train.evaluate((img) => img.naturalWidth > 720));
  const cash = () => page.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']));
  const fresh = await cash();
  assert.equal(fresh.lines[0].id, 1);
  assert.equal(fresh.cash, 0);
  await page.locator('[data-ride="drive"]').click();
  await page.locator('#loading').waitFor({ state: 'hidden' });
  await page.locator('.rr-go').click();
  await page.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 5);
  // All five train sounds plus the three optional recordings must decode
  // offline. Sunset uses cicadas and evening birds, rain uses the last clip.
  for (const [sky, count] of [
    [1, 7],
    [3, 8],
  ]) {
    await page.locator('[data-action="weather"]').click();
    await page.locator('[data-action="sky"][data-value="' + sky + '"]').click();
    await page.waitForFunction((n) => window.decodedSound >= n, count);
  }
  assert.equal(await page.evaluate(() => window.decodedSound), 8);
  await page.locator('#rr-top [data-action="japan"]').click();
  await page.reload();
  await page.locator('[data-ride="drive"]').waitFor();
  const saved = await cash();
  assert.ok(saved.lines[0].trip.position > 0);
  assert.equal(saved.lines[0].trip.running, true);
  assert.match(await page.locator('#rr-actions').innerText(), /Continue to Yokohama/);
  // The factory uses the packaged meshes and audio, even on a cold launch.
  // It never needs the optional video on Pages.
  const home = (id) =>
    page
      .locator('[data-ride="' + id + '"]')
      .first()
      .click();
  for (const id of ['settings', 'unlimited', 'close', 'trains', 'train:EF210', 'buy:EF210']) await home(id);
  const tour = page.locator('#assembly-tour');
  await tour.waitFor();
  assert.match(await tour.locator('.works-name').textContent(), /EF210/);
  await page.waitForFunction(() => Number(document.querySelector('#assembly-tour input')?.value) > 0.2);
  await tour.locator('[data-take="finish"]').click();
  await page.locator('[data-ride="drive"]').waitFor();
  await page.reload();
  await page.locator('[data-ride="drive"]').waitFor();
  const bought = await cash();
  assert.equal(bought.train, 'EF210');
  assert.deepEqual(bought.trains, ['E233', 'EF210']);
  assert.deepEqual(bought.lines, saved.lines);
  assert.equal(await tour.isVisible(), false);
  // Gallery links must stay in the installed or embedded game while offline.
  await page.evaluate(() => (location.hash = 'trains'));
  const gallery = page.locator('#rr-modal[data-view=gallery][open]');
  const sonic = gallery.locator('a[href="#train=885"]');
  await sonic.locator('img').evaluate((img) => img.decode());
  await sonic.click();
  await page.locator('#rr-exhibit[data-ready]').waitFor();
  await page.locator('[data-model="partition"]').click();
  await page.locator('[data-model=close]').click();
  await page.waitForURL(url + '#trains');
  await gallery.locator('[data-ride=close]').click();
  await page.waitForURL(url);
  assert.deepEqual((await cash()).lines, bought.lines);
  // Check decoding through both the embedded URLs and the installed
  // cache. A missing window view otherwise leaves an empty workshop.
  const windows = (await readdir('Art/Spots')).filter((file) => file.endsWith('.webp'));
  assert.ok(windows.includes('beppu.webp') && windows.includes('miyajima-moon.webp'));
  await page.evaluate(async (files) => {
    for (const file of files) {
      const path = 'Art/Spots/' + file;
      const img = new Image();
      img.src = globalThis.kaitrain2Files?.[path] ?? path;
      await img.decode();
      if (img.width < 2048 || img.height !== Math.ceil(img.width / Math.PI / 16) * 16)
        throw Error('Bad window panorama ' + file);
    }
  }, windows);
}
