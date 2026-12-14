// Real WebGL streaming profile for the short lines. Run from the checkout
// after Scripts/web.sh build. No keyboard events or screenshots during
// samples. Use VIEW=rides Scripts/web.sh profile for normal-speed UI timing.
import { writeFile } from 'node:fs/promises';
import { routes } from './routes.js';
import { withGame } from './route-browser.mjs';

const {
  ROUTES,
  BACK,
  SKY = '0',
  TRAIN = 'E233',
  CAMERA = '1',
  LAPS = '1',
  SCALE = '8',
  FROM = '0.04',
  FRAMES = '0',
  REPORT,
} = process.env;
const ids = ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
const segments = [];
const job = {
  reverse: !!BACK,
  full: false,
  sky: Number(SKY),
  train: TRAIN,
  view: Number(CAMERA),
  warp: Number(SCALE),
  progress: Number(FROM),
  frames: Number(FRAMES),
};
const round = (n) => Math.round(n * 10) / 10;
function stats(unsorted, ms = true) {
  const x = unsorted.slice().sort((a, b) => a - b),
    q = (f) => round(x[Math.ceil(x.length * f) - 1] ?? 0);
  return {
    n: x.length,
    median: q(0.5),
    p95: q(0.95),
    p99: q(0.99),
    max: q(1),
    over50: ms ? x.filter((v) => v > 50.05).length : undefined,
  };
}

await withGame(async (page, check, browser) => {
  const report = REPORT ?? 'BuildLocal/' + browser.name + '-' + browser.device + '-routes.json';
  const save = async () => {
    const summary = {
      frames: stats(segments.flatMap((r) => r.intervals)),
      submit: stats(segments.flatMap((r) => r.submit)),
      seams: stats(segments.flatMap((r) => r.seams)),
      calls: stats(
        segments.flatMap((r) => r.calls),
        false,
      ),
      triangles: stats(
        segments.flatMap((r) => r.triangles),
        false,
      ),
    };
    const data = {
      browser,
      job,
      summary,
      runs: segments.map(({ intervals, submit, seams, calls, triangles, ...item }) => ({
        ...item,
        frames: stats(intervals),
        submit: stats(submit),
        seams: stats(seams),
        calls: stats(calls, false),
        triangles: stats(triangles, false),
      })),
    };
    await writeFile(report, JSON.stringify(data, null, 2) + '\n');
    return summary;
  };
  for (let lap = 0; lap < Number(LAPS); lap++)
    for (const id of ids) {
      const segment = await page.evaluate(
        async (args) => {
          const { core, scene } = window.benchmark,
            renderer = window.benchmarkRenderer,
            info = renderer.info;
          const next = () => new Promise(requestAnimationFrame);
          const memory = () => ({ ...info.memory, buffers: window.liveBuffers });
          const clock = () => performance.now();
          const loadStart = clock();
          await window.loadRide(args);
          const shift = window.benchmark.run;
          info.autoReset = false;
          if (!core.command('view', args.view)) throw Error('Camera unavailable');
          const step = (dt) => {
            info.reset();
            const cam = core.step(dt, 0, 0, false, false, 0, 0).slice();
            const state = core.status();
            if (state.view !== args.view || !cam.every(Number.isFinite)) throw Error('Invalid view');
            state.shift = shift;
            scene.sync(state);
            scene.render(cam, dt, 0, 0, !dt);
            return state.position;
          };
          const from = step(0);
          const drawMs = Math.round(clock() - loadStart);
          for (let i = 0; i < 12; i++) {
            await next();
            step(0);
          }
          const gl = renderer.getContext();
          const buffer = [gl.drawingBufferWidth, gl.drawingBufferHeight];
          const max = memory();
          if (!core.command('journeyPower', 1) || !core.command('warp', args.warp))
            throw Error('Cannot run train');
          const intervals = [],
            submit = [],
            seams = [],
            calls = [],
            triangles = [];
          let pos = from,
            previous = await next();
          const length = shift.km * 1000;
          const limit = args.frames || Math.ceil((length * 16) / args.warp);
          for (let i = 0; i < limit; i++) {
            const cell = Math.floor(pos / 160);
            const start = clock();
            pos = step(1 / 60);
            submit.push(clock() - start);
            calls.push(info.render.calls);
            triangles.push(info.render.triangles);
            max.buffers = Math.max(max.buffers, window.liveBuffers);
            max.textures = Math.max(max.textures, info.memory.textures);
            max.geometries = Math.max(max.geometries, info.memory.geometries);
            const now = await next();
            intervals.push(now - previous);
            if (cell !== Math.floor(pos / 160)) seams.push(now - previous);
            previous = now;
            if (pos >= length - 2) break;
          }
          if (!(pos > from) || (!args.frames && pos < length - 2))
            throw Error('Incomplete ride at ' + pos + '/' + length);
          window.benchmark.release();
          return {
            from,
            to: pos,
            length,
            buffer,
            compact: scene.compact,
            drawMs,
            max,
            released: memory(),
            intervals,
            submit,
            seams,
            calls,
            triangles,
          };
        },
        { ...job, id },
      );
      check();
      const row = { id, lap: lap + 1, ...segment };
      segments.push(row);
      const frame = stats(segment.intervals);
      console.log(
        'ride',
        id,
        routes[id].a,
        routes[id].b,
        'frames',
        frame.n,
        'median',
        frame.median,
        'p95',
        frame.p95,
        'max',
        frame.max,
        'released',
        row.released,
      );
      if (segments.length % 5 === 0) await save();
    }
  console.log(browser, await save());
}, true);
