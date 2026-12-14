// Reproducible browser frame pacing. Each run owns a temporary local
// company, and uses a separate browser process for a fresh WebGL context.
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { writeFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';

const engine = process.env.BROWSER === 'webkit' ? webkit : chromium;
const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
  stdio: ['ignore', 'pipe', 'inherit'],
});
const repeats = Number(process.env.REPEATS || 1),
  frames = Number(process.env.FRAMES || 264);
const cabin = process.env.VIEW === 'aisle';
const fuji = process.env.VIEW === 'fuji';
const yard = process.env.VIEW === 'yard';
const seto = process.env.VIEW === 'seto';
const works = process.env.VIEW === 'factory';
const arrival = process.env.VIEW === 'arrival';
const winter = process.env.VIEW === 'winter';
const output =
  'BuildLocal/' +
  engine.name() +
  (cabin
    ? '-aisle'
    : fuji
      ? '-fuji'
      : yard
        ? '-yard'
        : seto
          ? '-seto'
          : works
            ? '-factory'
            : arrival
              ? '-arrival'
              : winter
                ? '-winter'
                : '') +
  '-frames';
const report = [];
try {
  const [line] = await once(server.stdout, 'data');
  const url = line.toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
  for (let i = 1; i <= repeats; i++) {
    const browser = await launch(engine);
    try {
      const p = await browser.newPage({ viewport: { width: 2560, height: 1440 }, deviceScaleFactor: 1 });
      const errors = [];
      p.on('pageerror', (e) => errors.push(e.message));
      p.on('console', (m) => {
        if (m.type() === 'error') errors.push(m.text().slice(0, 240));
      });
      const click = async (selector) => p.locator(selector).first().click();
      await p.goto(url + '?mode=tycoon');
      await click('[data-j="speed:0"]');
      await p.evaluate(
        async ({ fuji, seto, winter }) => {
          const key = 'kaitrain2.Japan.v1';
          let s = JSON.parse(localStorage.getItem(key));
          if (seto || winter) {
            const { Network } = await import('./network.js');
            const { default: start } = await import('./core.mjs');
            const game = new Network((await start()).catalogue().models);
            game.s.mode = 2;
            if (winter) {
              if (!game.order(50, 22)) throw Error('Kushiro service unavailable');
            } else if (!game.order(48, 0) || !game.order(41, 12)) throw Error('Seto service unavailable');
            s = game.s;
            s.rate = 0;
          }
          const t = s.lines[seto ? 2 : winter ? 1 : 0].fleet[0];
          t.precise = winter ? 1190 / 48100 : seto ? 31300 / 72000 : (fuji ? 126400 : 20) / 515000;
          t.ticks = Math.floor(t.precise * t.duration);
          t.speed = winter ? 60 : seto ? 120 : 278;
          localStorage.setItem(key, JSON.stringify(s));
          localStorage.setItem('kaitrain2.quality', 'high');
        },
        { fuji, seto, winter },
      );
      await p.reload();
      if (seto || winter) {
        await click('[data-j="fleet"]');
        await click(winter ? '[data-j="service:50:0"]' : '[data-j="service:41:0"]');
      }
      if (yard) {
        for (const key of ['bank', 'mode:2', 'works', 'freightLine:3', 'order', 'works:Tokyo'])
          await click('[data-j="' + key + '"]');
        for (let j = 0; j < 2; j++) {
          await click('[data-j="compareMill"]');
          await click('#jp-works [data-works="parts"]');
          await click('#jp-works [data-works="commit"]');
        }
        await click('[data-j="yard"]');
      }
      const start = performance.now();
      if (arrival) {
        await click('[data-j="challenge:0:0"]');
        await click('[data-stop=take]');
        await p.locator('#braking[data-phase=ready]').waitFor({ timeout: 60000 });
      } else if (works) {
        await click('[data-j="fleet"]');
        await click('[data-j="trainworks"]');
        await click('[data-j="make:3"]');
        await p.locator('#assembly-tour input').waitFor({ timeout: 60000 });
      } else
        await click(
          yard
            ? '[data-works="travel"]'
            : winter
              ? '[data-j="drive:0:50"]'
              : seto
                ? '[data-j="drive:0:41"]'
                : '[data-j="drive:0:0"]',
        );
      await p.locator('#loading').waitFor({ state: 'hidden', timeout: 60000 });
      if (cabin) {
        await click('[data-action="view"][data-value="2"]');
        await click('[data-action="places"]');
        await click('#coach-plan [data-car="1"]');
        await click('#coach-plan [data-seat="37"]');
        await click('[data-action="view"][data-value="0"]');
      } else if (!yard && !works && !arrival) await click('[data-action="view"][data-value="3"]');
      if (!yard && !works && !arrival) {
        await click('[data-action="auto"]');
        await p.waitForFunction(
          (threshold) => document.getElementById('kph')?.textContent > threshold,
          winter ? 50 : seto ? 92 : 200,
        );
      } else if (!works && !arrival) await p.locator('#speed').waitFor();
      const timeToPlay = Math.round(performance.now() - start);
      const actual = await p.evaluate(() => {
        const gl = document.getElementById('world').getContext('webgl2');
        return [gl.drawingBufferWidth, gl.drawingBufferHeight];
      });
      assert.deepEqual(actual, [2560, 1440]);
      const row = {
        iteration: i,
        camera: arrival
          ? 'Osaka approach'
          : works
            ? 'Assembly'
            : cabin
              ? 'aisle'
              : fuji
                ? 'Fuji chase'
                : yard
                  ? 'Tokyo works'
                  : seto
                    ? 'Seto crossing'
                    : winter
                      ? 'Kushiro winter'
                      : 'chase',
        browser: browser.version(),
        size: actual,
        timeToPlay,
        frames,
        speeds: {},
      };
      const shots = { hall: 0, arc: 3.35, axles: 7.65, coat: 11.84, open: 15.26 };
      for (const rate of arrival
        ? ['entry', 'stop', 'mark']
        : works
          ? Object.keys(shots)
          : yard
            ? ['Day', 'Sunset', 'Night', 'Rain']
            : [1, 8, 32, 96]) {
        const control = yard ? 'sky' : 'warp',
          value = yard || works || arrival ? rate : rate + '×';
        if (arrival) {
          if (rate === 'mark')
            await p.waitForFunction(
              () => parseFloat(document.querySelector('#braking .remain').textContent) < 16,
            );
          else {
            await p.locator('#braking[data-step="' + rate + '"]').waitFor();
            const area = await p.locator('.brake-range').boundingBox();
            await p.mouse.click(area.x + area.width * 0.5, area.y + area.height * 0.5);
          }
        } else if (works) {
          await p.locator('#assembly-tour input').evaluate((el, t) => {
            el.value = t;
            el.dispatchEvent(new Event('input'));
          }, shots[rate]);
          await click('[data-take="toggle"]');
        } else {
          if (rate !== 1 && rate !== 'Day') await click('[data-action="' + control + '"]');
          await p
            .locator('[data-action="' + control + '"]')
            .filter({ hasText: value })
            .waitFor();
        }
        const result = await p.evaluate(
          async (count) => {
            const times = [],
              hitches = [];
            let stamp = await new Promise(requestAnimationFrame);
            while (times.length < count) {
              const next = await new Promise(requestAnimationFrame);
              times.push(next - stamp);
              if (next - stamp > 50.05)
                hitches.push([
                  times.length,
                  Math.round(next - stamp),
                  document.getElementById('travel').textContent,
                ]);
              stamp = next;
            }
            times.sort((a, b) => a - b);
            const at = (p) => Math.round(times[Math.ceil(times.length * p) - 1] * 10) / 10;
            return {
              median: at(0.5),
              p95: at(0.95),
              p99: at(0.99),
              max: at(1),
              over50: times.filter((t) => t > 50.05).length,
              hitches,
              route: document.getElementById('travel').textContent,
            };
          },
          works ? Math.min(110, frames) : arrival ? Math.min(240, frames) : frames,
        );
        if (!works && !arrival)
          assert.equal(
            await p
              .locator('[data-action="' + control + '"]')
              .textContent()
              .then((t) => t.trim()),
            value,
            'Automatic clock reset during profiling',
          );
        row.speeds[rate] = result;
        console.log(engine.name(), i, value, JSON.stringify(result));
        await p.screenshot({ path: output + '-' + rate + 'x.jpg', quality: 92 });
      }
      if (arrival) await p.locator('#braking .stop-stars[data-stars="3"]').waitFor();
      assert.deepEqual(errors, []);
      report.push(row);
      await writeFile(output + '.json', JSON.stringify(report, null, 2) + '\n');
      await p.context().close();
    } finally {
      await browser.close();
    }
  }
} finally {
  server.kill();
}
