// Render repeatable frames with the shipped scene, WebAssembly and cameras.
// Only the lobby and HUD are omitted. No test hooks in the distribution.
// Run from the checkout after Scripts/web.sh build. For the earlier build,
// set BUILD=BuildLocal/Before and OUT=BuildLocal/original-frames.
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';
import { shots, highlight } from './route-frames.mjs';
import { firstTrain, distanceOf } from './rides.js';
import { marker } from './track-views.mjs';

const {
  OUT = 'BuildLocal/after',
  ROUTES,
  POINTS,
  GALLERY,
  LANDMARKS,
  VIEWS,
  BACK,
  FULL,
  SKY = '0',
  TRAIN = 'E233',
} = process.env;
// Photograph the timing marker separately. Never read the frame buffer
// during a timed run. Keep its E233 ticket, resolution and cruising speed.
const timing = LANDMARKS === '1';
if (timing && (TRAIN !== firstTrain || FULL || SKY !== '0' || GALLERY || POINTS || VIEWS))
  throw Error('LANDMARKS=1 uses the two daylight E233 views on each short ride');
function points(id) {
  if (timing) return [1, 3].map((view) => [marker(id, view, !!BACK), view]);
  return GALLERY
    ? [[highlight(id, !!BACK, GALLERY === 'phone'), 1]]
    : POINTS || VIEWS
      ? (POINTS ?? '20,45,70')
          .split(',')
          .map(Number)
          .flatMap((p) => (VIEWS ?? '1,3').split(',').map((v) => [p, Number(v)]))
      : shots(id);
}
const dir = OUT;
await mkdir(dir, { recursive: true });
await withGame(async (page, check) => {
  for (const id of ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id)) {
    const pairs = points(id);
    const metres = timing ? Math.round(distanceOf(id) * 1000) : undefined;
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
        const result = await page.evaluate(([view, length]) => window.capture(view, length), [view, metres]);
        check();
        const name = timing
          ? [id, BACK ? 'back' : 'out', view === 1 ? 'Driver' : 'Outside'].join('-')
          : id + (BACK ? '-back' : '') + '-' + percent + '-' + view;
        const path = dir + '/' + name + '.jpg';
        if (!result || result.length < 4000) throw Error('Empty frame ' + path);
        await writeFile(path, Buffer.from(result, 'base64'));
      }
    }
    console.log('Captured', id, routes[id].a, routes[id].b);
  }
}, timing);
