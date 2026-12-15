// Keep a surveying camera still in world space while the train travels.
// Read the game's horizon render target before any of the near scenery
// covers it. A second exposure with a shifted camera checks for parallax.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';

async function survey(ride) {
  const { core, scene, release } = window.benchmark;
  const renderer = window.benchmarkRenderer,
    render = renderer.render;
  let pixels = null;
  renderer.render = function (stage, camera) {
    const target = this.getRenderTarget();
    if (!target || !stage.children.some((m) => m.material?.defines?.HORIZON_PASS)) return;
    render.call(this, stage, camera);
    pixels = new Uint8Array(target.width * target.height * 4);
    this.readRenderTargetPixels(target, 0, 0, target.width, target.height, pixels);
  };
  function compare(a, b) {
    let n = 0;
    for (let i = 0; i < a.length; i += 4)
      if (Math.max(Math.abs(a[i] - b[i]), Math.abs(a[i + 1] - b[i + 1]), Math.abs(a[i + 2] - b[i + 2])) > 2)
        n++;
    return (n * 4) / a.length;
  }
  try {
    const board = async (progress) => {
      await window.loadRide({ ...ride, progress });
      core.command('view', 3);
      core.step(0, 0, 0, false, false, 0, 0);
      const state = core.status();
      state.shift = window.benchmark.run;
      scene.sync(state);
      return state;
    };
    // Use an open section near halfway even on a line under the sea.
    const start = await board(0.05),
      run = start.shift;
    const n = run.scenery.sections.length;
    const middle = Array.from({ length: n - 2 }, (_, i) => i + 1)
      .filter((i) => run.profile[i][2] !== 2)
      .sort((a, b) => Math.abs(a + 0.5 - n / 2) - Math.abs(b + 0.5 - n / 2))[0];
    function frame(state, side = 0) {
      pixels = null;
      // The renderer subtracts a multiple of 160 metres from every
      // object on crossing a boundary. Express one fixed camera in
      // these same coordinates and hold lighting and time constant.
      const x = run.km * 500 - 160 * Math.floor(state.position / 160);
      scene.render([x, side, 12, x + 48, side + 8, 12, 69, 0, 0, 1], 0, 0, 0, true);
      if (!pixels) throw Error('No horizon on ' + ride.id + ' at ' + state.position);
      return pixels;
    }
    const base = frame(start);
    const shifted = compare(base, frame(start, 160));
    const mid = compare(base, frame(await board((middle + 0.5) / n)));
    const finish = compare(base, frame(await board(0.95)));
    return { shifted, mid, finish };
  } finally {
    renderer.render = render;
    release();
  }
}

const train = process.env.TRAIN ?? 'E233';
const ids = process.env.ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
await withGame(async (page, check, browser) => {
  if (browser.device === 'desktop') await page.setViewportSize({ width: 1056, height: 594 });
  const results = [];
  for (const id of ids) {
    for (const reverse of [false, true]) {
      const got = await page.evaluate(survey, { id, reverse, sky: 0, train, full: false });
      check();
      results.push(got);
      if (process.env.DETAILS) console.log(id, reverse ? 'back' : 'out', got);
    }
  }
  const drift = Math.max(...results.flatMap((r) => [r.mid, r.finish]));
  const parallax = Math.min(...results.map((r) => r.shifted));
  console.log(browser.device, results.length, 'fixed views, worst drift', drift, 'least parallax', parallax);
  assert.ok(drift < 0.00001);
  assert.ok(parallax > 0.0001);
}, true);
