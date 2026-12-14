// Capture matching progress and weather from two independently staged
// builds. Only the driver sheets crop the cab surround. The original
// 1280 × 720 renders are kept under BuildLocal for closer inspection.
import assert from 'node:assert/strict';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { withGame } from './route-browser.mjs';
import { launch } from './launch.mjs';
import { routes } from './routes.js';

const {
  BEFORE_BUILD,
  AFTER_BUILD = 'BuildLocal/Web',
  FRAMES = 'BuildLocal/track-frames',
  OUT = 'Docs/Captures/Track',
} = process.env;
assert.ok(BEFORE_BUILD, 'Set BEFORE_BUILD to the staged main build');

// Route, Driver %, Outside %, caption. Outside looks back down the line.
const track = [
  [1, 51, 54, 'Meeting an E233 over the Tama'],
  [8, 36, 38, 'Solid slabs by the dairy pastures'],
  [15, 51, 47, 'Timber ties on the way to Wakkanai'],
  [19, 36, 38, 'The recessed panels under the pass'],
  [20, 63, 63, 'A curve on the Hokuriku Shinkansen'],
  [41, 51, 51, 'Between the Seto bridge walkways'],
  [3, 85, 88, 'The lines spread apart before the platform'],
];
// Driver goes out, Outside takes the return. Each percentage is
// measured from its boarding platform, including on the way back.
const roads = [
  [7, 36.7, 63.5, 'Green onions on a little flatbed'],
  [14, 50.8, 49.7, 'The canola fields of Sorachi'],
  [15, 52.3, 47.6, 'Milk collection below Mount Rishiri'],
  [30, 53.4, 47.8, 'The steps up to the Kuze crossing'],
  [31, 64.7, 35.4, 'Crates of oranges in the Izumi hills'],
  [45, 38, 61.8, 'The bus by the Hokuei turbines'],
];
const nights = [
  [1, 37, 55, 'The wheel beyond the Tama crossing'],
  [3, 67, 30, 'The suspended train beyond the freight yard'],
  [4, 58, 38, 'Lights in the Katsunuma cellar'],
  [9, 53, 44, 'Lanterns along the Kitakami'],
  [32, 37, 54, 'Kobe’s red tower and white sails'],
  [33, 19, 75, 'The cables by Maiko'],
  [35, 13, 85, 'The gate in the shallows at Miyajima'],
  [38, 63, 33, 'Two wheelhouses on the bay ferry'],
  [39, 8, 84, 'Tethered balloons on the Saga plain'],
  [41, 39, 58, 'Beneath the road deck at Seto Ohashi'],
];
const sheets = [
  { name: 'Night-Driver', title: 'After dark', rows: nights, view: 1, sky: 2 },
  { name: 'Night-Outside', title: 'The return at night', rows: nights, view: 3, sky: 2, reverse: true },
  { name: 'Driver', title: 'From the cab', rows: track, view: 1, sky: 0 },
  { name: 'Outside', title: 'Beside the train', rows: track, view: 3, sky: 0 },
  { name: 'Crossings-Driver', title: 'Six crossings from the cab', rows: roads, view: 1, sky: 0 },
  { name: 'Crossings-Outside', title: 'The return trip', rows: roads, view: 3, sky: 0, reverse: true },
];
const sides = ['before', 'after'];
const file = (sheet, side, index) => FRAMES + '/' + sheet.name + '-' + index + '-' + side + '.jpg';
await mkdir(FRAMES, { recursive: true });
await mkdir(OUT, { recursive: true });
for (const side of sides) {
  process.env.BUILD = side === 'before' ? BEFORE_BUILD : AFTER_BUILD;
  await withGame(async (page, check) => {
    for (const sheet of sheets) {
      const { view, sky, rows } = sheet;
      for (const [i, [id, cab, outside]] of rows.entries()) {
        const shot = await page.evaluate(
          async ({ view, ...args }) => {
            await window.loadRide(args);
            return window.capture(view);
          },
          {
            id,
            view,
            sky,
            train: 'E233',
            reverse: !!sheet.reverse,
            full: false,
            progress: (view === 1 ? cab : outside) / 100,
          },
        );
        check();
        assert.ok(shot.length > 4000);
        await writeFile(file(sheet, side, i), Buffer.from(shot, 'base64'));
      }
    }
  });
}

const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const sheet of sheets) {
    const cards = [];
    for (const [i, [id, cab, outside, caption]] of sheet.rows.entries()) {
      const { a, b } = routes[id];
      const files = await Promise.all(sides.map((s) => readFile(file(sheet, s, i), 'base64')));
      cards.push({
        line: sheet.reverse ? b + ' → ' + a : a + ' → ' + b,
        caption,
        files,
        percent: sheet.view === 1 ? cab : outside,
      });
    }
    const base64 = await page.evaluate(
      async ({ cards, title, view, light }) => {
        const c = document.createElement('canvas');
        const cab = view === 1;
        const w = cab ? 912 : 800,
          h = cab ? 316 : 450,
          pad = 24,
          step = h + 71;
        c.width = 2 * w + 3 * pad;
        c.height = 126 + cards.length * step;
        const ctx = c.getContext('2d');
        ctx.fillStyle = '#0c1924';
        ctx.fillRect(0, 0, c.width, c.height);
        ctx.imageSmoothingQuality = 'high';
        const text = (msg, x, y, size, color, align = 'left') => {
          ctx.fillStyle = color;
          ctx.font = '600 ' + size + 'px system-ui';
          ctx.textAlign = align;
          ctx.fillText(msg, x, y);
        };
        const accent = '#64e9c7',
          ink = '#eff4f6',
          dim = '#b5c5d4';
        text(title, pad, 52, 38, ink);
        text('E233   /   ' + light + '   /   HUD hidden', c.width - pad, 49, 23, dim, 'right');
        text('BEFORE', pad, 105, 20, dim);
        text('AFTER', 2 * pad + w, 105, 20, accent);
        for (const [i, row] of cards.entries()) {
          const y = 122 + i * step;
          for (const [j, data] of row.files.entries()) {
            const img = new Image();
            img.src = 'data:image/jpeg;base64,' + data;
            await img.decode();
            if (img.naturalWidth !== 1280 || img.naturalHeight !== 720) throw Error('Unexpected view size');
            const x = pad + j * (pad + w);
            if (cab) ctx.drawImage(img, 356, 147, w, h, x, y, w, h);
            else ctx.drawImage(img, x, y, w, h);
          }
          text(row.line, pad, y + h + 37, 23, ink);
          text(row.caption, w + pad * 1.5, y + h + 37, 22, dim, 'center');
          text(row.percent + '%', c.width - pad, y + h + 37, 21, accent, 'right');
        }
        return c.toDataURL('image/webp', 0.84).split(',')[1];
      },
      { cards, title: sheet.title, view: sheet.view, light: sheet.sky === 2 ? 'Night' : 'Day' },
    );
    await writeFile(OUT + '/' + sheet.name + '.webp', Buffer.from(base64, 'base64'));
    console.log(sheet.name, cards.length, 'matched pairs');
  }
} finally {
  await browser.close();
}
