// Cross-build regression for the long rides, including the original
// Fuji views, the Bisan crossing and the Senmo bridge. Use a staged
// original build, a new browser per build and identical boarding order.
import assert from 'node:assert/strict';
import { writeFile } from 'node:fs/promises';
import { routes } from './routes.js';
import { withGame } from './route-browser.mjs';

const { BEFORE_BUILD = 'BuildLocal/Before', BUILD = 'BuildLocal/Web', ROUTES } = process.env;
const ids = ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
const special = {
  0: [25, 26, 27.4, 27.6, 28, 29, 31, 33],
  5: [70, 74, 77, 80.7, 81.5, 83, 84, 85],
  41: [41.95, 42.01, 46, 50, 54, 58, 62.1, 62.3],
  50: [2.37, 2.5, 2.63, 2.77, 2.86, 2.96, 3.08, 13],
};

async function difference([before, after]) {
  const canvas = document.createElement('canvas');
  const ctx = canvas.getContext('2d', { willReadFrequently: true });
  async function pixels(bytes) {
    const frame = new Image();
    frame.src = 'data:image/jpeg;base64,' + bytes;
    await frame.decode();
    canvas.width = frame.naturalWidth;
    canvas.height = frame.naturalHeight;
    ctx.drawImage(frame, 0, 0);
    return ctx.getImageData(0, 0, canvas.width, canvas.height).data;
  }
  const a = await pixels(before),
    b = await pixels(after);
  if (a.length !== b.length || !a.length) throw Error('Frame size changed');
  let changes = 0,
    total = 0;
  for (let i = 0; i < a.length; i += 4) {
    const delta = Math.max(
      Math.abs(a[i] - b[i]),
      Math.abs(a[i + 1] - b[i + 1]),
      Math.abs(a[i + 2] - b[i + 2]),
    );
    if (delta > 32) changes++;
    total += delta;
  }
  return { fraction: (4 * changes) / a.length, mean: (4 * total) / a.length };
}

const originals = new Map(),
  differences = [];
for (const before of [true, false]) {
  process.env.BUILD = before ? BEFORE_BUILD : BUILD;
  await withGame(async (page, check) => {
    for (const id of ids) {
      // Board from a short trip too. The same texture must serve the full
      // survey after the local correction beside the Akashi bridge.
      if ([32, 41, 46].includes(id)) {
        await page.evaluate(async () => {
          await window.loadRide({ id: 33, reverse: false, progress: 0.2, train: 'E233', full: false, sky: 0 });
          window.capture(1);
        });
        check();
      }
      for (const reverse of [false, true]) {
        const places = (special[id] ?? []).map((p) => (reverse ? 100 - p : p) / 100);
        const progressions = [0, 0.24, 0.57, 1 - 32 / (routes[id].km * 1000), ...places].sort(
          (a, b) => a - b,
        );
        for (const progress of progressions) {
          const args = { id, reverse, progress, train: 'E233', full: true, sky: 0 };
          await page.evaluate((args) => window.loadRide(args), args);
          for (const view of [1, 3]) {
            const key = [id, reverse ? 'back' : 'out', progress.toFixed(6), view].join('-');
            const photo = await page.evaluate((view) => window.capture(view), view);
            check();
            assert.ok(photo?.length > 4000, 'empty ' + key);
            const bytes = Buffer.from(photo, 'base64');
            if (before) {
              assert.ok(!originals.has(key), 'duplicate ' + key);
              originals.set(key, bytes);
              continue;
            }
            const old = originals.get(key);
            assert.ok(old, 'missing ' + key);
            originals.delete(key);
            const delta = old.equals(bytes)
              ? { fraction: 0, mean: 0 }
              : await page.evaluate(difference, [old.toString('base64'), photo]);
            differences.push({ key, ...delta });
            if (delta.fraction >= 0.001 || delta.mean >= 0.5) {
              console.log('inspect', key, delta);
              await writeFile('BuildLocal/long-' + key + '-before.jpg', old);
              await writeFile('BuildLocal/long-' + key + '-after.jpg', bytes);
            }
          }
        }
      }
      console.log(before ? 'original' : 'revised', id, routes[id].a, routes[id].b);
    }
  });
}
assert.equal(originals.size, 0);
assert.equal(
  differences.length,
  ids.reduce((n, id) => n + 4 * (4 + (special[id]?.length ?? 0)), 0),
);
differences.sort((a, b) => b.fraction - a.fraction || b.mean - a.mean);
console.log(differences.length, 'full-length pairs, largest change', differences[0]);
for (const d of differences) assert.ok(d.fraction < 0.001 && d.mean < 0.5, JSON.stringify(d));
