// Leave a ticket before a passing train's new shaders have finished
// linking. Hold the completion signal in the test page so fast GPUs also
// exercise the case. The game still creates and frees the real programs.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';
import { journeys } from './route-scenery.js';

async function rapidExits(ids) {
  const { core, scene, release } = window.benchmark;
  const renderer = window.benchmarkRenderer;
  const gl = renderer.getContext();
  const completion = gl.getExtension('KHR_parallel_shader_compile')?.COMPLETION_STATUS_KHR;
  const query = gl.getProgramParameter.bind(gl);
  const remove = gl.deleteProgram.bind(gl);
  const waiting = new Set();
  let held = false,
    checks = 0,
    early = 0,
    freed = 0;
  gl.getProgramParameter = (program, key) => {
    if (key !== completion) return query(program, key);
    if (held) {
      checks++;
      waiting.add(program);
      return false;
    }
    const ready = query(program, key);
    if (ready) waiting.delete(program);
    return ready;
  };
  gl.deleteProgram = (program) => {
    if (held || (completion && !query(program, completion))) early++;
    freed++;
    remove(program);
  };

  const results = [];
  for (const reverse of [false, true]) {
    for (const id of ids) {
      await window.loadRide({ id, reverse, sky: 0, train: 'E233', full: false, progress: 0.05 });
      core.step(0, 0, 0, false, false, 0, 0);
      const state = core.status();
      state.shift = window.benchmark.run;
      if (!state.shift.scenery.meet) throw Error('Missing service on ' + id);
      held = !!completion;
      scene.sync(state);
      release();
      await Promise.resolve();
      held = false;
      const until = performance.now() + 10000;
      do {
        await new Promise((resolve) => setTimeout(resolve, 16));
        if (performance.now() > until) throw Error('Still linking after leaving ' + id);
      } while (waiting.size);
    }
    results.push([renderer.info.programs.length, window.liveBuffers]);
  }
  return { parallel: !!completion, checks, early, freed, results };
}

const ids = Object.keys(journeys)
  .filter((id) => journeys[id].meet || journeys[id].loop)
  .map(Number);
await withGame(async (page, check, browser) => {
  const { parallel, checks, early, freed, results } = await page.evaluate(rapidExits, ids);
  assert.equal(early, 0, 'Deleted a program before linking completed');
  assert.ok(!parallel || checks > 0);
  assert.ok(freed > 0);
  assert.deepEqual(results[0], results[1]);
  check();
  console.log(browser.name, ids.length * 2, 'quick exits,', checks, 'held queries,', freed, 'programs freed');
}, true);
