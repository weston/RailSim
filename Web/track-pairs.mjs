// Compare different routes directly. Equal length, equal progress and
// the same windscreen crop remove the cab's destination display as a clue.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { distanceOf } from './rides.js';
import { comparisonSheet, matchedRides, FRAMES, OUT, sides } from './track-capture.mjs';

const questions = [
  [2, 3, 62.5, 'Both left Tokyo. Which train goes to Chiba?'],
  [47, 26, 37.5, 'Both go to Nagoya. Which train started in Tokyo?'],
  [48, 33, 26.25, 'Both go to Okayama. Which train came from Kobe?'],
  [44, 41, 31.25, 'Both left Okayama. Which train goes to Takamatsu?'],
  [29, 30, 76, 'Both go to Nara. Which train came from Osaka?'],
  [28, 20, 65.5, 'These two take very similar turns. Which train goes to Osaka?'],
];
const file = (id) => (side) => FRAMES + '/Pair-' + side + '-' + id + '.jpg';
const tickets = questions.flatMap(([left, right, percent]) => {
  assert.equal(distanceOf(left), distanceOf(right));
  const metres = distanceOf(left) * 1000;
  return [left, right].map((id) => ({ id, percent, metres, view: 1, sky: 0, reverse: false, file: file(id) }));
});
assert.equal(new Set(tickets.map((t) => t.id)).size, tickets.length);
await matchedRides(tickets);

const format = (n) => n.toLocaleString('en-US') + ' m';
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const side of sides) {
    const label = side === 'before' ? 'Before' : 'After';
    const cards = [];
    for (const [left, right, percent, question] of questions) {
      const length = distanceOf(left) * 1000;
      const caption = format((length * percent) / 100) + ' of ' + format(length) + '   ·   ' + percent + '%';
      const files = await Promise.all([left, right].map((id) => readFile(file(id)(side), 'base64')));
      assert.notEqual(files[0], files[1], question);
      cards.push({ question, caption, files });
    }
    const data = await page.evaluate(comparisonSheet, {
      cards,
      title: 'Left or right?   ·   ' + label,
      view: 1,
      train: 'E233',
      light: 'Day',
    });
    await writeFile(OUT + '/WhichLine-' + label + '.webp', Buffer.from(data, 'base64'));
    console.log(label, cards.length, 'pairs of lines at equal distances');
  }
} finally {
  await browser.close();
}
