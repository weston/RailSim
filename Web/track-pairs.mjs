// Compare different routes from the same cab at the same distance.
// Both crops remove the destination display as a clue.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { districts } from './route-questions.mjs';
import { routes } from './routes.js';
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

const intro = questions.map(([left, right, percent, question]) => {
  assert.equal(distanceOf(left), distanceOf(right));
  return [left, right, (distanceOf(left) * 1000 * percent) / 100, question];
});
const more = process.env.MORE === '1';
const sets = more ? districts : [['', '', intro]];
const all = [...intro, ...districts.flatMap(([, , rows]) => rows)];
const ids = new Set(all.flatMap(([a, b]) => [a, b]));
assert.equal(ids.size, routes.length);
for (const id of ids) assert.ok(routes[id], 'No such route ' + id);

const file = (id) => (side) => FRAMES + '/Pair-' + side + '-' + id + '.jpg';
const tickets = [];
for (const [, , rows] of sets) {
  for (const [left, right, distance, , answer] of rows) {
    if (more) assert.ok(answer === 0 || answer === 1);
    for (const id of [left, right]) {
      const metres = distanceOf(id) * 1000;
      assert.ok(distance > 0 && distance < metres);
      const percent = (100 * distance) / metres;
      tickets.push({ id, percent, metres, view: 1, sky: 0, reverse: false, file: file(id) });
    }
  }
}
assert.equal(new Set(tickets.map((t) => t.id)).size, tickets.length);
await matchedRides(tickets);

const format = (n) => n.toLocaleString('en-US') + ' m';
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const [group, title, rows] of sets) {
    for (const side of sides) {
      const label = side === 'before' ? 'Before' : 'After';
      const cards = [];
      for (const [left, right, distance, question] of rows) {
        const length = distanceOf(left) * 1000;
        const caption = more
          ? format(distance) + ' from the start'
          : format(distance) + ' of ' + format(length) + '   ·   ' + (100 * distance) / length + '%';
        const files = await Promise.all([left, right].map((id) => readFile(file(id)(side), 'base64')));
        assert.notEqual(files[0], files[1], question);
        cards.push({ question, caption, files });
      }
      const data = await page.evaluate(comparisonSheet, {
        cards,
        title: (title || 'Left or right?') + '   ·   ' + label,
        view: 1,
        train: 'E233',
        light: 'Day',
      });
      await writeFile(OUT + '/WhichLine' + group + '-' + label + '.webp', Buffer.from(data, 'base64'));
      console.log(group, label, cards.length, 'pairs of lines at equal distances');
    }
  }
} finally {
  await browser.close();
}
