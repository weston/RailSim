// Measure the real-time starter ride. Keep the expensive screenshots and
// button presses between samples. Report frame intervals, never simulated FPS.
import assert from 'node:assert/strict';
import { once } from 'node:events';
import { spawn } from 'node:child_process';
import { writeFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';

const engine = process.env.BROWSER === 'webkit' ? webkit : chromium;
const server = process.env.SITE
  ? null
  : spawn('python3', ['Scripts/web_server.py', 'serve', '0'], { stdio: ['ignore', 'pipe', 'inherit'] });
const mobile = !!process.env.TOUCH;
const prefix = 'BuildLocal/' + engine.name() + (mobile ? '-phone' : '') + '-starter';
const reports = [];
try {
  const url =
    process.env.SITE ||
    (await once(server.stdout, 'data'))[0].toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
  for (let i = 1; i <= Number(process.env.REPEATS || 1); ++i) {
    const b = await launch(engine);
    try {
      const p = await b.newPage({
        viewport: mobile ? { width: 390, height: 844 } : { width: 2560, height: 1440 },
        hasTouch: mobile,
        isMobile: mobile,
        deviceScaleFactor: mobile ? 3 : 1,
      });
      const errors = [];
      p.on('pageerror', (e) => errors.push(e.message));
      p.on('console', (m) => {
        if (m.type() === 'error' || /INVALID_|OUT_OF_MEMORY/.test(m.text()))
          errors.push(m.text().slice(0, 160));
      });
      p.setDefaultTimeout(30000);
      const click = (selector) => p.locator(selector).first()[mobile ? 'tap' : 'click']();
      await p.goto(url);
      const ready = p.locator('[data-ride="drive"]');
      await ready.waitFor();
      const t = performance.now();
      await click('[data-ride="drive"]');
      await p.locator('#loading').waitFor({ state: 'hidden', timeout: 60000 });
      await p.locator('.rr-go').waitFor();
      const report = {
        run: i,
        browser: b.version(),
        startupMs: Math.round(performance.now() - t),
        segments: [],
      };
      await click('.rr-go');
      await p.waitForFunction(() => Number(document.getElementById('kph')?.textContent) > 3);
      const size = await p.evaluate(() => {
        const gl = document.getElementById('world').getContext('webgl2');
        return [gl.drawingBufferWidth, gl.drawingBufferHeight];
      });
      if (!mobile) assert.deepEqual(size, [2560, 1440]);
      report.size = size;
      console.log('Ready', report);
      // The middles of the bridge spans are 37.5 to 62.5 percent from Tokyo.
      for (const [label, view, start] of [
        ['cab', 'Driver', 0],
        ['trackside', 'Trackside', 9],
        ['bridge', 'Outside', 40],
        ['arrival', 'Driver', 76],
      ]) {
        await p.waitForFunction(
          (progress) => parseFloat(document.getElementById('rr-track')?.style.width) >= progress,
          start,
          { timeout: 60000 },
        );
        const camera = p.locator('#rr-bottom');
        for (let taps = 0; taps < 4 && (await camera.getAttribute('data-camera')) !== view; taps++) {
          await click('[data-action="views"]');
        }
        assert.equal(await camera.getAttribute('data-camera'), view);
        const result = await p.evaluate(
          async (frames) => {
            const next = () => new Promise(requestAnimationFrame);
            const progress = () => parseFloat(document.getElementById('rr-track')?.style.width);
            const times = [],
              hitches = [],
              from = progress();
            let last = await next();
            while (times.length < frames) {
              const now = await next();
              const dt = now - last;
              times.push(dt);
              if (dt > 50.05) hitches.push([times.length, Math.round(dt), Math.round(progress())]);
              last = now;
              if (document.getElementById('rr-prize')) break;
            }
            const ms = (v) => Math.round(v * 10) / 10;
            times.sort((a, b) => a - b);
            const pct = (v) => ms(times[Math.ceil(times.length * v) - 1]);
            return {
              from: ms(from),
              to: ms(progress()),
              frames: times.length,
              median: pct(0.5),
              p95: pct(0.95),
              p99: pct(0.99),
              max: pct(1),
              over50: hitches.length,
              hitches,
            };
          },
          Number(process.env.FRAMES || 240),
        );
        report.segments.push({ label, ...result });
        console.log(engine.name(), i, label, JSON.stringify(result));
        await p.screenshot({ path: prefix + '-' + label + '.jpg', quality: 93 });
      }
      await p.locator('#rr-prize').waitFor({ timeout: 60000 });
      assert.equal(await p.locator('#rr-prize h2').textContent(), 'Yokohama');
      assert.deepEqual(errors, []);
      reports.push(report);
      await writeFile(prefix + '.json', JSON.stringify(reports, null, 2) + '\n');
    } finally {
      await b.close();
    }
  }
} finally {
  server?.kill();
}
