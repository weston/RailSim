// Check the pixels through the actual windscreen, including the narrow
// mobile view. A fixture behind the cab roof cannot satisfy the test.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';

async function compare({ id, progress, reverse, sky }) {
  await window.loadRide({ id, progress, reverse, sky, train: 'E233', full: false });
  const { core, scene, run, release } = window.benchmark;
  core.command('view', 1);
  const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
  const state = core.status();
  state.shift = run;
  const gl = window.benchmarkRenderer.getContext();
  function render() {
    scene.sync(state);
    scene.render(camera, 0, 0, 0, true);
    const w = gl.drawingBufferWidth,
      h = gl.drawingBufferHeight;
    const pixels = new Uint8Array(w * h * 4);
    gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
    return pixels;
  }
  const original = render(),
    repeat = render();
  let lamps = 0;
  // Strip only the emission codes from this disposable ticket. Keep
  // the paint, crossing warnings, scene lights, sky and view unchanged.
  for (const part of window.routeChunks.values())
    part.traverse((mesh) => {
      if (!mesh.isInstancedMesh || mesh.material.name !== 'Wayside') return;
      const tint = mesh.instanceColor;
      let changed = false;
      for (let i = 0; i < tint.count; i++) {
        const r = tint.getX(i),
          g = tint.getY(i),
          b = tint.getZ(i);
        if (r >= 256 || Math.max(r, g, b) < 2) continue;
        tint.setXYZ(i, r % 2, g % 2, b % 2);
        changed = true;
        lamps++;
      }
      if (changed) tint.needsUpdate = true;
    });
  const dim = render();
  let drift = 0,
    visible = 0;
  for (let i = 0; i < dim.length; i += 4) {
    let control = 0,
      effect = 0;
    for (let j = i; j < i + 3; j++) {
      control = Math.max(control, Math.abs(original[j] - repeat[j]));
      effect = Math.max(effect, repeat[j] - dim[j]);
    }
    if (control > 6) drift++;
    else if (effect > 13) visible++;
  }
  release();
  return { lamps, drift, visible, total: dim.length / 4 };
}

// Independent points in each direction, measured from the departure.
const requested = process.env.ROUTES?.split(',').map(Number);
const pairs = [
  [0, 72, 6],
  [1, 41, 4],
  [3, 64, 12],
  [4, 58, 19],
  [7, 51, 31],
  [9, 53, 38],
  [13, 58, 18],
  [20, 61, 3],
  [24, 50, 28],
  [25, 16, 76],
  [28, 30, 35],
  [29, 74, 21],
  // Frame the lit depot from both sides, once clear of the tunnel.
  [31, 20, 60],
  [32, 38, 15],
  [33, 18, 47],
  [35, 12, 68],
  [36, 18, 44],
  [38, 61, 13],
  [39, 8, 52],
  [41, 39, 39],
  [43, 44, 40],
  [49, 72, 10],
].filter(([id]) => !requested || requested.includes(id));
if (requested) assert.equal(pairs.length, requested.length, 'Missing night checkpoint');
await withGame(
  async (page, check, browser) => {
    if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
    let samples = 0;
    const failures = [];
    for (const [id, out, back] of pairs)
      for (const reverse of [false, true]) {
        const progress = (reverse ? back : out) / 100;
        for (const sky of [0, 2]) {
          const spec = { id, reverse, progress, sky };
          const result = await page.evaluate(compare, spec);
          check();
          const { lamps, visible, total, drift } = result;
          // The distant lamps at Maiko occupy less area than a building.
          const fraction = id === 33 ? 0.000085 : 0.0005;
          const ok = lamps > 0 && (sky ? visible > Math.max(2 * drift, total * fraction) : visible <= drift);
          if (!ok) failures.push({ ...spec, ...result });
          if (process.env.DETAILS) console.log(id, reverse ? 'back' : 'out', sky, lamps, visible, drift);
          samples++;
        }
      }
    assert.deepEqual(failures, [], 'Missing lights or changed daylight paint ' + JSON.stringify(failures));
    console.log(browser.device, browser.name, samples, 'day and night windscreen renders passed');
  },
  true,
  true,
);
