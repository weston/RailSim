// Run after Scripts/web.sh build. Render with the original WebAssembly,
// scene and cameras. Observe the resident cells and GL objects only in
// the isolated browser page. No modifications to the packaged game.
import { trainMetres, withGame } from './route-browser.mjs';
import { distanceOf, firstTrain } from './rides.js';
import { routes } from './routes.js';
import assert from 'node:assert/strict';

const {
  ROUTES = '0,1,3,4,5,12,17,21,23,24,28,31,33,41,48,49,50',
  ALL_ROUTES,
  ALL_SEAMS,
  TRAIN = firstTrain,
} = process.env;
const ids = ALL_ROUTES ? routes.map((r) => r.id) : ROUTES.split(',').map(Number);

async function stream({ id, reverse, length, stop, train }) {
  const { core, scene, release } = window.benchmark;
  const resident = window.routeChunks;
  const watching = new Map(),
    seen = new WeakSet();
  const totals = { partial: 0, staged: 0, crossings: 0, released: 0 };
  const expect = (condition, details) => {
    if (!condition) throw Error([id, reverse, details].join(' '));
  };
  function disposal() {
    for (const [group, owned] of watching) {
      if (group.parent) continue;
      expect(owned.size === 0, 'unreleased resources ' + [...owned].map((o) => o.type));
      watching.delete(group);
    }
  }
  function monitor(group) {
    const owned = watching.get(group) ?? new Set();
    watching.set(group, owned);
    function watch(o) {
      if (!o || seen.has(o)) return;
      seen.add(o);
      owned.add(o);
      o.addEventListener('dispose', () => {
        expect(owned.delete(o), 'disposed twice');
        totals.released++;
      });
    }
    group.traverse((n) => {
      if (n.isInstancedMesh) watch(n);
      if (!n.userData.shared) watch(n.geometry);
    });
  }
  const span = scene.compact ? 4 : 5;
  await window.loadRide({ id, reverse, progress: 16 / length, sky: 0, train, full: false });
  const run = window.benchmark.run;
  const waitingLength = run.scenery.meet?.waiting
    ? core.catalogue().models.find((m) => m.code === run.scenery.meet.code).rideLength
    : 0;
  expect(run.km * 1000 === length, 'ticket length');
  core.command('view', reverse ? 3 : 1);
  core.command('journeyPower', 1);
  core.command('warp', 8);
  let previous = 0,
    prepared;
  for (let i = 0; i < 5000; i++) {
    const dt = i ? 1 / 60 : 0;
    const camera = core.step(dt, 0, 0, false, false, 0, 0).slice();
    const state = core.status();
    const s = state.position,
      cell = Math.floor(s / 160),
      at = s - cell * 160;
    state.shift = run;
    scene.sync(state);
    if (run.scenery.meet) {
      // An approaching train can start beyond the fog. Its paint shaders
      // must be ready before it enters the first visible cell.
      const finishes = window.benchmarkRenderer.info.programs.filter(
        (p) => p.cacheKey.includes('car/') && p.cacheKey.includes('/distance'),
      );
      if (!i) {
        expect(finishes.length > 0, 'no passing train shaders at departure');
        prepared = new Set(finishes);
      } else {
        for (const program of finishes) expect(prepared.has(program), 'late passing train shader at ' + s);
      }
      // On late and early encounters the opposite service must keep
      // travelling through the throat beyond either passenger stop.
      const meet = run.scenery.meet.at;
      const expected = run.scenery.meet.waiting
        ? meet + (reverse ? 0.5 : -0.5) * waitingLength
        : meet + 0.85 * (meet - s);
      if ((i % 11 === 0 || cell !== previous) && Math.abs(s - expected) < 1000)
        expect(Math.abs(core.pose(1)[1] - expected) < 0.002, 'stalled opposing train at ' + s);
    }
    const crossing = cell !== previous;
    previous = cell;
    if (!i || crossing || i % 11 === 0) scene.render(camera, dt, 0, 0, !dt);
    disposal();
    expect(resident.size <= 2 * span + 2, 'unbounded resident set at ' + s);
    for (let key = cell - span; key <= cell + span; key++) {
      const part = resident.get(key);
      expect(part?.visible && part.userData.ready, 'missing visible cell ' + key + ' at ' + s);
      expect(part.position.x === 160 * (key - cell), 'moving origin at ' + s);
    }
    for (const [key, part] of resident) {
      if (!watching.has(part) || part.userData.ready !== part.observedReady) {
        monitor(part);
        part.observedReady = part.userData.ready;
      }
      if (Math.abs(key - cell) > span) expect(!part.visible, 'early or late visibility at ' + s);
    }
    if (crossing) totals.crossings++;
    if (at >= 52 && cell + 1 < length / 160) {
      const ahead = resident.get(cell + span + 1);
      expect(ahead && !ahead.visible, 'no hidden spare at ' + s);
      if (at < 94) {
        expect(!ahead.userData.ready, 'early scenery at ' + s);
        totals.partial++;
      } else {
        expect(ahead.userData.ready, 'late scenery at ' + s);
        totals.staged++;
      }
    }
    if (s >= (stop ?? length - 2)) break;
    expect(i !== 4999, 'stalled at ' + s);
  }
  release();
  disposal();
  if (prepared) {
    const retained = new Set(window.benchmarkRenderer.info.programs);
    for (const p of prepared) expect(retained.has(p), 'discarded a reusable passing train shader');
  }
  expect(!resident.size && !watching.size, 'resident scenery after release');
  expect(totals.partial > 0 && (stop < 94 || totals.staged > 0), 'skipped prefetch');
  if (!stop) expect(totals.crossings === length / 160 - 1, 'missed boundary');
  // Take these from the boarded trip. The Yodo bridge ends in a
  // different cell on the E5 and on the return journey.
  const edges = [];
  for (let i = 1; i < length / 160; i++)
    if (run.profile[i - 1][2] !== run.profile[i][2]) edges.push(i * 160);
  // Hineno's blue end beam fills a corner of Outside as we draw
  // level with the platform canopy. Check the next change of origin.
  const airport = run.scenery.sights.find((s) => s.kind === 'airportSpur');
  if (airport) edges.push(160 * Math.ceil((reverse ? length - airport.at : airport.at) / 160));
  return { ...totals, buffers: window.liveBuffers, edges };
}

