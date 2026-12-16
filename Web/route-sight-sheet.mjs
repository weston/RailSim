// Make the reading examples from the saved Driver photographs. Keep
// the entire cab in both columns, including pillars and instruments.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';

const {
  INPUT = 'BuildLocal/sights',
  EXAMPLES = '60',
  SHEET = EXAMPLES === '70' ? 'BuildLocal/Six-Windows.webp' : 'BuildLocal/CabWindows.webp',
} = process.env;
assert.ok(['60', '70'].includes(EXAMPLES), 'Choose the examples for 60 or 70 trains');
const examples = EXAMPLES === '70' ? [
  ['RailStar', 25, false, 'postTown', 'Look right for the dark shopfronts at Narai'],
  ['400L', 19, true, 'kurobe', 'Find the red bridge over the Kurobe'],
  ['E353', 33, false, 'whiteHeron', 'Look up for the white keep at Himeji'],
  ['Max16', 14, true, 'topiary', 'Look left for the bear in the station gardens'],
  ['Paleo', 31, false, 'blueSpan', 'Find the blue bridge beyond the boiler'],
  ['885', 40, false, 'springs', 'Watch the steam rise above the baths'],
] : [
  ['GSE', 39, false, 'balloons', 'Look for the balloons over the Saga plain'],
  ['E233', 10, true, 'E6', 'Find the Komachi among the maples'],
  ['0', 44, false, 'cave', 'Watch for the falls behind the green footbridge'],
  ['C57', 26, true, 'lakeCruise', 'Watch for two bows on the lake boat'],
  ['E7', 31, true, 'mikanRail', 'Follow the orange crates up the slope'],
  ['103', 50, true, 'feedingGround', 'Find the cranes opposite the log station'],
];
const rows = [];
for (const [train, id, reverse, keys, clue] of examples) {
  const { a, b } = routes[id];
  const trip = reverse ? [b, a] : [a, b];
  const frames = [];
  for (const device of ['desktop', 'phone']) {
    const base = INPUT + '/' + train + '-' + device + '/';
    const data = JSON.parse(await readFile(base + 'summary.json', 'utf8'));
    const shot = data.find((r) => r.id === id && r.reverse === reverse);
    assert.ok(shot, train + ' missing on ' + trip.join(' → '));
    assert.equal(shot.train, train);
    assert.equal(shot.keys, keys);
    assert.ok(shot.approach.span >= 60);
    const file = id + (reverse ? '-back' : '') + '-' + shot.percent + '-1.jpg';
    frames.push({ src: await readFile(base + file, 'base64'), percent: shot.percent });
  }
  rows.push({ train, trip: trip.join(' → '), clue, frames });
}

const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  const sheet = await page.evaluate(async (rows) => {
    const canvas = document.createElement('canvas');
    const step = 552;
    canvas.width = 1080;
    canvas.height = 110 + rows.length * step;
    const context = canvas.getContext('2d');
    context.fillStyle = '#0c1924';
    context.fillRect(0, 0, canvas.width, canvas.height);
    context.imageSmoothingQuality = 'high';
    function label(text, x, y, size, color) {
      context.fillStyle = color;
      context.font = '600 ' + size + 'px system-ui';
      if (x + context.measureText(text).width > canvas.width - 12) throw Error('Clipped label ' + text);
      context.fillText(text, x, y);
    }
    const ink = '#eff4f6',
      muted = '#b5c5d4',
      green = '#64e9c7';
    label('Through two windows', 24, 50, 38, ink);
    label('Driver   /   Daylight   /   HUD hidden', 625, 48, 24, muted);
    label('The same sight from a desktop and a phone. Each percentage starts at the boarding station.', 24, 87, 22, muted);
    for (const [index, row] of rows.entries()) {
      const y = 174 + index * step;
      label(row.train, 24, y - 19, 30, green);
      const tripX = Math.max(122, 44 + Math.ceil(context.measureText(row.train).width));
      label(row.trip, tripX, y - 19, 30, ink);
      for (const [i, { src, percent }] of row.frames.entries()) {
        const image = new Image();
        image.src = 'data:image/jpeg;base64,' + src;
        await image.decode();
        const size = i ? [390, 844] : [1280, 720];
        if (image.naturalWidth !== size[0] || image.naturalHeight !== size[1]) throw Error('Unexpected viewport');
        const x = i ? 848 : 24;
        context.drawImage(image, x, y, i ? 208 : 800, 450);
        label((i ? 'Phone' : 'Desktop') + '   ' + percent + '%', x, y + 479, 22, green);
      }
      label(row.clue, 246, y + 479, 22, ink);
    }
    return canvas.toDataURL('image/webp', 0.88).split(',')[1];
  }, rows);
  await writeFile(SHEET, Buffer.from(sheet, 'base64'));
} finally {
  await browser.close();
}
