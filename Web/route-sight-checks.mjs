// Exercise the shipped survey, stream and cab, including the narrow
// portrait view. Finding a marker in the survey does not guarantee that
// the player can see it past the portal, vehicle, trees or cab roof.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';
import { moments } from './route-sights.mjs';

async function inspect({ id, reverse, percent, keys, capture }) {
  const { sights, stretches } = await import('./wayside.js');
  const gl = window.benchmarkRenderer.getContext();
  const { core, scene, release } = window.benchmark;
  const shot = { id, reverse, progress: percent / 100, sky: 0, train: 'E233', full: false };
  let image, camera, state;
  async function board() {
    await window.loadRide(shot);
    if (!core.command('view', 1)) throw Error('Driver camera missing');
    camera = core.step(0, 0, 0, false, false, 0, 0).slice();
    state = core.status();
    if (state.view !== 1) throw Error('Wrong view');
    state.shift = window.benchmark.run;
    scene.sync(state);
  }
  function render() {
    scene.render(camera, 0, 0, 0, true);
    const pixels = new Uint8Array(gl.drawingBufferWidth * gl.drawingBufferHeight * 4);
    gl.readPixels(0, 0, gl.drawingBufferWidth, gl.drawingBufferHeight, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
    return pixels;
  }
  await board();
  const original = render(),
    repeat = render();
  if (capture) image = gl.canvas.toDataURL('image/jpeg', 0.93).split(',')[1];
  release();
  // Rebuild the same scene with just the named landmark beyond the
  // far plane. Let its builder consume the same random numbers, so the
  // rest of the ticket, including trees and parked vehicles, is unchanged.
  // Count only the landmark itself. Keep such things as the baskets,
  // vegetation, approach deck at Maiko and workshops at Yahata.
  const parts = {
    dairySilos: (type, paint) => type === 'drum' || paint === 0xb52e24,
    twinLodges: (type) => type === 'bay',
    balloons: (type) => type === 'balloon' || type === 'patchwork',
    vineWalk: (type, paint) => type === 'box' && paint.isColor,
    cave: (type, paint) => type === 'box' && [0xc1dfe5, 0xf1fcff, 0x9ec7d9].includes(paint),
    falls: (type, paint) => type === 'box' && (paint & 255) > 160,
    akashi: (_, paint) => paint === 0x72849b || paint === 0x6e7f92 || paint === 0x8597af,
    blastFurnace: (type, paint) => (type === 'drum' || type === 'oval') && paint.isColor,
  };
  const restore = [];
  for (const key of keys.split(' ')) {
    const register = sights[key] ? sights : stretches;
    const build = register[key];
    if (!build) throw Error('Unknown landmark ' + key);
    restore.push(() => {
      register[key] = build;
    });
    register[key] = (plot, ...args) => {
      const { at, moving, put } = plot;
      // A station or a tower behind the wheel cannot stand in for the
      // moving landmark. Keep those and the support structures in view.
      if (
        [
          'cosmo',
          'airportSpur',
          'switchback',
          'ropeway',
          'hanging',
          'jet',
          'beamTrain',
          'sandLift',
          'flock',
        ].includes(key)
      ) {
        plot.moving = (frame, create, update) =>
          moving(frame, create, (node, ...params) => {
            update(node, ...params);
            node.position.x += 25000;
          });
      } else if (key === 'appleBarn') {
        // Count the pickup, ladders and harvest boxes along the rows,
        // keeping the larger and more distant packing shed in place.
        plot.at = (s, y, ...args) => {
          const frame = at(s, y, ...args);
          if (Math.abs(y) < 14) frame.x += 25000;
          return frame;
        };
      } else if (parts[key]) {
        plot.put = (type, color) => {
          if (!parts[key](type, color)) put(type, color);
        };
      } else
        plot.at = (...offset) => {
          const frame = at(...offset);
          frame.x += 25000;
          return frame;
        };
      try {
        return build(plot, ...args);
      } finally {
        plot.at = at;
        plot.moving = moving;
        plot.put = put;
      }
    };
  }
  let empty;
  try {
    await board();
    empty = render();
  } finally {
    for (const undo of restore) undo();
    release();
  }
  let visible = 0,
    drift = 0,
    inner = 0;
  const width = gl.drawingBufferWidth;
  for (let i = 0; i < original.length; i += 4) {
    let effect = 0,
      control = 0;
    for (let j = i; j < i + 3; j++) {
      control = Math.max(control, Math.abs(original[j] - repeat[j]));
      effect = Math.max(effect, Math.abs(repeat[j] - empty[j]));
    }
    if (control > 8) drift++;
    else if (effect > 22) {
      visible++;
      const x = (i / 4) % width;
      if (x >= width * 0.05 && x < width * 0.95) inner++;
    }
  }
  return { visible, inner, drift, total: original.length / 4, image };
}
const { ROUTES, OUT, DETAILS } = process.env;
const ids = ROUTES?.split(',').map(Number);
if (OUT) await mkdir(OUT, { recursive: true });
await withGame(async (page, check, browser) => {
  if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
  const results = [],
    failures = [];
  for (const [id, outbound, out, back, inbound = outbound] of moments) {
    if (ids && !ids.includes(id)) continue;
    for (const reverse of [false, true]) {
      const percent = reverse ? back : out;
      const keys = reverse ? inbound : outbound;
      const spec = { id, keys, reverse, percent };
      const { image, ...result } = await page.evaluate(inspect, { ...spec, capture: !!OUT });
      check();
      const { visible, inner, drift, total } = result;
      const name = id + (reverse ? '-back' : '') + '-' + percent + '-1';
      if (OUT) await writeFile(OUT + '/' + name + '.jpg', Buffer.from(image, 'base64'));
      // Reject animation noise and tiny slivers cut off by the screen.
      // The smallest targets are the cranes and distant turbine blades.
      if (visible <= Math.max(2 * drift, total * 0.0005) || inner < total * 0.0003)
        failures.push({ ...spec, ...result });
      if (DETAILS) console.log(id, keys, reverse ? 'back' : 'out', percent, visible, inner, drift, total);
      results.push({ ...spec, ...result });
    }
  }
  if (OUT) await writeFile(OUT + '/summary.json', JSON.stringify(results, null, 2) + '\n');
  assert.equal(results.length, 2 * (ids?.length ?? routes.length));
  assert.deepEqual(failures, [], 'Missing windscreen views ' + JSON.stringify(failures));
  console.log(
    browser.device,
    browser.name,
    results.length,
    'landmark views passed',
    Math.min(...results.map((row) => row.inner)),
    'minimum interior pixels',
    Math.max(...results.map((row) => row.drift)),
    'maximum control pixels',
  );
}, true);