// Across one rebase the camera travels less than half a millimetre.
// Count high-contrast pixel changes, allowing for edge antialiasing.
async function sameView({ id, length, reverse, cut, view, train }) {
  const { core, scene, release } = window.benchmark;
  let width;
  // Check the actual cars as well as pixels. A row of cars on a side
  // road can blink out together without covering much of the screen.
  const before = [],
    after = [];
  async function frame(s, cars) {
    await window.loadRide({ id, reverse, progress: s / length, sky: 0, train, full: false });
    core.command('view', view);
    const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
    const state = core.status();
    if (Math.sign(state.position - cut) !== Math.sign(s - cut))
      throw Error('Missing rebase at ' + s + ' (' + state.position + ')');
    state.shift = window.benchmark.run;
    scene.sync(state);
    // The exterior reflection probe renders one face per frame.
    // Compare two settled views, including through the train windows.
    const frames = view === 3 && !scene.compact ? 7 : 1;
    for (let i = 0; i < frames; i++) scene.render(camera, 0, 0, 0, true);
    const gl = window.benchmarkRenderer.getContext();
    const w = gl.drawingBufferWidth,
      h = gl.drawingBufferHeight;
    width = w;
    const pixels = new Uint8Array(w * h * 4);
    gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
    const root = window.routeChunks.values().next().value.parent;
    const base = Math.floor(state.position / 160) * 160;
    const [x, y, z, tx, ty, tz] = camera;
    for (const mesh of root.children) {
      if (!mesh.visible || !mesh.geometry?.attributes.bulb) continue;
      if (mesh.count === mesh.instanceMatrix.count) throw Error('Road traffic batch full');
      const matrix = mesh.instanceMatrix.array;
      for (let i = 0; i < mesh.count; i++) {
        const j = 16 * i + 12;
        const dx = matrix[j] - x,
          dy = matrix[j + 1] - y,
          dz = matrix[j + 2] - z;
        const ahead = dx * (tx - x) + dy * (ty - y) + dz * (tz - z) >= 0;
        const close = dx * dx + dy * dy + dz * dz < (scene.compact ? 500 : 650) ** 2;
        cars.push({ x: base + matrix[j], y: matrix[j + 1], z: matrix[j + 2], check: ahead && close });
      }
    }
    release();
    return pixels;
  }
  const a = await frame(cut - 0.0002, before),
    b = await frame(cut + 0.0002, after);
  let traffic = 0;
  for (const [cars, other] of [
    [before, after],
    [after, before],
  ]) {
    for (const p of cars) {
      if (!p.check) continue;
      if (!other.some((q) => (p.x - q.x) ** 2 + (p.y - q.y) ** 2 + (p.z - q.z) ** 2 < 0.002 ** 2))
        throw Error('Road car shifted ' + JSON.stringify({ id, reverse, cut, view, p }));
      traffic++;
    }
  }
  // A whole sign can flash without changing even 0.1% of the frame.
  // Slide a 12 px square over the difference mask to catch dense patches.
  // Keep just the last twelve rows and each column's running count.
  const size = 12;
  const rows = new Uint8Array(width * size);
  const columns = new Uint8Array(width);
  let total = 0,
    changes = 0,
    patch = 0,
    spot = 0;
  for (let i = 0, r = 0; i < a.length; r = (r + width) % rows.length) {
    let area = 0;
    for (let x = 0; x < width; x++, i += 4) {
      total += a[i + 1];
      const changed = Number(
        Math.max(Math.abs(a[i] - b[i]), Math.abs(a[i + 1] - b[i + 1]), Math.abs(a[i + 2] - b[i + 2])) > 32,
      );
      changes += changed;
      columns[x] += changed - rows[r + x];
      rows[r + x] = changed;
      area += columns[x] - (x >= size ? columns[x - size] : 0);
      if (area > patch) {
        patch = area;
        spot = i / 4;
      }
    }
  }
  if (total === 0) throw Error('Blank framebuffer');
  return {
    diff: (4 * changes) / a.length,
    traffic,
    patch,
    x: Math.max(0, (spot % width) - size + 1),
    y: Math.floor((a.length / 4 - 1 - spot) / width),
  };
}

