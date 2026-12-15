// The children's railway is separate from the timetable and the company
// ledger. A ticket covers one physical journey in either direction.
import { routes, winterLine } from './routes.js';
import { conditions } from './weather.js';
import { former } from './legacy.js';
export const firstLine = 1;
export const firstTrain = 'E233';
export const fare = 100;
export const passiveLimit = 100;
export const minute = 60_000;
export const firstPrice = 400;
// Keep tickets issued before a formation's running speed was corrected.
// The old limit is for reading only, including a parked return journey.
const oldLimits = new Map([
  ['500', 300],
  ['GSE', 120],
]);
// The same three stops for the View button, V and the right bumper.
export const rideViews = [1, 3, 6];
export const nextRideView = (id) => rideViews[(rideViews.indexOf(id) + 1) % rideViews.length];

export function trainPrice(model) {
  if (model.code === firstTrain) return 0;
  if (['N700S', 'C11', 'EF210', 'E235'].includes(model.code)) return firstPrice;
  // V9 keeps the original purchase price. Balances in saved games
  // include it even though the eight-car train now runs at 285 km/h.
  if (model.code === '500') return 700;
  return model.family === 4 || model.speed >= 300 ? 700 : model.family === 2 ? 400 : 500;
}
export function trackPrice(r) {
  if (r.id === firstLine) return 0;
  // Charge for the whole line even when the ride is shortened for play.
  return Math.ceil((r.km * 5) / 10) * 10;
}
// Saves made before distance pricing have no receipt. Count what was
// actually spent then, including lines now much cheaper or more expensive.
const oldPrice = (r) => (r.id === firstLine ? 0 : r.km <= 60 ? 400 : r.km <= 170 ? 500 : 600);
export const titleOf = (m) => m.title.replace(/\s+/g, ' ');
export const endpoints = (line) => {
  const r = routes[line.id];
  return line.reverse ? [r.b, r.a] : [r.a, r.b];
};
export function distanceOf(id, full = false) {
  const r = routes[id];
  if (full) return r.km;
  if (id === firstLine) return 1.28;
  if (id === winterLine) return 2.56;
  return r.km < 70 ? 1.6 : r.km < 170 ? 2.24 : 2.88;
}
// Checkpoint the simulated distance at departure. Older saves keep their
// existing track, as does a train swapped halfway through a journey.
export const rideKm = (id, trip) => (trip.metres ? trip.metres / 1000 : distanceOf(id, trip.full));
const track = (id, reverse = false) => ({ id, reverse, rides: 0 });
// Both directions can be in progress. Choosing the opposite direction
// parks the old checkpoint without finishing it or awarding a fare.
function turn(l) {
  l.reverse = !l.reverse;
  const { trip, back } = l;
  if (back) l.trip = back;
  else delete l.trip;
  if (trip) l.back = trip;
  else delete l.back;
}
const natural = (x) => Number.isSafeInteger(x) && x >= 0;
const object = (x) => x && typeof x === 'object' && !Array.isArray(x);
const joins = (stations, r) => r.id === winterLine || stations.has(r.a) || stations.has(r.b);
const inRange = (x, max) => Number.isFinite(x) && x >= 0 && x <= max;

