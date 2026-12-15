// Optional shop stress test. A new browser context owns all of its saves.
import assert from 'node:assert/strict';
import { steps } from './works-motion.js';

const key = 'kaitrain2.Rides.v1';
const normalize = (text) => text.replace(/\s+/g, ' ').trim().toLowerCase();

export async function purchases(browser, site, engine) {
  const context = await browser.newContext({
    viewport: { width: 390, height: 844 },
    isMobile: true,
    hasTouch: true,
    deviceScaleFactor: 2,
    reducedMotion: 'no-preference',
  });
  const page = await context.newPage(),
    errors = [];
  page.setDefaultTimeout(30000);
  page.on('pageerror', (err) => errors.push(err.message));
  page.on('console', (m) => {
    if (m.type() === 'error' || /INVALID_|OUT_OF_MEMORY/.test(m.text())) errors.push(m.text().slice(0, 180));
  });
  const read = () => page.evaluate((k) => JSON.parse(localStorage.getItem(k)), key);
  const home = (key) =>
    page
      .locator('[data-ride="' + key + '"]')
      .first()
      .tap();
  const take = (key) => page.locator('[data-take="' + key + '"]').tap();
  const shot = (name) =>
    page.screenshot({ path: 'BuildLocal/' + engine + 'Purchase' + name + '.jpg', quality: 92 });
  try {
    await page.goto(site);
    await home('settings');
    await home('unlimited');
    await home('close');
    const saved = await read();
    const models = await page.evaluate(async () => {
      const core = await (await import('./core.mjs')).default();
      return core.catalogue().models.map(({ code, title }) => ({ code, title }));
    });
    const shop = models.filter((m) => !saved.trains.includes(m.code));
    assert.equal(shop.length, models.length - 1);
    const owned = [...saved.trains];
    const tour = page.locator('#assembly-tour');
    for (const [i, { code, title }] of shop.entries()) {
      // A purchase must never overwrite an E5 already partway to Yokohama,
      // even if the player quits while the next train is being built.
      if (i === 1) {
        await home('drive');
        await page.locator('.rr-go').tap();
        await page.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 8);
        await page.locator('[data-action="japan"]').tap();
        await page.locator('[data-ride="drive"]').waitFor();
        saved.lines = (await read()).lines;
        assert.ok(saved.lines[0].trip.position > 0);
      }
      if (i === 5) await page.setViewportSize({ width: 844, height: 390 });
      if (i === 17) await page.setViewportSize({ width: 820, height: 1180 });
      if (i === 30) await page.setViewportSize({ width: 1024, height: 768 });
      await home('trains');
      await home('train:' + code);
      await home('buy:' + code);
      await tour.waitFor();
      owned.push(code);
      const during = await read();
      assert.equal(during.train, code);
      assert.deepEqual(during.trains, owned);
      assert.deepEqual(during.lines, saved.lines);
      assert.equal(normalize(await tour.locator('.works-name b').textContent()), normalize(title));
      const skip = await page.locator('[data-take="finish"]').boundingBox();
      const { width, height } = page.viewportSize();
      assert.ok(
        skip.width >= 44 &&
          skip.height >= 44 &&
          skip.x >= 0 &&
          skip.y >= 0 &&
          skip.x + skip.width <= width + 1 &&
          skip.y + skip.height <= height + 1,
      );
      if (i === 0) {
        for (const [n, [, label]] of steps.entries()) {
          const expected = n === steps.length - 1 ? 'Ready to ride' : label;
          await page.waitForFunction(
            (s) => document.querySelector('.works-playback strong')?.textContent === s,
            expected,
            { timeout: 9500 },
          );
          await page.waitForTimeout(n ? 1110 : 550);
          await shot('Step' + n);
        }
      } else if (i === 1) {
        await take('toggle');
        await page.reload();
      } else if (i === 2) {
        await page.keyboard.press('Escape');
      } else if (i === 3) {
        await page.keyboard.press('Space');
        assert.equal(await tour.locator('[data-take="toggle"]').getAttribute('aria-label'), 'Play');
        await page.keyboard.press('Enter');
      } else if (i === 4) {
        await take('back');
      } else {
        if (process.env.CAPTURE_SHOP) {
          await tour.locator('input').evaluate((slider) => {
            slider.value = '16.9';
            slider.dispatchEvent(new Event('input'));
          });
          await page.waitForTimeout(155);
          await shot('Model' + code);
        }
        await take('finish');
      }
      await tour.waitFor({ state: 'hidden' });
      await page.locator('[data-ride="drive"]').waitFor();
      const after = await read();
      assert.equal(after.train, code);
      assert.deepEqual(after.trains, owned);
      assert.deepEqual(after.lines, saved.lines);
      assert.equal(after.cash, after.passive);
      assert.deepEqual(errors, []);
      console.log(engine, 'factory', i + 1, code);
    }
    await page.reload();
    await home('trains');
    await home('train:' + owned[1]);
    assert.equal(await tour.isVisible(), false);
    assert.equal((await read()).train, owned[1]);
    assert.deepEqual((await read()).trains, owned);
    assert.deepEqual((await read()).lines, saved.lines);
    assert.equal(await page.evaluate(() => localStorage.getItem('kaitrain2.Japan.v1')), null);
    // A player who requests reduced motion gets the train immediately.
    const quiet = await browser.newPage({ reducedMotion: 'reduce' });
    quiet.on('pageerror', (e) => errors.push(e.message));
    try {
      await quiet.goto(site);
      for (const item of ['settings', 'unlimited', 'close', 'trains', 'train:E7', 'buy:E7'])
        await quiet
          .locator('[data-ride="' + item + '"]')
          .first()
          .click();
      await quiet.locator('#rr-alert').waitFor();
      assert.equal(await quiet.locator('#assembly-tour').isVisible(), false);
      assert.equal(await quiet.evaluate((k) => JSON.parse(localStorage.getItem(k)).train, key), 'E7');
      // The 18 recliners use child groups with no material of their own.
      // Check the real ride, where the renderer separates interior glass.
      await quiet.locator('[data-ride="drive"]').click();
      await quiet.locator('.rr-go').click();
      await quiet.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 3);
      await quiet.locator('[data-action="japan"]').click();
      await quiet.locator('[data-ride="drive"]').waitFor();
      assert.equal(
        await quiet.evaluate((k) => JSON.parse(localStorage.getItem(k)).lines[0].trip.train, key),
        'E7',
      );
    } finally {
      await quiet.close();
    }
    assert.deepEqual(errors, []);
    console.log(
      engine,
      shop.length +
        ' new assemblies, complete film, interrupt, checkpoint, skip, reduced motion and reuse passed',
    );
  } catch (e) {
    console.error(errors.slice(-5));
    await shot('Failed').catch(() => {});
    throw e;
  } finally {
    await context.close();
  }
}
