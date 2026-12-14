import { Network, DAY } from './network.js';
import { ahead, progress } from './dispatch.js';
import { placeById, tours } from './landmarks.js';
import { entryDistance, entrySpeed } from './stopping.js';
import { winterLine } from './routes.js';

export function trainsAt(g, id) {
  const spot = placeById(id);
  if (!spot) return [];
  return g.lines.flatMap((home) =>
    home.fleet.flatMap((t, slot) => (tours(t, spot) ? [{ home: home.id, slot, t }] : [])),
  );
}

// Let the real timetable resolve departures, maintenance, other trains and
// every fare. Only the selected train needs a sub-tick physical coordinate.
// Work on an isolated world so cancel, zoom and changing trains are free.
export function forecast(g, home, slot, id) {
  const spot = placeById(id);
  const t = g.byId.get(home)?.fleet[slot];
  if (!spot || !t || !tours(t, spot) || g.s.resume) return null;
  return passage(g, home, slot, spot);
}

export function approach(g, home, slot) {
  if (!g.byId.get(home)?.fleet[slot] || g.s.resume) return null;
  return passage(g, home, slot, null);
}
function passage(g, home, slot, spot) {
  const before = g.save();
  const sim = new Network(g.models);
  if (!sim.restore(before)) return null;
  const train = sim.byId.get(home).fleet[slot];
  for (let wait = 0; wait <= DAY * 5; wait++) {
    if (!train.waiting && (!spot || train.edge === spot.edge)) {
      const route = sim.routes[train.edge];
      const position = !spot ? route.km - entryDistance / 1000 : train.reverse ? route.km - spot.km : spot.km;
      const x = position / route.km;
      if (progress(train) <= x && Math.floor(x * train.duration) === train.ticks) {
        const bound = ahead(sim, train)?.limit ?? route.km * 1000;
        if (bound >= (spot ? position : route.km) * 1000) {
          const speed = !spot
            ? entrySpeed
            : Math.min(
                sim.limit(route),
                sim.models[train.model].speed,
                Math.sqrt((bound - position * 1000) * 1.45) * 3.6,
              );
          Object.assign(train, { precise: x, speed, restricted: false });
          return {
            id: spot?.id ?? 'stop',
            edge: train.edge,
            home,
            slot,
            before,
            after: sim.save(),
            events: [...sim.events],
            clock: sim.s.clock,
            day: sim.day,
            model: train.model,
            load: train.load,
            reverse: train.reverse,
            minutes: wait * 12,
            cash: sim.s.cash - g.s.cash,
            rail: sim.s.rail - g.s.rail,
          };
        }
      }
    }
    sim.step();
  }
  return null;
}

export function travel(g, plan) {
  if (!plan || g.save() !== plan.before || !g.restore(plan.after)) return null;
  g.events.push(...plan.events);
  return g.byId.get(plan.home).fleet[plan.slot];
}

// A postcard can also be a reason to expand. Offer the next missing
// service and its exact train quote without spending any company money.
export function approaches(g, id) {
  const place = placeById(id);
  if (!place || trainsAt(g, id).length) return [];
  const goal = g.routes[place.edge];
  const direct = g.connected(goal);
  const step = (name, ids) => {
    const first = g.routes[ids[0]];
    if (!g.connected(first)) return null;
    const code = first.id === winterLine ? 'C11' : first.id === 41 ? '285' : first.fast ? 'N700S' : 'EF210';
    const model = g.models.findIndex((v) => v.code === code);
    const path = [first.a, ...ids.map((edge) => g.routes[edge].b)];
    return { name, first, model, path, price: g.quote(first, model) };
  };
  if (direct) return [step(goal.name, [place.edge])];
  if (id === 'seto') {
    const short = g.hubs.has('Kobe');
    const paths = [
      step('Shinkansen', [48, 41]),
      step('Port freight', short ? [33, 41] : [32, 33, 41]),
    ].filter(Boolean);
    return short ? paths.reverse() : paths;
  }
  return [];
}
