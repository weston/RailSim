import { journeys } from './through.js';

// Quantities are tonnes. Each furnace takes twelve game hours for one heat.
// One yard can hold three batches per furnace on each side of the mill.
export const intake = 240,
  batch = 96,
  cycle = 60,
  energy = 800;
export const prices = [
  { cash: 42000, rail: 2 },
  { cash: 66000, rail: 3 },
];
export const pricePerTonne = (r) =>
  36 + Math.round(Math.min(38, r.km * 0.16)) + (r.market === 'Port' ? 18 : 0);
export const inputLimit = (w) => intake * 3 * w.level;
export const outputLimit = (w) => batch * 3 * w.level;
export const inTransit = (w) => w.lots * batch - w.sold - w.stock;
export const station = (r, from) => (r.a === from ? r.b : r.a);

// A single outbound leg must actually be served by freight, including
// one-way loops and visiting services. Never infer a return from an arrival.
export function freightCalls(g) {
  const sites = new Map();
  const at = (name) => {
    if (!sites.has(name)) sites.set(name, { name, inbound: new Map(), outbound: new Map() });
    return sites.get(name);
  };
  for (const name of Object.keys(g.s.works ?? {})) at(name);
  for (const l of g.lines)
    for (const t of l.fleet) {
      if (!g.models[t.model].freight) continue;
      const legs = journeys(t) ?? [
        { id: l.id, reverse: false },
        { id: l.id, reverse: true },
      ];
      for (const { id, reverse } of legs) {
        const r = g.routes[id],
          a = at(reverse ? r.b : r.a),
          b = at(reverse ? r.a : r.b);
        a.outbound.set(id, r);
        b.inbound.set(id, r);
      }
    }
  return sites;
}
export function quoteMill(g, name) {
  const w = g.s.works?.[name];
  const site = freightCalls(g).get(name);
  const price = prices[w?.level ?? 0];
  if (!site?.inbound.size || !price || !g.hubs.has(name)) return null;
  const { cash, rail } = g.creative ? { cash: 0, rail: 0 } : price;
  const market =
    [...site.outbound.values()].sort((a, b) => pricePerTonne(b) - pricePerTonne(a))[0]?.id ?? null;
  return {
    cash,
    rail,
    market,
    level: (w?.level ?? 0) + 1,
    ok: g.creative || (cash <= g.s.cash && rail <= g.s.rail),
  };
}
export function buildMill(g, name, plan = 'rail', market = null) {
  const q = quoteMill(g, name);
  if (!q?.ok || !['rail', 'parts'].includes(plan)) return false;
  if (market !== null && !freightCalls(g).get(name).outbound.has(market)) return false;
  if (plan === 'parts' && market === null && q.market === null) return false;
  if (!g.pay(q.cash, q.rail)) return false;
  const works = (g.s.works ??= {});
  if (works[name]) works[name].level = q.level;
  else
    works[name] = {
      level: 1,
      plan,
      market: market ?? q.market,
      built: g.s.clock,
      raw: 0,
      heat: 0,
      stock: 0,
      rails: 0,
      lots: 0,
      sold: 0,
      earned: 0,
      spent: 0,
    };
  return true;
}
export function setProduct(g, name, plan, market = null) {
  const w = g.s.works?.[name];
  if (!g.hubs.has(name) || !w || !['rail', 'parts'].includes(plan)) return false;
  const outlet = market ?? w.market;
  if ((plan === 'parts' || market !== null) && !freightCalls(g).get(name)?.outbound.has(outlet)) return false;
  w.plan = plan;
  w.market = outlet;
  return true;
}
export function idle(g, w) {
  // Reserve space until delivery, in case a schedule edit recalls a train.
  if (w.plan === 'parts' && w.stock + inTransit(w) + batch > outputLimit(w)) return 'storage';
  if (w.raw < intake) return 'supply';
  if (g.s.cash < energy && !g.creative) return 'cash';
  return '';
}