// Validate every purchase in order, including unselected vehicles.
// Neither installing an old save nor switching routes can complete a ride.
function valid(s, models) {
  if (
    !object(s) ||
    s.kind !== 'kaitrain2.Rides' ||
    s.version !== 1 ||
    !natural(s.cash) ||
    !natural(s.stamp) ||
    !natural(s.passive) ||
    s.passive > passiveLimit ||
    !Array.isArray(s.trains) ||
    s.trains[0] !== firstTrain ||
    s.trains.length > models.size ||
    !s.trains.every((code) => models.has(code)) ||
    new Set(s.trains).size !== s.trains.length ||
    !s.trains.includes(s.train) ||
    !Array.isArray(s.lines) ||
    s.lines[0]?.id !== firstLine ||
    s.lines.length > routes.length ||
    typeof s.full !== 'boolean' ||
    !natural(s.sky) ||
    s.sky >= conditions.length
  )
    return false;
  const test = s.testing;
  if (
    test !== undefined &&
    (!object(test) ||
      typeof test.enabled !== 'boolean' ||
      !Array.isArray(test.trains) ||
      test.trains.length >= s.trains.length ||
      new Set(test.trains).size !== test.trains.length ||
      test.trains.some((code) => code === firstTrain || !s.trains.includes(code)))
  )
    return false;
  const seen = new Set(),
    stations = new Set();
  let earned = 0,
    spent = s.trains.reduce((sum, c) => sum + (test?.trains.includes(c) ? 0 : trainPrice(models.get(c))), 0);
  for (const l of s.lines) {
    if (
      !object(l) ||
      !natural(l.id) ||
      !routes[l.id] ||
      seen.has(l.id) ||
      !natural(l.rides) ||
      typeof l.reverse !== 'boolean'
    )
      return false;
    const r = routes[l.id];
    if (seen.size && !joins(stations, r)) return false;
    seen.add(l.id);
    stations.add(r.a);
    stations.add(r.b);
    earned += l.rides * fare;
    if (l.paid !== undefined && l.paid !== trackPrice(r) && !(test && l.paid === 0)) return false;
    spent += l.paid ?? oldPrice(r);
    for (const p of [l.trip, l.back]) {
      if (p === undefined) continue;
      if (
        !object(p) ||
        typeof p.full !== 'boolean' ||
        (p.sky !== undefined && (!natural(p.sky) || p.sky >= conditions.length)) ||
        (p.running !== undefined && typeof p.running !== 'boolean') ||
        (p.platform !== undefined && typeof p.platform !== 'boolean') ||
        (p.platform && (p.position !== 0 || p.speed !== 0 || p.running || p.view !== 0)) ||
        !s.trains.includes(p.train) ||
        (p.metres !== undefined &&
          (p.full ||
            !natural(p.metres) ||
            p.metres % 160 !== 0 ||
            p.metres <= distanceOf(l.id) * 1000 ||
            p.metres > 10240)) ||
        !inRange(p.position, rideKm(l.id, p) * 1000) ||
        !inRange(p.speed, (oldLimits.get(p.train) ?? models.get(p.train).speed) + 8) ||
        !natural(p.view) ||
        p.view > 6 ||
        p.view === 5
      )
        return false;
      if (
        p.place !== undefined &&
        (!Array.isArray(p.place) ||
          p.place.length !== 2 ||
          !p.place.every(natural) ||
          p.place[0] >= (models.get(p.train).rideCars ?? models.get(p.train).cars) ||
          p.place[1] >= (models.get(p.train).rideCapacity ?? models.get(p.train).capacity))
      )
        return false;
    }
  }
  if (
    !test &&
    s.lines[0].rides < 2 &&
    (s.lines.length !== 1 || s.trains.length !== 1 || s.lines[0].reverse !== !!s.lines[0].rides)
  )
    return false;
  // Before each finished ride the player can have filled one passive meter.
  const balance = s.cash + spent - earned;
  return (
    seen.has(s.route) &&
    Number.isSafeInteger(earned) &&
    Number.isSafeInteger(balance) &&
    balance >= s.passive &&
    balance <= s.passive + (earned / fare) * passiveLimit
  );
}

