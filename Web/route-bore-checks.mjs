// Probe the actual Driver and Outside render. Replacing the offscreen
// horizon can change pixels through a real portal. It must not put
// daylight through the middle of concrete on the descent under Tsugaru.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';
import { distanceOf } from './rides.js';
import { routes } from './routes.js';
import { shortProfile } from './route-profile.js';

async function measure({ id = 12, reverse, progress, view, train = 'E233', cutting = false }) {
  const { Box3, Color } = await import('three');
  await window.loadRide({ id, train, full: false, progress, reverse, sky: 0 });
  const { core, scene, run, release } = window.benchmark;
  core.command('view', view);
  const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
  const state = core.status();
  state.shift = run;
  const renderer = window.benchmarkRenderer;
  const gl = renderer.getContext();
  function draw(hidden) {
    scene.sync(state);
    if (hidden) hidden.visible = false;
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
  if (id === 48) {
    // From the first exit the second bore lies across open air. Hide
    // just its entry cell and count any dark silhouette against the sky.
    const start = Math.floor(state.position / 160);
    const far = run.profile.findIndex((cell, i) => i > start && cell[2] === 2 && run.profile[i - 1][2] !== 2);
    const group = window.routeChunks.get(far);
    if (!group?.visible) throw Error('Distant tunnel not loaded');
    const probe = draw(group);
    for (let i = 0; i < probe.length; i += 4) {
      let lighter = 0,
        noise = 0;
      for (let j = i; j < i + 3; j++) {
        lighter = Math.max(lighter, probe[j] - control[j]);
        noise = Math.max(noise, Math.abs(snap[j] - control[j]));
      }
      if (noise > 8) drift++;
      else if (lighter > 28) changed++;
    }
    release();
    return { changed, drift, distance: far * 160 - state.position };
  }
  // The long E5 cab also sees sky above the banks through its side
  // windows. Project the entire first 160 m of lining, including the
  // opening. Keep the full frame for the tests from inside the tunnel.
  let mouth;
  renderer.render = function (layer, ...args) {
    if (cutting && !this.getRenderTarget()) {
      const first = run.profile.findIndex((cell) => cell[2] === 2);
      const group = window.routeChunks.get(first);
      const lining = group?.children.find((m) => m.material?.name === 'Lining');
      if (!group?.visible || !lining) throw Error('Missing Seikan tunnel entrance');
      const [eye] = args;
      const projection = eye.projectionMatrix.clone().multiply(eye.matrixWorldInverse);
      mouth = new Box3().setFromObject(lining).applyMatrix4(projection);
    }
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
    const w = gl.drawingBufferWidth,
      h = gl.drawingBufferHeight;
    let left = 0,
      right = w,
      bottom = 0,
      top = h;
    if (cutting) {
      if (!mouth || mouth.isEmpty()) throw Error('No projection of Seikan entrance');
      left = Math.max(0, Math.floor(((mouth.min.x + 1) * w) / 2) - 2);
      right = Math.min(w, Math.ceil(((mouth.max.x + 1) * w) / 2) + 2);
      bottom = Math.max(0, Math.floor(((mouth.min.y + 1) * h) / 2) - 2);
      top = Math.min(h, Math.ceil(((mouth.max.y + 1) * h) / 2) + 2);
      if (right - left < 10 || top - bottom < 5) throw Error('Seikan entrance outside the cab view');
    }
    for (let y = bottom; y < top; y++) {
      for (let x = left; x < right; x++) {
        const i = 4 * (y * w + x);
        if (Math.abs(snap[i] - control[i]) > 8) drift++;
        else if (probe[i] - control[i] > 24 && probe[i + 2] - control[i + 2] > 14) changed++;
      }
    }
  } finally {
    renderer.render = original;
    release();
  }
  return { horizon, changed, drift, total: snap.length / 4 };
}
await withGame(
  async (page, check, browser) => {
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
    // The E5 ticket has a long straight cutting on both shores.
    // Even with two cells between the driver and the first ring,
    // the sky must not leak into the bore.
    for (const reverse of [false, true]) {
      for (const progress of [0.274, 0.28, 0.29]) {
        const spec = { reverse, view: 1, progress, cutting: true, train: process.env.TRAIN ?? 'E5' };
        const result = await page.evaluate(measure, spec);
        check();
        const { changed, drift, horizon, total } = result;
        if (process.env.DETAILS)
          console.log('cut', reverse ? 'back' : 'out', progress, changed, drift, total);
        if (horizon !== 1 || changed > total * 0.000045 + drift) failures.push({ ...spec, ...result });
        count++;
      }
    }
    if (browser.device === 'phone') {
      // Anchor the camera to the far portal so changes in station
      // length cannot silently move every sample inside the first bore.
      const km = distanceOf(48);
      const { profile } = shortProfile(routes[48], km, false);
      const portals = profile.flatMap((cell, i) => (cell[2] === 2 && profile[i - 1]?.[2] !== 2 ? [i] : []));
      assert.equal(portals.length, 2, 'expected two tunnels at Shin-Kobe');
      const far = portals[1];
      for (const gap of [579, 557, 534, 512, 422]) {
        const progress = (far * 160 - gap) / (km * 1000);
        const result = await page.evaluate(measure, { id: 48, reverse: false, view: 1, progress });
        check();
        const { distance, changed, drift } = result;
        assert.ok(Math.abs(gap - distance) < 1, 'wrong valley entrance');
        // The compact view fades out by 560 m. The tunnel should emerge
        // with its hillside once the cab is close enough to see both.
        if (distance > 500 ? changed > drift + 10 : changed < 1000) failures.push({ progress, ...result });
        if (process.env.DETAILS) console.log('valley', progress, Math.round(distance), changed, drift);
        count++;
      }
    }
    assert.deepEqual(failures, [], JSON.stringify(failures));
    console.log(browser.device, count, 'bore and portal renders passed');
  },
  true,
  true,
);