export function forge(g) {
  const { s } = g;
  if (!s.works) return;
  for (const [name, w] of Object.entries(s.works)) {
    if (idle(g, w)) continue;
    w.heat += w.level;
    if (w.heat < cycle) continue;
    w.heat -= cycle;
    w.raw -= intake;
    if (!g.creative) {
      s.cash -= energy;
      s.today.expenses += energy;
      w.spent += energy;
    }
    if (w.plan === 'rail') {
      s.rail++;
      if (++w.rails === 1) g.events.push(name + ' steelworks · First rail ready');
    } else {
      w.stock += batch;
      if (++w.lots === 1) g.events.push(name + ' steelworks · ' + batch + ' t of parts ready');
    }
  }
}

export function freightStock(g, from, id) {
  const w = g.s.works?.[from];
  return w?.market === id ? w.stock : 0;
}

// Finished steel is real load. Keep room for ordinary freight and live
// transfers. A change of market only applies to goods still on the ground.
export function loadParts(g, t, from, capacity) {
  const units = Math.min(freightStock(g, from, t.edge), capacity - t.load, Math.ceil(capacity * 0.5));
  if (!units) return;
  t.parts = units;
  t.load += units;
  g.s.works[from].stock -= units;
}

export function supply(g, t, r, to, final) {
  const made = t.parts ?? 0;
  if (made) {
    const origin = g.s.works[station(r, to)];
    origin.sold += made;
    origin.earned += made * pricePerTonne(r);
  }
  // Only ordinary, finally delivered freight can supply the works.
  // Parts arriving at a second works cannot be recycled into new parts.
  const w = g.s.works?.[to];
  if (w) w.raw = Math.min(inputLimit(w), w.raw + final - made);
}

export function validWorks(s, routes, used, reached, models) {
  const nat = (x) => Number.isSafeInteger(x) && x >= 0;
  const works = s.works === undefined ? {} : s.works;
  if (!works || typeof works !== 'object' || Array.isArray(works)) return false;
  const traveling = new Map();
  for (const home of s.lines)
    for (const t of home.fleet) {
      if (t.parts === undefined) continue;
      const m = models[t.model],
        from = routes[t.edge][t.reverse ? 'b' : 'a'];
      const through = Object.values(t.through).reduce((sum, x) => sum + x, 0);
      if (
        !m.freight ||
        t.waiting ||
        !nat(t.parts) ||
        !t.parts ||
        t.parts > Math.ceil(m.capacity * 0.5) ||
        t.parts + through > t.load ||
        !Object.hasOwn(works, from) ||
        t.pay < t.parts * pricePerTonne(routes[t.edge])
      )
        return false;
      traveling.set(from, (traveling.get(from) ?? 0) + t.parts);
    }
  for (const [name, w] of Object.entries(works)) {
    if (!reached.has(name) || !w || ![1, 2].includes(w.level) || !['rail', 'parts'].includes(w.plan))
      return false;
    if (![w.raw, w.stock, w.built, w.heat, w.lots, w.rails, w.sold, w.earned, w.spent].every(nat))
      return false;
    const r = routes[w.market];
    if (
      w.market === null
        ? w.plan !== 'rail'
        : !used.has(w.market) || !r?.goods || (r.a !== name && r.b !== name)
    )
      return false;
    if (
      w.built > s.clock ||
      w.heat >= cycle ||
      w.raw > inputLimit(w) ||
      w.stock + inTransit(w) > outputLimit(w)
    )
      return false;
    const heats = w.lots + w.rails;
    if (
      heats * cycle + w.heat > (s.clock - w.built) * w.level ||
      heats * intake + w.raw > s.towns[name].delivered
    )
      return false;
    if (
      w.lots * batch !== w.sold + w.stock + (traveling.get(name) ?? 0) ||
      w.spent > heats * energy ||
      w.spent % energy ||
      w.earned > w.sold * 92 ||
      w.earned < w.sold * 36
    )
      return false;
  }
  return true;
}
