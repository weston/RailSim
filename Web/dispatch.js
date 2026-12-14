// Dispatch and safety calculations live in railway coordinates. One company
// tick is twelve timetable minutes. The renderer samples the same lanes.
export const kinds = ['Single block', 'Section signals', 'Close spacing'];
export const directions = ['In turn', 'Riders first', 'Freight first'];
export const tracks = (l) => Math.max(1, Math.min(2, l.fleet.length));
export const limit = (l) => 2 << l.signals;
export const sections = (g, l) => (1 << l.signals) + Number(g.has('control'));
export const progress = (t) => (t.waiting ? 0 : (t.precise ?? t.ticks / t.duration));
export const along = (t, f = 0) =>
  t.waiting ? 0 : (t.precise ?? Math.min(1, (t.ticks + (t.restricted ? 0 : f)) / t.duration));

// Sample both views from one dispatch decision. Predict the next legal
// tick before interpolating, so a stopped train cannot briefly be passed
// between two updates. A manually driven train reports its exact position.
export function positions(g, fraction, edge = null, cab = null) {
  const moving = new Map(),
    lanes = new Map();
  for (const l of g.lines)
    for (const t of l.fleet) {
      if (edge !== null && t.edge !== edge) continue;
      if (t.waiting) {
        moving.set(t, 0);
        continue;
      }
      const key = t.edge * 2 + t.track;
      if (!lanes.has(key)) lanes.set(key, []);
      lanes.get(key).push(t);
    }
  for (const list of lanes.values()) {
    if (list.length > 1) list.sort((a, b) => progress(b) - progress(a));
    const gap = separation(g, g.byId.get(list[0].edge));
    let bound = 1,
      displayBound = 1;
    for (const t of list) {
      const proposed = (t.ticks + 1) / t.duration;
      const at = progress(t);
      const target = t !== cab && proposed <= bound + 1e-9 ? proposed : at;
      // Start a returned cab at its exact location, even mid-tick. Cap
      // followers against the displayed leader as well as the next signal.
      const start = t.handover ?? 0;
      const f = Math.max(0, fraction - start) / (1 - start);
      const shown = Math.max(at, Math.min(displayBound, at + f * (target - at)));
      moving.set(t, shown);
      displayBound = shown - gap;
      bound = target - gap;
    }
  }
  return moving;
}

export function upgrade(g, l) {
  if (l.signals === 2) return null;
  const r = g.routes[l.id],
    level = l.signals + 1;
  const rail = level + Math.ceil(r.km / 280);
  const cash = Math.round((24000 + r.km * 112) * (level === 1 ? 1 : 1.65));
  return { cash, rail, level, slots: 2 << level, ok: g.creative || (g.s.cash >= cash && g.s.rail >= rail) };
}

// Keep at least a train length plus a margin even on short custom routes.
// On long lines a following train starts only once the first block clears.
export function separation(g, l) {
  const r = g.routes[l.id];
  return Math.max(0.25 / r.km, Math.min(0.115, (0.33 + (r.limit + (r.fast ? 40 : 15)) / 152) / r.km));
}
export function occupied(g) {
  const slots = { edges: new Map(), platform: new Map() };
  for (const home of g.lines)
    for (const t of home.fleet) {
      if (t.waiting) continue;
      reserve(slots, t);
      if (!t.ticks) {
        const from = g.routes[t.edge][t.reverse ? 'b' : 'a'];
        slots.platform.set(from, (slots.platform.get(from) || 0) + 1);
      }
    }
  return slots;
}
export function reserve(slots, t) {
  let row = slots.edges.get(t.edge);
  if (!row) slots.edges.set(t.edge, (row = [[], []]));
  row[t.track].push(t);
}
// Alternate tracks can accept opposite movements at the same time.
// A single track is reversible only once the last train has cleared it.
export function path(g, l, t, slots) {
  const n = sections(g, l),
    count = tracks(l);
  const lanes = slots.edges.get(l.id);
  const index = count === 1 ? 0 : +t.reverse;
  const cars = lanes?.[index];
  if (!cars?.length) return index;
  if (cars.length >= n || cars.some((x) => x.reverse !== t.reverse || progress(x) < 1 / n)) return -1;
  return index;
}

