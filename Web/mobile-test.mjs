// Run on an isolated loopback origin. Every action uses the public controls
// and actual browser storage. Never load a developer's real company.
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { readFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';

const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
  stdio: ['ignore', 'pipe', 'inherit'],
});
const key = 'DreamRail.Japan.v1';
try {
  const [line] = await once(server.stdout, 'data');
  const url = line.toString().match(/http:\/\/127.0.0.1:\d+\//)[0];
  for (const engine of [chromium, webkit]) {
    if (process.env.BROWSER && process.env.BROWSER !== engine.name()) continue;
    const browser = await engine.launch(engine === chromium ? { channel: 'chrome' } : {});
    try {
      const context = await browser.newContext({
        isMobile: true,
        hasTouch: true,
        acceptDownloads: true,
        viewport: { width: 390, height: 844 },
        deviceScaleFactor: 2,
      });
      const page = await context.newPage();
      const errors = [];
      page.on('pageerror', (e) => errors.push(e.message));
      page.on('console', (m) => {
        if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
          errors.push(m.text().slice(0, 128));
      });
      page.setDefaultTimeout(12000);
      const button = (cmd) => page.locator('[data-j="' + cmd + '"]').first();
      const tap = async (key) => button(key).tap();
      const saved = () => page.evaluate((k) => localStorage.getItem(k), key);
      const shot = async (name) => {
        await page.waitForTimeout(150);
        await page.screenshot({
          path: 'BuildLocal/' + engine.name() + name + '.jpg',
          quality: 88,
          scale: 'css',
        });
      };
      async function fits() {
        const broken = await page.evaluate(() => {
          const box = (el) => el.getBoundingClientRect();
          const elements = [
            ...document.querySelectorAll(
              '#jp-tabs button,#jp-head>button,#jp-bank button,#jp-legend button,#jp-mission button,#jp-clock button,#jp-tools button,#jp-overview,#jp-action button',
            ),
          ].filter((b) => b.clientWidth);
          const bad = [];
          for (const [i, el] of elements.entries()) {
            const a = box(el);
            if (a.right > innerWidth + 1 || a.left < -1 || a.top < -1 || a.bottom > innerHeight + 1)
              bad.push('offscreen ' + el.dataset.j);
            for (const other of elements.slice(i + 1)) {
              const b = box(other);
              if (
                Math.min(a.right, b.right) - Math.max(a.left, b.left) > 2 &&
                Math.min(a.bottom, b.bottom) - Math.max(a.top, b.top) > 2
              )
                bad.push('overlap ' + el.dataset.j + ' / ' + other.dataset.j);
            }
          }
          const scroll = document.getElementById('jp-scroll');
          if (scroll.scrollWidth > scroll.clientWidth + 1)
            bad.push('panel overflow ' + (scroll.scrollWidth - scroll.clientWidth));
          return bad;
        });
        assert.deepEqual(broken, [], JSON.stringify(page.viewportSize()) + ' ' + broken.join(', '));
      }
      await page.goto(url);
      await tap('speed:0');
      for (const [width, height] of [
        [320, 568],
        [375, 667],
        [844, 390],
        [667, 375],
        [768, 1024],
        [820, 1180],
        [1180, 820],
        [1024, 768],
        [430, 932],
        [390, 844],
      ]) {
        await page.setViewportSize({ width, height });
        await page.waitForTimeout(100);
        await tap('map');
        await fits();
        if (width === 390 || width === 820 || width === 844) await shot('Home' + width);
      }
      await tap('sheet');
      await tap('sheet');
      await tap('fit');
      await tap('in');
      await tap('out');
      await tap('map');
      await tap('expand');
      await tap('start:Tokyo');
      await tap('line:1');
      await fits();
      await tap('cargo:1');
      await tap('cargo:0');
      await tap('next');
      await tap('prev');
      await tap('choose');
      await tap('model:9');
      await shot('Booking');
      await tap('order');
      assert.equal(JSON.parse(await saved()).lines.length, 2);
      await tap('busy');
      await tap('usage:1');
      await tap('measure:0');
      await fits();
      const before = await saved();
      await tap('trial');
      assert.equal(await saved(), before);
      await shot('Capacity');
      await tap('timing:0:1');
      assert.equal(JSON.parse(await saved()).lines[1].fleet[0].pattern, 1);
      await tap('map');
      await tap('saves');
      await tap('pin');
      await page.getByText('Copy saved.', { exact: true }).waitFor();
      const original = await saved();
      const [download] = await Promise.all([page.waitForEvent('download'), tap('download')]);
      const contents = await readFile(await download.path());
      assert.equal(JSON.parse(contents.toString()).data, original);
      await tap('restart');
      await tap('confirmLoad');
      await page.waitForSelector('#jp-archive', { state: 'hidden' });
      assert.equal(JSON.parse(await saved()).lines.length, 1);
      await tap('speed:0');
      await tap('saves');
      const fresh = await saved();
      const send = async (data) => {
        const [choose] = await Promise.all([page.waitForEvent('filechooser'), tap('import')]);
        await choose.setFiles({ name: 'Test.json', mimeType: 'application/json', buffer: data });
      };
      await send(Buffer.from('{"format":"DreamRail.backup.v1","data":""}'));
      await page
        .getByText(/could not be read/)
        .first()
        .waitFor();
      assert.equal(await saved(), fresh);
      await send(contents);
      await tap('cancelLoad');
      assert.equal(await saved(), fresh);
      await send(contents);
      await tap('confirmLoad');
      await page.waitForSelector('#jp-archive', { state: 'hidden' });
      assert.equal(await saved(), original);
      await tap('saves');
      await shot('Recovery');
      await page.locator('.jp-backup button').filter({ hasText: 'Pinned' }).first().tap();
      await tap('confirmLoad');
      await page.waitForSelector('#jp-archive', { state: 'hidden' });
      assert.equal(await saved(), original);
      console.log(
        engine.name(),
        'responsive controls, planning, backup download, corruption, cancel, reload and pinned copy passed',
      );

      await page.reload();
      await tap('speed:0');
      assert.equal(await saved(), original);
      await tap('line:1');
      // Visit the first line even if the added shuttle is awaiting a platform.
      await tap('map');
      await tap('fleet');
      await tap('service:0:0');
      await tap('ride:0:0');
      await page.waitForSelector('#speed', { timeout: 45000 });
      await page.waitForFunction(() => Number(document.getElementById('kph')?.textContent) > 1);
      await page.locator('[data-action="view"][data-value="6"]').tap();
      await page.waitForSelector('#move-pad');
      assert.equal(await page.locator('#hint').textContent(), '');
      await page.locator('[data-action="recenter"]').tap();
      await shot('Fly');
      await page.locator('[data-action="photo"]').tap();
      await page.waitForSelector('.film');
      const speed = await page.locator('#kph').textContent();
      await page.locator('.film input').evaluate((el) => (el.value = '1.25'));
      await page.waitForTimeout(350);
      assert.equal(await page.locator('#kph').textContent(), speed);
      const [photo] = await Promise.all([
        page.waitForEvent('download'),
        page.locator('[data-shot="capture"]').tap(),
      ]);
      assert.match(photo.suggestedFilename(), /^DreamRail-N700S-[0-9]+\.jpg$/);
      await photo.saveAs('BuildLocal/' + engine.name() + 'Postcard.jpg');
      await page.touchscreen.tap(194, 361);
      await page.waitForSelector('.film', { state: 'hidden' });
      await page.touchscreen.tap(194, 361);
      await page.locator('[data-shot="time"]').tap();
      await page.locator('[data-shot="exit"]').tap();
      await page.waitForSelector('#move-pad');
      await page.locator('[data-action="sky"]').tap();
      await page.waitForTimeout(300);
      await page.reload();
      await page.waitForSelector('#jp-resume[open]');
      const paused = JSON.parse(await saved());
      assert.ok(paused.resume.auto && paused.resume.sky === 1 && paused.resume.view === 6);
      assert.ok(paused.lines[0].fleet[0].precise > 0);
      await tap('resume');
      await page.waitForSelector('#speed', { timeout: 45000 });
      await page.waitForSelector('#move-pad');
      await page.locator('#nav [data-action="japan"]').tap();
      await tap('speed:0');
      const returned = JSON.parse(await saved());
      assert.equal(returned.resume, undefined);
      assert.ok(returned.lines[0].fleet[0].precise >= paused.lines[0].fleet[0].precise);

      if (engine === chromium) {
        const session = await context.newCDPSession(page);
        async function finger(type, points) {
          await session.send('Input.dispatchTouchEvent', {
            type,
            touchPoints: points.map(([x, y], id) => ({ x, y, id })),
          });
        }
        const center = async (selector) => {
          const box = await page.locator(selector).boundingBox();
          return [box.x + box.width / 2, box.y + box.height / 2];
        };
        // Simultaneous camera and walking input, followed by a held departure
        // through the HUD rebuild when doors close.
        await tap('map');
        await tap('fleet');
        await tap('service:0:0');
        await tap('board:0:0');
        await page.waitForSelector('#move-pad');
        await shot('TouchBoard');
        const [x, y] = await center('#move-pad');
        await finger('touchStart', [
          [x, y],
          [264, 330],
        ]);
        await finger('touchMove', [
          [x + 18, y - 24],
          [304, 366],
        ]);
        await page.waitForTimeout(380);
        assert.ok(
          await page
            .locator('#transport')
            .evaluate((el) => parseFloat(el.style.getPropertyValue('--move-y')) < 0),
        );
        await finger('touchEnd', []);
        await page.waitForFunction(
          () => !document.getElementById('transport').style.getPropertyValue('--move-y'),
        );
        await page.locator('[data-action="action"]').first().tap();
        await page.locator('[data-action="view"][data-value="1"]').tap();
        const power = await center('[data-hold="power"]');
        await finger('touchStart', [power]);
        await page.waitForFunction(() => +document.getElementById('kph').textContent >= 3);
        await finger('touchEnd', []);
        await shot('TouchCab');
        const brake = await center('[data-hold="brake"]');
        await finger('touchStart', [brake]);
        await page.waitForFunction(() => +document.getElementById('kph').textContent === 0);
        await finger('touchEnd', []);
        await page.locator('#nav [data-action="japan"]').tap();
        console.log('Multi-touch walking, boarding, holding power across departure and braking passed');
      }

      const other = await context.newPage();
      await other.goto(url);
      await other.locator('[data-j="speed:0"]').tap();
      await tap('bank');
      await tap('mode:2');
      const changed = await saved();
      await other.locator('[data-j="bank"]').first().tap();
      await other.locator('[data-j="mode:1"]').first().tap();
      assert.equal(await saved(), changed);
      await other.locator('#jp-saves.unsaved').waitFor();
      await other.close();
      await page.reload();
      await tap('speed:0');
      await tap('saves');
      await tap('storage:1');
      await tap('pin');
      await page.getByText('Copy saved.', { exact: true }).waitFor();
      await page.locator('.jp-backup button').filter({ hasText: 'Pinned' }).first().tap();
      await tap('confirmLoad');
      await page.waitForSelector('#jp-archive', { state: 'hidden' });
      assert.equal(await saved(), changed);
      assert.ok(
        await page.evaluate(() =>
          localStorage.getItem('DreamRail.Midori.company-v2').startsWith('DreamRailCompany'),
        ),
      );
      assert.deepEqual(errors, []);
      console.log(engine.name(), 'trip resume, weather, separate saves and second tab protection passed');
    } finally {
      await browser.close();
    }
  }
} finally {
  server.kill();
}
