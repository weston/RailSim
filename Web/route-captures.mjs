// Render repeatable frames with the shipped scene, WebAssembly and cameras.
// Only the lobby and HUD are omitted. No test hooks in the distribution.
// Run from the checkout after Scripts/web.sh build. For the earlier build,
// set BUILD=BuildLocal/Before and OUT=BuildLocal/original-frames.
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';
import { shots, highlight } from './route-frames.mjs';

const {
  OUT = 'BuildLocal/after',
  ROUTES,
  POINTS,
  GALLERY,
  VIEWS,
  BACK,
  FULL,
  SKY = '0',
  TRAIN = 'E233',
} = process.env;
const dir = OUT;
await mkdir(dir, { recursive: true });
await withGame(async (page, check) => {
  for (const id of ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id)) {
    const pairs = GALLERY
      ? [[highlight(id, !!BACK, GALLERY === 'phone'), 1]]
      : POINTS || VIEWS
        ? (POINTS ?? '20,45,70')
            .split(',')
            .map(Number)
            .flatMap((p) => (VIEWS ?? '1,3').split(',').map((v) => [p, Number(v)]))
        : shots(id);
    for (const percent of new Set(pairs.map(([p]) => p))) {
      await page.evaluate((args) => window.loadRide(args), {
        id,
        progress: percent / 100,
        reverse: !!BACK,
        full: !!FULL,
        sky: Number(SKY),
        train: TRAIN,
      });
      for (const [p, view] of pairs) {
        if (percent !== p) continue;
        const result = await page.evaluate((view) => window.capture(view), view);
        check();
        const path = dir + '/' + id + (BACK ? '-back' : '') + '-' + percent + '-' + view + '.jpg';
        if (!result || result.length < 4000) throw Error('Empty frame ' + path);
        await writeFile(path, Buffer.from(result, 'base64'));
      }
    }
    console.log('Captured', id, routes[id].a, routes[id].b);
  }
});
