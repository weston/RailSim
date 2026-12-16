// Drive from a wooded cut into the first street, then out of Kushiro
// and back across the river. A cold shader can take a single long frame
// and leave even p99 unchanged. Check the actual draws, without a timer.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';

async function firstUse() {
  const { core, scene, release } = window.benchmark;
  const renderer = window.benchmarkRenderer;
  const gl = renderer.getContext();
  const seen = new Set(),
    cold = new Set();
  const draw = renderer.renderBufferDirect;
  let shops = false;
  for (const name of ['texImage2D', 'texSubImage2D']) {
    const upload = gl[name];
    gl[name] = function (...args) {
      if (shops && args.at(-1) instanceof HTMLCanvasElement) cold.add('shopfront texture');
      return upload.apply(this, args);
    };
  }
  renderer.renderBufferDirect = function (...args) {
    const [, , geometry, paint, object] = args;
    const target = renderer.getRenderTarget();
    let subject;
    shops = paint.name === 'Station district';
    if (!paint.isMeshDepthMaterial) {
      if (shops && object.isInstancedMesh) subject = 'houses';
      else if (geometry.attributes.bulb && object.count) subject = 'road traffic';
      else if (
        ['Wayside', 'Wayside vapour', 'Alder', 'Winter shadows', 'Winter willows'].includes(paint.name)
      )
        subject = paint.name;
      else if (target && !target.isWebGLCubeRenderTarget && object.layers.isEnabled(1))
        subject = 'river reflection';
    }
    const before = renderer.info.programs.length;
    const result = draw.apply(this, args);
    shops = false;
    if (subject) {
      seen.add(subject);
      if (renderer.info.programs.length > before) cold.add(subject);
    }
    return result;
  };
  async function drive(id, reverse, progress, until, view) {
    await window.loadRide({ id, reverse, progress, train: 'E233', full: false, sky: 0 });
    if (!core.command('view', view) || !core.command('journeyPower', 1) || !core.command('warp', 8))
      throw Error('Cannot drive ' + id);
    const shift = window.benchmark.run;
    const end = shift.km * 1000 * until;
    let last = -1;
    for (let step = 0; step < 800; step++) {
      const dt = step ? 1 / 60 : 0;
      const camera = core.step(dt, 0, 0, false, false, 0, 0).slice();
      const state = core.status();
      state.shift = shift;
      scene.sync(state);
      const cell = Math.floor(state.position / 160);
      if (cell !== last || !(step % 8)) scene.render(camera, dt, 0, 0, !dt);
      last = cell;
      if (state.position >= end) {
        release();
        return;
      }
    }
    throw Error('Stalled on ' + id);
  }
  await drive(4, false, 0.515, 0.75, 1);
  await drive(13, false, 0.34, 0.55, 1);
  await drive(50, false, 0.04, 0.34, 1);
  if (!scene.compact) await drive(50, true, 0.25, 0.42, 3);
  return { seen: [...seen], cold: [...cold], compact: scene.compact };
}

await withGame(async (page, check, browser) => {
  const { seen, cold, compact } = await page.evaluate(firstUse);
  check();
  const required = [
    'houses',
    'road traffic',
    'Wayside',
    'Wayside vapour',
    'Alder',
    'Winter shadows',
    'Winter willows',
  ];
  if (!compact) required.push('river reflection');
  assert.deepEqual(seen.sort(), required.sort(), 'Missing scenery in test');
  assert.deepEqual(cold, [], 'First visible draw needed a new program or shopfront upload');
  console.log(browser.name, browser.device, 'ready before first draw', seen);
}, true);
