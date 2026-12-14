import assert from 'node:assert/strict';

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
