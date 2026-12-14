// Short cab gallery for review, using the same paused frames as the
// comparison sheets. Crop all of them to the same E233 windscreen.
import { chromium } from 'playwright-core';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { galleries } from './route-frames.mjs';
import { routes } from './routes.js';
import { launch } from './launch.mjs';

const { AFTER = 'BuildLocal/after', OUT = 'Docs/Captures/Routes' } = process.env;
await mkdir(OUT, { recursive: true });
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const [region, title, rows] of galleries) {
    const cards = [];
    for (const [id, out, back] of rows) {
      const { a, b } = routes[id];
      for (const reverse of [false, true]) {
        const point = reverse ? back : out;
        const name = id + (reverse ? '-back' : '') + '-' + point + '-1.jpg';
        const bytes = await readFile(AFTER + '/' + name);
        cards.push({
          id: String(id).padStart(2, '0'),
          from: reverse ? b : a,
          to: reverse ? a : b,
          point,
          image: 'data:image/jpeg;base64,' + bytes.toString('base64'),
        });
      }
    }
    const data = await page.evaluate(
      async ({ title, cards }) => {
        const c = document.createElement('canvas');
        const width = 912,
          height = 316,
          gap = 20,
          row = height + 59;
        c.width = width * 2 + gap * 3;
        c.height = 105 + (row * cards.length) / 2 + gap;
        const ctx = c.getContext('2d');
        const ink = '#f3f7f9',
          accent = '#59e1bd',
          secondary = '#bccddd';
        ctx.fillStyle = '#0d1924';
        ctx.fillRect(0, 0, c.width, c.height);
        function text(msg, x, y, size, color, align = 'left') {
          ctx.font = '600 ' + size + 'px system-ui';
          ctx.fillStyle = color;
          ctx.textAlign = align;
          ctx.fillText(msg, x, y);
        }
        text(title, gap, 48, 36, ink);
        text(
          'DreamRail   /   E233   ·   Driver   ·   Day   ·   Short ride',
          c.width - gap,
          46,
          21,
          secondary,
          'right',
        );
        text('OUTBOUND', gap, 98, 18, ink);
        text('RETURN', width + gap * 2, 98, 18, accent);
        for (const [i, card] of cards.entries()) {
          const x = gap + (i % 2) * (width + gap);
          const y = 105 + Math.floor(i / 2) * row;
          const color = i % 2 ? accent : ink;
          const frame = new Image();
          frame.src = card.image;
          await frame.decode();
          if (frame.naturalWidth !== 1280 || frame.naturalHeight !== 720)
            throw Error('Capture at the default desktop size for ' + card.from);
          text(card.id, x, y + 37, 22, secondary);
          text(card.from + ' → ' + card.to, x + 52, y + 37, 26, color);
          text(card.point + '%', x + width, y + 37, 21, secondary, 'right');
          ctx.drawImage(frame, 356, 147, width, height, x, y + 52, width, height);
        }
        return c.toDataURL('image/webp', 0.85).split(',')[1];
      },
      { title, cards },
    );
    await writeFile(OUT + '/Driver-' + region + '.webp', Buffer.from(data, 'base64'));
  }
} finally {
  await browser.close();
}
