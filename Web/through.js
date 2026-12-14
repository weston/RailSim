// A linear service uses one train. Every consecutive stretch is a
// surveyed route id, so the timetable, track occupation and fares stay shared.
export function outAndBack(ids, reverse, routes) {
  if (!Array.isArray(ids) || ids.length < 1 || ids.length > routes.length || typeof reverse !== 'boolean')
    return null;
  let stop = routes[ids[0]]?.[reverse ? 'b' : 'a'];
  if (!stop) return null;
  const seen = new Set([stop]),
    legs = [];
  for (const id of ids) {
    const r = routes[id];
    if (!Number.isInteger(id) || !r || (r.a !== stop && r.b !== stop)) return null;
    const to = stop === r.a ? r.b : r.a;
    if (seen.has(to)) return null;
    legs.push({ id, from: stop, to, reverse: stop === r.b });
    seen.add(to);
    stop = to;
  }
  return [
    ...legs,
    ...legs
      .slice()
      .reverse()
      .map((v) => ({ id: v.id, from: v.to, to: v.from, reverse: !v.reverse })),
  ];
}

export function journeys(t) {
  return t.stops || t.loop;
}
export function nextStop(t) {
  const plan = journeys(t);
  if (!plan) return null;
  const here = plan.findIndex((v) => v.id === t.edge && v.reverse === t.reverse);
  return here < 0 ? null : plan[(here + 1) % plan.length];
}

export const outward = (t, home, routes) =>
  t.stops ? t.stops.slice(0, t.stops.length / 2) : [outAndBack([home.id], false, routes)[0]];

export function serves(t, home, id) {
  return journeys(t)?.some((leg) => leg.id === id) ?? home.id === id;
}

export function visitors(g, edge) {
  const trains = [];
  for (const home of g.lines) {
    if (home === edge) continue;
    home.fleet.forEach((train, slot) => {
      if (serves(train, home, edge.id)) trains.push({ home, train, slot });
    });
  }
  return trains;
}

// Direct options for the recommended path, including a loop that passes
// through its home stop during the trip. A reversing train must match the
// direction on every edge, not just visit all the requested stations.
export function directService(g, path, freight = false) {
  if (!path?.legs.length) return null;
  for (const home of g.lines) {
    for (const [slot, t] of home.fleet.entries()) {
      if (g.models[t.model].freight !== freight || t.change) continue;
      const service = journeys(t) || outAndBack([home.id], false, g.routes);
      const start = service.findIndex((v) => v.id === path.legs[0].id && v.reverse === path.legs[0].reverse);
      if (
        start >= 0 &&
        path.legs.every(({ id, reverse }, i) => {
          const leg = service[(i + start) % service.length];
          return leg.id === id && leg.reverse === reverse;
        })
      )
        return { home, t, slot };
    }
  }
  return null;
}

// The Tokyo–Osaka bypass already passes Nagoya and Kyoto. Do not offer
// a connection that doubles back along the same stretch as a new stop.
function doublesBack(path, routes) {
  const stops = new Map();
  for (const { id } of path) {
    const r = routes[id];
    stops.set(r.path[0].join(','), r.a);
    stops.set(r.path.at(-1).join(','), r.b);
  }
  for (const { id } of path) {
    const r = routes[id];
    if (r.plan) continue;
    if (r.path.slice(1, -1).some((p) => stops.has(p.join(',')))) return true;
  }
  return false;
}

// The whole extension is one purchase. A failed quote leaves inventory,
// bookings, civil works and the original service entirely unchanged.
export function quotePath(g, home, t, ids, reverse) {
  if (
    !home ||
    g.byId.get(home.id) !== home ||
    !home.fleet.includes(t) ||
    t.next !== null ||
    t.loop ||
    t.change !== undefined
  )
    return null;
  const legs = outAndBack(ids, reverse, g.routes);
  if (!legs || !ids.includes(home.id)) return null;
  const path = legs.slice(0, ids.length);
  if (doublesBack(path, g.routes)) return null;
  const m = g.models[t.model],
    works = [];
  let cash = 0,
    rail = 0,
    km = 0;
  // Build outwards from the home corridor on both sides. The save loader
  // verifies that each new piece was connected when it opened.
  const at = ids.indexOf(home.id);
  for (const id of [...ids.slice(0, at).reverse(), ...ids.slice(at + 1)]) {
    const r = g.routes[id],
      line = g.byId.get(id);
    if (g.compatible(r, m)) return null;
    const extension = m.length > r.platform && !line?.extended;
    if (!line || extension) {
      const cost = (line ? 0 : r.price) + (extension ? 25000 : 0),
        units = (line ? 0 : r.rail) + Number(extension);
      works.push({ id, build: !line, extension, cash: cost, rail: units });
      cash += cost;
      rail += units;
    }
  }
  for (const id of ids) km += g.routes[id].km;
  const before = outward(t, home, g.routes);
  const changed = path.length !== before.length || path.some((leg) => !before.some((v) => v.id === leg.id));
  return {
    ids,
    reverse,
    path,
    legs,
    km,
    works,
    cash,
    rail,
    changed,
    ok: changed && (g.creative || (cash <= g.s.cash && rail <= g.s.rail)),
  };
}

export function servicePlans(g, home, t, path) {
  const start = path[0].from,
    end = path.at(-1).to;
  const ids = path.map((v) => v.id);
  const offers = [];
  for (const r of g.routes) {
    if (ids.includes(r.id)) continue;
    for (const from of [end, start]) {
      if (r.a !== from && r.b !== from) continue;
      const first = from === start,
        to = r.a === from ? r.b : r.a;
      const q = quotePath(
        g,
        home,
        t,
        first ? [r.id, ...ids] : [...ids, r.id],
        first ? r.b === to : path[0].reverse,
      );
      if (q) offers.push({ id: r.id, first, from, to, q });
    }
  }
  return offers.sort((a, b) => Number(b.q.ok) - Number(a.q.ok) || a.q.cash - b.q.cash || a.id - b.id);
}

// A train never moves to another line during an edit. A shortened working
// takes effect at the first shared leg. Existing orders stay on board.
export function assignStops(g, t, legs) {
  if (!legs.some((v) => v.id === t.edge)) {
    t.change = legs;
    return;
  }
  if (legs.length === 2) delete t.stops;
  else t.stops = legs;
  delete t.change;
  g.table = null;
}

export function validLinear(legs, home, lines, routes, m, compatible) {
  if (!Array.isArray(legs) || !legs.length || legs.length % 2 || legs.length > routes.length * 2)
    return false;
  const ids = legs.slice(0, legs.length / 2).map((leg) => leg.id);
  const actual = outAndBack(ids, legs[0].reverse, routes);
  if (!actual || !ids.includes(home.id) || JSON.stringify(actual) !== JSON.stringify(legs)) return false;
  if (doublesBack(actual.slice(0, ids.length), routes)) return false;
  for (const id of ids) {
    const line = lines.find((l) => l.id === id),
      r = routes[id];
    if (!line || compatible(r, m) || (!line.extended && r.platform < m.length)) return false;
  }
  return true;
}
