import { rideKm, endpoints, firstTrain } from './rides.js';
import { routes, winterLine } from './routes.js';
import { rideBends } from './ride-bends.js';
import { profile } from './survey.js';
import { shortProfile, stationReach } from './route-profile.js';

// A short outing keeps metres, braking and rail gauge at their usual scale.
// Only the distance between the named stops is compressed. A full survey is
// selectable before setting out and is retained for an unfinished journey.
export function rideTrip(book) {
  const { line: l, model: m } = book,
    r = routes[l.id],
    trip = book.start();
  const km = rideKm(l.id, trip),
    [origin, destination] = endpoints(l);
  const bends = rideBends(r, km, trip.full);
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
    bends,
    wetland: l.id === winterLine,
    track: 0,
    ...(trip.full
      ? { profile: profile(r, l.reverse), tracks: l.id === winterLine ? 1 : 2 }
      : shortProfile(r, km, l.reverse, stationReach(km, m, book.models, firstTrain), bends)),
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
