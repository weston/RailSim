// Generate the static instrument faces for the native renderers.
import { chromium } from 'playwright-core';
import { writeFile } from 'node:fs/promises';
import { fixtures, stationNames } from './wayfinding.js';
import { paintPanel } from './instruments.js';
const browser = await chromium.launch({ channel: 'chrome' });
try {
  const page = await browser.newPage();
  const data = await page.evaluate((code) => {
    const paint = Function('return (' + code + ')')();
    return paint(document.createElement('canvas')).toDataURL('image/png').split(',')[1];
  }, paintPanel.toString());
  await writeFile('Art/Panel.png', Buffer.from(data, 'base64'));
  const board = await page.evaluate(
    ([source, stations]) => {
      const artist = Function('stationNames', 'return (' + source + ')')(stations);
      return artist(document.createElement('canvas')).toDataURL('image/png').split(',')[1];
    },
    [fixtures.toString(), stationNames],
  );
  await writeFile('Art/Fixtures.png', Buffer.from(board, 'base64'));
} finally {
  await browser.close();
}
