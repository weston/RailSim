import assert from 'node:assert/strict';
import { barriers, passingPosition, contact, beds } from './route-profile.js';

// Test all ticket lengths, including the older lengths the game accepts
// when restoring a journey. Both systems address the same place, one by
// distance from A and the other by distance from the boarding platform.
export function checkCrossing(plan, a, b, route, metres) {
  const label = route.a + ' to ' + route.b + ' ' + metres;
  assert.deepEqual(a.scenery.crossing, b.scenery.crossing, label);
  for (const run of [a, b])
    assert.equal(run.profile.filter((x) => x[10]).length, plan.crossing ? 1 : 0, label);
  if (!plan.crossing) return;
  assert.ok(!route.fast);
  const [percent, district, kind] = plan.crossing;
  const { at } = a.scenery.crossing;
  assert.ok(Math.abs(at / metres - percent / 100) < 0.025, label);
  assert.ok(Math.min(at, metres - at) > 500);
  assert.equal(a.scenery.sections[Math.floor(at / 160)], district);
  for (const run of [a, b]) {
    const index = run.profile.findIndex((x) => x[10]);
    const cell = run.profile[index];
    assert.ok([56, 104].includes(cell[10]));
    assert.equal(index * 160 + cell[10], run === a ? at : metres - at);
    assert.equal(cell[11], kind === 'kuze');
    assert.equal(cell[2], 0, 'bridge or tunnel at crossing');
    assert.ok([contact.open, contact.bracket].includes(cell[8]));
    assert.ok([beds.stone, beds.timber].includes(cell[9]));
    assert.ok(run.scenery.sights.every((s) => Math.abs(s.at - at) >= 38));
  }
}

export function checkHinges(run, fleet) {
  const length = fleet[run.t.model].rideLength;
  const { crossing, meet } = run.scenery;
  const point = run.reverse ? run.km * 1000 - crossing.at : crossing.at;
  const state = barriers(run, fleet);
  assert.ok(Number.isFinite(length) && length > 0);
  assert.equal(state(point), 1);
  assert.equal(state(point + length), 1);
  const other = meet && fleet.find((m) => m.code === meet.code);
  for (let s = 0; s <= run.km * 1000; s += 3) {
    const position = meet ? passingPosition(meet, s) : Infinity;
    const bar = state(s);
    assert.ok(bar >= 0 && bar <= 1);
    if (
      (s >= point - 6 && s <= point + length + 6) ||
      (other && position <= point + 6 && position + other.length >= point - 6)
    )
      assert.equal(bar, 1, 'bar raised during train movement at ' + run.edge);
    if (s < point - 310 || s > point + length + 100) {
      if (!other || position > point + 310 || position + other.length < point - 100)
        assert.equal(bar, 0, 'bar stayed down at ' + run.edge);
    }
    assert.ok(Math.abs(state(s + 0.5) - bar) < 0.01, 'bar jumped');
  }
}
