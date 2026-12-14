import { rideKm, endpoints, firstLine } from './rides.js';
import { routes, winterLine } from './routes.js';
import { rideBends } from './ride-bends.js';
import { profile } from './survey.js';

// A short outing keeps metres, braking and rail gauge at their usual scale.
// Only the distance between the named stops is compressed. A full survey is
// selectable before setting out and is retained for an unfinished journey.
export function rideTrip(book) {
  const { line: l, model: m } = book,
    r = routes[l.id],
    trip = book.start();
  const km = rideKm(l.id, trip),
    [origin, destination] = endpoints(l);
  const terrain = profile({ ...r, km }, l.reverse);
  if (!trip.full) {
    const middle = Math.floor(terrain.length / 2);
    // A short crossing can fit a river span. The full Seto trip streams
    // the original six bridge sections and the archipelago.
    if ([firstLine, 2, 3, 41, 42].includes(l.id)) {
      for (const i of [middle - 1, middle]) terrain[i][2] = 1;
    } else if (l.id === 12 || l.id === 4 || l.id === 10) {
      for (const i of [middle - 2, middle - 1, middle, middle + 1]) terrain[i][2] = 2;
    }
  }
  const size = (city) =>
    ['Tokyo', 'Yokohama', 'Osaka', 'Nagoya', 'Kyoto', 'Sapporo', 'Hakata'].includes(city)
      ? 3
      : city === 'Shibecha'
        ? 0
        : 1;
  const load = Math.max(
    1,
    Math.round((m.rideCapacity ?? m.capacity) * (0.5 + 0.05 * ((l.id * 11 + l.rides * 3) % 9))),
  );
  return {
    trip,
    short: !trip.full,
    // A short Tokaido outing passes the Fuji viewpoint in Shizuoka.
    scenicFraction: l.id === 0 ? 127.336 / r.km : undefined,
    t: { model: book.models.indexOf(m), load },
    edge: l.id,
    reverse: l.reverse,
    origin,
    destination,
    limit: m.speed,
    km,
    service: r.name,
    code: m.code,
    seed: l.id + 1,
    bends: rideBends(r, km, trip.full),
    wetland: l.id === winterLine,
    track: 0,
    tracks: l.id === winterLine ? 1 : 2,
    profile: terrain,
    path: r.path,
    start: size(origin),
    end: size(destination),
    industry: [0, 0],
    works: [0, 0],
    crowd: m.freight ? 0 : load,
    sky: trip.sky,
    view: trip.view,
    platform: false,
    // Older saves only recorded speed. Keep their previous behaviour.
    running: trip.running ?? trip.speed > 0,
    resumeSpeed: trip.speed,
    progress: trip.position / (km * 1000),
    manifest: load + (m.freight ? ' t' : ' riders'),
    done: false,
  };
}
