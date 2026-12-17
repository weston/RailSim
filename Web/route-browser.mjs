import { once } from 'node:events';
import { spawn } from 'node:child_process';
import { readFile } from 'node:fs/promises';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';
import { firstTrain } from './rides.js';

// A short ticket uses the longer of the route and train distances.
// The starting train always keeps the route distance.
export async function trainMetres(page, train) {
  if (train === firstTrain) return 0;
  const metres = await page.evaluate(
    (code) => window.benchmark.core.catalogue().models.find((m) => m.code === code)?.shortMetres,
    train,
  );
  if (!Number.isFinite(metres)) throw Error('Unknown train ' + train);
  return metres;
}

// Isolate every test in a clean, nonpersistent browser context. The
// scripts and art may also come from a prior unmodified game build.
export async function withGame(use, profile = false, observeStream = false) {
  const { BUILD = 'BuildLocal/Web', BROWSER, TOUCH, DEVICE = TOUCH ? 'phone' : 'desktop' } = process.env;
  const sizes = {
    phone: [390, 844, 3],
    landscape: [844, 390, 3],
    ipad: [1024, 768, 2],
    desktop: profile ? [2560, 1440, 1] : [1280, 720, 1],
  };
  const [width, height, deviceScaleFactor] = sizes[DEVICE],
    mobile = DEVICE !== 'desktop';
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
      viewport: { width, height },
      isMobile: mobile,
      hasTouch: mobile,
      deviceScaleFactor,
    });
    page.on('pageerror', (e) => errors.push(e.message));
    page.on('console', (m) => {
      if (m.type() === 'error' || /INVALID_|OUT_OF_MEMORY/.test(m.text()))
        errors.push(m.text().slice(0, 300));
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
    if (profile) {
      // Expose three.js counters to the measurement page only. The game
      // loop, cameras, uniforms, passes and files on disk stay unchanged.
      const scene = await readFile(BUILD + '/scene.js', 'utf8');
      const body = scene.replace(
        'const renderer = new T.WebGLRenderer',
        'const renderer = window.benchmarkRenderer = new T.WebGLRenderer',
      );
      if (body === scene) throw Error('Cannot read renderer counters');
      await page.route('**/scene.js', (r) => r.fulfill({ contentType: 'application/javascript', body }));
    }
    if (observeStream) {
      // Observe the real resident groups and their Three.js disposal
      // events in this page only. No testing state in a shipped ride.
      const source = await readFile(BUILD + '/stream.js', 'utf8');
      const body = source.replace(
        'const chunks = new Map()',
        'const chunks = window.routeChunks = new Map()',
      );
      if (body === source) throw Error('Cannot monitor active scenery');
      await page.route('**/stream.js', (r) => r.fulfill({ contentType: 'application/javascript', body }));
    }
    await page.goto(url);
    await page.evaluate(async (profile) => {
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
      if (profile) {
        // Monitor the per-mesh instance buffers too. They are not
        // included in renderer.info.memory.geometries.
        const gl = canvas.getContext('webgl2', {
          antialias: true,
          alpha: false,
          powerPreference: 'high-performance',
        });
        const live = new WeakSet();
        const create = gl.createBuffer.bind(gl),
          destroy = gl.deleteBuffer.bind(gl);
        window.liveBuffers = 0;
        gl.createBuffer = () => {
          const result = create();
          if (result) {
            live.add(result);
            window.liveBuffers++;
          }
          return result;
        };
        gl.deleteBuffer = (buffer) => {
          if (live.delete(buffer)) window.liveBuffers--;
          destroy(buffer);
        };
      }
      const scene = await createScene(canvas, core, catalog, () => {});
      const fleet = new Rides(catalog.models);
      fleet.unlimited = true;
      while (fleet.offers.length) {
        if (!fleet.build(fleet.offers[0].id)) throw Error('Could not build test line');
      }
      const unlocked = fleet.save();
      let shift;
      if (profile) {
        await scene.preload();
        window.benchmark = {
          core,
          scene,
          get run() {
            return shift;
          },
          release() {
            if (!shift) return;
            scene.release();
            core.endRun();
            shift = null;
          },
        };
      }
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
        // Recent builds choose a sky on first departure. Pin it in the
        // disposable test trip as well as the older book-wide setting.
        book.start(() => 0).sky = sky;
        shift = rideTrip(book);
        if (shift.sky !== sky) throw Error('Weather mismatch on line ' + id);
        if (id === 41 && full) await scene.inlet();
        shift.progress = progress;
        if (profile && progress > 0) shift.resumeSpeed = shift.limit;
        if (!core.beginRun(shift.t.model, shift.limit, shift.t.load, true) || !core.useRoute(shift))
          throw Error('Could not board ' + id);
        core.command('journeyPower', 0);
      };
      window.capture = (view, expectedMetres, yaw = 0, pitch = 0) => {
        core.command('view', view);
        const cam = core.step(0, 0, 0, false, false, yaw, pitch).slice();
        const state = core.status();
        if (state.view !== view) throw Error('Wrong camera');
        if (expectedMetres !== undefined) {
          const delta = Math.abs(state.position - shift.progress * expectedMetres);
          if (shift.km * 1000 !== expectedMetres || !Number.isFinite(delta) || delta >= 0.001)
            throw Error('Unequal tickets or positions on ' + shift.origin + ' to ' + shift.destination);
        }
        state.shift = shift;
        scene.sync(state);
        // Fill the exterior reflection probe before taking the picture.
        // All six faces see the current ride at the same paused instant.
        const frames = view === 3 && !scene.compact ? 7 : 1;
        for (let i = 0; i < frames; i++) scene.render(cam, 0, 0, 0, true);
        return canvas.toDataURL('image/jpeg', 0.93).split(',')[1];
      };
    }, profile);
    await use(
      page,
      () => {
        if (errors.length) throw Error(errors.join('\n'));
      },
      { name: browser.browserType().name(), version: browser.version(), device: DEVICE, width, height },
    );
    if (errors.length) throw Error(errors.join('\n'));
  } finally {
    await browser?.close();
    server.kill();
  }
}
