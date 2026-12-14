// National campaign. Fixed steps, integer money in thousands of yen, no DOM
// or wall clock. A manifest is reserved on departure and paid on arrival.
import {
  departure,
  arrived,
  turnedAway,
  held as logHold,
  validUsage,
  connectionsWaiting,
} from './capacity.js';
import { circuits, itinerary } from './patterns.js';
import { assignStops, journeys, nextStop, quotePath, validLinear } from './through.js';
import { survey } from './survey.js';
import { timetable, addDemand, boardConnections, unload } from './traffic.js';
import {
  measures,
  industrialLevel,
  town,
  strategy,
  projects,
  contracts,
  dayEnd,
  settleContract,
} from './strategy.js';
import { routes as stock, cities as hubs, destinations, firstJunction, winterLine } from './routes.js';
import * as dispatch from './dispatch.js';
import { atPlace, validPostcards } from './landmarks.js';
import { validStops, validAttempt } from './stopping.js';
import { kindsTested, validTrials } from './trials.js';
import { loadParts, pricePerTonne, supply, forge, validWorks, freightStock } from './steel.js';

export const DAY = 120;
export const rates = [0, 1, 4, 12];
export const fares = ['Value', 'Standard', 'Premium'];
const seasons = [
  ['City', 'Commuter week'],
  ['Scenic', 'Sightseeing week'],
  ['Port', 'Export week'],
  ['Express', 'Holiday week'],
  ['Airport', 'Travel week'],
];
const shipmentGoal = [
  'Ship 500 t of parts',
  (g) => Object.values(g.s.works ?? {}).reduce((sum, w) => sum + w.sold, 0),
  500,
  28000,
  2,
];
const winterGoal = [
  'Carry 1,000 on the winter line',
  (g) => g.byId.get(winterLine)?.riders ?? 0,
  1000,
  26000,
  2,
];
const goals = [
  ['Open a second line', (g) => g.count, 2, 26000, 2],
  ['Deliver 800 tonnes', (g) => g.s.tonnes, 800, 45000, 3],
  ['Carry 20,000 riders', (g) => g.s.riders, 20000, 42000, 2],
  ['Run two trains on one line', (g) => +g.lines.some((l) => l.fleet.length > 1), 1, 30000, 3],
  [
    'Add another high-speed line',
    (g) => +g.lines.some((l) => l.id !== 0 && g.routes[l.id].fast),
    1,
    57000,
    4,
  ],
  ['Run a circular service', (g) => +g.lines.some((l) => l.fleet.some((t) => t.loop)), 1, 74000, 5],
  ['Reach 10 cities', (g) => g.hubs.size, 10, 95000, 6],
  ...destinations.map((city) => ['Reach ' + city, (g) => +g.linked.has(city), 1, 125000, 8]),
  shipmentGoal,
  ['Test three train families', kindsTested, 3, 22000, 3],
  winterGoal,
];
export const supplyCost = 48000;
export const supplyTonnes = 1800;
const blank = () => ({ income: 0, expenses: 0, riders: 0, tonnes: 0 });
const line = (r) => ({
  id: r.id,
  fleet: [],
  signals: 0,
  priority: 0,
  fare: 1,
  queue: [
    [r.riders * 0.04, r.goods * 0.04],
    [r.riders * 0.04, r.goods * 0.04],
  ],
  profit: 0,
  riders: 0,
  tonnes: 0,
  extended: false,
  delayed: 0,
});
const train = (model, edge) => ({
  model,
  edge,
  through: {},
  pattern: 0,
  phase: 0,
  track: 0,
  restricted: false,
  waiting: false,
  wear: 0,
  ready: 0,
  loop: null,
  next: null,
  load: 0,
  reverse: false,
  ticks: 0,
  duration: 0,
  pay: 0,
  cost: 0,
});

