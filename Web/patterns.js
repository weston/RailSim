import { routes as stock } from './routes.js';

// A circuit starts on the train's home line. The ordered edges must form
// a closed sequence of distinct stations. Direction is part of the schedule.
export function itinerary(ids, reverse = false, routes = stock) {
  if (!Array.isArray(ids) || ids.length < 3 || ids.length > routes.length || typeof reverse !== 'boolean')
    return null;
  if (reverse) ids = [ids[0], ...ids.slice(1).reverse()];
  const start = routes[ids[0]]?.[reverse ? 'b' : 'a'];
  let city = start;
  const result = [],
    seen = new Set();
  for (const id of ids) {
    const r = routes[id];
    if (!Number.isInteger(id) || !r || seen.has(city) || (r.a !== city && r.b !== city)) return null;
    const to = r.a === city ? r.b : r.a;
    seen.add(city);
    result.push({ id, from: city, to, reverse: city !== r.a });
    city = to;
  }
  return city === start ? result : null;
}

export function circuits(home, allowed, routes = stock) {
  // Shortest alternatives first. Search only the matching track family.
  const graph = new Map();
  for (const r of routes) {
    if (r.fast !== home.fast || !allowed(r) || r === home) continue;
    for (const name of [r.a, r.b]) {
      if (!graph.has(name)) graph.set(name, []);
      graph.get(name).push(r);
    }
  }
  const options = [],
    paths = [{ cities: [home.a, home.b], ids: [home.id] }];
  for (let i = 0; i < paths.length && i < 2500 && options.length < 6; i++) {
    const { cities, ids } = paths[i],
      last = cities.at(-1);
    for (const r of graph.get(last) || []) {
      const next = r.a === last ? r.b : r.a;
      if (next === home.a && ids.length >= 2) options.push([...ids, r.id]);
      else if (!cities.includes(next)) paths.push({ cities: [...cities, next], ids: [...ids, r.id] });
    }
  }
  return options;
}
