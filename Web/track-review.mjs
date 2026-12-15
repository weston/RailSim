// Capture matching progress and weather from two independently staged
// builds. Only the driver sheets crop the cab surround. The original
// 1280 × 720 renders are kept under BuildLocal for closer inspection.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { matchedRides, FRAMES, OUT, sides } from './track-capture.mjs';
import { galleries } from './route-frames.mjs';
import { daytime } from './track-views.mjs';

assert.deepEqual(
  daytime.map((row) => row[0]),
  routes.map((r) => r.id),
);
const all = galleries.flatMap(([region, title, lines]) => {
  const rows = lines.map(([id]) => daytime[id]);
  return [
    { name: region + '-Driver', title: title + ' · Driver', rows, view: 1, sky: 0 },
    { name: region + '-Outside', title: title + ' · Outside', rows, view: 3, sky: 0 },
  ];
});
// Driver goes out, Outside takes the return. Each percentage is
// measured from its boarding platform, including on the way back.
const roads = [
  [7, 36.7, 63.5, 'Green onions on a little flatbed'],
  [14, 50.8, 49.7, 'The canola fields of Sorachi'],
  [15, 52.3, 47.6, 'Milk collection below Mount Rishiri'],
  [30, 53.4, 47.8, 'The steps up to the Kuze crossing'],
  [31, 54.7, 45.4, 'Crates of oranges in the Izumi hills'],
  [45, 37, 61.8, 'The bus by the Hokuei turbines'],
];
const nights = [
  [1, 41, 55, 'The wheel beyond the Tama crossing'],
  [3, 65, 32, 'The suspended train beyond the freight yard'],
  [4, 58, 38, 'Lights in the Katsunuma cellar'],
  [9, 53, 44, 'Lanterns along the Kitakami'],
  [13, 59.5, 40, 'The Muroran furnaces through the tunnel mouth'],
  [20, 61, 30, 'The glass dome and drums at Kanazawa'],
  [28, 30, 67, 'The cask yard on the Yamazaki bend'],
  [29, 74, 23, 'The deer and lanterns of Nara'],
  [32, 37, 58, 'Kobe’s red tower and white sails'],
  [33, 19, 80, 'The cables by Maiko'],
  [35, 13, 85, 'The gate in the shallows at Miyajima'],
  [38, 63, 33, 'Two wheelhouses on the bay ferry'],
  [39, 8, 84, 'Tethered balloons on the Saga plain'],
  [41, 39, 62, 'The lights of Iwakuro under Seto Ohashi'],
  [43, 44, 54, 'Illuminated vines above the Yoshino'],
];
// These are still short tickets. The E5 covers more ground, including
// a separate dock on the Yokohama approach. Board there for row three.
const extended = [
  [1, 52.86, 53.1, 'An E233 on the Tama crossing'],
  [1, 66.4, 72, 'A turn of the wheel above the quay'],
  [1, 25.74, 29.24, 'Leaving Yokohama past the white sails', true],
  [3, 73.8, 77.55, 'A suspended monorail crosses the line'],
  [4, 66, 68.9, 'Rows of vines below the wooded cut'],
  [12, 30.08, 31.8, 'Into the Seikan tunnel'],
  [24, 61.8, 64.47, 'The reversing station at Obasute'],
  [31, 30.42, 32.7, 'The airport branch alongside the depot'],
  [41, 42, 54.8, 'Iwakuro and the Nabeshima lighthouse'],
  [50, 39.32, 40.4, 'The river winds through the snow'],
];
const sheets = [
  { name: 'E5-Driver', title: 'Longer tickets · Driver', rows: extended, view: 1, sky: 0, train: 'E5' },
  { name: 'E5-Outside', title: 'Longer tickets · Outside', rows: extended, view: 3, sky: 0, train: 'E5' },
  { name: 'Night-Driver', title: 'After dark', rows: nights, view: 1, sky: 2 },
  { name: 'Night-Outside', title: 'The return at night', rows: nights, view: 3, sky: 2, reverse: true },
  ...all,
  { name: 'Crossings-Driver', title: 'Six crossings from the cab', rows: roads, view: 1, sky: 0 },
  { name: 'Crossings-Outside', title: 'The return trip', rows: roads, view: 3, sky: 0, reverse: true },
];
const file = (sheet, side, index) => FRAMES + '/' + sheet.name + '-' + index + '-' + side + '.jpg';
await matchedRides(
  sheets.flatMap((sheet) =>
    sheet.rows.map(([id, cab, outside, , reverse = sheet.reverse], i) => ({
      id,
      view: sheet.view,
      sky: sheet.sky,
      reverse: !!reverse,
      train: sheet.train,
      percent: sheet.view === 1 ? cab : outside,
      file: (side) => file(sheet, side, i),
    })),
  ),
);

// A shorter sheet for the PR opening. Use the same stored frames as the
// six regional sheets, with no second exposure or change to the crop.
for (const view of [1, 3]) {
  const rows = [1, 3, 4, 41, 50].map((id) => daytime[id]);
  const name = view === 1 ? 'Driver' : 'Outside';
  sheets.push({ name, title: 'Five rides · ' + name, view, sky: 0, rows, sampler: true });
}

const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const sheet of sheets) {
    const cards = [];
    for (const [i, [id, cab, outside, caption, reverse = sheet.reverse]] of sheet.rows.entries()) {
      const { a, b } = routes[id];
      const source = sheet.sampler
        ? all.find((s) => s.view === sheet.view && s.rows.includes(daytime[id]))
        : sheet;
      const index = sheet.sampler ? source.rows.indexOf(daytime[id]) : i;
      const files = await Promise.all(sides.map((s) => readFile(file(source, s, index), 'base64')));
      cards.push({
        line: reverse ? b + ' → ' + a : a + ' → ' + b,
        caption,
        files,
        percent: sheet.view === 1 ? cab : outside,
      });
    }
    const base64 = await page.evaluate(
      async ({ cards, title, view, light, train }) => {
        const c = document.createElement('canvas');
        const cab = view === 1;
        const w = cab ? 880 : 800,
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
        text(train + '   /   ' + light + '   /   HUD hidden', c.width - pad, 49, 23, dim, 'right');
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
            if (cab) {
              const [left, top] = train === 'E5' ? [308, 95] : [392, 100];
              ctx.drawImage(img, left, top, w, h, x, y, w, h);
            } else ctx.drawImage(img, x, y, w, h);
          }
          text(row.line, pad, y + h + 37, 23, ink);
          text(row.caption, w + pad * 1.5, y + h + 37, 22, dim, 'center');
          text(row.percent + '%', c.width - pad, y + h + 37, 21, accent, 'right');
        }
        return c.toDataURL('image/webp', 0.84).split(',')[1];
      },
      {
        cards,
        train: sheet.train ?? 'E233',
        title: sheet.title,
        view: sheet.view,
        light: sheet.sky === 2 ? 'Night' : 'Day',
      },
    );
    await writeFile(OUT + '/' + sheet.name + '.webp', Buffer.from(base64, 'base64'));
    console.log(sheet.name, cards.length, 'matched pairs');
  }
} finally {
  await browser.close();
}
