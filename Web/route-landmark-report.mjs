// Pair the normal-speed LANDMARKS=1 runs. See Docs/TrackScenery.md.
// Reject any pair taken at a different place, in a different cab, with
// fewer samples, or with a different camera, sky or drawing buffer.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { routes } from './routes.js';
import { distanceOf, firstTrain } from './rides.js';
import { daytime } from './track-views.mjs';

const { INPUT = 'BuildLocal/landmarks', REPORT = 'BuildLocal/TrackLandmarkTimings.csv' } = process.env;
const builds = ['main', 'scenery'];
const columns = [
  'median_ms',
  'p95_ms',
  'p99_ms',
  'peak_ms',
  'over_50_ms',
  'boundary_peak_ms',
  'submit_p95_ms',
  'median_draw_calls',
  'median_triangles',
];
const data = [
  [
    'route_id',
    'origin',
    'destination',
    'layout',
    'camera',
    'buffer_width',
    'buffer_height',
    'length_m',
    'target_pct',
    'start_m',
    'end_m',
    'frames',
    'boundaries',
    ...builds.flatMap((build) => columns.map((key) => build + '_' + key)),
  ],
];
function timing({ frames, seams, submit, calls, triangles }) {
  for (const series of [frames, submit, calls, triangles]) assert.equal(series.n, 360);
  assert.ok(frames.median > 0 && frames.median <= frames.p95 && frames.p95 <= frames.p99 && frames.p99 <= frames.max);
  assert.ok(seams.max <= frames.max && frames.over50 >= 0 && frames.over50 <= frames.n);
  return [
    frames.median,
    frames.p95,
    frames.p99,
    frames.max,
    frames.over50,
    seams.n ? seams.max : '',
    submit.p95,
    calls.median,
    triangles.median,
  ];
}

for (const layout of ['desktop', 'phone', 'ipad', 'landscape']) {
  const engine = layout === 'desktop' ? 'chromium' : 'webkit';
  let screen;
  for (const reverse of [false, true]) {
    for (const view of [1, 3]) {
      const camera = view === 1 ? 'Driver' : 'Outside';
      const name = [layout, reverse ? 'back' : 'out', camera].join('-');
      const [before, after] = await Promise.all(
        builds.map(async (build) => {
          const file = INPUT + '/' + name + '-' + build + '.json';
          const { browser, job, runs } = JSON.parse(await readFile(file, 'utf8'));
          assert.equal(browser.name, engine, file);
          assert.equal(browser.device, layout, file);
          screen ??= browser;
          assert.deepEqual(browser, screen, file);
          assert.deepEqual(
            job,
            { reverse, full: false, sky: 0, train: firstTrain, view, warp: 1, landmarks: true, frames: 360 },
            file,
          );
          assert.equal(runs.length, routes.length, file);
          return runs;
        }),
      );
      for (const { id, a, b } of routes) {
        const x = before[id],
          y = after[id];
        const length = Math.round(distanceOf(id) * 1000);
        const [line, driver, outside] = daytime[id];
        assert.equal(line, id);
        const [cabPoint, sidePoint] = reverse ? [100 - outside, 100 - driver] : [driver, outside];
        const pct = view === 1 ? cabPoint : sidePoint;
        for (const row of [x, y]) {
          assert.equal(row.id, id);
          assert.equal(row.length, length);
          assert.ok(Math.abs(row.target - (length * pct) / 100) < 0.001);
          assert.ok(Math.abs(row.from + 80 - row.target) < 0.001 && row.target <= row.to && row.to < length);
          assert.equal(row.seams.n, Math.floor(row.to / 160) - Math.floor(row.from / 160));
        }
        for (const key of ['from', 'to', 'buffer', 'compact']) assert.deepEqual(x[key], y[key], name + ' ' + id);
        assert.deepEqual(x.buffer, [screen.width, screen.height]);
        data.push([
          id,
          ...(reverse ? [b, a] : [a, b]),
          layout,
          camera,
          ...x.buffer,
          length,
          +pct.toFixed(2),
          x.from.toFixed(3),
          x.to.toFixed(3),
          x.frames.n,
          x.seams.n,
          ...timing(x),
          ...timing(y),
        ]);
      }
    }
  }
}
for (const row of data) {
  assert.equal(row.length, data[0].length);
  for (const field of row) {
    if (typeof field === 'string') assert.doesNotMatch(field, /[,"\r\n]/);
    else assert.ok(Number.isFinite(field));
  }
}
await writeFile(REPORT, data.map((row) => row.join(',')).join('\n') + '\n');
console.log(data.length - 1, 'matched landmark runs');
