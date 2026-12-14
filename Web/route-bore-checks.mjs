// Probe the actual Driver and Outside render. Replacing the offscreen
// horizon can change pixels through a real portal. It must not put
// daylight through the middle of concrete on the descent under Tsugaru.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';

async function measure({ reverse, progress, view }) {
  const { Color } = await import('three');
  await window.loadRide({ id: 12, train: 'E233', full: false, progress, reverse, sky: 0 });
  const { core, scene, run, release } = window.benchmark;
  core.command('view', view);
  const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
  const state = core.status();
  state.shift = run;
  const renderer = window.benchmarkRenderer;
  const gl = renderer.getContext();
  function draw() {
    scene.sync(state);
    scene.render(camera, 0, 0, 0, true);
    const w = gl.drawingBufferWidth,
      h = gl.drawingBufferHeight;
    const result = new Uint8Array(w * h * 4);
    gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, result);
    return result;
  }
  const snap = draw(),
    control = draw();
  const original = renderer.render;
  let horizon = 0,
    changed = 0,
    drift = 0;
  renderer.render = function (layer, ...args) {
    if (this.getRenderTarget() && layer.children.some((m) => m.material?.defines?.HORIZON_PASS)) {
      const old = this.getClearColor(new Color()),
        alpha = this.getClearAlpha();
      this.setClearColor(0xff00ff, 1);
      this.clear();
      this.setClearColor(old, alpha);
      horizon++;
      return;
    }
    return original.call(this, layer, ...args);
  };
  try {
    const probe = draw();
    for (let i = 0; i < probe.length; i += 4) {
      if (Math.abs(snap[i] - control[i]) > 8) drift++;
      else if (probe[i] - control[i] > 24 && probe[i + 2] - control[i + 2] > 14) changed++;
    }
  } finally {
    renderer.render = original;
    release();
  }
  return { horizon, changed, drift, total: snap.length / 4 };
}
await withGame(async (page, check, browser) => {
  if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
  const failures = [];
  let count = 0;
  for (const reverse of [false, true])
    for (const view of [1, 3])
      for (const f of [0.32, 0.35, 0.39, 0.43, 0.46, 0.5, 0.56, 0.62, 0.67]) {
        const spec = { reverse, view, progress: view === 1 ? f : 1 - f };
        const result = await page.evaluate(measure, spec);
        check();
        const { horizon, changed, drift, total } = result;
        if (process.env.DETAILS)
          console.log(reverse ? 'back' : 'out', view, f, changed, drift, horizon, total);
        if (
          (f < 0.46 && changed > total * 0.000045 + drift) ||
          (f > 0.6 && (horizon !== 1 || changed < total * 0.00019))
        )
          failures.push({ ...spec, ...result });
        count++;
      }
  assert.deepEqual(failures, [], JSON.stringify(failures));
  console.log(browser.device, count, 'bore and portal renders passed');
}, true);
