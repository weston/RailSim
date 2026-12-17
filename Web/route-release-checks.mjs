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
    if (held || waiting.has(program) || (completion && !query(program, completion))) early++;
    freed++;
    remove(program);
  };

  async function leave(id, reverse, draw = false) {
    await window.loadRide({ id, reverse, sky: 0, train: 'E233', full: false, progress: draw ? 0.52 : 0.05 });
    if (draw) core.command('view', 3);
    const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
    const state = core.status();
    state.shift = window.benchmark.run;
    if (!state.shift.scenery.meet) throw Error('Missing service on ' + id);
    held = !!completion;
    scene.sync(state);
    // Draw the passing E233 on the Tama so the GPU owns
    // instance matrices as well as buffers for the shared geometry.
    if (draw) scene.render(camera, 0, 0, 0, true);
    release();
    const detached = window.liveBuffers;
    await Promise.resolve();
    held = false;
    const until = performance.now() + 10000;
    do {
      await new Promise((resolve) => setTimeout(resolve, 16));
      if (performance.now() > until) throw Error('Still linking after leaving ' + id);
    } while (waiting.size);
    if (window.liveBuffers !== detached)
      throw Error('Instance buffers outlived the passing train on ' + id);
  }

  const results = [];
  for (const reverse of [false, true]) {
    for (const id of ids) await leave(id, reverse);
    results.push([renderer.info.programs.length, window.liveBuffers]);
  }
  await leave(1, false, true);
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
  console.log(
    browser.name,
    ids.length * 2,
    'quick exits and one rendered pass,',
    checks,
    'held queries,',
    freed,
    'programs freed',
  );
}, true);
