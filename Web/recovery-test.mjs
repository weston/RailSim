// Drop one request after the map is fully playable. Failed imports and
// failed images need different recovery paths, especially in WebKit.
import assert from 'node:assert/strict';

export async function interruptedDeparture(browser, url, engine) {
  for (const file of ['scene.js', 'JapanRelief.bin', 'asphalt_02_nor_gl_1k.jpg']) {
    const p = await browser.newPage({
      isMobile: true,
      hasTouch: true,
      viewport: { width: 390, height: 844 },
    });
    p.setDefaultTimeout(25000);
    const errors = [];
    p.on('pageerror', (e) => errors.push(e.message));
    let launches = 0;
    p.on('framenavigated', (frame) => {
      if (frame === p.mainFrame()) launches++;
    });
    const read = () => p.evaluate(() => JSON.parse(localStorage['DreamRail.Rides.v1']));
    const action = (name) =>
      p
        .locator('[data-ride="' + name + '"]')
        .first()
        .tap();
    const drop = (path) => p.route('**/' + path, (r) => r.abort('internetdisconnected'), { times: 1 });
    const retry = p.locator('[data-ride=retry]');
    const module = !file.endsWith('.jpg');
    try {
      // Each Three.js renderer installs a restore listener. A failed
      // attempt should leave no listener or renderer attached to the canvas.
      await p.addInitScript(() => {
        const owners = new Set();
        window.renderers = () => owners.size;
        const canvas = HTMLCanvasElement.prototype;
        for (const method of ['addEventListener', 'removeEventListener']) {
          const original = canvas[method];
          canvas[method] = function (type, listener, ...args) {
            if (this.id === 'world' && type === 'webglcontextrestored')
              owners[method === 'addEventListener' ? 'add' : 'delete'](listener);
            return original.call(this, type, listener, ...args);
          };
        }
      });
      await p.goto(url);
      await p.locator('[data-ride=drive]').waitFor();
      if (file === 'JapanRelief.bin') {
        // Use a second line and a purchased Shinkansen. Skip the
        // factory so the map still has to load the engine at departure.
        await p.emulateMedia({ reducedMotion: 'reduce' });
        for (const name of [
          'settings',
          'unlimited',
          'close',
          'trains',
          'train:N700S',
          'buy:N700S',
          'tracks',
          'preview:3',
          'build:3',
        ])
          await action(name);
      }
      await drop(file);
      await action('drive');
      await retry.waitFor();
      const before = await read();
      assert.equal(await p.evaluate(() => window.renderers()), 0);
      assert.equal(before.cash, 0);
      if (file === 'JapanRelief.bin') {
        assert.equal(before.route, 3);
        assert.equal(before.train, 'N700S');
      }
      assert.ok(await p.locator('#notice').isHidden());
      assert.equal(await p.locator('#loading.boarding').count(), 0);
      if (file === 'scene.js') {
        await p.screenshot({ path: 'BuildLocal/' + engine + 'TrainRetry.jpg' });
        // The map stays open if we still cannot download the page.
        await drop('index.html');
        await retry.tap();
        await retry.waitFor();
        assert.equal(launches, 1);
        assert.ok(await p.locator('#rides').isVisible());
        await p.locator('.rr-center [data-ride=close]').tap();
        await action('drive');
      } else await retry.tap();
      await p.locator('.rr-go').waitFor();
      await p.locator('#loading').waitFor({ state: 'hidden' });
      assert.equal(await p.evaluate(() => window.renderers()), 1);
      assert.equal(launches, module ? 2 : 1);
      assert.ok(await p.locator('#notice').isHidden());
      assert.equal(await p.locator('#loading.boarding').count(), 0);
      const after = await read();
      assert.equal(after.route, before.route);
      assert.equal(after.train, before.train);
      const line = after.lines.find((l) => l.id === after.route);
      assert.equal(line.rides, 0);
      assert.equal(line.trip.train, before.train);
      if (!module) assert.equal(line.trip.sky, before.lines[0].trip.sky);
      await p.locator('.rr-go').tap();
      await p.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 2);
      await p.locator('[data-action=japan]').first().tap();
      await p.reload();
      await p.locator('[data-ride=drive]').waitFor();
      assert.ok(await p.locator('#loading').isHidden());
      assert.equal(await p.locator('.rr-go').count(), 0);
      assert.deepEqual(errors, []);
      console.log(engine, 'recovered the original departure after losing', file);
    } finally {
      await p.close();
    }
  }
}
