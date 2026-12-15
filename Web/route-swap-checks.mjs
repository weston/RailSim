// Change tickets with the same player train, then change trains as well.
// A passing service may still be linking when its ticket is released.
// The player's next draw should reuse the finishes it has in common.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';

async function departures() {
  const { core, scene, release } = window.benchmark;
  const renderer = window.benchmarkRenderer;
  const compile = renderer.compileAsync.bind(renderer);
  const linking = [];
  renderer.compileAsync = (...args) => {
    const job = compile(...args);
    linking.push(job);
    return job;
  };
  const trainPrograms = () => renderer.info.programs.filter((p) => p.cacheKey.includes('car/'));
  const tickets = [
    [1, 'E233', 0.52],
    [3, 'E233', 0.64],
    [4, 'Chuo', 0.57],
    [10, 'Chuo', 0.61],
    [48, 'D51', 0.39],
    [1, 'D51', 0.53],
    [21, 'C11', 0.61],
    [4, 'C11', 0.29],
    [0, 'N700S', 0.44],
    [28, 'E5', 0.46],
  ];
  const results = [];
  let uses = 0;
  for (let pass = 0; pass < 3; pass++) {
    const counts = [];
    let previous, train;
    for (const [id, code, progress] of tickets) {
      await window.loadRide({ id, train: code, reverse: false, sky: 0, full: false, progress });
      if (!core.command('view', 3)) throw Error('Outside camera missing');
      const eye = core.step(0, 0, 0, false, false, 0, 0).slice();
      const state = core.status();
      state.shift = window.benchmark.run;
      scene.sync(state);
      // Settle the six reflection faces before comparing paint programs.
      for (let frame = 0; frame < 8; frame++) scene.render(eye, 0, 0, 0, true);
      if (train === code) {
        const common = trainPrograms().filter((p) => previous.has(p.cacheKey));
        if (!common.length) throw Error('No common paint for ' + train);
        for (const p of common) {
          if (previous.get(p.cacheKey) !== p) throw Error('Recompiled ' + train + ' paint on line ' + id);
        }
        uses += common.length;
      }
      release();
      await Promise.all(linking.splice(0));
      previous = new Map(trainPrograms().map((p) => [p.cacheKey, p]));
      train = code;
      counts.push([id, code, window.liveBuffers, renderer.info.programs.length, renderer.info.memory.geometries]);
    }
    results.push(counts);
  }
  return { results, uses };
}

await withGame(async (page, check, browser) => {
  const { results, uses } = await page.evaluate(departures);
  check();
  assert.deepEqual(results[2], results[1], 'Resource count changed between repeat passes');
  console.log(browser.device, results.flat().length, 'departures, reused', uses, 'common paint programs');
}, true, true);
