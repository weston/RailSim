import { winterLine } from './routes.js';

// A point on a real service, in kilometres from the route's first stop.
// Poses are in the cab's local frame. Reverse travel has its own composition.
export const places = [
  {
    id: 'fuji',
    name: 'Mount Fuji',
    short: 'Mt Fuji',
    region: 'Shizuoka',
    edge: 0,
    km: 127.336,
    radius: 4,
    sky: 0,
    angles: [
      [4, 31, 3.1, -1.835, 0.048, 43],
      [-4, -35, 3.2, 1.562, 0.053, 43],
    ],
    portrait: [
      [4, 31, 3.1, -1.75, 0.048, 43],
      [-4, -35, 3.2, 1.562, 0.053, 43],
    ],
  },
  {
    id: 'tokyo',
    name: 'Tokyo lights',
    short: 'Tokyo',
    region: 'Tokyo',
    edge: 0,
    km: 0.364,
    radius: 1.25,
    sky: 2,
    angles: [
      [8, 11, 3.9, -2.5, -0.01, 62],
      [7, 5.5, 2, -2.75, 0.064, 56],
    ],
  },
  {
    id: 'seto',
    name: 'Great Seto Bridge',
    short: 'Seto',
    region: 'Inland Sea',
    edge: 41,
    km: 39.43,
    radius: 4.15,
    sky: 1,
    angles: [
      [-172, 213, 24, -0.6, -0.14, 63],
      [167, -209, 23, 2.633, -0.114, 57],
    ],
    portrait: [
      [-218, 237, 16, -0.61, -0.109, 74],
      [171, -222, 16, 2.62, -0.109, 64],
    ],
  },
  {
    id: 'winter',
    name: 'Kushiro River',
    short: 'Kushiro',
    region: 'Hokkaido',
    edge: winterLine,
    km: 1.302,
    radius: 0.079,
    sky: 0,
    angles: [
      [16, 28, 2.42, -2.398, -0.032, 57],
      [25, 33, 3.28, -2.405, -0.056, 49],
    ],
    portrait: [
      [34, 46, 2.42, -2.394, -0.023, 50],
      [34, 46, 2.42, -2.394, -0.023, 50],
    ],
  },
];

export const placeById = (id) => places.find((v) => v.id === id);
export function pose(id, reverse, aspect) {
  const spot = placeById(id);
  if (!spot) return;
  const angles = spot.portrait && aspect < 0.59 ? spot.portrait : spot.angles;
  return angles[+reverse];
}
export function atPlace(g, t, id) {
  const spot = placeById(id);
  if (!spot || t.waiting || spot.edge !== t.edge) return false;
  const x = t.precise ?? t.ticks / t.duration;
  return Math.abs((t.reverse ? 1 - x : x) * g.routes[t.edge].km - spot.km) <= spot.radius;
}
export function tours(t, spot) {
  return t.edge === spot.edge || (t.stops || t.loop)?.some((v) => v.id === spot.edge);
}

export function validPostcards(album, clock, models) {
  if (album === undefined) return true;
  if (!Array.isArray(album) || album.length > places.length) return false;
  const seen = new Set();
  for (const card of album) {
    if (
      !card ||
      !placeById(card.id) ||
      seen.has(card.id) ||
      !Number.isSafeInteger(card.clock) ||
      card.clock < 0 ||
      card.clock > clock ||
      !Number.isInteger(card.model) ||
      !models[card.model] ||
      !Number.isInteger(card.sky) ||
      card.sky < 0 ||
      card.sky > 4 ||
      typeof card.thumb !== 'string' ||
      card.thumb.length > 49152 ||
      !/^data:image\/jpeg;base64,\/9j\/[a-zA-Z0-9+/]+={0,2}$/.test(card.thumb)
    )
      return false;
    seen.add(card.id);
  }
  return true;
}

export function stamp(g, t, sky, thumb) {
  const spot = places.find((p) => atPlace(g, t, p.id) && (p.id !== 'tokyo' || sky === 2));
  if (!spot) return null;
  const card = { id: spot.id, clock: g.s.clock, model: t.model, sky, thumb };
  if (!validPostcards([card], g.s.clock, g.models)) return null;
  const album = (g.s.album ??= []);
  const index = album.findIndex((v) => v.id === spot.id);
  if (index < 0) {
    album.push(card);
    g.s.rail++;
  } else album[index] = card;
  return { spot, first: index < 0 };
}
