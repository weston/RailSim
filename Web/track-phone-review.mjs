// The full width of the 390 × 844 WebKit windscreen. A landmark that
// looks excellent on a desktop can be completely out of shot here.
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { galleries } from './route-frames.mjs';
import { moments } from './route-sights.mjs';
import { matchedRides, FRAMES, OUT, sides } from './track-capture.mjs';

process.env.DEVICE = 'phone';
process.env.BROWSER = 'webkit';
const file = (id, reverse, side) => FRAMES + '/Phone-' + id + (reverse ? '-back-' : '-') + side + '.jpg';
const directions = [false, true];
await matchedRides(
  moments.flatMap(([id, , out, back]) =>
    directions.map((reverse) => ({
      id,
      view: 1,
      sky: 0,
      reverse,
      percent: reverse ? back : out,
      file: (side) => file(id, reverse, side),
    })),
  ),
);

const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const [group, title, rows] of galleries) {
    const pairs = [];
    for (const [id] of rows) {
      const { a, b } = routes[id];
      const [, , out, back] = moments[id];
      const cards = [];
      for (const reverse of directions) {
        const photos = await Promise.all(sides.map((side) => readFile(file(id, reverse, side), 'base64')));
        cards.push({
          journey: reverse ? b + ' → ' + a : a + ' → ' + b,
          percent: reverse ? back : out,
          photos,
        });
      }
      pairs.push({ id, cards });
    }
    const webp = await page.evaluate(
      async ({ title, pairs }) => {
        const c = document.createElement('canvas');
        const pad = 24,
          gap = 10,
          w = 390,
          h = 374,
          step = h + 70,
          column = w * 2 + gap;
        c.width = column * 2 + 4 * pad;
        c.height = 128 + pairs.length * step;
        const ctx = c.getContext('2d');
        const bg = '#0c1924',
          accent = '#64e9c7',
          ink = '#eff4f6',
          dim = '#b5c5d4';
        ctx.fillStyle = bg;
        ctx.fillRect(0, 0, c.width, c.height);
        const label = (msg, x, y, size, color, align = 'left') => {
          ctx.font = '600 ' + size + 'px system-ui';
          ctx.fillStyle = color;
          ctx.textAlign = align;
          ctx.fillText(msg, x, y);
        };
        label(title, pad, 47, 35, ink);
        label(
          'WebKit   /   390 × 844   /   Driver   /   E233   /   Day   /   HUD hidden',
          c.width - pad,
          45,
          22,
          dim,
          'right',
        );
        for (const j of [0, 1]) {
          const x = pad + j * (2 * pad + column);
          label('BEFORE', x, 100, 19, dim);
          label('AFTER', x + w + gap, 100, 19, accent);
          label(j ? 'RETURN' : 'OUTBOUND', x + column, 100, 19, dim, 'right');
          for (const [i, { id, cards }] of pairs.entries()) {
            const { journey, percent, photos } = cards[j];
            const y = 118 + i * step;
            for (const [k, data] of photos.entries()) {
              const img = new Image();
              img.src = 'data:image/jpeg;base64,' + data;
              await img.decode();
              if (img.naturalWidth !== w || img.naturalHeight !== 844) throw Error('Unexpected phone size');
              ctx.drawImage(img, 0, 132, w, h, x + k * (w + gap), y, w, h);
            }
            label(String(id).padStart(2, '0'), x, y + h + 36, 23, dim);
            label(journey, x + 51, y + h + 36, 24, ink);
            label(percent + '%', x + column, y + h + 36, 23, accent, 'right');
          }
        }
        return c.toDataURL('image/webp', 0.85).split(',')[1];
      },
      { title, pairs },
    );
    await writeFile(OUT + '/Phone-' + group + '.webp', Buffer.from(webp, 'base64'));
    console.log(group, 2 * rows.length, 'phone pairs');
  }
} finally {
  await browser.close();
}