function verifyChanges(pairs, ...context) {
  pairs.sort((a, b) => b.diff - a.diff);
  console.log(...context, pairs.length, 'matched views', pairs.slice(0, 4));
  for (const pair of pairs) if (pair.diff >= 0.01) console.log('check', JSON.stringify(pair));
  assert.ok(pairs[0].diff < 0.01, 'visible jump ' + JSON.stringify(pairs[0]));
  pairs.sort((a, b) => b.patch - a.patch);
  console.log('Densest 12 px squares', pairs.slice(0, 4));
  const limit = (12 * 12 * 2) / 3;
  for (const pair of pairs) if (pair.patch >= limit) console.log('patch', JSON.stringify(pair));
  assert.ok(pairs[0].patch < limit, 'local flash ' + JSON.stringify(pairs[0]));
}

// The final cell change brings the overhead boards into view. A narrow
// windscreen can make a single flickering board fill much of the glass.
// Finish one train’s arrivals before loading the next paint finish.
async function checkArrivals(page, check, browser) {
  const trains = await page.evaluate(() => window.benchmark.core.catalogue().models.map((m) => m.code));
  const pairs = [];
  for (const train of trains) {
    const metres = await trainMetres(page, train);
    let peak = 0;
    for (const id of ids) {
      const length = Math.max(distanceOf(id) * 1000, metres);
      for (const reverse of [false, true]) {
        const place = { id, length, reverse, cut: length - 160, view: 1, train };
        const change = await page.evaluate(sameView, place);
        check();
        pairs.push({ ...place, ...change });
        peak = Math.max(peak, change.patch);
      }
    }
    console.log(train, 'arrivals', ids.length * 2, 'densest patch', peak);
  }
  verifyChanges(pairs, browser, trains.length, 'trains at the final boundary');
}

