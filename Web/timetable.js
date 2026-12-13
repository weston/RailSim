import { Network, DAY } from './network.js';

// Replay the exact upcoming timetable in a separate company. This captures
// demand, transfers, block delays, other lines and maintenance as well as
// the service being edited. A departure is emitted only after path booking.
export function predict(g, l, plan = 'current') {
  const sim = new Network(g.models);
  if (!sim.restore(g.save())) return null;
  const line = sim.byId.get(l.id);
  if (!line || (plan !== 'current' && !sim.setFleetPattern(line, plan))) return null;
  const owners = new Map();
  for (const home of sim.lines) home.fleet.forEach((t, slot) => owners.set(t, { id: home.id, slot }));
  const { clock } = sim.s;
  const start = { ...line };
  const rows = [];
  const bins = Array.from({ length: 6 }, () => [[], []]);
  sim.onDispatch = (t, edge) => {
    if (edge !== line) return;
    const { capacity, freight } = g.models[t.model];
    const row = {
      ...owners.get(t),
      model: t.model,
      at: sim.s.clock,
      capacity,
      load: t.load,
      freight,
      reverse: t.reverse,
    };
    rows.push(row);
    bins[Math.floor((row.at - clock) / 20)][+row.reverse].push(row);
  };
  for (let i = 0; i < DAY; i++) sim.step();
  const gap = [false, true].map((reverse) => {
    let last = clock,
      longest = 0;
    for (const trip of rows) {
      if (trip.reverse !== reverse) continue;
      longest = Math.max(longest, trip.at - last);
      last = trip.at;
    }
    return Math.max(longest, clock + DAY - last) * 12;
  });
  return {
    plan,
    rows,
    bins,
    gap,
    clock,
    net: line.profit - start.profit,
    delay: (line.delayed - start.delayed) * 12,
    riders: line.riders - start.riders,
    tonnes: line.tonnes - start.tonnes,
  };
}
