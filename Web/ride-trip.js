import { distanceOf, endpoints } from './rides.js';
import { routes, winterLine } from './routes.js';
import { profile } from './survey.js';
import { shortProfile } from './route-profile.js';

// A short outing keeps metres, braking and rail gauge at their usual scale.
// Only the distance between the named stops is compressed. A full survey is
// selectable before setting out and is retained for an unfinished journey.
export function rideTrip(book) {
  const { line: l, model: m, s } = book,
    r = routes[l.id],
    trip = book.start();
  const km = distanceOf(l.id, trip.full),
    [origin, destination] = endpoints(l);
  const local = !trip.full && shortProfile(r, km, l.reverse);
  const size = (city) =>
    ['Tokyo', 'Yokohama', 'Osaka', 'Nagoya', 'Kyoto', 'Sapporo', 'Hakata'].includes(city)
      ? 3
      : city === 'Shibecha'
        ? 0
        : 1;
  const load = Math.max(1, Math.round(m.capacity * (0.5 + 0.05 * ((l.id * 11 + l.rides * 3) % 9))));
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
    wetland: l.id === winterLine,
    track: 0,
    tracks: l.id === winterLine ? 1 : 2,
    ...(local || { profile: profile({ ...r, km }, l.reverse) }),
    path: r.path,
    start: size(origin),
    end: size(destination),
    industry: [0, 0],
    works: [0, 0],
    crowd: m.freight ? 0 : load,
    sky: s.sky,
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
