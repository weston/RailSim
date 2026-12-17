// Use the original 2560 × 1440 desktop captures from the timing markers.
// The return Driver faces the same stretch that Outside saw on the way out.
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import assert from 'node:assert/strict';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { comparisonSheet, OUT } from './track-capture.mjs';
import { galleries } from './route-frames.mjs';
import { daytime, marker } from './track-views.mjs';

const { BEFORE, AFTER, REGIONS } = process.env;
assert.ok(BEFORE && AFTER && BEFORE !== AFTER, 'Set BEFORE and AFTER to separate desktop capture folders');
const returns = [
  [1, 'The other train in the side window', 'The Ferris wheel behind the trains'],
  [3, 'A blue monorail hangs over the curve', 'Containers on both sides of the tracks'],
  [4, 'Vines on the left, trees on the right', 'The red brick cellar beside the vines'],
  [41, 'The lighthouse behind the white truss', 'Islands through the gaps in Seto Ohashi'],
  [50, 'Cranes beside the bend in the river', 'The line between the reeds'],
];
// The E233's left window catches the chairlift at Tottori, the bridge
// at Akashi and the pagoda at Nara. Keep that window and stop above
// the destination display. Both builds use the same crop and camera.
const groups = [{ name: 'Markers', title: 'Five return rides', back: true, rows: returns }];
if (REGIONS === '1') {
  const ids = [];
  for (const [region, title, lines] of galleries) {
    const rows = lines.map(([id]) => {
      ids.push(id);
      assert.equal(daytime[id][0], id);
      return [id, daytime[id][3], routes[id].name];
    });
    groups.push({ name: 'Markers-' + region, title, back: false, rows });
  }
  assert.deepEqual(ids.sort((a, b) => a - b), routes.map((r) => r.id));
}

await mkdir(OUT, { recursive: true });
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const { name, title, rows, back } of groups) {
    for (const view of [1, 3]) {
      const camera = view === 1 ? 'Driver' : 'Outside';
      const cards = [];
      for (const [id, front, behind] of rows) {
        const { a, b } = routes[id];
        const filename = '/' + id + (back ? '-back-' : '-out-') + camera + '.jpg';
        cards.push({
          line: back ? b + ' → ' + a : a + ' → ' + b,
          caption: view === 1 ? front : behind,
          percent: Number(marker(id, view, back).toFixed(2)),
          files: await Promise.all([BEFORE, AFTER].map((dir) => readFile(dir + filename, 'base64'))),
        });
      }
      const data = await page.evaluate(comparisonSheet, {
        cards,
        train: 'E233',
        title: title + ' · ' + camera,
        view,
        wideCab: true,
        scale: 2,
        light: 'Day',
      });
      await writeFile(OUT + '/' + name + '-' + camera + '.webp', Buffer.from(data, 'base64'));
      console.log(name, camera, cards.length, 'matched pairs');
    }
  }
} finally {
  await browser.close();
}
