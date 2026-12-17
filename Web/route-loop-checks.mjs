import assert from 'node:assert/strict';
import { Matrix4, Vector3 } from 'three';
import { passingRate, passingPosition } from './route-crossings.js';
import { panel } from './route-profile.js';

// Independent of the native rail builder. Check both sides of every
// turnout against the surveyed centre, including when the ticket starts
// in Akita and the extra road appears to the right of the running line.
export function loopOffset(run, s) {
  const x = Math.abs(run.scenery.meet.at - s);
  if (x >= 240) return 0;
  const u = Math.min(1, (240 - x) / 120);
  return (run.reverse ? -4.4 : 4.4) * u * u * (3 - 2 * u);
}

export function checkLoop(run, models, core) {
  const { loop, profile, reverse, scenery } = run;
  const { at, code, waiting } = scenery.meet;
  assert.ok(waiting && loop && loop % 40 === 0);
  assert.equal(run.tracks, 1);
  assert.equal(at, reverse ? run.km * 1000 - loop : loop);
  const train = models.find((m) => m.code === code);
  assert.equal(train.rideCars, 7);
  assert.ok(train.rideLength < 240);
  if (core) {
    const front = at + (reverse ? 0.5 : -0.5) * train.rideLength;
    const parked = core.passing(1, models.indexOf(train), front, !reverse, 0, true);
    assert.equal(parked.cars, train.rideCars);
    const frames = core.pose(1);
    assert.equal(frames[1], front);
    assert.equal(frames[2], 0);
    assert.equal(Math.sign(frames[3]), reverse ? 1 : -1);
  }
  for (let s = at - 248; s <= at + 248; s += 8) {
    const index = Math.floor(s / 160);
    assert.equal(profile[index][2], 0, 'Loop reaches the tunnel');
    if (Math.abs(s - at) <= train.rideLength / 2) assert.equal(Math.abs(loopOffset(run, s)), 4.4);
  }
}

// Sample both station approaches that the passing train can reach
// during this ride. Put the leading pivot exactly over a fastening row.
// The displayed bogie and both axles must follow the second track even
// when the car spans the bend and the two track directions differ.
export function checkPassing(run, models, core) {
  const { meet } = run.scenery;
  if (!meet || meet.waiting || !run.approachLength) return;
  const index = models.findIndex((m) => m.code === meet.code);
  if (models[index].freight) return;
  if (meet.code === '285') {
    const ordinary = core.passing(1, index, meet.at, true, 0, false);
    assert.equal(ordinary.cars, models[index].cars, 'Only the scenic service uses the long set');
  }
  core.passing(1, index, meet.at, true, 0, true);
  const cars = core.assemble(1);
  if (meet.code === '285') {
    assert.equal(cars.length, 7, 'The Sunrise passing near Yonago has seven cars');
    assert.equal(cars.length, models[index].rideCars);
    assert.ok(cars.every((car) => !car.seats?.length), 'The passing sleeper needs no berth interiors');
  }
  assert.ok(cars.every((car) => car.bogies?.length === 2), meet.code);
  // Scene appends the independent bogies after all body and axle frames.
  const first = core.pose(1);
  const pivot = first.length - 2 * cars.length * 16;
  const x = first[pivot + 12];
  const pitch = run.railPitch;
  const half = run.profile.some((cell) => panel(cell[9])) ? 0.5 : 0;
  const centre = run.course[0][0] + run.approachLength * 0.5;
  const length = run.km * 1000;
  let samples = 0;
  for (const s of [centre, length - centre]) {
    const row = Math.round(s / pitch - half);
    const head = (row + half) * pitch + x;
    const player = meet.at + (meet.at - head) / passingRate;
    if (player < 0 || player > length) continue;
    core.passing(1, index, passingPosition(meet, player), true, 0, true);
    const frames = core.pose(1);
    const rail = core.fasteningFrames(row, 1);
    const body = new Matrix4().fromArray(frames, 3);
    const left = new Vector3().fromArray(rail, 16 + 4).negate();
    const label = run.origin + ' ' + meet.code + ' approaching row ' + row;
    for (const offset of [pivot, 3 + 16, 3 + 32]) {
      const axle = new Vector3().fromArray(frames, offset + 4).transformDirection(body);
      assert.ok(axle.distanceTo(left) < 1e-5, label);
    }
    samples++;
  }
  assert.ok(samples > 0, meet.code + ' never reached either approach');
}