export class Rides {
  constructor(models, now = Date.now()) {
    this.models = models;
    this.byCode = new Map(models.map((m) => [m.code, m]));
    this.s = {
      kind: 'kaitrain2.Rides',
      version: 1,
      cash: 0,
      stamp: now,
      passive: 0,
      train: firstTrain,
      trains: [firstTrain],
      route: firstLine,
      lines: [track(firstLine)],
      full: false,
      sky: 0,
    };
  }
  get line() {
    return this.s.lines.find((l) => l.id === this.s.route);
  }
  get model() {
    return this.byCode.get(this.s.train);
  }
  get stations() {
    return new Set(this.s.lines.flatMap(endpoints));
  }
  get count() {
    return this.s.lines.reduce((sum, l) => sum + l.rides, 0);
  }
  get shops() {
    return (
      this.unlimited || this.s.lines[0].rides >= 2 || this.s.trains.length > 1 || this.s.lines.length > 1
    );
  }
  // Never store Infinity or replace the player's wallet. Free purchases
  // keep zero-cost receipts so returning to normal play is reversible.
  get unlimited() {
    return !!this.s.testing?.enabled;
  }
  set unlimited(on) {
    this.s.testing ??= { enabled: false, trains: [] };
    this.s.testing.enabled = !!on;
  }
  get offers() {
    if (!this.shops) return [];
    const stops = this.stations,
      owned = new Set(this.s.lines.map((l) => l.id));
    return routes
      .filter((r) => !owned.has(r.id) && joins(stops, r))
      .sort((a, b) => trackPrice(a) - trackPrice(b) || a.id - b.id);
  }
  // Use the same clock when playing, away and restoring a file. Only a
  // completed ride opens the meter. Retain partial minutes across saves.
  collect(now = Date.now()) {
    const s = this.s;
    if (!natural(now) || now <= s.stamp) return 0;
    const elapsed = Math.floor((now - s.stamp) / minute);
    const amount = Math.min(passiveLimit - s.passive, elapsed);
    if (!amount) return 0;
    s.cash += amount;
    s.passive += amount;
    s.stamp += amount * minute;
    return amount;
  }
  canPay(price) {
    return this.shops && price > 0 && (this.unlimited || price <= this.s.cash);
  }
  buyTrain(code) {
    const m = this.byCode.get(code);
    if (!m || this.s.trains.includes(code) || !this.canPay(trainPrice(m))) return false;
    if (this.unlimited) this.s.testing.trains.push(code);
    else this.s.cash -= trainPrice(m);
    this.s.trains.push(code);
    return this.chooseTrain(code);
  }
  build(id) {
    const r = this.offers.find((r) => r.id === id);
    if (!r) return false;
    if (!this.canPay(trackPrice(r))) return false;
    const paid = this.unlimited ? 0 : trackPrice(r);
    const reverse = !this.stations.has(r.a) && this.stations.has(r.b);
    this.s.cash -= paid;
    this.s.lines.push({ ...track(id, reverse), paid });
    return this.chooseLine(id);
  }
  chooseLine(id) {
    if (!this.s.lines.some((l) => l.id === id)) return false;
    this.s.route = id;
    return true;
  }
  departures(from) {
    const options = [];
    for (const line of this.s.lines) {
      const [a, b] = endpoints(line);
      if (a === from) options.push({ id: line.id, to: b, trip: line.trip });
      else if (b === from && this.shops) options.push({ id: line.id, to: a, trip: line.back });
    }
    return options;
  }
  chooseJourney(from, to) {
    const next = this.departures(from).find((d) => d.to === to);
    if (!next || !this.chooseLine(next.id)) return false;
    if (endpoints(this.line)[0] !== from) turn(this.line);
    return true;
  }
  chooseTrain(code) {
    if (!this.s.trains.includes(code)) return false;
    this.s.train = code;
    return true;
  }
  swap() {
    if (!this.shops || this.line.trip) return false;
    turn(this.line);
    return true;
  }
  // Each line keeps its place. A child can leave, try another one, even
  // swap trains and carry on towards the original destination.
  start(random = Math.random) {
    const l = this.line;
    let p = l.trip;
    if (!p) {
      // The first trip can start under any sky. On later departures pick
      // uniformly from the others, so a round trip always has variety.
      const previous = this.s.lines.some((line) => line.rides || line.trip || line.back) ? this.s.sky : null;
      const options = conditions.map((_, i) => i).filter((i) => i !== previous);
      const sky = options[Math.floor(random() * options.length)];
      p = { position: 0, speed: 0, view: 1, full: this.s.full, sky };
    }
    p.sky ??= this.s.sky;
    this.s.sky = p.sky;
    if (p.train !== this.s.train) {
      if (!p.full && p.position === 0) {
        delete p.metres;
        const distance = this.model.shortMetres;
        // Keep the original first lesson and the saved length of each
        // train already on the line. New fast departures need more room.
        if (this.s.train !== firstTrain && distance > distanceOf(l.id) * 1000) p.metres = distance;
      }
      p.view = 1;
      p.speed = Math.min(this.model.speed, p.speed);
      p.train = this.s.train;
    }
    l.trip = p;
    return p;
  }
  update(trip, state) {
    if (
      !trip ||
      this.line.trip !== trip ||
      !inRange(state.position, rideKm(this.line.id, trip) * 1000) ||
      !inRange(state.speed, this.model.speed + 8)
    )
      return false;
    trip.position = state.position;
    trip.speed = state.speed;
    // A train can still be moving for several seconds after the player
    // taps Stop. Keep their command even when leaving in that interval.
    if (typeof state.auto === 'boolean') trip.running = state.auto;
    if (rideViews.includes(state.view)) trip.view = state.view;
    return true;
  }
  finish(trip, now = Date.now()) {
    const l = this.line;
    if (
      !trip ||
      trip !== l.trip ||
      trip.train !== this.s.train ||
      trip.speed > 0.049 ||
      trip.position < rideKm(l.id, trip) * 1000 - 2
    )
      return 0;
    this.collect(now);
    this.s.cash += fare;
    if (this.s.passive === passiveLimit) this.s.stamp = now;
    this.s.passive = 0;
    l.rides++;
    delete l.trip;
    turn(l);
    return fare;
  }
  save() {
    return JSON.stringify(this.s);
  }
  read(data, apply = true) {
    try {
      const s = JSON.parse(data);
      if (s?.kind === former + '.Rides') s.kind = 'kaitrain2.Rides';
      if (!valid(s, this.byCode)) return null;
      if (apply) {
        // Previous releases could save a seat or a walk on the platform.
        // Keep every line's position, braking command and purchases.
        for (const trip of s.lines.flatMap((l) => [l.trip, l.back])) {
          if (!trip) continue;
          // Earlier saves kept a single weather choice for all journeys.
          trip.sky ??= s.sky;
          if (oldLimits.has(trip.train)) trip.speed = Math.min(trip.speed, this.byCode.get(trip.train).speed);
          if (!rideViews.includes(trip.view)) trip.view = trip.view === 4 ? 3 : 1;
          delete trip.platform;
          delete trip.place;
        }
        this.s = s;
      }
      return {
        rides: s.lines.reduce((total, l) => total + l.rides, 0),
        trains: s.trains.length,
        cash: s.cash,
      };
    } catch {
      return null;
    }
  }
}