export class Network {
  constructor(models) {
    this.models = models;
    this.routes = [...stock];
    this.cities = { ...hubs };
    this.events = [];
    this.s = {
      version: 4,
      ...strategy(),
      clock: 0,
      rate: 1,
      cash: 164000,
      rail: 8,
      lines: [line(stock[0])],
      towns: Object.fromEntries(Object.keys(hubs).map((name) => [name, town()])),
      today: blank(),
      yesterday: blank(),
      riders: 0,
      tonnes: 0,
      awards: [],
      won: 0,
      capital: 0,
    };
    this.reindex();
    this.add(
      this.lines[0],
      models.findIndex((m) => m.code === 'N700S'),
    );
  }
  record(key, value, t) {
    const prior = this.s.records[key];
    if (!value || value <= (prior?.value ?? 0)) return;
    this.s.records[key] = {
      value,
      model: t.model,
      route: t.edge,
      day: this.day,
      previous: prior?.value ?? 0,
    };
  }
  get services() {
    return (this.table ??= { people: timetable(this), goods: timetable(this, true) });
  }
  get trips() {
    return this.services.people;
  }
  get shipments() {
    return this.services.goods;
  }
  get creative() {
    return this.s.mode === 2;
  }
  has(id) {
    return this.s.projects.includes(id);
  }
  pay(cash, rail = 0) {
    if (this.creative) return true;
    if (this.s.cash < cash || this.s.rail < rail) return false;
    this.s.cash -= cash;
    this.s.capital += cash;
    this.s.rail -= rail;
    return true;
  }
  project(index) {
    const p = projects[index];
    if (
      !Number.isInteger(index) ||
      !p ||
      this.has(p.id) ||
      (!this.creative && this.count < p.lines) ||
      !this.pay(p.price, p.rail)
    )
      return false;
    this.s.projects.push(p.id);
    this.table = null;
    return true;
  }
  sign(index) {
    const c = contracts[index];
    if (!Number.isInteger(index) || !c || this.s.contract || !this.pay(c.fee)) return false;
    this.s.contract = { id: index, base: this.s[c.field], due: this.s.clock + c.days * DAY };
    return true;
  }
  loan() {
    if (this.creative || this.s.debt) return false;
    this.s.debt = 120000;
    this.s.cash += 120000;
    return true;
  }
  repay() {
    if (!this.s.debt || this.s.cash < this.s.debt) return false;
    this.s.cash -= this.s.debt;
    this.s.debt = 0;
    return true;
  }
  platform(name) {
    const v = this.s.towns[name];
    if (!this.hubs.has(name) || v.platforms >= 4 || !this.pay(v.platforms * 32000, 2)) return false;
    v.platforms++;
    v.growth += 800;
    return true;
  }
  propose(plan) {
    if (!plan || this.s.custom.length >= 32 || !this.hubs.has(plan.a)) return null;
    const r = survey(this.cities, this.routes.length, plan, firstJunction + this.s.custom.length);
    if (
      !r ||
      this.routes.some(
        (v) => v.fast === r.fast && ((v.a === r.a && v.b === r.b) || (v.a === r.b && v.b === r.a)),
      )
    )
      return null;
    return r;
  }
  construct(plan, model) {
    const r = this.propose(plan);
    if (!r || !Number.isInteger(model) || !this.models[model] || !this.quote(r, model).ok) return false;
    this.routes.push(r);
    this.s.custom.push(r.plan);
    if (!this.cities[r.b]) {
      this.cities[r.b] = r.path.at(-1);
      this.s.towns[r.b] = town();
    }
    return this.order(r.id, model);
  }
  setPattern(t, pattern) {
    if (
      !Number.isInteger(pattern) ||
      pattern < 0 ||
      pattern > 3 ||
      !this.lines.some((l) => l.fleet.includes(t))
    )
      return false;
    t.pattern = pattern;
    this.table = null;
    return true;
  }
  setPhase(t, phase) {
    if (!Number.isInteger(phase) || phase < 0 || phase > 5 || !this.setPattern(t, 2)) return false;
    t.phase = phase;
    return true;
  }
  setFleetPattern(l, plan) {
    if (!l || this.byId.get(l.id) !== l || !['auto', 'express', 'space'].includes(plan)) return false;
    if (plan === 'space') {
      // Distribute departures by the end of the line each train will
      // leave next. The first slot is the earliest arrival at that end.
      for (const end of [false, true]) {
        const group = l.fleet
          .filter((t) => (t.waiting ? t.reverse : !t.reverse) === end)
          .sort((a, b) => a.ready - b.ready);
        group.forEach((t, i) => {
          const first = Math.max(this.s.clock, group[0].ready);
          this.setPhase(t, (first + Math.floor((i * 6) / group.length)) % 6);
        });
      }
    } else for (const t of l.fleet) this.setPattern(t, plan === 'express' ? 1 : 0);
    return true;
  }
  signal(l) {
    if (!l || this.byId.get(l.id) !== l) return false;
    const next = dispatch.upgrade(this, l);
    if (!next?.ok || !this.pay(next.cash, next.rail)) return false;
    l.signals = next.level;
    this.table = null;
    return true;
  }
  prioritize(l, value) {
    if (!l || this.byId.get(l.id) !== l || ![0, 1, 2].includes(value)) return false;
    l.priority = value;
    return true;
  }
  get lines() {
    return this.s.lines;
  }
  get day() {
    return Math.floor(this.s.clock / DAY) + 1;
  }
  get season() {
    return seasons[Math.floor((this.day - 1) / 7) % seasons.length];
  }
  get count() {
    return this.lines.length;
  }
  get targets() {
    return [
      ...destinations.map((city) => [city, +this.linked.has(city), 1]),
      ['Passengers', this.s.riders, 100000],
      ['Freight (t)', this.s.tonnes, 5000],
    ];
  }
  get rewards() {
    return goals.map(([title, get, max, cash, rail], i) => ({
      title,
      value: get(this),
      max,
      cash,
      rail,
      done: this.s.awards.includes(i),
    }));
  }
  get steelOrder() {
    return this.rewards[goals.indexOf(shipmentGoal)];
  }
  get winterOrder() {
    return this.rewards[goals.indexOf(winterGoal)];
  }
  reindex() {
    this.byId = new Map();
    this.table = null;
    this.hubs = new Map();
    const adjacency = new Map();
    for (const l of this.lines) {
      this.byId.set(l.id, l);
      const r = this.routes[l.id];
      for (const city of [r.a, r.b]) this.hubs.set(city, (this.hubs.get(city) || 0) + 1);
      for (const [from, to] of [
        [r.a, r.b],
        [r.b, r.a],
      ]) {
        if (!adjacency.has(from)) adjacency.set(from, []);
        adjacency.get(from).push(to);
      }
    }
    // The regional franchise can grow before the islands are joined.
    // National stars still require one continuous railway from Tokyo.
    this.linked = new Set(['Tokyo']);
    for (const city of this.linked) for (const next of adjacency.get(city) ?? []) this.linked.add(next);
  }
  connected(r) {
    // A single regional franchise is for sale in eastern Hokkaido.
    // Its riders can transfer to the mainland only once the rails meet.
    return r.id === winterLine || this.hubs.has(r.a) || this.hubs.has(r.b);
  }
  // Daily demand for a specific origin and destination. New interchanges
  // attract residents, and recent arrivals create onward travel at the hub.
  demand(r, fare = 1, reverse = false) {
    const from = reverse ? r.b : r.a,
      to = reverse ? r.a : r.b;
    const a = this.s.towns[from] || town(),
      b = this.s.towns[to] || town();
    const local = this.byId.has(r.id) ? 1 : 0;
    const links = (name) => (this.hubs.get(name) || 0) - local;
    const market = this.season[0] === r.market ? 1.4 : 1;
    const growth = (a.growth + b.growth) / 120000;
    const interchange = 1 + 0.07 * links(from) + 0.12 * links(to);
    const flow = Math.min(0.6, a.flow / 12000);
    const bias = ((r.id % 4) + 1) * 0.032 * (reverse ? 1 : -1);
    const riders = r.riders * (0.5 + bias) * market * (interchange + growth + flow);
    const goods =
      r.goods *
      (1 + 0.12 * industrialLevel(a)) *
      (this.has('cargo') ? 1.3 : 1) *
      (0.5 - bias) *
      market *
      (interchange + growth);
    return [Math.round(riders * [1.38, 1, 0.6][fare]), Math.round(goods)];
  }
  options(l, t, planned = false) {
    const m = this.models[t.model];
    return circuits(
      this.routes[l.id],
      (r) =>
        !this.compatible(r, m) &&
        (planned || (this.byId.has(r.id) && (this.byId.get(r.id).extended || m.length <= r.platform))),
      this.routes,
    );
  }
  routeTrain(home, t, ids, reverse = false) {
    const q = quotePath(this, home, t, ids, reverse);
    if (!q?.ok || !this.pay(q.cash, q.rail)) return false;
    for (const work of q.works) {
      const l = work.build ? this.openTrack(this.routes[work.id]) : this.byId.get(work.id);
      if (work.build) l.trackOnly = true;
      if (work.extension) l.extended = true;
    }
    assignStops(this, t, q.legs);
    this.checkGoals();
    return true;
  }
  // Switching between loops and shuttles cancels a partial leg without paying for it.
  // Everyone aboard re-enters the correct directional queue first.
  schedule(l, t, ids, reverse = false) {
    if (this.byId.get(l.id) !== l || !l.fleet.includes(t) || t.next !== null) return false;
    if (t.stops) return ids === null && this.routeTrain(l, t, [l.id]);
    const loop = ids === null ? null : itinerary(ids, reverse, this.routes);
    if (
      ids !== null &&
      (!loop || ids[0] !== l.id || !this.options(l, t).some((v) => v.join() === ids.join()))
    )
      return false;
    const prior = this.routes[t.edge],
      source = t.reverse ? prior.b : prior.a;
    const wait = this.s.towns[source][this.models[t.model].freight ? 'depot' : 'wait'];
    // A cancelled steel shipment returns to its original yard. Returning it
    // to the ordinary queue would create raw freight and lose the sale.
    if (t.parts) this.s.works[source].stock += t.parts;
    let local = t.load - (t.parts ?? 0);
    for (const [dest, n] of Object.entries(t.through)) {
      wait[dest] = (wait[dest] || 0) + n;
      local -= n;
    }
    this.byId.get(t.edge).queue[+t.reverse][+this.models[t.model].freight] += local;
    this.table = null;
    t.loop = loop;
    t.reverse = loop?.[0].reverse ?? false;
    t.edge = l.id;
    t.ready = this.s.clock;
    this.release(t);
    this.dispatch(t);
    this.checkGoals();
    return true;
  }
  compatible(r, m) {
    if (r.fast !== (m.family === 0)) return r.fast ? 'Choose a Shinkansen' : 'Needs high-speed track';
    if (m.freight && !r.goods) return 'No freight demand';
    if (r.id === winterLine && m.family !== 1 && !['KiHa40', 'Stars', '87', 'E001'].includes(m.code))
      return 'Choose steam or diesel';
    return '';
  }
  // Multiple stops favour quick starts. Longer routes reward sustained speed.
  limit(r) {
    return r.limit + (this.has('rapid') ? (r.fast ? 40 : 15) : 0);
  }
  service(r, m, fare, load = m.capacity) {
    const speed = Math.min(m.speed, this.limit(r));
    const accel = (m.accel * m.mass) / (m.mass + (m.freight ? load : 0));
    const stops = Math.ceil(r.km / (r.fast ? 85 : r.market === 'City' ? 4 : 22));
    const minutes = 9 + (r.km * 60) / speed + stops * (0.6 + speed / 180 / accel);
    const duration = Math.max(4, Math.round(minutes / 6));
    const scenic = m.family === 1 || m.family === 4;
    const premium = scenic
      ? r.market === 'Scenic'
        ? 3.75
        : 1.32
      : m.family === 3
        ? r.market === 'Airport'
          ? 2.75
          : 1.85
        : r.fast
          ? 0.85 + speed / 450
          : 1;
    const ticket = m.freight
      ? (3300 + 96 * r.km) * (r.market === 'Port' ? 1.22 : 1)
      : (810 + 25 * r.km) * premium * [0.78, 1, 1.32][fare];
    return {
      speed,
      duration,
      unit: Math.round(ticket * (m.freight && this.has('cargo') ? 1.25 : 1)),
      cost: Math.round(
        m.running * (this.has('regen') ? 0.85 : 1) * (this.s.mode === 1 ? 1.3 : 1) * (0.011 + 0.00042 * r.km),
      ),
    };
  }
  forecast(r, model, slot, fare = this.byId.get(r.id)?.fare ?? 1) {
    const m = this.models[model];
    const stats = this.service(r, m, fare);
    const trips = DAY / stats.duration;
    const capacity = trips * m.capacity;
    const share = [capacity / 2, capacity / 2];
    // Shuttles take turns. A loop competes only in the direction it runs.
    for (const l of this.lines)
      l.fleet.forEach((t, i) => {
        const other = this.models[t.next ?? t.model];
        if ((l.id === r.id && i === slot) || other.freight !== m.freight) return;
        if (journeys(t)) {
          for (const leg of journeys(t))
            if (leg.id === r.id) share[+leg.reverse] += (DAY * other.capacity) / this.cycleTime(t);
        } else if (l.id === r.id) {
          const seats = (other.capacity * DAY) / this.service(r, other, fare).duration;
          share[0] += seats / 2;
          share[1] += seats / 2;
        }
      });
    const load = share.reduce(
      (sum, seats, i) => sum + (Math.min(1, this.demand(r, fare, !!i)[+m.freight] / seats) * capacity) / 2,
      0,
    );
    return {
      ...stats,
      load: Math.round(load),
      fill: load / capacity,
      trips,
      profit: Math.round((load * stats.unit) / 1000 - stats.cost * trips),
    };
  }
  cycleTime(t) {
    return journeys(t).reduce(
      (sum, leg) => sum + this.service(this.routes[leg.id], this.models[t.model], 1).duration,
      0,
    );
  }
  quote(r, model, slot = 0, includeSignals = false) {
    const l = this.byId.get(r.id),
      m = this.models[model];
    const old = l?.fleet[slot];
    const track = l ? (!old && slot === 1 ? Math.round(r.price * 0.55) : 0) : r.price;
    const extension = m.length > r.platform && !l?.extended ? 25000 : 0;
    const trade = old ? Math.floor(this.models[old.model].price * 0.65) : 0;
    const signal = includeSignals && l && slot === dispatch.limit(l) ? dispatch.upgrade(this, l) : null;
    const rail =
      (l ? (track ? Math.ceil(r.rail * 0.5) : 0) : r.rail) + (extension ? 1 : 0) + (signal?.rail ?? 0);
    const cash = track + extension + m.price - trade + (signal?.cash ?? 0);
    let reason = this.compatible(r, m);
    if (!this.connected(r)) reason = 'Connect ' + r.a + ' or ' + r.b + ' first';
    else if (!Number.isInteger(slot) || slot < 0 || slot > (l?.fleet.length || 0))
      reason = 'No track available';
    else if (l && !signal && slot >= dispatch.limit(l))
      reason = l.signals < 2 ? 'Upgrade signals first' : 'Fleet full';
    else if (old && journeys(old)) reason = 'Switch back to shuttle first';
    else if (old?.next != null) reason = 'Train exchange pending';
    else if (old?.model === model) reason = 'Already in service';
    return {
      reason,
      cash,
      rail,
      track,
      signal,
      trade,
      extension,
      ok: !reason && (this.creative || (cash <= this.s.cash && rail <= this.s.rail)),
    };
  }
  openTrack(r) {
    const l = line(r);
    for (const name of [r.a, r.b]) this.s.towns[name].growth += 1200;
    this.lines.push(l);
    this.reindex();
    return l;
  }
  order(id, model, slot = 0, includeSignals = false) {
    const r = this.routes[id];
    if (!r || !this.models[model] || !Number.isInteger(id) || !Number.isInteger(model)) return false;
    const q = this.quote(r, model, slot, includeSignals);
    if (!q.ok || !this.pay(q.cash, q.rail)) return false;
    const l = this.byId.get(id) ?? this.openTrack(r);
    delete l.trackOnly;
    if (q.extension) l.extended = true;
    if (q.signal) l.signals = q.signal.level;
    if (l.fleet[slot]) l.fleet[slot].next = model;
    else this.add(l, model);
    this.checkGoals();
    return true;
  }
  extend(l) {
    if (this.byId.get(l.id) !== l || l.extended || this.routes[l.id].platform >= 105 || !this.pay(25000, 1))
      return false;
    l.extended = true;

    return true;
  }
  buyRail() {
    if (!this.pay(supplyCost)) return false;
    this.s.rail += 3;
    return true;
  }
  setFare(id, fare) {
    if (!this.byId.has(id) || !Number.isInteger(fare) || !fares[fare]) return false;
    this.byId.get(id).fare = fare;
    this.table = null;
    return true;
  }
  add(l, model) {
    const t = train(model, l.id);
    t.reverse = !!(l.fleet.length % 2);
    t.duration = this.service(this.routes[l.id], this.models[model], l.fare).duration;
    t.waiting = true;
    t.ready = this.s.clock;
    l.fleet.push(t);
    this.table = null;
    this.dispatch(t);
  }
  // Single-line blocks and station slots are shared by every shuttle and
  // visiting service. Waiting trains retain only through bookings.
  release(t) {
    delete t.parts;
    delete t.handover;
    delete t.precise;
    delete t.speed;
    t.waiting = true;
    t.restricted = false;
    t.track = 0;
    t.load = t.pay = t.cost = t.ticks = 0;
    t.through = {};
  }
  // Purchases, manual arrivals and timetable changes share the same limits
  // as dispatch from the clock. Only clock steps count toward delay totals.
  occupied() {
    return dispatch.occupied(this);
  }
  delay(l, origin, track, platform) {
    this.s.delays++;
    if (origin) origin.delay++;
    l.delayed++;
    logHold(this, l, track, platform);
  }
  dispatch(t, slots = this.occupied()) {
    const l = this.byId.get(t.edge),
      r = this.routes[t.edge],
      s = this.s;
    const from = t.reverse ? r.b : r.a,
      origin = s.towns[from],
      m = this.models[t.model];
    const queue = l.queue[+t.reverse];
    const platform = slots.platform.get(from) || 0;
    if (dispatch.nextWindow(t, s.clock) > s.clock) return;
    const track = dispatch.path(this, l, t, slots);
    if (track < 0 || platform >= origin.platforms) {
      if (slots.clock) this.delay(l, origin, track < 0, platform >= origin.platforms);
      return;
    }
    t.track = track;
    t.restricted = false;
    dispatch.reserve(slots, t);
    slots.platform.set(from, platform + 1);
    delete t.handover;
    delete t.precise;
    delete t.speed;
    t.waiting = false;
    t.ticks = 0;
    if (m.freight) loadParts(this, t, from, m.capacity);
    const vacant = m.capacity - t.load;
    if (vacant && Object.keys(m.freight ? origin.depot : origin.wait).length)
      boardConnections(
        this,
        t,
        from,
        Math.max(Math.floor(vacant * 0.4), vacant - Math.floor(queue[+m.freight])),
      );
    const local = Math.min(m.capacity - t.load, Math.floor(queue[+m.freight]));
    t.load += local;
    queue[+m.freight] -= local;
    const left = queue[+m.freight] + (m.freight ? freightStock(this, from, r.id) : 0);
    departure(
      this,
      l,
      m.freight,
      t.load,
      m.capacity,
      left >= 1 || t.load < m.capacity ? left : left + connectionsWaiting(this, l, t.reverse, m.freight),
    );
    const stats = this.service(r, m, l.fare, t.load);
    t.duration = t.pattern === 1 ? Math.max(3, Math.floor(stats.duration * 0.85)) : stats.duration;
    t.pay = Math.round((t.load * stats.unit * (t.loop ? 1.3 : 1)) / 1000);
    if (t.parts) t.pay += t.parts * pricePerTonne(r);
    t.wear = Math.round((t.wear + r.km) * 10) / 10;
    const service = t.wear >= 3000;
    t.cost =
      Math.round(stats.cost * (t.pattern === 1 ? 1.32 : t.pattern === 2 ? 0.84 : 1)) + (service ? 1250 : 0);
    if (service) t.wear = 0;
    t.ready = s.clock + t.duration - 1 + (service ? 2 : 0);
    this.onDispatch?.(t, l);
  }
  arrive(t, slots = null) {
    if (t.waiting) return;
    const s = this.s,
      m = this.models[t.model],
      freight = m.freight;
    const leg = this.byId.get(t.edge),
      r = this.routes[leg.id],
      to = t.reverse ? r.a : r.b;
    const field = freight ? 'tonnes' : 'riders';
    this.record(field, t.load, t);
    this.record('span', Math.round(m.length * 10) / 10, t);
    this.record('distance', r.km, t);
    arrived(this, leg, freight, t);
    const next = nextStop(t),
      staying = {};
    const final = unload(this, t, to, next, staying);
    if (freight)
      s.rail += Math.floor((s.tonnes + final) / supplyTonnes) - Math.floor(s.tonnes / supplyTonnes);
    s[field] += final;
    s.today[field] += final;
    s.today.income += t.pay;
    s.today.expenses += t.cost;
    s.cash += t.pay - t.cost;
    leg.profit += t.pay - t.cost;
    leg[field] += t.load;
    const dest = s.towns[to];
    dest.growth += Math.min(Math.max(0, 40000 - dest.growth), Math.ceil(t.load * (freight ? 0.12 : 0.035)));
    if (!freight) dest.flow += t.load;
    else {
      const last = industrialLevel(dest);
      dest.delivered += final;
      supply(this, t, r, to, final);
      if (last < industrialLevel(dest)) this.events.push(to + ' expanded · +12% base outbound freight');
    }
    if (next) {
      t.edge = next.id;
      t.reverse = next.reverse;
      if (t.change) assignStops(this, t, t.change);
    } else t.reverse = !t.reverse;
    if (t.next !== null) {
      t.model = t.next;
      t.next = null;
      t.wear = 0;
      this.table = null;
    }
    this.release(t);
    t.through = staying;
    t.load = Object.values(staying).reduce((a, b) => a + b, 0);
    if (!slots) {
      // Cab driving can finish earlier or later than the estimated schedule.
      t.ready = s.clock + (t.wear === 0 ? 2 : 0);
      this.dispatch(t);
    }
    settleContract(this);
    this.checkGoals();
  }
  checkGoals() {
    const s = this.s;
    for (const [i, g] of this.rewards.entries()) {
      if (!g.done && g.value >= g.max) {
        s.awards.push(i);
        s.cash += g.cash;
        s.rail += g.rail;
        this.events.push(g.title + '  ·  +¥' + g.cash / 1000 + 'm  ·  +' + g.rail + ' rail');
      }
    }
    if (!s.won && this.targets.every(([, v, max]) => v >= max)) {
      s.won = this.day;
      this.events.push('Japan united on day ' + s.won + '!');
    }
  }
  step(held) {
    const s = this.s;
    forge(this);
    if (s.clock % DAY === 0) this.table = null;
    if (s.clock % 12 === 0) addDemand(this);
    const clock = s.clock % DAY;
    for (const l of this.lines) {
      for (const [dir, queue] of l.queue.entries()) {
        const demand = this.demand(this.routes[l.id], l.fare, !!dir);
        const from = this.routes[l.id][dir ? 'b' : 'a'];
        const rush = (clock >= 30 && clock < 46) || (clock >= 78 && clock < 99);
        const scale = rush ? 1.65 : 0.71;
        for (let i = 0; i < 2; i++) {
          const next = queue[i] + (demand[i] * (i ? 1 : scale)) / DAY;
          queue[i] = Math.min(Math.max(demand[i] * 0.38 * this.s.towns[from].platforms, 500, queue[i]), next);
          turnedAway(this, l, !!i, next - queue[i]);
          if (!i) s.lost += Math.floor(next - queue[i]);
        }
      }
    }
    // Move leaders first. A fast train may only use space that the train
    // ahead has actually vacated, including a player who stops mid-route.
    const lanes = new Map();
    for (const home of this.lines)
      for (const t of home.fleet) {
        if (t.waiting) continue;
        const lane = t.edge * 2 + t.track;
        if (!lanes.has(lane)) lanes.set(lane, []);
        lanes.get(lane).push(t);
      }
    for (const trains of lanes.values()) {
      if (trains.length > 1) trains.sort((a, b) => dispatch.progress(b) - dispatch.progress(a));
      const edge = this.byId.get(trains[0].edge);
      const gap = dispatch.separation(this, edge);
      let bound = 1;
      for (const t of trains) {
        if (t !== held) {
          delete t.handover;
          t.restricted = (t.ticks + 1) / t.duration > bound + 1e-9;
          if (t.restricted) {
            this.delay(edge, null, true, false);
            if (t.speed !== undefined) t.speed = 0;
          } else {
            delete t.precise;
            delete t.speed;
            if (++t.ticks >= t.duration) {
              this.arrive(t, true);
              bound = 1 - gap;
              continue;
            }
          }
        }
        bound = dispatch.progress(t) - gap;
      }
    }
    const slots = this.occupied();
    slots.clock = true;
    const pending = [];
    for (const home of this.lines) for (const t of home.fleet) if (t.waiting && t !== held) pending.push(t);
    pending.sort((a, b) => dispatch.priority(this, a) - dispatch.priority(this, b));
    for (const t of pending) this.dispatch(t, slots);
    for (const city of this.hubs.keys()) s.towns[city].flow *= 0.988;
    if (++s.clock % DAY === 0) {
      s.rail++;
      dayEnd(this);
      s.yesterday = s.today;
      s.today = blank();
    }
  }
  save() {
    return JSON.stringify(this.s);
  }
  restore(data) {
    // Validate before replacing live state, including connectivity in build order.
    try {
      const s = JSON.parse(data);
      if (s.version === 1) {
        Object.assign(s, strategy(), { version: 2 });
        for (const [name, v] of Object.entries(s.towns)) s.towns[name] = { ...town(), ...v };
        for (const l of s.lines) {
          l.delayed = 0;
          l.fleet = l.fleet.map((t) => ({ ...train(t.model, t.edge), ...t }));
        }
      }
      const legacy = s.version === 2;
      if (legacy) {
        s.version = 3;
        for (const l of s.lines) {
          l.signals = l.priority = 0;
          for (const t of l.fleet) {
            t.phase = t.track = 0;
            t.restricted = false;
          }
        }
      }
      if (s.version === 3) openHokkaido(s);
      const routes = [...stock],
        cities = { ...hubs };
      if (!Array.isArray(s.custom) || s.custom.length > 32) return false;
      for (const plan of s.custom) {
        const r = survey(cities, routes.length, plan, firstJunction + routes.length - stock.length, true);
        if (
          !r ||
          routes.some(
            (v) => v.fast === r.fast && ((v.a === r.a && v.b === r.b) || (v.a === r.b && v.b === r.a)),
          )
        )
          return false;
        routes.push(r);
        cities[r.b] = r.path.at(-1);
      }
      const nat = (n) => Number.isSafeInteger(n) && n >= 0;
      const ledger = (d) => Object.keys(blank()).every((k) => nat(d[k]));
      if (
        s.version !== 4 ||
        ![0, 1, 2].includes(s.mode) ||
        ![s.delays, s.debt, s.transfers, s.transshipments, s.lost, s.fulfilled].every(nat) ||
        !s.records ||
        typeof s.records !== 'object' ||
        Array.isArray(s.records) ||
        Object.entries(s.records).some(
          ([k, r]) =>
            !Object.hasOwn(measures, k) ||
            !nat(r.model) ||
            !this.models[r.model] ||
            !nat(r.route) ||
            !routes[r.route] ||
            !nat(r.day) ||
            ![r.value, r.previous].every((v) => Number.isFinite(v) && v >= 0),
        ) ||
        !Array.isArray(s.projects) ||
        !s.projects.every((id) => projects.some((p) => p.id === id)) ||
        (s.contract !== null &&
          (!nat(s.contract.id) ||
            !contracts[s.contract.id] ||
            !nat(s.contract.due) ||
            !nat(s.contract.base))) ||
        !rates.includes(s.rate) ||
        (s.phase !== undefined && (!Number.isFinite(s.phase) || s.phase < 0 || s.phase >= 1)) ||
        !Number.isSafeInteger(s.cash) ||
        ![s.rail, s.clock, s.capital, s.tonnes, s.riders, s.won].every(nat) ||
        !ledger(s.today) ||
        !ledger(s.yesterday) ||
        !Array.isArray(s.lines) ||
        s.lines[0].id !== 0 ||
        !Array.isArray(s.awards) ||
        !s.awards.every((i) => nat(i) && goals[i]) ||
        new Set(s.awards).size !== s.awards.length
      )
        return false;
      for (const name of Object.keys(cities)) {
        const t = s.towns[name];
        if (
          ![1, 2, 3, 4].includes(t.platforms) ||
          !nat(t.changes) ||
          !nat(t.delay) ||
          !nat(t.delivered) ||
          [t.wait, t.depot].some(
            (q) =>
              !q ||
              typeof q !== 'object' ||
              Array.isArray(q) ||
              Object.entries(q).some(([k, v]) => !Object.hasOwn(cities, k) || !nat(v)),
          )
        )
          return false;
        if (!nat(t.growth) || !Number.isFinite(t.flow) || t.flow < 0) return false;
      }
      const used = new Set(),
        reached = new Set(['Tokyo']);
      for (const l of s.lines) {
        const r = routes[l.id];
        if (
          !nat(l.id) ||
          !r ||
          used.has(l.id) ||
          !(l.id === winterLine || reached.has(r.a) || reached.has(r.b)) ||
          !nat(l.fare) ||
          !fares[l.fare] ||
          !validUsage(l.usage, s.clock) ||
          !nat(l.delayed) ||
          !nat(l.riders) ||
          !nat(l.tonnes) ||
          !Number.isSafeInteger(l.profit) ||
          !Array.isArray(l.queue) ||
          l.queue.length !== 2 ||
          !l.queue.every(
            (row) => Array.isArray(row) && row.length === 2 && row.every((q) => Number.isFinite(q) && q >= 0),
          ) ||
          typeof l.extended !== 'boolean' ||
          !Array.isArray(l.fleet) ||
          ![0, 1, 2].includes(l.signals) ||
          ![0, 1, 2].includes(l.priority) ||
          (l.fleet.length === 0 ? l.trackOnly !== true || l.id === 0 : l.trackOnly !== undefined) ||
          l.fleet.length > dispatch.limit(l)
        )
          return false;
        used.add(l.id);
        reached.add(r.a);
        reached.add(r.b);
        for (const t of l.fleet) {
          const fits = (i) =>
            nat(i) &&
            this.models[i] &&
            !this.compatible(r, this.models[i]) &&
            (l.extended || this.models[i].length <= r.platform);
          if (
            ![0, 1, 2, 3].includes(t.pattern) ||
            !nat(t.phase) ||
            t.phase >= 6 ||
            ![0, 1].includes(t.track) ||
            typeof t.restricted !== 'boolean' ||
            (t.waiting && (t.track || t.restricted || t.precise !== undefined)) ||
            !nat(t.ready) ||
            !Number.isFinite(t.wear) ||
            !nat(t.wear * 10) ||
            t.wear >= 3000 ||
            typeof t.waiting !== 'boolean' ||
            !t.through ||
            typeof t.through !== 'object' ||
            Array.isArray(t.through) ||
            Object.entries(t.through).some(([k, v]) => !Object.hasOwn(cities, k) || !nat(v)) ||
            Object.values(t.through).reduce((a, b) => a + b, 0) > t.load ||
            (t.waiting &&
              (t.load !== Object.values(t.through).reduce((a, b) => a + b, 0) ||
                t.pay ||
                t.cost ||
                t.ticks)) ||
            (t.speed !== undefined &&
              (!Number.isFinite(t.speed) || t.speed < 0 || t.speed > 600 || t.precise === undefined)) ||
            (t.handover !== undefined &&
              (t.precise === undefined ||
                !Number.isFinite(t.handover) ||
                t.handover < 0 ||
                t.handover >= 1)) ||
            (t.precise !== undefined &&
              (!Number.isFinite(t.precise) ||
                t.precise < 0 ||
                t.precise >= 1 ||
                Math.floor(t.precise * t.duration) !== t.ticks)) ||
            !fits(t.model) ||
            (t.next !== null && !fits(t.next)) ||
            typeof t.reverse !== 'boolean' ||
            ![t.ticks, t.duration, t.pay, t.cost, t.load].every(nat) ||
            t.ticks >= t.duration ||
            t.load > this.models[t.model].capacity
          )
            return false;
          if (t.stops !== undefined) {
            const validate = (legs) =>
              validLinear(legs, l, s.lines, routes, this.models[t.model], this.compatible);
            if (
              t.loop !== null ||
              t.next !== null ||
              !validate(t.stops) ||
              t.stops.length < 4 ||
              !t.stops.some((v) => v.id === t.edge && v.reverse === t.reverse) ||
              (t.change !== undefined && (!validate(t.change) || t.change.some((v) => v.id === t.edge)))
            )
              return false;
            continue;
          }
          if (t.change !== undefined) return false;
          if (t.loop === null) {
            if (t.edge !== l.id) return false;
          } else {
            const [first, ...rest] = t.loop.map((v) => v.id);
            const reverse = t.loop[0].reverse;
            const actual = itinerary([first, ...(reverse ? rest.reverse() : rest)], reverse, routes);
            if (
              !actual ||
              actual[0].id !== l.id ||
              t.next !== null ||
              !actual.some((v) => v.id === t.edge && v.reverse === t.reverse) ||
              JSON.stringify(actual) !== JSON.stringify(t.loop)
            )
              return false;
            for (const v of actual) {
              const edge = s.lines.find((e) => e.id === v.id),
                m = this.models[t.model];
              if (
                !edge ||
                this.compatible(routes[v.id], m) ||
                (!edge.extended && m.length > routes[v.id].platform)
              )
                return false;
            }
          }
        }
      }
      if (routes.slice(stock.length).some((r) => !used.has(r.id))) return false;
      if (!validPostcards(s.album, s.clock, this.models)) return false;
      if (!validTrials(s.trials, this.models)) return false;
      if (!validStops(s.stops, s, routes, this.models)) return false;
      if (!validWorks(s, routes, used, reached, this.models)) return false;
      if (s.resume !== undefined) {
        const resume = s.resume;
        if (
          !resume ||
          !nat(resume.home) ||
          !nat(resume.slot) ||
          !nat(resume.view) ||
          (resume.view > 4 && resume.view !== 6) ||
          !nat(resume.sky) ||
          resume.sky > 4 ||
          typeof resume.auto !== 'boolean' ||
          typeof resume.platform !== 'boolean'
        )
          return false;
        const train = s.lines.find((l) => l.id === resume.home)?.fleet[resume.slot];
        if (!train || train.waiting) return false;
        if (!validAttempt(resume, train, routes)) return false;
        if (resume.yard !== undefined) {
          const start = routes[train.edge][train.reverse ? 'b' : 'a'];
          if (
            resume.yard !== true ||
            resume.platform ||
            resume.view !== 6 ||
            train.precise ||
            train.ticks ||
            !s.works?.[start] ||
            !this.models[train.model].freight
          )
            return false;
        }
        if (
          resume.landmark !== undefined &&
          (resume.platform || resume.view !== 6 || !atPlace({ routes }, train, resume.landmark))
        )
          return false;
        const place = resume.place;
        if (
          place !== undefined &&
          (resume.view !== 2 ||
            !Array.isArray(place) ||
            place.length !== 2 ||
            !nat(place[0]) ||
            !nat(place[1]) ||
            place[0] >= this.models[train.model].cars ||
            place[1] >= 256 ||
            this.models[train.model].freight)
        )
          return false;
      }
      if (!dispatch.validateLanes(s, routes, this.models, legacy)) return false;
      // The canvas and editor keep references to these two collections.
      // Only change them once every aspect of a backup has passed validation.
      for (const key of Object.keys(this.cities)) delete this.cities[key];
      Object.assign(this.cities, cities);
      this.routes.splice(0, this.routes.length, ...routes);
      this.s = s;
      this.reindex();
      this.events.length = 0;
      return true;
    } catch {
      return false;
    }
  }
}

// Versions 1–3 had 50 national routes followed by a company's own junctions.
// Preserve the named stations and every reference to a custom edge. This
// works on the parsed candidate only. restore validates before replacing s.
function openHokkaido(s) {
  const translate = (id) => (Number.isInteger(id) && id >= 50 ? id + 1 : id);
  for (const line of s.lines) {
    line.id = translate(line.id);
    for (const t of line.fleet) {
      t.edge = translate(t.edge);
      for (const legs of [t.loop, t.stops, t.change])
        if (legs) for (const leg of legs) leg.id = translate(leg.id);
    }
  }
  if (s.resume) s.resume.home = translate(s.resume.home);
  for (const record of Object.values(s.records)) record.route = translate(record.route);
  for (const stop of s.stops ?? []) stop.edge = translate(stop.edge);
  for (const works of Object.values(s.works ?? {})) works.market = translate(works.market);
  s.towns.Shibecha = town();
  s.version = 4;
}
