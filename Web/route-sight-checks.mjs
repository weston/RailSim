// Exercise the shipped survey, stream and cab, including the narrow
// portrait view. Finding a marker in the survey does not guarantee that
// the player can see it past the portal, vehicle, trees or cab roof.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { trainMetres, withGame } from './route-browser.mjs';
import { distanceOf, firstTrain } from './rides.js';
import { viewpoint } from './route-viewpoints.mjs';
import { inView, moments } from './route-sights.mjs';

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
  const meet = service?.code === keys;
  release();
  // Rebuild the same scene with just the named landmark beyond the
  // far plane. Let its builder consume the same random numbers, so the
  // rest of the ticket, including trees and parked vehicles, is unchanged.
  // Count only the landmark itself. Keep such things as the baskets,
  // vegetation, approach deck at Maiko and workshops at Yahata.
  const parts = {
    // Count the structures themselves and only the loaded carts on
    // the orchard slope. Leave the clearing, banks and wake in place.
    // At Yui count the shrimp above the arch without the posts or street.
    sakuraArch: (type) => type === 'oval',
    sannai: (_, paint) =>
      [0x78503c, 0x9a7053, 0x543f33, 0x876047, 0xc39b6e, 0xd0ad83, 0xa48360].includes(paint),
    tulipTower: (type, paint) => type === 'drum' || paint.isColor || paint === 0x5a933e || paint === 0x82b549,
    lakeCruise: (_, paint) => paint !== 0xcfe6df,
    ohikage: (type, paint) =>
      type === 'arch' ||
      [0x96573f, 0x552f28, 0x251e1d, 0x110f14, 0x784533, 0xb87556, 0xb57454, 0x713d30, 0x683f35, 0x854a34].includes(paint),
    hasagake: (_, paint) => [0xe7a635, 0xf6cf69, 0xd6922f, 0xe8ba4a].includes(paint),
    shirahige: (_, paint) => [0x523e3a, 0x2b3239, 0x9b6846, 0x533729, 0xc0956b, 0x694130].includes(paint),
    dairy: (type) => type === 'oval',
    horses: (_, paint) =>
      [0x693728, 0x41291c, 0xb6683a, 0x3f2d20, 0x431f18, 0x2e241a, 0x241c1b, 0x221a15].includes(paint),
    vineyard: (type) => type === 'vine' || type === 'bunch',
    dairySilos: (type, paint) => type === 'drum' || paint === 0xb52e24,
    twinLodges: (type) => type === 'bay',
    balloons: (type) => type === 'balloon' || type === 'patchwork',
    vineWalk: (type, paint) => type === 'box' && paint.isColor,
    cave: (type, paint) => type === 'box' && [0xc1dfe5, 0xf1fcff, 0x9ec7d9].includes(paint),
    falls: (type, paint) => type === 'box' && (paint & 255) > 160,
    // Keep the wooded shore behind the torii and the rocky islands
    // under the village and lighthouse while measuring the buildings.
    greatGate: (type) => type === 'box' || type === 'drum',
    miyajimaFerry: (_, paint) => paint !== 0xd6f4ee,
    // Only the stay and suspension cables. Leave both decks, the
    // towers and the blue-white trusses in the comparison frame.
    seto: (type, paint) => type === 'box' && paint === 0xc5cfd2,
    iwakuro: (type, paint) =>
      type === 'box' && (paint.isColor || [0xf4f1e5, 0xe1c594, 0x3b4854, 0xab5534, 0x674f3e].includes(paint)),
    nabeshima: (_, paint) => paint.isColor || [0xf4f1e5, 0x3b4854, 0x98aaa3].includes(paint),
    // Count the log walls, door frames and gable. Leave the lamps,
    // flag, snowbanks and every crane in the photograph.
    kayanuma: (type, paint) =>
      type === 'attic' ||
      (type === 'drum' && (paint === 0x603c2f || paint === 0x6e4836)) ||
      (type === 'box' && (paint === 0x975a32 || paint === 0xd98a33)),
    blueSpan: (type, paint) => type === 'box' && paint === 0x155795,
    akashi: (_, paint) => paint === 0x72849b || paint === 0x6e7f92 || paint === 0x8597af,
    // Keep the trains, wharf, island and yard in place while checking
    // the transfer gantry, suspension bridge and red slipway steelwork.
    hoist: (_, paint) => paint === 0xe95323,
    hakucho: (type, paint) => type === 'box' && paint.isColor,
    dryDock: (type, paint) => type === 'box' && paint === 0xba4732,
    blastFurnace: (type, paint) => (type === 'drum' || type === 'oval') && paint.isColor,
  };
  const restore = [];
  const feeding = keys === 'feedingGround';
  const builders = feeding ? ['kayanuma'] : keys.split(' ');
  for (const key of meet ? [] : builders) {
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
          'waterwheels',
          'mikanRail',
          'sherpa',
          'oyashirazu',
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
        // Count the pickup, sorting shade, ladders and boxes along the rows,
        // keeping the larger and more distant packing shed in place.
        plot.at = (s, y, ...args) => {
          const frame = at(s, y, ...args);
          if (Math.abs(y) < 14) frame.x += 25000;
          return frame;
        };
      } else if (feeding) {
        // The crane families, including the two displaying birds, are
        // on the left from Kushiro. The right-hand platform stays put.
        plot.at = (s, y, ...args) => {
          const frame = at(s, y, ...args);
          if (y > 0) frame.x += 25000;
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
  // Keep the shadows from the normal frame, including the subject's
  // own shadow. A crane crossing overhead can darken the snow in the
  // side window even when the bird itself is hidden by the cab roof.
  const map = window.benchmarkRenderer.shadowMap;
  const { autoUpdate, needsUpdate } = map;
  try {
    await board(meet);
    map.autoUpdate = map.needsUpdate = false;
    empty = render();
  } finally {
    map.autoUpdate = autoUpdate;
    map.needsUpdate = needsUpdate;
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

// Check the extra views separately so a good score for the brick
// viaduct, Kurobe bridge or post town cannot conceal a missed sight.
// Both road traffic and the trolley are measured without their supports.
const { ROUTES, OUT, DETAILS, APPROACH, RIDGES, MARSH, MIYAJIMA, TRAIN = firstTrain } = process.env;
const ridges = [
  [18, 'sherpa', 8.4, 78.6],
  [19, 'oyashirazu', 39.49, 52.1],
  [25, 'kisoArch', 20, 70.1],
];
const marsh = [
  [50, 'kayanuma', 62.84, 32.95],
  [50, 'feedingGround', 63.1, 33.1],
];
// The ferry passes behind the gate on the way back. Measure the
// hull and superstructure separately from the gate and the wake.
const coast = [
  [35, 'miyajimaFerry', 5.07, 72.08],
  [35, 'greatGate', 12, 68],
];
const selectedViews = [
  [RIDGES, ridges],
  [MARSH, marsh],
  [MIYAJIMA, coast],
].flatMap(([enabled, rows]) => (enabled === '1' ? rows : []));
const extra = selectedViews.length > 0;
if (extra) assert.equal(TRAIN, firstTrain, 'The extra checkpoints use the E233 cab');
const views = extra ? selectedViews : moments;
const ids = ROUTES?.split(',').map(Number);
if (OUT) await mkdir(OUT, { recursive: true });
await withGame(async (page, check, browser) => {
  if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
  const length = await trainMetres(page, TRAIN);
  const results = [],
    failures = [];
  for (const [id, nameOfSight, out, back] of views) {
    if (ids && !ids.includes(id)) continue;
    for (const reverse of [false, true]) {
      const { keys, percent } = extra
        ? { keys: nameOfSight, percent: reverse ? back : out }
        : viewpoint(TRAIN, id, reverse, length, browser.device);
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
  if (ids) for (const id of ids) assert.ok(views.some(([route]) => route === id), 'Unlisted route ' + id);
  const selected = ids ? views.filter(([route]) => ids.includes(route)) : views;
  assert.equal(results.length, 2 * selected.length);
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
