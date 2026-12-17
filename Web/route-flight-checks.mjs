// Follow the first flight over the marsh or the final approach at Narita.
// A view that looks good when paused should last at cruising speed.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { comparisonSheet } from './track-capture.mjs';
import { routes } from './routes.js';
import { inView } from './route-sights.mjs';

async function fly({ reverse, capture, train, airport }) {
  const { core, scene, release } = window.benchmark;
  const { sights } = await import('./wayside.js');
  const kind = airport ? 'jet' : 'flock';
  const ticket = { id: airport ? 6 : 50, reverse, sky: 0, train, full: false };
  await window.loadRide({ ...ticket, progress: 0 });
  const { km, scenery } = window.benchmark.run;
  const metres = km * 1000;
  const crossings = scenery.sights.filter((s) => s.kind === kind);
  const target = Math.min(...crossings.map(({ at }) => (reverse ? metres - at : at)));
  release();
  const start = target - (airport ? 404 : 205);
  const end = target + (airport ? -174 : 5);
  if (crossings.length !== (airport ? 1 : 2) || start <= 0) throw Error('Missing flight over the line');

  // Toggle only the moving groups between paused exposures. The
  // parked aircraft and the birds in the reeds stay in the picture.
  const original = sights[kind];
  let hidden = false;
  sights[kind] = (plot, ...args) => {
    const moving = plot.moving;
    plot.moving = (frame, create, update) =>
      moving(frame, create, (node, ...vars) => {
        update(node, ...vars);
        node.visible = !hidden;
      });
    try {
      return original(plot, ...args);
    } finally {
      plot.moving = moving;
    }
  };
  try {
    await window.loadRide({ ...ticket, progress: start / metres });
    if (!core.command('view', 1) || !core.command('journeyPower', 1) || !core.command('warp', 1))
      throw Error('Cannot start rolling approach');
    const gl = window.benchmarkRenderer.getContext();
    // The approach is across the track. On the way back the jet
    // crosses the window earlier, before the train clears the apron.
    const marks = airport
      ? reverse ? [385, 346, 307] : [307, 259, 211]
      : train === 'E5' ? [132, 106, 35] : [132, 106, 64];
    const frames = [],
      samples = [];
    const shadow = window.benchmarkRenderer.shadowMap;
    let last = 0,
      subject,
      repeat,
      empty;
    const run = window.benchmark.run;
    // Match the rolling start for each train. Keep the 60 Hz step and
    // take a normal frame, a noise control and a mask every three frames.
    const minimum = train === 'E5' ? 300 : run.limit * 0.9;
    const ticks = Math.ceil(((end - start) * 3.6 * 60) / minimum) + 1;
    for (let i = 0; i <= ticks; i++) {
      const dt = i ? 1 / 60 : 0;
      const camera = core.step(dt, 0, 0, false, false, 0, 0).slice();
      const state = core.status();
      if (state.view !== 1 || state.speed < minimum || state.position <= last) throw Error(train + ' approach');
      state.shift = run;
      last = state.position;
      scene.sync(state);
      hidden = false;
      scene.render(camera, dt, 0, 0, !i);
      const w = gl.drawingBufferWidth,
        h = gl.drawingBufferHeight;
      if (!i) {
        if (w * h < 300000) throw Error('Unexpected canvas size');
        subject = new Uint8Array(4 * w * h);
        repeat = new Uint8Array(subject.length);
        empty = new Uint8Array(subject.length);
        continue;
      }
      if (capture && target - last <= marks[0]) {
        marks.shift();
        frames.push({
          tick: i,
          position: last,
          percent: ((100 * last) / metres).toFixed(2),
          pixels: gl.canvas.toDataURL('image/jpeg', 0.95).split(',')[1],
        });
      }
      if (i % 3 === 0) {
        scene.render(camera, 0, 0, 0, true);
        gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, subject);
        scene.render(camera, 0, 0, 0, true);
        gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, repeat);
        // Leave the shadow of the aircraft or flock on the ground. It
        // can pass the side window after the subject clears the cab.
        const { autoUpdate, needsUpdate } = shadow;
        try {
          hidden = true;
          shadow.autoUpdate = shadow.needsUpdate = false;
          scene.render(camera, 0, 0, 0, true);
          gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, empty);
        } finally {
          hidden = false;
          shadow.autoUpdate = autoUpdate;
          shadow.needsUpdate = needsUpdate;
        }
        let visible = 0,
          inner = 0,
          drift = 0;
        for (let k = 0; k < subject.length; k += 4) {
          let change = 0,
            control = 0;
          for (let j = k; j < k + 3; j++) {
            change = Math.max(change, Math.abs(repeat[j] - empty[j]));
            control = Math.max(control, Math.abs(subject[j] - repeat[j]));
          }
          if (control > 8) {
            drift++;
            continue;
          }
          if (change <= 22) continue;
          visible++;
          const x = (k / 4) % w;
          if (x >= w * 0.05 && x < w * 0.95) inner++;
        }
        samples.push({ visible, inner, drift, total: w * h });
      }
      if (last >= end) break;
    }
    if (last < end) throw Error('Incomplete crossing');
    return { frames, samples };
  } finally {
    sights[kind] = original;
    release();
  }
}

