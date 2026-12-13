// National campaign. Fixed steps, integer money in thousands of yen, no DOM
// or wall clock. A manifest is reserved on departure and paid on arrival.
import { circuits, itinerary } from './patterns.js';
import { routes, cities, destinations } from './routes.js';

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
const goals = [
  ['Open a second line', (g) => g.count, 2, 26000, 2],
  ['Deliver 800 tonnes', (g) => g.s.tonnes, 800, 45000, 3],
  ['Carry 20,000 riders', (g) => g.s.riders, 20000, 42000, 2],
  ['Run two trains on one line', (g) => +g.lines.some((l) => l.fleet.length > 1), 1, 30000, 3],
  ['Add another high-speed line', (g) => +g.lines.some((l) => l.id !== 0 && routes[l.id].fast), 1, 57000, 4],
  ['Run a circular service', (g) => +g.lines.some((l) => l.fleet.some((t) => t.loop)), 1, 74000, 5],
  ['Reach 10 cities', (g) => g.hubs.size, 10, 95000, 6],
  ...destinations.map((city) => ['Reach ' + city, (g) => +g.hubs.has(city), 1, 125000, 8]),
];
export const supplyCost = 48000;
export const supplyTonnes = 1800;
const blank = () => ({ income: 0, expenses: 0, riders: 0, tonnes: 0 });
const line = (r) => ({
  id: r.id,
  fleet: [],
  fare: 1,
  queue: [
    [r.riders * 0.04, r.goods * 0.04],
    [r.riders * 0.04, r.goods * 0.04],
  ],
  profit: 0,
  riders: 0,
  tonnes: 0,
  extended: false,
});
const train = (model, edge) => ({
  model,
  edge,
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
    this.events = [];
    this.s = {
      version: 1,
      clock: 0,
      rate: 1,
      cash: 164000,
      rail: 8,
      lines: [line(routes[0])],
      towns: Object.fromEntries(Object.keys(cities).map((name) => [name, { growth: 0, flow: 0 }])),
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
      ...destinations.map((city) => [city, +this.hubs.has(city), 1]),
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
  reindex() {
    this.byId = new Map();
    this.hubs = new Map();
    for (const l of this.lines) {
      this.byId.set(l.id, l);
      const r = routes[l.id];
      for (const city of [r.a, r.b]) this.hubs.set(city, (this.hubs.get(city) || 0) + 1);
    }
  }
  connected(r) {
    return this.hubs.has(r.a) || this.hubs.has(r.b);
  }
  // Daily demand for a specific origin and destination. New interchanges
  // attract residents, and recent arrivals create onward travel at the hub.
  demand(r, fare = 1, reverse = false) {
    const from = reverse ? r.b : r.a,
      to = reverse ? r.a : r.b;
    const a = this.s.towns[from],
      b = this.s.towns[to];
    const local = this.byId.has(r.id) ? 1 : 0;
    const links = (name) => (this.hubs.get(name) || 0) - local;
    const market = this.season[0] === r.market ? 1.4 : 1;
    const growth = (a.growth + b.growth) / 120000;
    const interchange = 1 + 0.07 * links(from) + 0.12 * links(to);
    const flow = Math.min(0.6, a.flow / 12000);
    const bias = ((r.id % 4) + 1) * 0.032 * (reverse ? 1 : -1);
    const riders = r.riders * (0.5 + bias) * market * (interchange + growth + flow);
    const goods = r.goods * (0.5 - bias) * market * (interchange + growth);
    return [Math.round(riders * [1.38, 1, 0.6][fare]), Math.round(goods)];
  }
  options(l, t, planned = false) {
    const m = this.models[t.model];
    return circuits(
      routes[l.id],
      (r) =>
        !this.compatible(r, m) &&
        (planned || (this.byId.has(r.id) && (this.byId.get(r.id).extended || m.length <= r.platform))),
    );
  }
  // A schedule change cancels a partial leg without paying for it.
  // Everyone aboard re-enters the correct directional queue first.
  schedule(l, t, ids, reverse = false) {
    if (this.byId.get(l.id) !== l || !l.fleet.includes(t) || t.next !== null) return false;
    const loop = ids === null ? null : itinerary(ids, reverse);
    if (
      ids !== null &&
      (!loop || ids[0] !== l.id || !this.options(l, t).some((v) => v.join() === ids.join()))
    )
      return false;
    this.byId.get(t.edge).queue[+t.reverse][+this.models[t.model].freight] += t.load;
    t.loop = loop;
    t.reverse = loop?.[0].reverse ?? false;
    t.edge = l.id;
    this.dispatch(t);
    this.checkGoals();
    return true;
  }
  compatible(r, m) {
    if (r.fast !== (m.family === 0)) return r.fast ? 'Choose a Shinkansen' : 'Needs high-speed track';
    if (m.freight && !r.goods) return 'No freight demand';
    return '';
  }
  // Multiple stops favour quick starts. Longer routes reward sustained speed.
  service(r, m, fare, load = m.capacity) {
    const speed = Math.min(m.speed, r.limit);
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
      unit: Math.round(ticket),
      cost: Math.round(m.running * (0.011 + 0.00042 * r.km)),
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
        if (t.loop) {
          const leg = t.loop.find((v) => v.id === r.id);
          if (leg) share[+leg.reverse] += (DAY * other.capacity) / this.cycleTime(t);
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
    return t.loop.reduce(
      (sum, leg) => sum + this.service(routes[leg.id], this.models[t.model], 1).duration,
      0,
    );
  }
  quote(r, model, slot = 0) {
    const l = this.byId.get(r.id),
      m = this.models[model];
    const old = l?.fleet[slot];
    const track = l ? (old ? 0 : Math.round(r.price * 0.55)) : r.price;
    const extension = m.length > r.platform && !l?.extended ? 25000 : 0;
    const trade = old ? Math.floor(this.models[old.model].price * 0.65) : 0;
    const rail = (l ? (old ? 0 : Math.ceil(r.rail * 0.5)) : r.rail) + (extension ? 1 : 0);
    const cash = track + extension + m.price - trade;
    let reason = this.compatible(r, m);
    if (!this.connected(r)) reason = 'Connect ' + r.a + ' or ' + r.b + ' first';
    else if (!Number.isInteger(slot) || slot < 0 || slot > 1 || slot > (l?.fleet.length || 0))
      reason = 'No track available';
    else if (old?.loop) reason = 'Switch back to shuttle first';
    else if (old?.next != null) reason = 'Train exchange pending';
    else if (old?.model === model) reason = 'Already in service';
    return {
      reason,
      cash,
      rail,
      track,
      trade,
      extension,
      ok: !reason && cash <= this.s.cash && rail <= this.s.rail,
    };
  }
  order(id, model, slot = 0) {
    const r = routes[id];
    if (!r || !this.models[model] || !Number.isInteger(id) || !Number.isInteger(model)) return false;
    const q = this.quote(r, model, slot);
    if (!q.ok) return false;
    this.s.cash -= q.cash;
    this.s.capital += q.cash;
    this.s.rail -= q.rail;
    let l = this.byId.get(id);
    if (!l) {
      l = line(r);
      for (const name of [r.a, r.b]) this.s.towns[name].growth += 1200;
      this.lines.push(l);
      this.reindex();
    }
    if (q.extension) l.extended = true;
    if (l.fleet[slot]) l.fleet[slot].next = model;
    else this.add(l, model);
    this.checkGoals();
    return true;
  }
  extend(l) {
    if (
      this.byId.get(l.id) !== l ||
      l.extended ||
      routes[l.id].platform >= 105 ||
      this.s.cash < 25000 ||
      this.s.rail < 1
    )
      return false;
    l.extended = true;
    this.s.cash -= 25000;
    this.s.capital += 25000;
    this.s.rail--;
    return true;
  }
  buyRail() {
    if (this.s.cash < supplyCost) return false;
    this.s.cash -= supplyCost;
    this.s.capital += supplyCost;
    this.s.rail += 3;
    return true;
  }
  setFare(id, fare) {
    if (!this.byId.has(id) || !Number.isInteger(fare) || !fares[fare]) return false;
    this.byId.get(id).fare = fare;
    return true;
  }
  add(l, model) {
    const t = train(model, l.id);
    t.reverse = l.fleet.length > 0;
    l.fleet.push(t);
    this.dispatch(t);
  }
  dispatch(t) {
    const l = this.byId.get(t.edge),
      queue = l.queue[+t.reverse];
    const m = this.models[t.model],
      index = +m.freight;
    t.load = Math.min(m.capacity, Math.floor(queue[index]));
    queue[index] -= t.load;
    const stats = this.service(routes[l.id], m, l.fare, t.load);
    t.duration = stats.duration;
    t.ticks = 0;
    t.pay = Math.round((t.load * stats.unit * (t.loop ? 1.3 : 1)) / 1000);
    t.cost = stats.cost;
  }
  arrive(t) {
    const s = this.s,
      freight = this.models[t.model].freight;
    const field = freight ? 'tonnes' : 'riders';
    if (freight)
      s.rail += Math.floor((s.tonnes + t.load) / supplyTonnes) - Math.floor(s.tonnes / supplyTonnes);
    s[field] += t.load;
    s.today[field] += t.load;
    s.today.income += t.pay;
    s.today.expenses += t.cost;
    const leg = this.byId.get(t.edge);
    s.cash += t.pay - t.cost;
    leg.profit += t.pay - t.cost;
    leg[field] += t.load;
    const r = routes[leg.id],
      dest = s.towns[t.reverse ? r.a : r.b];
    dest.growth += Math.min(Math.max(0, 40000 - dest.growth), Math.ceil(t.load * (freight ? 0.12 : 0.035)));
    if (!freight) dest.flow += t.load;
    if (t.loop) {
      const next = t.loop[(t.loop.findIndex((v) => v.id === t.edge) + 1) % t.loop.length];
      t.edge = next.id;
      t.reverse = next.reverse;
    } else t.reverse = !t.reverse;
    t.model = t.next ?? t.model;
    t.next = null;
    this.dispatch(t);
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
    for (const l of this.lines) {
      for (const [dir, queue] of l.queue.entries()) {
        const demand = this.demand(routes[l.id], l.fare, !!dir);
        for (let i = 0; i < 2; i++)
          queue[i] = Math.min(Math.max(demand[i] * 0.5, 500), queue[i] + demand[i] / DAY);
      }
    }
    for (const l of this.lines) {
      for (const t of l.fleet) {
        if (t !== held && ++t.ticks >= t.duration) this.arrive(t);
      }
    }
    for (const city of this.hubs.keys()) s.towns[city].flow *= 0.988;
    if (++s.clock % DAY === 0) {
      s.rail++;
      s.yesterday = s.today;
      s.today = blank();
      if (s.cash < 0) {
        s.cash = 60000;
        this.events.push('Recovery grant · Try a busier route or a cheaper train');
      }
    }
  }
  save() {
    return JSON.stringify(this.s);
  }
  restore(data) {
    // Validate before replacing live state, including connectivity in build order.
    try {
      const s = JSON.parse(data);
      const nat = (n) => Number.isSafeInteger(n) && n >= 0;
      const ledger = (d) => Object.keys(blank()).every((k) => nat(d[k]));
      if (
        s.version !== 1 ||
        !rates.includes(s.rate) ||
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
          !(reached.has(r.a) || reached.has(r.b)) ||
          !nat(l.fare) ||
          !fares[l.fare] ||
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
          ![1, 2].includes(l.fleet.length)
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
            !fits(t.model) ||
            (t.next !== null && !fits(t.next)) ||
            typeof t.reverse !== 'boolean' ||
            ![t.ticks, t.duration, t.pay, t.cost, t.load].every(nat) ||
            t.ticks >= t.duration ||
            t.load > this.models[t.model].capacity
          )
            return false;
          if (t.loop === null) {
            if (t.edge !== l.id) return false;
          } else {
            const [first, ...rest] = t.loop.map((v) => v.id);
            const reverse = t.loop[0].reverse;
            const actual = itinerary([first, ...(reverse ? rest.reverse() : rest)], reverse);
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
      this.s = s;
      this.reindex();
      this.events.length = 0;
      return true;
    } catch {
      return false;
    }
  }
}
