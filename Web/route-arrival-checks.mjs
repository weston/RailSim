// Check that the real controller can climb and stop on every short
// profile. Run after Scripts/web.sh build. No browser or player save.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { resolve } from 'node:path';
import { pathToFileURL } from 'node:url';

// CHECKOUT can point at a separate build for a before-and-after pass.
const { CHECKOUT = '.', ROUTES, TRAINS, REPORT, SINGLE_STEP } = process.env;
const file = (name) => pathToFileURL(resolve(CHECKOUT, name));
const { default: start } = await import(file('BuildLocal/Web/core.mjs'));
const { rideTrip } = await import(file('Web/ride-trip.js'));
const { Rides } = await import(file('Web/rides.js'));
const { routes } = await import(file('Web/routes.js'));
const core = await start({ wasmBinary: await readFile(file('BuildLocal/Web/core.wasm')) });
const { models } = core.catalogue();
const ids = ROUTES ? ROUTES.split(',').map(Number) : routes.map((r) => r.id);
const codes = TRAINS ? TRAINS.split(',') : models.map((m) => m.code);
const fleet = new Rides(models);
fleet.unlimited = true;
while (fleet.offers.length) assert.ok(fleet.build(fleet.offers[0].id));
for (const code of codes) if (!fleet.s.trains.includes(code)) assert.ok(fleet.buyTrain(code));
const unlocked = fleet.save();

// Each warp count advances the controller by that many 1/120 s steps.
// Allow for acceleration when deciding how far the next call can take
// the train. With a few metres left, observe every step until it stops.
function batchSize(remaining, speed) {
  if (SINGLE_STEP === '1') return 1;
  if (remaining > 3 + (96 / 120) * (speed + 2)) return 96;
  if (remaining > 2.1 + (8 / 120) * (speed + 1)) return 8;
  return 1;
}

function test(id, reverse, code) {
  const book = new Rides(models);
  assert.ok(book.read(unlocked) && book.chooseTrain(code) && book.chooseLine(id));
  if (book.line.reverse !== reverse) assert.ok(book.swap());
  book.start(() => 0).sky = 0;
  const run = rideTrip(book);
  const metres = run.km * 1000;
  const label = run.origin + ' → ' + run.destination + ' ' + code;
  assert.equal(run.code, code);
  assert.equal(run.progress, 0);
  assert.ok(run.short && run.scenery && !run.platform);
  assert.ok(core.beginRun(run.t.model, run.limit, run.t.load, true) && core.useRoute(run), label);
  assert.ok(core.command('view', 1) && core.command('journeyPower', 1), label);

  let ticks = 0;
  let prior = 0;
  let state = core.status();
  let moving = false;
  // A stuck train should fail with its position instead of hanging the suite.
  const stopBy = 120 * (300 + metres / 4);
  while (ticks < stopBy) {
    const steps = batchSize(metres - state.position, state.speed / 3.6);
    if (steps !== state.timeScale) assert.ok(core.command('warp', steps));
    const camera = core.step(1 / 120, 0, 0, false, false, 0, 0);
    state = core.status();
    ticks += steps;
    assert.ok(camera.every(Number.isFinite) && state.view === 1, label);
    assert.ok(state.position >= prior && state.position <= metres, label);
    assert.ok(state.speed >= 0 && state.speed <= run.limit + 0.001, label);
    if (state.speed > 0) moving = true;
    prior = state.position;
    if (!state.auto) {
      assert.equal(steps, 1, label + ' missed final motion step');
      break;
    }
    assert.equal(state.timeScale, steps, label);
  }
  const left = metres - state.position;
  assert.ok(
    moving && left >= 0 && left <= 2 && state.speed === 0 && !state.auto,
    label + ' stopped ' + left + ' m short',
  );
  assert.ok(core.command('leave', 0), label + ' cannot leave at the platform');
  core.endRun();
  return { id, reverse, code, metres, ticks, left };
}

const rows = [];
for (const id of ids) {
  for (const code of codes) {
    const out = test(id, false, code);
    const back = test(id, true, code);
    assert.equal(out.metres, back.metres);
    rows.push(out, back);
  }
  console.log(id, routes[id].a, routes[id].b, codes.length, 'formations arrived both ways');
}
assert.equal(rows.length, ids.length * codes.length * 2);
if (REPORT) await writeFile(REPORT, JSON.stringify(rows) + '\n');
const farthest = Math.max(...rows.map((r) => r.left));
console.log(rows.length, 'stops, maximum distance to target', farthest.toFixed(3), 'm');
