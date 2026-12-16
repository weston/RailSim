// Compare the actual rail tangents at the same fractions of every ticket.
// Neither the number of cells nor the locations of authored control points
// should make two otherwise identical bends pass as different routes.
import assert from 'node:assert/strict';
import { distanceOf } from './rides.js';

function headings(core, run) {
  const cells = (run.km * 1000) / 160;
  assert.ok(Number.isInteger(cells));
  assert.ok(core.beginRun(run.t.model, run.limit, run.t.load, true) && core.useRoute(run));
  const angles = [];
  // A cell has 20 eight-metre intervals. Each 5% step is therefore
  // exactly one interval per cell, even on the shortest tickets.
  for (let step = 1; step < 20; step++) {
    const index = step * cells;
    const road = core.roadside(Math.floor(index / 20));
    const at = 1 + 6 * (index % 20);
    angles.push((Math.atan2(-road[at + 3], road[at + 4]) * 180) / Math.PI);
  }
  core.endRun();
  return angles;
}

export function compareShapes(core) {
  const earlier = [];
  const results = { comparisons: 0, closest: null, starter: null };
  const name = (run) => run.origin + ' → ' + run.destination + ' ' + run.km + ' km';
  function check(id, out, back) {
    const label = name(out);
    const starter = out.km === distanceOf(id);
    const forward = headings(core, out);
    const reverse = headings(core, back);
    // In each train's local coordinates the return sees the same rail
    // directions in reverse order. This also covers back vs back below.
    for (const [i, angle] of forward.entries()) {
      assert.ok(Math.abs(angle - reverse.at(-1 - i)) < 0.001, label + ' at ' + (i + 1) * 5 + '%');
    }
    for (const other of earlier) {
      if (id === other.id) continue;
      for (const angles of [other.forward, other.reverse]) {
        // The closest profiles are the pair whose largest separation
        // is smallest. Keep the position along the ride for the photos.
        let difference = 0;
        let percent = 0;
        for (let i = 0; i < forward.length; i++) {
          const gap = Math.abs(forward[i] - angles[i]);
          if (gap > difference) {
            difference = gap;
            percent = (i + 1) * 5;
          }
        }
        const mate = angles === other.forward ? other.label : other.returning;
        // Two degrees put the two sight lines about 3.5 m apart at 100 m.
        assert.ok(difference > 2, label + ' repeats the turns of ' + mate);
        results.comparisons++;
        if (!results.closest || difference < results.closest.difference)
          results.closest = { label, mate, difference, percent };
        if (starter && other.starter && (!results.starter || difference < results.starter.difference))
          results.starter = { label, mate, difference, percent };
      }
    }
    earlier.push({ id, label, returning: name(back), starter, forward, reverse });
  }
  return { check, results };
}
