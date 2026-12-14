// A correct pose can still leave an approaching train invisible. Compare
// a settled pair of renders to a third render with just that service
// removed. This changes only the disposable ticket in the test page.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { journeys } from './route-scenery.js';
import { distanceOf } from './rides.js';
import { conditions } from './weather.js';

async function inspect({ id, sky, reverse, progress, view, capture }) {
  await window.loadRide({ id, sky, reverse, train: 'E233', full: false, progress });
  const { core, scene, run, release } = window.benchmark;
  const gl = window.benchmarkRenderer.getContext();
  if (!core.command('view', view)) throw Error('Missing camera');
  const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
  const state = core.status();
  state.shift = run;
  function frame() {
    scene.sync(state);
    // Outside renders one face of the reflection probe per frame.
    const frames = view === 3 && !scene.compact ? 7 : 1;
    for (let i = 0; i < frames; i++) scene.render(camera, 0, 0, 0, true);
    const w = gl.drawingBufferWidth,
      h = gl.drawingBufferHeight;
    const pixels = new Uint8Array(w * h * 4);
    gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
    return pixels;
  }
  const original = frame(),
    repeat = frame();
  const ahead = core.pose(1)[1] - state.position;
  const image = capture ? window.capture(view) : undefined;
  run.scenery.meet = null;
  const empty = frame();
  const width = gl.drawingBufferWidth;
  let visible = 0,
    drift = 0,
    margin = width;
  for (let i = 0; i < original.length; i += 4) {
    let control = 0,
      effect = 0;
    for (let j = i; j < i + 3; j++) {
      control = Math.max(control, Math.abs(original[j] - repeat[j]));
      effect = Math.max(effect, Math.abs(repeat[j] - empty[j]));
    }
    if (control > 8) drift++;
    else if (effect > 16) {
      visible++;
      if (capture) {
        const x = (i / 4) % width;
        margin = Math.min(margin, x, width - 1 - x);
      }
    }
  }
  release();
  return { ahead, visible, drift, total: original.length / 4, image, margin: margin / width };
}

const services = Object.keys(journeys)
  .filter((id) => journeys[id].meet)
  .map(Number);
assert.equal(services.length, 13);
const { ROUTES, OUT } = process.env;
const ids = ROUTES ? ROUTES.split(',').map(Number) : services;
if (OUT) await mkdir(OUT, { recursive: true });
await withGame(
  async (page, check, browser) => {
    if (browser.device === 'desktop') await page.setViewportSize({ width: 1280, height: 720 });
    for (const [sky, condition] of conditions.entries()) {
      const samples = [];
      for (const id of ids) {
        const at = journeys[id].meet[0] / 100;
        for (const reverse of [false, true]) {
          for (const view of [1, 3]) {
            // Forward just before meeting, then back as the cabs pass.
            const offset = view === 1 ? -45 : 33;
            const progress = (reverse ? 1 - at : at) + offset / (distanceOf(id) * 1000);
            const capture = !!OUT && view === 1 && !sky;
            const args = { id, sky, reverse, progress, view, capture };
            const { image, ...result } = await page.evaluate(inspect, args);
            check();
            const details = JSON.stringify({ ...args, ...result });
            assert.ok(Math.abs(result.ahead + 1.85 * offset) < 0.01, 'Train position ' + details);
            // Require a visible patch well above the stationary control.
            // The closer Outside view should show a much larger area.
            const minimum = result.total * (view === 1 ? 0.00025 : 0.0025);
            assert.ok(result.visible > Math.max(result.drift * 2, minimum), 'Missing service ' + details);
            samples.push({ id, reverse, view, ...result });
            if (capture) {
              // The test above always uses the same distance. For the
              // portrait sheet, step back on the bend if the train is
              // already leaving the left edge of the narrow windscreen.
              let shot = { image, ...result };
              for (const metres of [55, 65, 80]) {
                if (shot.margin >= 0.015) break;
                const earlier = (reverse ? 1 - at : at) - metres / (distanceOf(id) * 1000);
                shot = await page.evaluate(inspect, { ...args, progress: earlier });
                check();
              }
              const file = id + (reverse ? '-back' : '-out') + '.jpg';
              assert.ok(shot.visible > Math.max(shot.drift * 2, minimum) && shot.margin >= 0.015, file);
              await writeFile(OUT + '/' + file, Buffer.from(shot.image, 'base64'));
            }
          }
        }
      }
      const least = (view) => Math.min(...samples.filter((r) => r.view === view).map((r) => r.visible));
      console.log(condition.name, samples.length, 'views, minimum changed pixels', least(1), least(3));
    }
  },
  true,
);
