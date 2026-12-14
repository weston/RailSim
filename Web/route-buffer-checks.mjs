// Measure GL vertex and index storage after the common scene preload.
// Querying current buffer bindings can affect timings, so use a separate
// browser for this test. Includes instances. Excludes textures and targets.
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';
import { writeFile } from 'node:fs/promises';
import assert from 'node:assert/strict';

const { ROUTES, REPORT, TRAIN = 'E233' } = process.env;
const ids = ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
const mib = (n) => Number((n / (1024 * 1024)).toFixed(2));

function observe() {
  const gl = window.benchmarkRenderer.getContext();
  const sizes = new WeakMap(),
    count = { bytes: 0, live: 0, peak: 0, max: 0, allocated: 0, freed: 0 };
  const binding = new Map([
    [gl.ARRAY_BUFFER, gl.ARRAY_BUFFER_BINDING],
    [gl.ELEMENT_ARRAY_BUFFER, gl.ELEMENT_ARRAY_BUFFER_BINDING],
  ]);
  const upload = gl.bufferData.bind(gl),
    remove = gl.deleteBuffer.bind(gl);
  function release(id) {
    if (!sizes.has(id)) return;
    count.freed += sizes.get(id);
    count.bytes -= sizes.get(id);
    count.live--;
    sizes.delete(id);
  }
  gl.bufferData = (target, src, usage, ...extra) => {
    if (!binding.has(target)) return upload(target, src, usage, ...extra);
    const id = gl.getParameter(binding.get(target));
    // Three supplies full typed arrays or a size. Reject subranges until
    // we can account for their offset and length in units of elements.
    if (!id || extra.length) throw Error('Unexpected buffer upload');
    const size = typeof src === 'number' ? src : src.byteLength;
    upload(target, src, usage);
    release(id);
    sizes.set(id, size);
    count.live++;
    count.bytes += size;
    count.allocated += size;
    count.peak = Math.max(count.peak, count.bytes);
    count.max = Math.max(count.max, count.live);
  };
  gl.deleteBuffer = (id) => {
    release(id);
    remove(id);
  };
  window.routeGL = count;
}

async function drive(args) {
  const { core, scene, release } = window.benchmark;
  const count = window.routeGL;
  count.peak = count.bytes;
  count.max = count.live;
  await window.loadRide(args);
  const shift = window.benchmark.run;
  if (
    !core.command('journeyPower', 1) ||
    !core.command('warp', 8) ||
    !core.command('view', args.reverse ? 3 : 1)
  )
    throw Error('Unpowered train');
  let previous = -1;
  for (let step = 0; step < 5000; step++) {
    const dt = step ? 1 / 60 : 0;
    const cam = core.step(dt, 0, 0, false, false, 0, 0).slice();
    const s = core.status();
    s.shift = shift;
    scene.sync(s);
    const cell = Math.floor(s.position / 160);
    const arriving = s.position >= shift.km * 1000 - 2;
    if (step % 10 === 0 || previous !== cell || arriving) scene.render(cam, dt, 0, 0, !step);
    previous = cell;
    if (arriving) {
      release();
      return { ...count };
    }
  }
  throw Error('Did not arrive on ' + args.id);
}

await withGame(async (page, check, browser) => {
  await page.evaluate(observe);
  const results = [];
  async function test(id, reverse) {
    const data = await page.evaluate(drive, {
      train: TRAIN,
      id,
      reverse,
      full: false,
      progress: 0.04,
      sky: 0,
    });
    check();
    assert.ok(data.peak > 0 && data.live > 0);
    assert.equal(data.allocated - data.freed, data.bytes);
    results.push({ id, reverse, ...data });
    console.log(
      id,
      reverse ? 'return' : 'out',
      data.max,
      'peak MiB',
      mib(data.peak),
      'settled',
      mib(data.bytes),
    );
  }
  for (const id of ids) {
    await test(id, false);
    await test(id, true);
  }
  const samples = results.slice().sort((a, b) => a.peak - b.peak);
  // Alternate a passing train and a freight yard. With both routes fully
  // warmed, the same static geometry should remain after each round.
  for (const id of [1, 3, 1, 3, 1, 3]) await test(id, false);
  const steady = results.slice(-6).filter((r) => r.id === 3);
  assert.equal(steady[1].bytes, steady[2].bytes);
  assert.equal(steady[1].live, steady[2].live);
  const mid = (samples[samples.length / 2 - 1].peak + samples[samples.length / 2].peak) / 2;
  const high = samples.at(-1);
  console.log(
    browser.name,
    browser.device,
    samples.length,
    'rides, MiB median peak',
    mib(mid),
    'max',
    mib(high.peak),
    high.id,
    'released',
    steady.map((x) => mib(x.bytes)),
  );
  if (REPORT) await writeFile(REPORT, JSON.stringify({ browser, train: TRAIN, results }, null, 2) + '\n');
}, true);
