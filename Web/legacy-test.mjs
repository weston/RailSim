import assert from 'node:assert/strict';

// A player arrives from the original Pages path with all three slots, a
// custom train, an unfinished ride and a pinned file. Boot the real game
// twice so a regression that copies the old save over new play is visible.
export async function renameTest(browser, url, engine) {
  const page = await browser.newPage({ hasTouch: true, viewport: { width: 390, height: 844 } });
  const errors = [];
  page.on('pageerror', (e) => errors.push(e.message));
  try {
    await page.route('**/game.js', (r) => r.fulfill({ body: '', contentType: 'text/javascript' }));
    await page.goto(url);
    await page.unroute('**/game.js');
    const before = await page.evaluate(async () => {
      const { Rides } = await import('./rides.js');
      const { Network } = await import('./network.js');
      const { backup, decode } = await import('./saves.js');
      const core = await (await import('./core.mjs')).default();
      const { models } = core.catalogue();
      const r = new Rides(models);
      r.unlimited = true;
      r.buyTrain('N700S');
      r.build(3);
      Object.assign(r.start(), { position: 195, speed: 13 });
      const ride = r.save().replace('kaitrain2.Rides', 'DreamRail.Rides');
      const japan = new Network(models);
      japan.s.rate = 0;
      const midori = core.save().replace('kaitrain2Company', 'DreamRailCompany');
      const entries = [japan.save(), midori, ride];
      const keys = ['DreamRail.Japan.v1', 'DreamRail.Midori.company-v2', 'DreamRail.Rides.v1'];
      for (let i = 0; i < entries.length; i++) localStorage.setItem(keys[i], entries[i]);
      localStorage.setItem('DreamRail.muted', 'true');
      localStorage.setItem('DreamRail.hideRideMap', 'true');
      localStorage.setItem('DreamRail.quality', 'light');
      localStorage.setItem('kaitrain2.quality', 'high');
      const pinned = { ...backup(2, ride), format: 'DreamRail.backup.v1', pin: true, reason: 'Pinned' };
      const slotNames = entries.map((row) => decode(row).company);
      let bad = false;
      try {
        decode(JSON.stringify({ ...pinned, data: ride + ' ' }));
      } catch {
        bad = true;
      }
      await new Promise((resolve, reject) => {
        const request = indexedDB.open('DreamRail.Saves', 1);
        request.onupgradeneeded = () =>
          request.result.createObjectStore('copies', { autoIncrement: true, keyPath: 'id' });
        request.onerror = () => reject(request.error);
        request.onsuccess = () => {
          const db = request.result,
            tx = db.transaction('copies', 'readwrite');
          tx.objectStore('copies').add(pinned);
          tx.oncomplete = () => {
            db.close();
            resolve();
          };
          tx.onabort = () => reject(tx.error);
        };
      });
      return { slotNames, ride, bad };
    });
    assert.deepEqual(before.slotNames, ['Japan', 'Midori', 'Rides']);
    assert.equal(before.bad, true);
    await page.reload();
    const menu = async () => {
      await page.locator('[data-ride="settings"]').tap();
      await page.locator('[data-ride="saves"]').tap();
      const pins = page.locator('.jp-backup').filter({ hasText: 'Pinned' });
      await pins.first().waitFor();
      assert.equal(await pins.count(), 1);
      return pins.first();
    };
    await page.locator('[data-ride=drive]').waitFor();
    assert.match(await page.title(), /^kaitrain2/);
    assert.equal((await page.locator('#rr-mark .brand').textContent()).trim(), 'kaitrain2');
    const progress = await page.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']));
    assert.equal(progress.kind, 'kaitrain2.Rides');
    assert.equal(progress.train, 'N700S');
    assert.equal(progress.route, 3);
    assert.equal(progress.lines[1].trip.position, 195);
    assert.deepEqual(
      await page.evaluate(() =>
        ['muted', 'hideRideMap', 'quality'].map((k) => localStorage['kaitrain2.' + k]),
      ),
      ['true', 'true', 'high'],
    );
    await (await menu()).tap();
    await page.locator('#jp-archive [data-j=confirmLoad]').waitFor();
    await page.reload();
    await menu();
    await page.goto(url.split('?')[0] + '?mode=tycoon');
    await page.waitForFunction(
      () => localStorage['kaitrain2.Japan.v1'] && localStorage['kaitrain2.Midori.company-v2'],
    );
    assert.equal(await page.evaluate(() => JSON.parse(localStorage['kaitrain2.Japan.v1']).rate), 0);
    assert.match(
      await page.evaluate(() => localStorage['kaitrain2.Midori.company-v2']),
      /^kaitrain2Company 2/,
    );
    await page.evaluate(() => {
      const key = 'kaitrain2.Rides.v1';
      const current = JSON.parse(localStorage[key]);
      current.lines[1].trip.position = 260;
      localStorage[key] = JSON.stringify(current);
    });
    await page.goto(url);
    await page.locator('[data-ride=drive]').waitFor();
    assert.equal(
      await page.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']).lines[1].trip.position),
      260,
    );
    assert.equal(await page.evaluate(() => localStorage['DreamRail.Rides.v1']), before.ride);
    assert.deepEqual(errors, []);
    console.log(
      engine,
      'original ride, fleet, companies, preferences, file checksums and single pinned copy passed',
    );
  } finally {
    await page.close();
  }
}
