import { serves } from './through.js';
import { freightStock } from './steel.js';

// Capacity is observed at the loading platform. The rolling window follows
// the physical track even when a service's home station is on another line.
const BUCKET = 10; // two in-game hours
const WINDOWS = 12;
const PEOPLE = 1,
  GOODS = 7,
  HELD = 13,
  BLOCK = 14,
  PLATFORM = 15,
  INCOME = 16,
  COST = 17,
  FIELDS = 18;
// One sparse event row per simulation tick keeps the 24-hour total
// accurate between chart columns and immediately after a manual delivery.
const now = (g) => g.s.clock;
function current(g, l) {
  const stamp = now(g),
    history = (l.usage ??= []);
  if (history.at(-1)?.[0] !== stamp) {
    history.push([stamp, ...Array(FIELDS - 1).fill(0)]);
    while (history[0][0] < stamp - WINDOWS * BUCKET) history.shift();
  }
  return history.at(-1);
}
export function validUsage(history, clock) {
  return (
    history === undefined ||
    (Array.isArray(history) &&
      history.length <= WINDOWS * BUCKET + 1 &&
      history.every(
        (row, i) =>
          Array.isArray(row) &&
          row.length === FIELDS &&
          row.every((v) => Number.isFinite(v) && v >= 0) &&
          Number.isSafeInteger(row[0]) &&
          row[0] <= clock &&
          (!i || row[0] > history[i - 1][0]) &&
          row[PEOPLE] <= row[PEOPLE + 1] &&
          row[GOODS] <= row[GOODS + 1],
      ))
  );
}
export function departure(g, l, freight, load, capacity, stillWaiting) {
  const b = current(g, l),
    i = freight ? GOODS : PEOPLE;
  b[i] += load;
  b[i + 1] += capacity;
  b[i + 2]++;
  // Count full departures with a queue. Summing the entire waiting crowd
  // at every departure would count the same traveller many times.
  if (load === capacity && stillWaiting >= 1) b[i + 3]++;
}
export function arrived(g, l, freight, t) {
  const b = current(g, l);
  b[(freight ? GOODS : PEOPLE) + 4] += t.load;
  b[INCOME] += t.pay;
  b[COST] += t.cost;
}
export function turnedAway(g, l, freight, amount) {
  if (amount > 0) current(g, l)[(freight ? GOODS : PEOPLE) + 5] += amount;
}
export function held(g, l, block, platform) {
  const b = current(g, l);
  b[HELD]++;
  if (block) b[BLOCK]++;
  if (platform) b[PLATFORM]++;
}

export const levels = [
  { label: 'Open seats', color: '#37c9ac', ink: '#006655' },
  { label: 'Steady', color: '#57bbf9', ink: '#126297' },
  { label: 'Busy', color: '#ffb748', ink: '#995100' },
  { label: 'Overloaded', color: '#ff6963', ink: '#b83638' },
];
function total(g, line) {
  const bins = Array(WINDOWS).fill(null);
  const sum = Array(FIELDS).fill(0);
  for (const b of line.usage || []) {
    const n = WINDOWS - 1 - Math.floor(Math.max(0, now(g) - b[0] - 1) / BUCKET);
    if (n < 0) continue;
    const column = (bins[n] ??= Array(FIELDS).fill(0));
    for (let j = 1; j < FIELDS; j++) {
      sum[j] += b[j];
      column[j] += b[j];
    }
  }
  return { bins, sum };
}
function calls(g, l, freight) {
  let count = 0;
  for (const home of g.lines)
    for (const train of home.fleet) {
      if (g.models[train.model].freight !== freight) continue;
      if (serves(train, home, l.id)) count++;
    }
  return count;
}
export function connectionsWaiting(g, l, reverse, freight) {
  const r = g.routes[l.id],
    from = reverse ? r.b : r.a;
  const pool = g.s.towns[from][freight ? 'depot' : 'wait'];
  let units = freight ? freightStock(g, from, l.id) : 0;
  const paths = (freight ? g.shipments : g.trips).get(from);
  for (const name of Object.keys(pool)) {
    const next = paths?.get(name)?.legs[0];
    if (next?.id === l.id && next.reverse === reverse) units += pool[name];
  }
  return units;
}
export function usage(g, l) {
  const { bins, sum } = total(g, l);
  const parts = [false, true].map((freight) => {
    const i = freight ? GOODS : PEOPLE;
    const services = calls(g, l, freight);
    const waiting = [0, 1].map(
      (dir) => Math.floor(l.queue[dir][+freight]) + connectionsWaiting(g, l, !!dir, freight),
    );
    const load = sum[i],
      capacity = sum[i + 1],
      trips = sum[i + 2],
      left = sum[i + 3],
      delivered = sum[i + 4],
      lost = Math.floor(sum[i + 5]);
    const fill = capacity ? load / capacity : 0;
    const crowd = trips ? Math.max(...waiting) / (capacity / trips) : 0;
    const severity = !services
      ? -1
      : left >= 2 || (lost > 0 && crowd > 0.8)
        ? 3
        : left || fill >= 0.85 || crowd >= 1
          ? 2
          : fill >= 0.5 || crowd >= 0.5
            ? 1
            : 0;
    return {
      freight,
      services,
      waiting,
      load,
      capacity,
      trips,
      left,
      delivered,
      lost,
      fill,
      severity,
      trend: bins.map((b) => (b ? [b[i], b[i + 1], b[i + 4]] : [0, 0, 0])),
    };
  });
  const focus = parts[1].severity > parts[0].severity ? 1 : 0;
  const delay = sum[HELD] * 12;
  const level = Math.max(0, parts[focus].severity, delay >= 144 ? 3 : delay >= 48 ? 2 : 0);
  return {
    parts,
    focus,
    level,
    delay,
    block: sum[BLOCK] * 12,
    platform: sum[PLATFORM] * 12,
    net: sum[INCOME] - sum[COST],
    label: !parts[focus].services
      ? 'Idle'
      : !parts[focus].capacity && level === 0
        ? 'Starting'
        : level === 0 && focus
          ? 'Spare capacity'
          : levels[level].label,
  };
}
export function bottleneck(g, l, data = usage(g, l), focus = data.focus) {
  const part = data.parts[focus],
    r = g.routes[l.id];
  const origin = part.waiting[1] > part.waiting[0] ? r.b : r.a;
  if (!part.services)
    return { kind: 'train', origin, label: focus ? 'Start freight service' : 'Start passenger service' };
  if (data.delay >= 36 && data.platform >= data.block) {
    const city = [r.a, r.b]
      .sort((a, b) => g.s.towns[b].delay - g.s.towns[a].delay)
      .find((v) => g.s.towns[v].platforms < 4);
    if (city) return { kind: 'platform', origin: city, label: 'Expand ' + city };
  }
  if (data.block >= 36) {
    if (l.signals < 2)
      return { kind: 'blocks', origin, label: 'Add signal blocks to run trains closer together' };
    if (!g.has('control')) return { kind: 'signals', origin, label: 'Try network-wide digital signaling' };
    return { kind: 'spacing', origin, label: 'Spread out departures to keep trains moving' };
  }
  if (part.left || part.fill > 0.84 || part.severity >= 2)
    return { kind: 'train', origin, label: l.fleet.length < 8 ? 'Add a train' : 'Compare larger trains' };
  return { kind: 'free', origin, label: part.trips ? 'Room to grow' : 'Collecting trips' };
}
