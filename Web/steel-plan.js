import { Network, DAY } from './network.js';
import { buildMill, quoteMill, setProduct, freightCalls, inTransit, idle } from './steel.js';

// Prefer a departure when the furnaces are lit. If a mill is starved or
// blocked, still let the player inspect it from the next freight train.
// Committing this preview reuses scenic.travel's stale-timetable check.
export function yardTrip(g, name) {
  if (!g.hubs.has(name) || !g.s.works?.[name] || g.s.resume || !freightCalls(g).get(name)?.outbound.size)
    return null;
  const before = g.save(),
    sim = new Network(g.models);
  if (!sim.restore(before)) return null;
  const w = sim.s.works[name];
  let fallback = null;
  for (let wait = 0; wait <= DAY * 2; wait++) {
    const lit = !idle(sim, w);
    if (lit || !fallback) {
      for (const home of sim.lines) {
        for (const [slot, train] of home.fleet.entries()) {
          if (train.waiting || train.ticks || train.precise || !sim.models[train.model].freight) continue;
          const r = sim.routes[train.edge];
          if ((train.reverse ? r.b : r.a) !== name) continue;
          const plan = {
            before,
            after: sim.save(),
            events: [...sim.events],
            home: home.id,
            slot,
            name,
            lit,
            day: sim.day,
            clock: sim.s.clock,
            minutes: 12 * wait,
            model: train.model,
            destination: train.reverse ? r.a : r.b,
            cash: sim.s.cash - g.s.cash,
            rail: sim.s.rail - g.s.rail,
          };
          if (lit) return plan;
          fallback ??= plan;
        }
      }
    }
    sim.step();
  }
  return fallback;
}

// Compare output over two full days using the same trains, queues and track
// conflicts. Capital shows separately so a purchase never looks like a fare.
export function outlook(g, name, market, expand = false) {
  const current = g.s.works?.[name];
  const site = freightCalls(g).get(name);
  if (!site || (!current && !site.inbound.size)) return null;
  const data = g.save();
  const construction = !current || expand ? quoteMill(g, name) : null;
  function run(plan) {
    const sim = new Network(g.models);
    if (!sim.restore(data)) return null;
    if (construction) {
      sim.s.cash = Math.max(sim.s.cash, construction.cash);
      sim.s.rail = Math.max(sim.s.rail, construction.rail);
      if (!buildMill(sim, name, plan, market)) return null;
    }
    if (!setProduct(sim, name, plan, market)) return null;
    const w = sim.s.works[name];
    const before = sim.s.cash;
    for (let i = 0; i < DAY * 2; i++) sim.step();
    return {
      rails: w.rails - (current?.rails ?? 0),
      lots: w.lots - (current?.lots ?? 0),
      sold: w.sold - (current?.sold ?? 0),
      margin: w.earned - (current?.earned ?? 0) - w.spent + (current?.spent ?? 0),
      stock: w.stock,
      traveling: inTransit(w),
      raw: w.raw,
      cash: sim.s.cash - before,
    };
  }
  if ((!current || expand) && !construction) return null;
  const canShip = site.outbound.has(market);
  return { rail: run('rail'), parts: canShip ? run('parts') : null };
}
