// Sweep the small volume in front of the Outside camera on regular
// short rides. A white pixel means the new near plane would cut an
// object that was visible with the cab's near plane. The game and
// camera pose are unmodified. Only this page draws the diagnostic pass.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';

async function sweep(ride) {
  const T = await import('three');
  const { core, scene, release } = window.benchmark;
  const renderer = window.benchmarkRenderer;
  const target = new T.WebGLRenderTarget(64, 36);
  const pixels = new Uint8Array(64 * 36 * 4);
  const paint = new T.MeshBasicMaterial({ fog: false, toneMapped: false });
  const black = new T.Color(0);
  const probe = new T.PerspectiveCamera();
  const render = renderer.render;
  const shadows = renderer.shadowMap.enabled;
  renderer.shadowMap.enabled = false;
  const clipped = [];
  let at = 0,
    seen = 0,
    control = 0,
    samples = 0;
  await window.loadRide(ride);
  const run = window.benchmark.run;
  const length = run.km * 1000;
  // Skip the water and reflection targets. Test the main camera against
  // the same visible models as the real render, including rolling stock.
  renderer.render = function (stage, eye) {
    if (this.getRenderTarget()) return;
    const saved = stage.background;
    const hidden = stage.children.filter((m) => m.visible && m.material?.isShaderMaterial);
    hidden.forEach((m) => (m.visible = false));
    stage.overrideMaterial = paint;
    stage.background = black;
    if (eye.near <= 0.035 || eye.near > 0.35) throw Error('Outside near plane ' + eye.near);
    probe.copy(eye);
    probe.near = 0.035;
    this.setRenderTarget(target);
    const check = (far) => {
      probe.far = far;
      probe.updateProjectionMatrix();
      render.call(this, stage, probe);
      this.readRenderTargetPixels(target, 0, 0, 64, 36, pixels);
      for (let i = 0; i < pixels.length; i += 4) if (pixels[i] > 50) return true;
      return false;
    };
    // The longer probe must see nearby geometry at departure.
    if (!samples && check(32)) control++;
    if (check(eye.near)) clipped.push(+at.toFixed(2));
    this.setRenderTarget(null);
    stage.background = saved;
    stage.overrideMaterial = null;
    hidden.forEach((m) => (m.visible = true));
    samples++;
  };
  try {
    core.command('view', 3);
    core.command('journeyPower', 1);
    core.command('warp', 8);
    for (let i = 0; i < 5000; i++) {
      const dt = i ? 1 / 60 : 0;
      const cam = core.step(dt, 0, 0, false, false, 0, 0).slice();
      const state = core.status();
      at = state.position;
      state.shift = run;
      scene.sync(state);
      scene.render(cam, dt, 0, 0, !i);
      seen++;
      if (at >= length - 2) break;
    }
    if (at < length - 2 || !control || samples !== seen)
      throw Error(JSON.stringify({ at, length, seen, samples, control }));
    return { samples, clipped };
  } finally {
    renderer.render = render;
    renderer.shadowMap.enabled = shadows;
    target.dispose();
    paint.dispose();
    release();
  }
}
const { ROUTES, TRAIN = 'E233' } = process.env;
const ids = ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
await withGame(async (page, check, browser) => {
  const errors = [];
  let total = 0;
  for (const id of ids) {
    for (const reverse of [false, true]) {
      const { samples, clipped } = await page.evaluate(sweep, {
        id,
        reverse,
        sky: 0,
        train: TRAIN,
        full: false,
        progress: 0,
      });
      check();
      if (clipped.length) errors.push({ id, reverse, clipped });
      total += samples;
      console.log(
        id,
        reverse ? 'back' : 'out',
        samples,
        'frames',
        clipped.length,
        'clipped',
        clipped.slice(0, 6),
      );
    }
  }
  assert.deepEqual(errors, []);
  console.log(browser.device, TRAIN, ids.length * 2, 'journeys', total, 'Outside poses clear');
}, true);
