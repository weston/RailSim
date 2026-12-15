// Compare actual ride models without a variable journey, changing weather
// or hardware-dependent simulation speed. The renderer remains alive when
// switching models, as it does on repeat trips in the game.
import { withGame } from './route-browser.mjs';
import { conditions } from './weather.js';

const {
  TRAINS = 'E233,103,N700S,0,E5,E7,E1,300,D51,E956,E6,500,GSE,Stars,M250',
  FRAMES = '104',
  REPEATS = '1',
  SKY = '0',
} = process.env;
const frames = Number(FRAMES),
  repeats = Number(REPEATS),
  sky = Number(SKY);
if (!Number.isInteger(sky) || !conditions[sky])
  throw Error('Use a SKY index from 0 to ' + (conditions.length - 1));
if (!Number.isInteger(frames) || frames < 16 || !Number.isInteger(repeats) || repeats < 1)
  throw Error('Use FRAMES of at least 16 and REPEATS of at least 1');

await withGame(async (page, check) => {
  const fleet = await page.evaluate(() => window.benchmark.core.catalogue().models.map((m) => m.code));
  const trains = TRAINS === '*' ? fleet : TRAINS.split(',').map((s) => s.trim());
  for (const code of trains) if (!fleet.includes(code)) throw Error('Unknown train ' + code);
  for (let run = 1; run <= repeats; run++) {
    for (const train of trains) {
      const report = await page.evaluate(
        async ({ train, frames, sky }) => {
          const { scene, core } = window.benchmark;
          const renderer = window.benchmarkRenderer;
          const gl = renderer.getContext();
          const begin = performance.now();
          await window.loadRide({ id: 1, train, reverse: false, sky, progress: 0.424, full: false });
          core.command('view', 3);
          const shift = window.benchmark.run;
          function draw(dt) {
            const camera = core.step(dt, 0, 0, false, false, 0, 0).slice();
            const state = core.status();
            if (state.view !== 3) throw Error('Outside view unavailable on ' + train);
            state.shift = shift;
            scene.sync(state);
            scene.render(camera, dt, 0, 0, false);
          }
          draw(0);
          const firstDrawMs = Math.round(performance.now() - begin);
          let last = 0;
          const intervals = [],
            calls = [],
            triangles = [];
          for (let i = -16; i < frames; i++) {
            const tick = await new Promise(requestAnimationFrame);
            draw(1 / 60);
            if (i >= 0) {
              intervals.push(tick - last);
              calls.push(renderer.info.render.calls);
              triangles.push(renderer.info.render.triangles);
            }
            last = tick;
          }
          const duration = intervals.reduce((sum, value) => sum + value, 0);
          function percentile(data, fraction = 0.5) {
            data.sort((a, b) => a - b);
            return +data[Math.floor((data.length - 1) * fraction)].toFixed(2);
          }
          const stats = {
            size: [gl.drawingBufferWidth, gl.drawingBufferHeight],
            firstDrawMs,
            fps: +((frames * 1000) / duration).toFixed(1),
            p50Ms: percentile(intervals),
            p95Ms: percentile(intervals, 0.95),
            draws: percentile(calls),
            triangles: percentile(triangles),
            buffers: window.liveBuffers,
          };
          if (gl.isContextLost() || !stats.draws || !stats.triangles) throw Error('Empty ride on ' + train);
          window.benchmark.release();
          return stats;
        },
        { train, frames, sky },
      );
      check();
      console.log(JSON.stringify({ run, train, frames, sky: conditions[sky].name, ...report }));
    }
  }
}, true);