const airport = process.env.AIRPORT === '1';
const { BUILD = 'BuildLocal/Web', BEFORE_BUILD, OUT, TRAIN = airport ? 'Chuo' : 'E5' } = process.env;
const capture = !!(OUT && BEFORE_BUILD);
if (capture) assert.notEqual(BUILD, BEFORE_BUILD);
const cards = [];
for (const build of capture ? [BEFORE_BUILD, BUILD] : [BUILD]) {
  process.env.BUILD = build;
  await withGame(async (page, check, browser) => {
    if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
    if (capture) assert.equal(browser.device, 'desktop');
    const { a, b } = routes[airport ? 6 : 50];
    for (const reverse of [false, true]) {
      const line = reverse ? b + ' → ' + a : a + ' → ' + b;
      const { frames, samples } = await page.evaluate(fly, { reverse, capture, train: TRAIN, airport });
      check();
      let streak = 0,
        longest = 0;
      for (const sample of samples) {
        streak = inView(sample) ? streak + 1 : 0;
        longest = Math.max(longest, streak);
      }
      const seconds = Math.max(0, longest - 1) / 20;
      console.log(browser.device, build, TRAIN, line, samples.length, 'samples, longest run in seconds', seconds);
      if (build === BUILD) assert.ok(seconds >= 1.2, 'Brief view of flight on ' + line);
      if (!capture) continue;
      assert.equal(frames.length, 3);
      const first = frames[0].tick;
      for (const [k, { position, percent, pixels, tick }] of frames.entries()) {
        const caption = k ? '+' + ((tick - first) / 60).toFixed(2) + ' s' : 'First view';
        if (build === BEFORE_BUILD) cards.push({ line, caption, percent, position, tick, files: [pixels] });
        else {
          const card = cards[k + (reverse ? 3 : 0)];
          assert.equal(tick, card.tick);
          assert.equal(position, card.position);
          card.files.push(pixels);
        }
      }
    }
    if (capture && build === BUILD) {
      const image = await page.evaluate(comparisonSheet, {
        cards,
        train: TRAIN,
        title: airport ? 'Final approach at Narita · Driver' : 'Cranes over Kushiro Marsh · Driver',
        view: 1,
        light: 'Day',
      });
      await mkdir(OUT, { recursive: true });
      const name = airport ? 'Narita-' + TRAIN : TRAIN === 'E5' ? 'Cranes' : 'Cranes-' + TRAIN;
      await writeFile(OUT + '/' + name + '.webp', Buffer.from(image, 'base64'));
    }
  }, true);
}
