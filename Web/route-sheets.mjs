// Arrange the untouched game frames from route-captures.mjs in pairs.
// No HUD, post-processing, camera overrides or replacement scenery.
import { chromium } from 'playwright-core';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { routes } from './routes.js';
import { shots } from './route-frames.mjs';
import { launch } from './launch.mjs';

const {
  BEFORE = 'BuildLocal/original-frames',
  AFTER = 'BuildLocal/after',
  ROUTES,
  OUT = 'Docs/Captures/Routes',
} = process.env;
await mkdir(OUT, { recursive: true });
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const id of ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id)) {
    const { a, b, name } = routes[id];
    const pairs = [];
    for (const [at, view] of shots(id)) {
      const files = await Promise.all(
        [BEFORE, AFTER].map(
          async (dir) =>
            'data:image/jpeg;base64,' +
            (await readFile(dir + '/' + id + '-' + at + '-' + view + '.jpg')).toString('base64'),
        ),
      );
      pairs.push({ at, view: view === 1 ? 'Driver' : 'Outside', files });
    }
    const data = await page.evaluate(
      async ({ a, b, name, pairs, id }) => {
        const c = document.createElement('canvas');
        const w = 640,
          h = 360;
        c.width = 2 * w + 60;
        c.height = 130 + (h + 53) * pairs.length;
        const ctx = c.getContext('2d');
        ctx.fillStyle = '#0d1924';
        ctx.fillRect(0, 0, c.width, c.height);
        ctx.imageSmoothingQuality = 'high';
        const text = (msg, x, y, size, color) => {
          ctx.font = '600 ' + size + 'px system-ui';
          ctx.fillStyle = color;
          ctx.fillText(msg, x, y);
        };
        text(a + ' → ' + b, 22, 44, 32, '#f3f7f9');
        text('DreamRail   /   ' + String(id).padStart(2, '0') + '   /   ' + name, 22, 77, 19, '#b8c6d4');
        text('E233    ·    DAY    ·    SHORT RIDE', c.width - 328, 46, 18, '#b8c6d4');
        text('BEFORE', 22, 119, 21, '#d6dfe8');
        text('AFTER', w + 40, 119, 21, '#59e1bd');
        for (let i = 0; i < pairs.length; i++) {
          const y = 133 + (h + 53) * i,
            p = pairs[i];
          for (let k = 0; k < 2; k++) {
            const shot = new Image();
            shot.src = p.files[k];
            await shot.decode();
            if (shot.naturalWidth !== 1280 || shot.naturalHeight !== 720)
              throw Error('Unexpected output size');
            ctx.drawImage(shot, k * (w + 20) + 20, y, w, h);
          }
          text(p.view + '   /   ' + p.at + '%', 22, y + h + 29, 18, '#d4e1ec');
        }
        return c.toDataURL('image/webp', 0.79).split(',')[1];
      },
      { a, b, name, pairs, id },
    );
    await writeFile(OUT + '/' + String(id).padStart(2, '0') + '.webp', Buffer.from(data, 'base64'));
  }
} finally {
  await browser.close();
}
