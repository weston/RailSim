// Render the real cab on a parked, night-time ride. An unchanged camera
// and paused clock should reproduce the same embers on the next frame.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';

await withGame(async (page, check, { name }) => {
  await page.setViewportSize({ width: 740, height: 510 });
  for (const model of ['D51', '8620']) {
    await page.evaluate(
      (train) => window.loadRide({ id: 1, train, sky: 2, reverse: false, progress: 0.16 }),
      model,
    );
    const result = await page.evaluate(() => {
      const { core, scene, run } = window.benchmark;
      core.command('view', 1);
      core.step(0, 0, 0, false, false, 0, 0);
      const state = core.status();
      state.shift = run;
      scene.sync(state);
      const pose = core.pose(0).slice(3, 19);
      const nose = state.design.nose / 100;
      const at = (x, y, z) =>
        [0, 1, 2].map((i) => pose[i + 12] + pose[i] * (x - nose) + pose[i + 4] * y + pose[i + 8] * z);
      const camera = [...at(-1.329, 0.263, 2.011), ...at(-0.26, 0, 1.841), 49, 0, 0, 1];
      const canvas = document.querySelector('#world');
      const gl = canvas.getContext('webgl2');
      function render(paused) {
        scene.render(camera, 0.074, 0, 0, paused);
        const rgba = new Uint8Array(120 * 200 * 4);
        gl.readPixels(
          (canvas.width - 120) / 2,
          (canvas.height - 200) / 2,
          120,
          200,
          gl.RGBA,
          gl.UNSIGNED_BYTE,
          rgba,
        );
        return rgba;
      }
      const changes = (a, b) => a.reduce((n, v, i) => n + (Math.abs(v - b[i]) > 4), 0);
      render(true);
      const parked = render(true);
      const still = render(true);
      const moving = render(false);
      const paused = render(true);
      return {
        before: changes(parked, still),
        active: changes(still, moving),
        after: changes(moving, paused),
      };
    });
    check();
    assert.equal(result.before + result.after, 0, model + ' fire continued while paused');
    assert.ok(result.active > 50, model + ' fire did not animate');
    console.log(name, model, 'firebox, ride clock and pause passed', result);
  }
}, true);
