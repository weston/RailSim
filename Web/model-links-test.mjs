import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';

export async function modelLinks(browser, url, engine) {
  const page = await browser.newPage({
    viewport: { width: 390, height: 844 },
    hasTouch: true,
    isMobile: true,
    serviceWorkers: 'block',
    reducedMotion: 'reduce',
  });
  const errors = [],
    seen = new Set();
  page.on('pageerror', (error) => errors.push(error.message));
  page.on('request', (r) => seen.add(new URL(r.url()).pathname.split('/').pop()));
  page.setDefaultTimeout(24000);
  const open = async (code) => {
    await page.locator('#rr-exhibit[data-ready][data-bookmark="#train=' + code + '"]').waitFor();
    assert.ok(await page.locator('#rr-exhibit .rr-caption h2').isVisible());
  };
  const action = (id) => page.locator('[data-model="' + id + '"]').tap();
  const closed = () => page.locator('#rr-exhibit').waitFor({ state: 'detached' });
  const select = (hash) => page.evaluate((v) => (location.hash = v), hash);
  const save = () => page.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']));
  try {
    await page.clock.setFixedTime(new Date());
    await page.goto(url + '#train=885');
    await open('885');
    assert.ok(await page.locator('#rr-tools').isHidden());
    const start = await save();
    assert.deepEqual(start.trains, ['E233']);
    await action('partition');
    await page.locator('#rr-exhibit canvas').focus();
    await page.keyboard.press('Enter');
    await page.keyboard.press('ArrowLeft');
    await open('885');
    await select('#train=Max16');
    await open('Max16');
    await action('join');
    await action('close');
    await closed();
    assert.equal(new URL(page.url()).hash, '');
    assert.ok(await page.locator('[data-ride=drive]').isVisible());
    assert.ok(await page.locator('#rr-tools').isHidden());
    assert.deepEqual(await save(), start);
    // No ticket, purchase, permanent setting or demand to download the
    // landscape can follow from a bookmark, including a malformed one.
    await select('#train=N700S&buy=1');
    await page.waitForTimeout(120);
    assert.equal(await page.locator('#rr-exhibit').count(), 0);
    await select('#train=0');
    await open('0');
    await page.keyboard.press('Escape');
    await closed();
    assert.deepEqual(await save(), start);
    assert.ok(!seen.has('scene.js'));
    const book = await page.evaluate(async () => {
      const { Rides } = await import('./rides.js');
      const core = await (await import('./core.mjs')).default();
      const { models } = core.catalogue();
      const r = new Rides(models);
      Object.assign(r.start(), { position: 331, speed: 10, sky: 2 });
      localStorage['kaitrain2.Rides.v1'] = r.save();
      return models.map((m) => m.code);
    });
    await page.reload();
    await page.getByRole('button', { name: 'Continue to Yokohama' }).waitFor();
    const parked = await save();
    await select('#train=001');
    await open('001');
    await page.reload();
    await open('001');
    await action('close');
    await closed();
    assert.deepEqual(await save(), parked);
    // Addresses copied from the normal shop open the same model.
    const tap = (id) =>
      page
        .locator('[data-ride="' + id + '"]')
        .first()
        .tap();
    await tap('settings');
    await tap('unlimited');
    await tap('close');
    await tap('trains');
    await tap('look:E5');
    await open('E5');
    assert.equal(new URL(page.url()).hash, '#train=E5');
    await action('close');
    await closed();
    assert.equal(new URL(page.url()).hash, '');
    assert.ok(await page.locator('.rr-shelf').isVisible());
    assert.deepEqual((await save()).lines, parked.lines);
    const guide = await readFile(new URL('../Docs/Fleet.md', import.meta.url), 'utf8');
    const links = [
      ...guide.matchAll(
        /^\| (\d+) \| \[[^\]]+\]\(https:\/\/weston\.github\.io\/kaitrain2\/#train=([A-Za-z0-9]+)\)/gm,
      ),
    ];
    assert.equal(links.length, book.length);
    assert.equal(new Set(links.map((m) => m[2])).size, book.length);
    for (const [, key, name] of links) assert.equal(book[Number(key)], name);
    assert.deepEqual(errors, []);
    console.log(
      engine,
      book.length,
      'model links, first trip, switching, close, malformed URL and parked ride passed',
    );
  } finally {
    await page.close();
  }
}
