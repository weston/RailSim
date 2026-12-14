import { journeys } from './through.js';

// Only trains actually calling in a given direction create transport arcs.
// Each station retains a queue of travellers keyed by final destination.
export function timetable(g, freight = false) {
  const graph = new Map([...g.hubs.keys()].map((name) => [name, []]));
  const flow = new Map();
  for (const l of g.lines)
    for (const train of l.fleet) {
      const m = g.models[train.model];
      if (m.freight !== freight) continue;
      const legs = journeys(train) || [
        { id: l.id, reverse: false },
        { id: l.id, reverse: true },
      ];
      const cost = legs.map(({ id }) => g.service(g.routes[id], m, g.byId.get(id).fare));
      const times = cost.map((stat) =>
        train.pattern === 1 ? Math.max(3, Math.floor(stat.duration * 0.85)) : stat.duration,
      );
      const interval =
        times.reduce((n, v) => n + v, 0) + (train.pattern === 2 ? 8 : train.pattern === 3 ? 32 : 0);
      for (let i = 0; i < legs.length; i++) {
        const { id, reverse } = legs[i],
          r = g.routes[id];
        const from = reverse ? r.b : r.a,
          to = reverse ? r.a : r.b;
        // Only services of the same type, in the same direction, reduce
        // the wait and crowding here. Through services can contribute.
        const key = id * 2 + Number(reverse);
        if (!flow.has(key)) flow.set(key, { from, to, id, reverse, hz: 0, room: 0, time: 0, tickets: 0 });
        const arc = flow.get(key);
        arc.hz += 1 / interval;
        arc.room += m.capacity / interval;
        arc.time += times[i] / interval;
        arc.tickets += cost[i].unit / interval;
      }
    }
  for (const { from, to, id, reverse, hz, room, time, tickets } of flow.values()) {
    const r = g.routes[id];
    const demand = freight ? r.goods : r.riders;
    const crowd = Math.min(15, demand / (240 * room));
    const duration = time / hz,
      interval = 1 / hz;
    const weight = duration + interval * 0.28 + tickets / hz / 4000 + crowd;
    graph.get(from).push({ from, to, id, reverse, duration, weight, interval });
  }
  const table = new Map();
  // All-pairs shortest paths at station scale. Positive edge weights guarantee
  // that every first hop moves closer to the destination in the current table.
  for (const [start] of graph) {
    const best = new Map([[start, { cost: 0, legs: [] }]]);
    const todo = new Set(graph.keys());
    while (todo.size) {
      let current,
        low = Infinity;
      for (const name of todo) {
        const value = best.get(name);
        if (value && value.cost < low) {
          current = name;
          low = value.cost;
        }
      }
      if (!current) break;
      todo.delete(current);
      for (const leg of graph.get(current)) {
        const cost = low + leg.weight + (current === start ? 0 : 3);
        if (cost < (best.get(leg.to)?.cost ?? Infinity)) {
          best.set(leg.to, { cost, legs: [...best.get(current).legs, leg] });
        }
      }
    }
    best.delete(start);
    table.set(start, best);
  }
  return table;
}
export const waiting = (town, freight = false) =>
  Object.values(freight ? town.depot : town.wait).reduce((a, b) => a + b, 0);

export function addDemand(g) {
  for (const freight of [false, true])
    for (const [from, choices] of freight ? g.shipments : g.trips) {
      const town = g.s.towns[from],
        pool = freight ? town.depot : town.wait;
      const targets = [...choices].filter(([, route]) => route.legs.length >= 2);
      for (const [dest, route] of targets) {
        const target = g.s.towns[dest];
        const value =
          (24 + g.hubs.get(dest) * 6 + target.growth / 2000 + town.flow / 900) /
          (1 + route.cost / 50) /
          Math.sqrt(targets.length);
        const cap = 200 + town.platforms * 300;
        // Queue limits only turn away new business. Never erase transfers.
        const prior = pool[dest] || 0;
        const requested = Math.ceil(value * (freight ? 0.38 : 1)),
          admitted = Math.min(requested, Math.max(0, cap - prior));
        pool[dest] = prior + admitted;
        if (!freight) g.s.lost += requested - admitted;
      }
    }
}
export function boardConnections(g, t, from, seats) {
  const freight = g.models[t.model].freight;
  const pool = g.s.towns[from][freight ? 'depot' : 'wait'],
    paths = (freight ? g.shipments : g.trips).get(from);
  for (const dest of Object.keys(pool)) {
    const leg = paths?.get(dest)?.legs[0];
    if (!leg || leg.id !== t.edge || leg.reverse !== t.reverse) continue;
    const units = Math.min(seats, pool[dest]);
    if (!units) continue;
    t.through[dest] = (t.through[dest] || 0) + units;
    pool[dest] -= units;
    if (!pool[dest]) delete pool[dest];
    seats -= units;
    t.load += units;
    if (!seats) break;
  }
}
export function unload(g, t, to, next = null, staying = {}) {
  let final = t.load;
  for (const [dest, units] of Object.entries(t.through)) {
    if (dest === to) continue;
    const town = g.s.towns[to];
    const freight = g.models[t.model].freight,
      pool = freight ? town.depot : town.wait;
    final -= units;
    if (next) {
      const hop = (freight ? g.shipments : g.trips).get(to)?.get(dest)?.legs[0];
      if (hop?.id === next.id && hop.reverse === next.reverse) {
        staying[dest] = units;
        continue;
      }
    }
    pool[dest] = (pool[dest] || 0) + units;
    if (freight) g.s.transshipments += units;
    else {
      town.changes += units;
      g.s.transfers += units;
    }
  }
  return final;
}
