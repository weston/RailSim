// Use the original 2560 × 1440 desktop captures from the timing markers.
// The return Driver faces the same stretch that Outside saw on the way out.
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import assert from 'node:assert/strict';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { comparisonSheet, OUT } from './track-capture.mjs';
import { marker } from './track-views.mjs';

const { BEFORE, AFTER } = process.env;
assert.ok(BEFORE && AFTER && BEFORE !== AFTER, 'Set BEFORE and AFTER to separate desktop capture folders');
const returns = [
  [1, 'The other train in the side window', 'The Ferris wheel behind the trains'],
  [3, 'A blue monorail hangs over the curve', 'Containers on both sides of the tracks'],
  [4, 'Vines on the left, trees on the right', 'The red brick cellar beside the vines'],
  [41, 'The lighthouse behind the white truss', 'Islands through the gaps in Seto Ohashi'],
  [50, 'Cranes beside the bend in the river', 'The line between the reeds'],
];
await mkdir(OUT, { recursive: true });
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const view of [1, 3]) {
    const camera = view === 1 ? 'Driver' : 'Outside';
    const cards = [];
    for (const [id, front, behind] of returns) {
      const { a, b } = routes[id];
      const filename = '/' + id + '-back-' + camera + '.jpg';
      cards.push({
        line: b + ' → ' + a,
        caption: view === 1 ? front : behind,
        percent: Number(marker(id, view, true).toFixed(2)),
        files: await Promise.all([BEFORE, AFTER].map((dir) => readFile(dir + filename, 'base64'))),
      });
    }
    const data = await page.evaluate(comparisonSheet, {
      cards,
      train: 'E233',
      title: 'Five return rides · ' + camera,
      view,
      wideCab: true,
      scale: 2,
      light: 'Day',
    });
    await writeFile(OUT + '/Markers-' + camera + '.webp', Buffer.from(data, 'base64'));
  }
} finally {
  await browser.close();
}
