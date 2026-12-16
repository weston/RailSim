// Real WebGL streaming profile for the short lines. Run from the checkout
// after Scripts/web.sh build. No keyboard events or screenshots during
// samples. Use VIEW=rides Scripts/web.sh profile for normal-speed UI timing.
import { writeFile } from 'node:fs/promises';
import { routes } from './routes.js';
import { distanceOf, firstTrain } from './rides.js';
import { daytime } from './track-views.mjs';
import { withGame } from './route-browser.mjs';

const {
  ROUTES,
  BACK,
  SKY = '0',
  TRAIN = 'E233',
  CAMERA = '1',
  LAPS = '1',
  LANDMARKS,
  SCALE = LANDMARKS === '1' ? '1' : '8',
  FROM = '0.04',
  FRAMES = LANDMARKS === '1' ? '360' : '0',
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
  ...(LANDMARKS === '1' ? { landmarks: true } : { progress: Number(FROM) }),
  frames: Number(FRAMES),
};

// Start 80 m before the location on the comparison sheet. Outside looks
// back. Coming home, the Driver sees that stretch first and Outside
// passes the point where we took the outbound Driver picture.
function landmark(id) {
  if (!job.landmarks) return {};
  if (job.train !== firstTrain || ![1, 3].includes(job.view) || job.warp !== 1 || job.frames !== 360)
    throw Error('LANDMARKS=1 uses E233, Driver or Outside, and 360 frames at normal speed');
  const [line, driver, outside] = daytime[id];
  const photo = (job.view === 1) !== job.reverse ? driver : outside;
  const percent = job.reverse ? 100 - photo : photo;
  const length = Math.round(distanceOf(id) * 1000);
  const target = (length * percent) / 100;
  if (line !== id || !(target > 80 && target < length)) throw Error('Invalid photograph on line ' + id);
  return { target, progress: (target - 80) / length };
}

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
      const site = landmark(id);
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
        { ...job, id, ...site },
      );
      check();
      if (job.landmarks) {
        const { from, to, intervals, length } = segment;
        if (
          Math.abs(from + 80 - site.target) > 0.001 ||
          to < site.target ||
          intervals.length !== job.frames ||
          length !== Math.round(distanceOf(id) * 1000)
        )
          throw Error('Did not cover the photograph on line ' + id);
      }
      const row = { id, lap: lap + 1, target: site.target, ...segment };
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