await withGame(
  async (page, check, browser) => {
    if (browser.device === 'desktop') await page.setViewportSize({ width: 1056, height: 594 });
    if (process.env.FLEET_ARRIVALS) return checkArrivals(page, check, browser);
    const totals = { partial: 0, staged: 0, crossings: 0, released: 0 };
    const pairs = [];
    const metres = await trainMetres(page, TRAIN);
    const lengthOf = (id) => Math.max(distanceOf(id) * 1000, metres);
    const session = async (id, reverse, stop) => {
      const length = lengthOf(id);
      const result = await page.evaluate(stream, { id, length, reverse, stop, train: TRAIN });
      check();
      for (const key of Object.keys(totals)) totals[key] += result[key];
      return result;
    };
    // Leave while the spare is half-built and again after population.
    // Repeat to catch growing per-instance allocations missed by info.memory.
    const levels = [];
    const coats = [];
    for (let pass = 0; pass < 3; pass++) {
      // Reboarding at the Tama must reuse the same program and the same
      // number of materials referencing it, including instanced liveries.
      await session(1, false, 114);
      coats.push(
        await page.evaluate(() =>
          window.benchmarkRenderer.info.programs
            .filter((p) => p.cacheKey.includes('car/') && p.cacheKey.includes('/distance'))
            .map((p) => [p.id, p.usedTimes])
            .sort(([a], [b]) => a - b),
        ),
      );
      await session(3, false, 66);
      levels.push((await session(3, false, 114)).buffers);
    }
    assert.deepEqual(coats[2], coats[1], 'passing paint rebuilt or retained twice');
    assert.ok(levels.at(-1) <= levels[1], 'GL buffer growth ' + levels);
    for (const id of ids) {
      const length = lengthOf(id);
      for (const reverse of [false, true]) {
        const { edges } = await session(id, reverse);
        // Cover the open line, both station throats and every change of
        // structure, including the near view of the shop at Tsuruga.
        const cuts = ALL_SEAMS
          ? Array.from({ length: length / 160 - 1 }, (_, i) => (i + 1) * 160)
          : new Set([160, 160 * Math.round(length / 320), length - 640, length - 480, length - 160, ...edges]);
        for (const cut of cuts) {
          for (const view of [1, 3]) {
            const change = await page.evaluate(sameView, { id, length, reverse, cut, view, train: TRAIN });
            pairs.push({ id, reverse, cut, view, ...change });
            check();
          }
        }
      }
      const line = pairs.filter((x) => x.id === id);
      const worst = line.sort((a, b) => b.diff - a.diff)[0];
      console.log(
        id,
        'largest change',
        worst.diff.toFixed(6),
        worst.reverse ? 'back' : 'out',
        worst.cut,
        worst.view,
        'densest patch',
        Math.max(...line.map((p) => p.patch)),
      );
    }
    const cars = pairs.reduce((sum, pair) => sum + pair.traffic, 0);
    if (ALL_ROUTES && ALL_SEAMS) assert.ok(cars > 1000, 'Missing road traffic');
    console.log(cars, 'road car positions matched');
    verifyChanges(pairs, browser, TRAIN, totals, levels);
  },
  true,
  true,
);
