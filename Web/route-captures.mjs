// Render repeatable frames with the shipped scene, WebAssembly and cameras.
// Only the lobby and HUD are omitted. No test hooks in the distribution.
// Run from the checkout after Scripts/web.sh build. For the earlier build,
// set BUILD=BuildLocal/Before and OUT=BuildLocal/before.
import { once } from 'node:events';
import { spawn } from 'node:child_process';
import { mkdir, writeFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { shots } from './route-frames.mjs';

const {
  BUILD = 'BuildLocal/Web',
  OUT = 'BuildLocal/after',
  ROUTES,
  POINTS,
  VIEWS,
  BACK,
  FULL,
  TOUCH,
  SKY = '0',
  TRAIN = 'E233',
  BROWSER,
} = process.env;
const dir = OUT;
await mkdir(dir, { recursive: true });
// The module graph opens a burst of connections. Use the same queue as
// the game tests (including for a saved build from an earlier checkout).
const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
  stdio: ['ignore', 'pipe', 'inherit'],
});
const errors = [];
let browser;
try {
  const url = (await once(server.stdout, 'data'))[0].toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
  browser = await launch(BROWSER === 'webkit' ? webkit : chromium);
  const page = await browser.newPage({
    viewport: TOUCH ? { width: 390, height: 844 } : { width: 1280, height: 720 },
    isMobile: !!TOUCH,
    hasTouch: !!TOUCH,
    deviceScaleFactor: TOUCH ? 3 : 1,
  });
  page.on('pageerror', (e) => errors.push(e.message));
  page.on('console', (m) => {
    if (m.type() === 'error' || /INVALID_|OUT_OF_MEMORY/.test(m.text())) errors.push(m.text().slice(0, 300));
  });
  if (BUILD !== 'BuildLocal/Web') {
    // Playwright supplies the MIME type from the file extension. Serve
    // the archived files only to this new local browser page.
    await page.route(url + '**', (route) => {
      const pathname = new URL(route.request().url()).pathname;
      return route.fulfill({ path: BUILD + (pathname === '/' ? '/index.html' : pathname) });
    });
  }
  await page.route('**/game.js', (route) =>
    route.fulfill({ contentType: 'application/javascript', body: '' }),
  );
  await page.goto(url);
  await page.evaluate(async () => {
    const [{ default: start }, { createScene }, { rideTrip }, { file }, { Rides }] = await Promise.all([
      import('./core.mjs'),
      import('./scene.js'),
      import('./ride-trip.js'),
      import('./files.js'),
      import('./rides.js'),
    ]);
    const core = await start({ locateFile: file });
    const catalog = core.catalogue();
    const canvas = document.querySelector('#world');
    document.body.replaceChildren(canvas);
    canvas.hidden = false;
    const scene = await createScene(canvas, core, catalog, () => {});
    const fleet = new Rides(catalog.models);
    fleet.unlimited = true;
    while (fleet.offers.length) {
      if (!fleet.build(fleet.offers[0].id)) throw Error('Could not build test line');
    }
    const unlocked = fleet.save();
    let shift;
    window.loadRide = async ({ id, reverse, sky, train, full, progress }) => {
      if (shift) {
        scene.release();
        core.endRun();
      }
      const book = new Rides(catalog.models);
      if (!book.read(unlocked) || !book.chooseLine(id)) throw Error('Missing line ' + id);
      if (book.line.reverse !== reverse && !book.swap()) throw Error('Cannot reverse ' + id);
      if (book.s.train !== train && !book.buyTrain(train)) throw Error('Missing train ' + train);
      Object.assign(book.s, { full, sky });
      shift = rideTrip(book);
      if (id === 41 && full) await scene.inlet();
      shift.progress = progress;
      if (!core.beginRun(shift.t.model, shift.limit, shift.t.load, true) || !core.useRoute(shift))
        throw Error('Could not board ' + id);
      core.command('journeyPower', 0);
    };
    window.capture = (view) => {
      core.command('view', view);
      const cam = core.step(0, 0, 0, false, false, 0, 0).slice();
      const state = core.status();
      if (state.view !== view) throw Error('Wrong camera');
      state.shift = shift;
      scene.sync(state);
      scene.render(cam, 0, 0, 0, true);
      return canvas.toDataURL('image/jpeg', 0.93).split(',')[1];
    };
  });
  for (const id of ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id)) {
    const pairs =
      POINTS || VIEWS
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
        if (errors.length) throw Error(errors.join('\n'));
        const path = dir + '/' + id + (BACK ? '-back' : '') + '-' + percent + '-' + view + '.jpg';
        if (!result || result.length < 4000) throw Error('Empty frame ' + path);
        await writeFile(path, Buffer.from(result, 'base64'));
      }
    }
    console.log('Captured', id, routes[id].a, routes[id].b);
  }
} finally {
  await browser?.close();
  server.kill();
}
