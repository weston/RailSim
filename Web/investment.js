import { Network, DAY } from './network.js';

// Resolve the same timetable that would have run on the map. A price
// preview isn't permission to buy, borrow money or abandon a contract.
export function funding(g, cost) {
  if (
    g.creative ||
    g.s.resume ||
    !cost ||
    cost.reason ||
    cost.ok ||
    !Number.isSafeInteger(cost.cash) ||
    !Number.isSafeInteger(cost.rail) ||
    cost.cash < 0 ||
    cost.rail < 0
  )
    return null;
  const sim = new Network(g.models),
    before = g.save();
  if (!sim.restore(before)) return null;
  const history = [[g.s.clock, g.s.cash, g.s.rail]];
  // Bound the amount of work on a phone with a large network.
  const horizon = DAY * Math.max(2, Math.min(45, Math.floor(240 / g.lines.length)));
  let blocked = '';
  for (let n = 1; n <= horizon; n++) {
    const updates = sim.events.length;
    sim.step();
    const s = sim.s;
    const news = sim.events.slice(updates);
    if (s.debt !== g.s.debt || news.some((v) => v.startsWith('Recovery grant'))) {
      blocked = 'This plan would need emergency funds.';
      break;
    }
    if (news.some((v) => v.endsWith('Entry fee spent'))) {
      blocked = 'Your contract ends before the money is ready.';
      break;
    }
    const ready = s.cash >= cost.cash && s.rail >= cost.rail;
    if (s.clock % DAY === 0 || ready || n === horizon) history.push([s.clock, s.cash, s.rail]);
    if (ready) {
      s.rate = 0;
      const after = sim.save();
      return {
        before,
        after,
        history,
        events: [...sim.events],
        day: sim.day,
        clock: s.clock,
        riders: s.riders - g.s.riders,
        tonnes: s.tonnes - g.s.tonnes,
        cash: s.cash,
        rail: s.rail,
      };
    }
  }
  return {
    history,
    blocked:
      blocked || 'Still short after ' + horizon / DAY + ' days. Try another train or improve a busy line.',
  };
}

export function advance(g, plan) {
  if (!plan?.after || g.save() !== plan.before || !g.restore(plan.after)) return false;
  g.events.push(...plan.events);
  return true;
}
