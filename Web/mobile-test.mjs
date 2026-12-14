// Run on an isolated loopback origin. Every action uses the public controls
// and actual browser storage. Never load a developer's real company.
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { readFile } from 'node:fs/promises';
import { postcardTest } from './postcard-test.mjs';
import { industryTest } from './industry-test.mjs';
import { setoTest } from './seto-test.mjs';
import { winterTest } from './winter-test.mjs';
import { worksTest } from './works-test.mjs';
import { stoppingTest } from './stopping-test.mjs';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';

const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
  stdio: ['ignore', 'pipe', 'inherit'],
});
const key = 'DreamRail.Japan.v1';
try {
  const [line] = await once(server.stdout, 'data');
  const url = line.toString().match(/http:\/\/127.0.0.1:\d+\//)[0] + '?mode=tycoon';
  for (const engine of [chromium, webkit]) {
    if (process.env.BROWSER && process.env.BROWSER !== engine.name()) continue;
    const browser = await launch(engine);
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
      const tap = async (key) => {
        if (process.env.TRACE_TOUCH) console.log('touch', key);
        return button(key).tap();
      };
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
        const initial = await saved();
        await tap('scenic:fuji:0:0');
        const trip = page.locator('#jp-vista[open]');
        await trip.waitFor();
        assert.ok(await trip.evaluate((el) => el.scrollWidth <= el.clientWidth + 1));
        const advance = trip.locator('[data-trip="travel"]');
        assert.ok((await advance.boundingBox()).height >= 44);
        if (width === 390 || width === 667) await shot('Scenic' + width);
        await trip.locator('[data-place="tokyo"]').tap();
        await trip.locator('[data-trip="close"]').tap();
        assert.equal(await saved(), initial);
        await tap('stops:0');
        await tap('append:48');
        await fits();
        if (width === 820) await shot('ExtendedService');
        await tap('back');
      }
      const firstDay = await saved();
      await tap('stops:0');
      await page.waitForTimeout(220);
      // Use the actual station marker at the western end of the proposal.
      const map = await page.locator('#jp-canvas').boundingBox();
      await page.touchscreen.tap(map.x + map.width * 0.168, map.y + map.height * 0.61);
      await button('runStops').waitFor();
      assert.match(await page.innerText('#jp-scroll'), /Company profit/);
      await tap('undoStop');
      assert.equal(await button('runStops').count(), 0);
      await tap('redoStop');
      await tap('append:34');
      assert.ok(await button('runStops').isDisabled());
      await tap('trim:0');
      assert.deepEqual(await saved(), firstDay);
      await tap('runStops');
      const extended = JSON.parse(await saved());
      assert.equal(extended.lines.length, 2);
      assert.equal(extended.lines[1].fleet.length, 0);
      assert.equal(extended.lines[0].fleet[0].stops[1].to, 'Okayama');
      await page.reload();
      await tap('bank');
      await tap('line:48');
      assert.match(await page.innerText('#jp-scroll'), /Visiting service/);
      await tap('departures');
      await fits();
      await tap('back');
      await tap('map');
      await tap('find');
      await tap('to:Okayama');
      assert.match(await page.innerText('#jp-scroll'), /N700S · Direct/);
      await tap('service:0:0');
      await tap('stops:0');
      await tap('trim:0');
      await tap('runStops');
      await tap('bank');
      await tap('line:48');
      assert.match(await page.innerText('#jp-scroll'), /Idle track/);
      await tap('plan:0');
      await fits();
      await tap('map');
      await tap('saves');
      await tap('restart');
      await tap('confirmLoad');
      await tap('speed:0');
      console.log(
        engine.name(),
        'two-ended stop planner, map tap, quote, undo, new line, through service and restore passed',
      );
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
      await page.locator('[data-action="places"]').tap();
      const picker = page.locator('#coach-plan[open]');
      await picker.waitFor();
      await picker.locator('[data-car="1"]').tap();
      assert.equal(await picker.locator('[data-seat]').count(), 70);
      assert.equal(await picker.locator('.seat-row').count(), 14);
      await shot('SeatMap');
      for (const [width, height] of [
        [320, 568],
        [812, 375],
        [844, 390],
        [390, 844],
      ]) {
        await page.setViewportSize({ width, height });
        const extent = await picker.evaluate((el) => {
          const box = el.querySelector('.coach-scroll');
          return [el.scrollWidth - el.clientWidth, box.scrollWidth - box.clientWidth, box.clientHeight];
        });
        assert.ok(
          extent[0] <= 1 && extent[1] <= 1 && extent[2] > 43,
          'Seat map does not fit ' + width + ' ' + extent,
        );
      }
      await picker.locator('[data-seat="8"]').tap();
      await picker.waitFor({ state: 'hidden' });
      await page.reload();
      await page.waitForSelector('#jp-resume[open]');
      assert.deepEqual(JSON.parse(await saved()).resume.place, [1, 8]);
      await tap('resume');
      await page.waitForSelector('#speed', { timeout: 45000 });
      await page.locator('[data-action="places"]').tap();
      await picker.locator('[data-car="1"][aria-pressed=true]').waitFor();
      await picker.locator('[data-seat="8"][aria-pressed=true]').waitFor();
      await picker.locator('[data-close]').tap();
      await page.locator('[data-action="view"][data-value="0"]').tap();
      await page.waitForSelector('#move-pad');
      assert.match(await page.locator('#hint').textContent(), /Car 2/);
      await shot('Saloon');
      await page.locator('[data-action="warp"]').tap();
      await page.waitForTimeout(260);
      assert.match(await page.locator('[data-action="warp"]').textContent(), /8×/);
      await page.touchscreen.tap(44, 550);
      await page.locator('[data-action="places"]').waitFor();
      await page.locator('[data-action="places"]').tap();
      await picker.locator('[data-car="1"][aria-pressed=true]').waitFor();
      assert.equal(await picker.locator('.your-place').count(), 1);
      await picker.locator('[data-close]').tap();
      console.log(engine.name(), 'seat map, seat swap, restore and walk through car two passed');
      await page.locator('[data-action="view"][data-value="6"]').tap();
      await page.waitForSelector('#move-pad');
      assert.equal(await page.locator('#hint').textContent(), '');
      await page.locator('[data-action="recenter"]').tap();
      await shot('Fly');
      await page.locator('[data-action="photo"]').tap();
      await page.waitForSelector('.film');
      const speed = await page.locator('#kph').textContent();
      const pausedMotion = () =>
        page.evaluate((key) => {
          dispatchEvent(new Event('pagehide'));
          const s = JSON.parse(localStorage.getItem(key)),
            t = s.lines[0].fleet[0];
          return [s.clock, t.precise, t.speed];
        }, key);
      const frozenState = await pausedMotion();
      assert.equal(Number(speed), Math.round(frozenState[2]));
      await page.locator('.film input').evaluate((el) => (el.value = '1.25'));
      await page.waitForTimeout(350);
      assert.equal(await page.locator('#kph').textContent(), speed);
      assert.deepEqual(await pausedMotion(), frozenState);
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
      await tap('map');
      await tap('cycle:-1');
      await button('line:0').waitFor();
      await tap('cycle:1');
      await button('line:1').waitFor();
      if (engine === chromium) {
        const cdp = await context.newCDPSession(page);
        const box = await page.locator('.jp-cover.is-compact .jp-photo').boundingBox();
        const y = box.y + box.height / 2,
          x = box.x + box.width * 0.7;
        await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x, y }] });
        await cdp.send('Input.dispatchTouchEvent', { type: 'touchMove', touchPoints: [{ x: x - 90, y }] });
        await cdp.send('Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] });
        await button('line:0').waitFor();
        await cdp.detach();
      }
      await tap('fleet');
      await tap('service:0:0');
      for (let i = 1; i < 3; i++) {
        await tap('plan:' + i);
        if (i === 2) await page.getByText('Signals · room for 4 trains').waitFor();
        await tap('order');
      }
      await tap('depart:0:2');
      await button('ride:2:0').waitFor();
      const firstDeparture = JSON.parse(await saved());
      assert.equal(firstDeparture.rate, 0);
      assert.equal(firstDeparture.lines[0].fleet[2].ticks, 0);
      assert.equal(firstDeparture.lines[0].fleet[2].track, 0);
      assert.equal(await button('board:0:0').count(), 0);
      for (let i = 3; i < 8; i++) {
        await tap('plan:' + i);
        if (i === 4) await page.getByText('Signals · room for 8 trains').waitFor();
        await tap('order');
      }
      assert.equal(await page.locator('.jp-roster button').count(), 8);
      await fits();
      await shot('Dispatch');
      await tap('page:1');
      const baseline = await saved();
      await tap('departures');
      await tap('preview:space');
      await tap('window:2');
      await fits();
      assert.equal(await saved(), baseline);
      await tap('window:1');
      await shot('Timetable');
      await tap('spacing:space');
      const scheduled = JSON.parse(await saved());
      const service = scheduled.lines[0];
      assert.equal(service.signals, 2);
      assert.ok(service.fleet.every((t) => t.pattern === 2));
      assert.ok(new Set(service.fleet.map((t) => t.phase)).size >= 3);
      await page.reload();
      await tap('speed:0');
      assert.deepEqual(JSON.parse(await saved()), scheduled);
      await tap('fleet');
      await tap('service:0:0');
      await tap('page:1');
      await tap('departures');
      await tap('preview:express');
      await page.locator('.jp-departure').first().tap();
      await button('departures').waitFor();
      assert.deepEqual(JSON.parse(await saved()), scheduled);
      console.log(
        engine.name(),
        'eight trains, automatic dispatch stop, previews, editing departures and restore passed',
      );
      assert.deepEqual(errors, []);
      console.log(engine.name(), 'trip resume, weather, separate saves and second tab protection passed');
      await context.close();
      await postcardTest(browser, url, engine.name());
      await industryTest(browser, url, engine.name());
      await setoTest(browser, url, engine.name());
      await worksTest(browser, url, engine.name());
      await stoppingTest(browser, url, engine.name());
      await winterTest(browser, url, engine.name());
    } finally {
      await browser.close();
    }
  }
} finally {
  server.kill();
}
