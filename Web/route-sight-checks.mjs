// Exercise the shipped survey, stream and cab, including the narrow
// portrait view. Finding a marker in the survey does not guarantee that
// the player can see it past the portal, vehicle, trees or cab roof.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { trainMetres, withGame } from './route-browser.mjs';
import { routes } from './routes.js';
import { distanceOf, firstTrain } from './rides.js';
import { shortProfile } from './route-profile.js';
import { moments } from './route-sights.mjs';

// A train that covers more ground on a short ticket sees each
// landmark from a different percentage. Keep the physical viewing
// distance to the next matching site. Sections retain their progress.
// Some long approaches frame a better view closer to the landmark.
function checkpoint(id, keys, reverse, original, length) {
  const starter = Math.round(distanceOf(id) * 1000);
  if (length <= starter) return original;
  const { scenery, profile } = shortProfile(routes[id], length / 1000, reverse);
  if (keys === scenery.meet?.code && scenery.meet.waiting) return (100 * (scenery.meet.at - 126)) / length;
  if (keys === 'seikan') {
    // The conduits begin at a whole-cell boundary inside the entrance.
    return (100 * (160 * profile.findIndex((cell) => cell[2] === 2) - 26)) / length;
  }
  const ahead = scenery.sights
    .filter(({ kind }) => keys.split(' ').includes(kind))
    .map(({ at }) => (reverse ? length - at : at))
    .filter((at) => at > (original * length) / 100);
  if (!ahead.length) return original;
  const site = Math.min(...ahead);
  const standard = (site / length - original / 100) * starter;
  const distances = {
    cosmo: [238, 246],
    appleBarn: [109, 109],
    topiary: [112, 173],
    switchback: [181, 53],
    airportSpur: [132, 192],
    cave: [179, 202],
    // Catch the lower drop across the platform before the N700S
    // windscreen pillar crosses it on the return through Shin-Kobe.
    falls: [314, 240],
    flock: [50, 50],
  };
  const distance = distances[keys]?.[Number(reverse)] ?? standard;
  return (100 * (site - distance)) / length;
}

async function inspect({ train, id, reverse, percent, keys, capture }) {
  const { sights, stretches } = await import('./wayside.js');
  const gl = window.benchmarkRenderer.getContext();
  const { core, scene, release } = window.benchmark;
  const shot = { id, reverse, progress: percent / 100, sky: 0, train, full: false };
  let image, camera, state;
  async function board(hideTrain = false) {
    await window.loadRide(shot);
    if (!core.command('view', 1)) throw Error('Driver camera missing');
    camera = core.step(0, 0, 0, false, false, 0, 0).slice();
    state = core.status();
    if (state.view !== 1) throw Error('Wrong view');
    state.shift = window.benchmark.run;
    if (hideTrain) state.shift.scenery.meet = null;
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
  const service = state.shift.scenery.meet;
  const waiting = service?.waiting && service.code === keys;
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
    // Keep the trains, wharf, island and yard in place while checking
    // the transfer gantry, suspension bridge and red slipway steelwork.
    hoist: (_, paint) => paint === 0xe95323,
    hakucho: (type, paint) => type === 'box' && paint.isColor,
    dryDock: (type, paint) => type === 'box' && paint === 0xba4732,
    blastFurnace: (type, paint) => (type === 'drum' || type === 'oval') && paint.isColor,
  };
  const restore = [];
  for (const key of waiting ? [] : keys.split(' ')) {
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
    await board(waiting);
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
// Follow the landmark across the windscreen. Keep the scheduled centre
// shot and require a run of at least four good views that includes it.
// A glimpse on the far side of an obstruction cannot extend a run.
function inView({ visible, inner, drift, total }) {
  return visible > Math.max(2 * drift, total * 0.0005) && inner >= total * 0.0003;
}

async function approach(page, check, spec, result, metres) {
  const samples = [];
  for (let offset = -80; offset <= 80; offset += 20) {
    const percent = spec.percent + (100 * offset) / metres;
    if (percent < 0 || percent >= 100) continue;
    const frame = offset ? await page.evaluate(inspect, { ...spec, percent }) : result;
    check();
    const { visible, inner, drift } = frame;
    samples.push({ offset, visible, inner, drift, seen: inView(frame) });
  }
  let first = samples.findIndex((s) => s.offset === 0);
  let last = first;
  if (!samples[first].seen) return { span: 0, samples };
  while (samples[first - 1]?.seen) first--;
  while (samples[last + 1]?.seen) last++;
  return { span: samples[last].offset - samples[first].offset, samples };
}

const { ROUTES, OUT, DETAILS, APPROACH, TRAIN = firstTrain } = process.env;
const ids = ROUTES?.split(',').map(Number);
if (OUT) await mkdir(OUT, { recursive: true });
await withGame(async (page, check, browser) => {
  if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
  const length = await trainMetres(page, TRAIN);
  const results = [],
    failures = [];
  for (const [id, outbound, out, back, inbound = outbound] of moments) {
    if (ids && !ids.includes(id)) continue;
    for (const reverse of [false, true]) {
      const keys = reverse ? inbound : outbound;
      const percent = +checkpoint(id, keys, reverse, reverse ? back : out, length).toFixed(2);
      assert.ok(percent > 0 && percent < 100, 'Invalid position on ' + id);
      const spec = { id, keys, reverse, percent, train: TRAIN };
      const { image, ...result } = await page.evaluate(inspect, { ...spec, capture: !!OUT });
      check();
      const { visible, inner, drift, total } = result;
      const name = id + (reverse ? '-back' : '') + '-' + percent + '-1';
      if (OUT) await writeFile(OUT + '/' + name + '.jpg', Buffer.from(image, 'base64'));
      // Reject animation noise and tiny slivers cut off by the screen.
      // The smallest targets are the cranes and distant turbine blades.
      if (APPROACH) {
        const metres = Math.max(length, Math.round(distanceOf(id) * 1000));
        result.approach = await approach(page, check, spec, result, metres);
        if (DETAILS) console.log('approach', id, reverse ? 'back' : 'out', result.approach.span);
      }
      if (!inView(result) || result.approach?.span < 60) failures.push({ ...spec, ...result });
      if (DETAILS) console.log(id, keys, reverse ? 'back' : 'out', percent, visible, inner, drift, total);
      results.push({ ...spec, ...result });
    }
  }
  if (OUT) await writeFile(OUT + '/summary.json', JSON.stringify(results, null, 2) + '\n');
  assert.equal(results.length, 2 * (ids?.length ?? routes.length));
  if (APPROACH) {
    const spans = results.map((r) => r.approach.span);
    const frames = results.reduce((sum, r) => sum + r.approach.samples.length, 0);
    console.log(frames, 'positions checked, shortest landmark span in metres', Math.min(...spans));
  }
  assert.deepEqual(failures, [], 'Missing windscreen views ' + JSON.stringify(failures));
  console.log(
    browser.device,
    browser.name,
    TRAIN,
    results.length,
    'landmark views passed',
    Math.min(...results.map((row) => row.inner)),
    'minimum interior pixels',
    Math.max(...results.map((row) => row.drift)),
    'maximum control pixels',
  );
}, true);
