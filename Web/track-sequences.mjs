// Run track-review.mjs first. Reuse each regional pair once and add
// two more pairs per camera, so the six rows read in travel order.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { galleries } from './route-frames.mjs';
import { daytime } from './track-views.mjs';
import { passages } from './track-passages.mjs';
import { matchedRides, FRAMES, OUT, sides } from './track-capture.mjs';

assert.deepEqual(
  passages.map(([id]) => id),
  routes.map((r) => r.id),
);
const tickets = [];
const sheets = passages.map(([id, cab, outside]) => {
  const [region, , lines] = galleries.find(([, , rows]) => rows.some(([line]) => line === id));
  const index = lines.findIndex(([line]) => line === id);
  const name = 'Line-' + String(id).padStart(2, '0');
  const rows = [];
  for (const [view, label, points, primary] of [
    [1, 'Driver', cab, daytime[id][1]],
    [3, 'Outside', outside, daytime[id][2]],
  ]) {
    const sequence = [...points, primary].sort((a, b) => a - b);
    assert.equal(sequence.length, 3);
    assert.ok(sequence[0] > 0 && sequence[2] < 100 && sequence[2] - sequence[0] >= 30, name);
    for (const [i, percent] of sequence.entries()) {
      if (i) assert.ok(percent - sequence[i - 1] >= 8, name + ' ' + label);
      const prefix =
        percent === primary ? region + '-' + label + '-' + index : name + '-' + label + '-' + percent;
      const file = (side) => FRAMES + '/' + prefix + '-' + side + '.jpg';
      if (percent !== primary) tickets.push({ id, view, sky: 0, reverse: false, percent, file });
      rows.push({ label, percent, file });
    }
  }
  return { id, name, rows };
});
assert.equal(tickets.length, routes.length * 4);
await matchedRides(tickets);

const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const { id, name, rows } of sheets) {
    const { a, b, name: line } = routes[id];
    const cards = [];
    for (const { label, percent, file } of rows) {
      const files = await Promise.all(sides.map((side) => readFile(file(side), 'base64')));
      cards.push({ label, percent, files });
    }
    const base64 = await page.evaluate(
      async ({ title, subtitle, cards }) => {
        const c = document.createElement('canvas');
        const pad = 24,
          w = 672,
          gutter = 108,
          gap = 12,
          header = 104,
          section = 68;
        const hCab = Math.round((w * 316) / 880),
          hOutside = (w * 9) / 16;
        const x2 = pad + w + gutter;
        c.width = x2 + w + pad;
        c.height = header + 2 * section + 3 * (hCab + hOutside) + 4 * gap + pad;
        const ctx = c.getContext('2d');
        ctx.fillStyle = '#0c1924';
        ctx.fillRect(0, 0, c.width, c.height);
        ctx.imageSmoothingQuality = 'high';
        const ink = '#eff4f6',
          accent = '#64e9c7',
          dim = '#b5c5d4';
        const text = (msg, x, y, size, color, align = 'left') => {
          ctx.font = '600 ' + size + 'px system-ui';
          ctx.fillStyle = color;
          ctx.textAlign = align;
          ctx.fillText(msg, x, y);
        };
        text(title, pad, 53, 36, ink);
        text(subtitle, pad, 88, 22, dim);
        text('E233   /   Day   /   HUD hidden', c.width - pad, 51, 22, dim, 'right');
        text('Distance from departure', c.width - pad, 88, 21, dim, 'right');
        let y = header;
        for (const [i, { label, percent, files }] of cards.entries()) {
          const cab = label === 'Driver',
            h = cab ? hCab : hOutside;
          if (i % 3 === 0) {
            y += section;
            text('BEFORE', pad, y - 18, 20, dim);
            text(
              label + (cab ? '  ·  Looking ahead' : '  ·  Looking back'),
              c.width / 2,
              y - 18,
              24,
              ink,
              'center',
            );
            text('AFTER', c.width - pad, y - 18, 20, accent, 'right');
          } else y += gap;
          text(percent + '%', c.width / 2, y + h / 2 + 8, 23, accent, 'center');
          for (const [j, data] of files.entries()) {
            const img = new Image();
            img.src = 'data:image/jpeg;base64,' + data;
            await img.decode();
            if (img.naturalWidth !== 1280 || img.naturalHeight !== 720) throw Error('Unexpected view size');
            const x = j ? x2 : pad;
            if (cab) ctx.drawImage(img, 392, 100, 880, 316, x, y, w, h);
            else ctx.drawImage(img, x, y, w, h);
          }
          y += h;
        }
        return c.toDataURL('image/webp', 0.81).split(',')[1];
      },
      { title: a + ' → ' + b, subtitle: line, cards },
    );
    await writeFile(OUT + '/' + name + '.webp', Buffer.from(base64, 'base64'));
    console.log(name, cards.length, 'matched pairs');
  }
} finally {
  await browser.close();
}