export function nextWindow(t, now) {
  let tick = Math.max(now, t.ready);
  if (t.pattern === 2) tick += (6 + (t.phase || 0) - (tick % 6)) % 6;
  if (t.pattern === 3) {
    const p = tick % 120;
    if (p < 30) tick += 30 - p;
    else if (p >= 46 && p < 78) tick += 78 - p;
    else if (p >= 99) tick += 150 - p;
  }
  return tick;
}
// Prefer the requested traffic type for at most three ticks. Older trains
// eventually take priority at a hub even against a continuous commuter rush.
export function priority(g, t) {
  const rule = g.byId.get(t.edge).priority;
  const preferred = rule && rule === 1 + Number(g.models[t.model].freight);
  return t.ready - (preferred ? 3 : 0);
}
export function ahead(g, t, fraction = 0) {
  if (t.waiting) return null;
  let next = null,
    at = Infinity;
  const start = progress(t);
  for (const home of g.lines)
    for (const other of home.fleet) {
      if (
        t === other ||
        other.waiting ||
        other.edge !== t.edge ||
        other.track !== t.track ||
        other.reverse !== t.reverse
      )
        continue;
      const s = along(other, fraction);
      if (progress(other) > start && s < at) {
        at = s;
        next = other;
      }
    }
  if (!next) return null;
  const l = g.byId.get(t.edge);
  return { train: next, limit: Math.max(start, at - separation(g, l)) * g.routes[t.edge].km * 1000 };
}

// Backups through v2 counted occupants but did not store the physical
// track. Reconstruct only those assignments. If a legacy passing block
// has overlapping traffic, the booked journey takes priority. Other
// passengers and goods return to the original queue with no new sale.
export function validateLanes(state, routes, models, legacy) {
  const booked =
    state.resume && state.lines.find((l) => l.id === state.resume.home)?.fleet[state.resume.slot];
  const g = {
    routes,
    has: (key) => state.projects.includes(key),
    limit: (r) => r.limit + (state.projects.includes('rapid') ? (r.fast ? 40 : 15) : 0),
  };
  const built = new Map(state.lines.map((l) => [l.id, l]));
  const traffic = new Map();
  const active = state.lines.flatMap((l) => l.fleet).filter((t) => !t.waiting);
  if (booked && legacy) active.sort((a, b) => Number(b === booked) - Number(a === booked));
  for (const t of active) {
    const l = built.get(t.edge),
      count = tracks(l),
      n = sections(g, l);
    const gap = separation(g, l);
    if (!traffic.has(t.edge)) traffic.set(t.edge, [[], []]);
    const lanes = traffic.get(t.edge);
    const valid = (i) =>
      i >= 0 &&
      i < count &&
      Number.isInteger(i) &&
      lanes[i].length < n &&
      lanes[i].every(
        (peer) => peer.reverse === t.reverse && Math.abs(progress(peer) - progress(t)) >= gap - 1e-8,
      );
    if (legacy) {
      t.track = count === 1 ? 0 : +t.reverse;
      if (!valid(t.track)) t.track = 1 - t.track;
      if (!valid(t.track)) {
        const local = t.load - Object.values(t.through).reduce((a, b) => a + b, 0);
        const goods = models[t.model].freight;
        l.queue[+t.reverse][+goods] += local;
        const start = routes[t.edge][t.reverse ? 'b' : 'a'];
        const q = state.towns[start][goods ? 'depot' : 'wait'];
        for (const [to, units] of Object.entries(t.through)) q[to] = (q[to] || 0) + units;
        delete t.precise;
        delete t.speed;
        Object.assign(t, {
          track: 0,
          ticks: 0,
          ready: state.clock,
          pay: 0,
          cost: 0,
          through: {},
          load: 0,
          waiting: true,
        });
        continue;
      }
    }
    if (!valid(t.track)) return false;
    lanes[t.track].push(t);
  }
  return true;
}
export function canBoard(g, t) {
  if (t.waiting) return false;
  const gap = separation(g, g.byId.get(t.edge));
  return !g.lines.some((l) =>
    l.fleet.some(
      (other) =>
        t !== other &&
        other.edge === t.edge &&
        !other.waiting &&
        t.track === other.track &&
        progress(other) < Math.max(gap, progress(t)),
    ),
  );
}
