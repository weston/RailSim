// Track the first flight on each approach to the marsh. A view that looks
// good when paused should last long enough to follow at cruising speed.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { comparisonSheet } from './track-capture.mjs';
import { routes } from './routes.js';

async function fly({ reverse, capture, train }) {
  const { core, scene, release } = window.benchmark;
  const { sights } = await import('./wayside.js');
  const ticket = { id: 50, reverse, sky: 0, train, full: false };
  await window.loadRide({ ...ticket, progress: 0 });
  const { km, scenery } = window.benchmark.run;
  const metres = km * 1000;
  const crossings = scenery.sights.filter((s) => s.kind === 'flock');
  const target = Math.min(...crossings.map(({ at }) => (reverse ? metres - at : at)));
  release();
  if (crossings.length !== 2 || target <= 205) throw Error('Missing crane flights');

  // Toggle the moving groups in place between two paused exposures. No
  // other part of the marsh moves, including the birds down in the reeds.
  const original = sights.flock;
  let hidden = false;
  sights.flock = (plot, ...args) => {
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
    await window.loadRide({ ...ticket, progress: (target - 205) / metres });
    if (!core.command('view', 1) || !core.command('journeyPower', 1) || !core.command('warp', 1))
      throw Error('Cannot start rolling approach');
    const gl = window.benchmarkRenderer.getContext();
    const marks = train === 'E5' ? [132, 106, 35] : [132, 106, 64];
    const frames = [];
    let streak = 0,
      longest = 0,
      count = 0,
      last = 0,
      birds,
      empty;
    const run = window.benchmark.run;
    // A 110 km/h observation train needs longer to cover the same
    // 210 metres as the E5. Keep the 60 Hz step and sample every 3 frames.
    const minimum = train === 'E5' ? 300 : run.limit * 0.9;
    const ticks = Math.ceil((210 * 3.6 * 60) / minimum) + 1;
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
        birds = new Uint8Array(4 * w * h);
        empty = new Uint8Array(birds.length);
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
        gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, birds);
        hidden = true;
        scene.render(camera, 0, 0, 0, true);
        gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, empty);
        let area = 0,
          inner = 0;
        for (let k = 0; k < birds.length; k += 4) {
          let change = 0;
          for (let j = k; j < k + 3; j++) change = Math.max(change, Math.abs(birds[j] - empty[j]));
          if (change <= 22) continue;
          area++;
          const x = (k / 4) % w;
          if (x >= w * 0.05 && x < w * 0.95) inner++;
        }
        streak = area > w * h * 0.0005 && inner >= w * h * 0.0003 ? streak + 1 : 0;
        longest = Math.max(longest, streak);
        count++;
      }
      if (last >= target + 5) break;
    }
    if (last < target + 5) throw Error('Incomplete crossing');
    return { frames, count, seconds: Math.max(0, longest - 1) / 20 };
  } finally {
    sights.flock = original;
    release();
  }
}

const { BUILD = 'BuildLocal/Web', BEFORE_BUILD, OUT, TRAIN = 'E5' } = process.env;
const capture = !!(OUT && BEFORE_BUILD);
if (capture) assert.notEqual(BUILD, BEFORE_BUILD);
const cards = [];
for (const build of capture ? [BEFORE_BUILD, BUILD] : [BUILD]) {
  process.env.BUILD = build;
  await withGame(async (page, check, browser) => {
    if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
    if (capture) assert.equal(browser.device, 'desktop');
    const { a, b } = routes[50];
    for (const reverse of [false, true]) {
      const line = reverse ? b + ' → ' + a : a + ' → ' + b;
      const { frames, count, seconds } = await page.evaluate(fly, { reverse, capture, train: TRAIN });
      check();
      console.log(browser.device, build, TRAIN, line, count, 'samples, longest run in seconds', seconds);
      if (build === BUILD) assert.ok(seconds >= 1.2, 'Brief view of cranes on ' + line);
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
        title: 'Cranes over Kushiro Marsh · Driver',
        view: 1,
        light: 'Day',
      });
      await mkdir(OUT, { recursive: true });
      const name = TRAIN === 'E5' ? 'Cranes' : 'Cranes-' + TRAIN;
      await writeFile(OUT + '/' + name + '.webp', Buffer.from(image, 'base64'));
    }
  }, true);
}
