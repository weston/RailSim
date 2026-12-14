import { tiles } from './elevation.js';
import { winterLine } from './routes.js';

// Terrarium z7, quantized to 12 m with zero reserved for open water.
// Decode only the tiles crossed by the player's railway.
const cache = new Map();
export function elevation([lon, lat]) {
  const x = Math.floor(((lon + 180) * 32768) / 360) - 109 * 256;
  const y = Math.floor((1 - Math.asinh(Math.tan((lat * Math.PI) / 180)) / Math.PI) * 16384) - 45 * 256;
  if (x < 0 || x >= 2048 || y < 0 || y >= 2048) return -1;
  const index = (y >> 8) * 8 + (x >> 8);
  const height = tile(index)[(y & 255) * 256 + (x & 255)];
  return height ? (height - 1) * 12 : -1;
}
function tile(index) {
  if (!cache.has(index)) {
    const data = new Uint8Array(65536),
      source = atob(tiles[index]);
    let j = 0;
    for (let i = 0; i < source.length; i++) {
      const b = source.charCodeAt(i);
      if (b) data[j++] = b;
      else j += source.charCodeAt(++i);
    }
    cache.set(index, data);
  }
  return cache.get(index);
}

// One byte per cell. Hardware bilinear filtering joins neighboring tiles
// in the background landscape without loading the 3D layer on the map.
export function terrainGrid() {
  const pixels = new Uint8Array(2048 * 2048);
  for (let i = 0; i < tiles.length; i++) {
    const data = tile(i);
    for (let row = 0; row < 256; row++) {
      pixels.set(data.subarray(row * 256, (row + 1) * 256), ((i >> 3) * 256 + row) * 2048 + (i & 7) * 256);
    }
  }
  return pixels;
}
const km = (a, b) =>
  111.2 * Math.hypot((a[0] - b[0]) * Math.cos(((a[1] + b[1]) * Math.PI) / 360), a[1] - b[1]);
const mix = (p, q, f) => p.map((v, i) => v + (q[i] - v) * f);
export function coordinate(p) {
  return (
    Array.isArray(p) &&
    p.length === 2 &&
    p.every(Number.isFinite) &&
    p[0] >= 128 &&
    p[0] <= 146 &&
    p[1] >= 30 &&
    p[1] <= 46
  );
}
function smooth(points) {
  const path = [points[0]];
  for (let i = 1; i < points.length - 1; i++) {
    const p = points[i],
      a = mix(p, points[i - 1], 0.18),
      b = mix(p, points[i + 1], 0.18);
    for (let f = 0; f <= 1; f += 0.125) path.push(mix(mix(a, p, f), mix(p, b, f), f));
  }
  return path.concat([points.at(-1)]);
}
function distance(path) {
  return path.slice(1).reduce((sum, p, i) => sum + km(p, path[i]), 0);
}
export function sample(path) {
  const total = distance(path);
  let start = 0;
  const lengths = path.slice(1).map((p, i) => {
    const end = start + km(p, path[i]);
    start = end;
    return end;
  });
  return (f) => {
    const d = Math.max(0, Math.min(total, f * total));
    const i = lengths.findIndex((x) => x >= d);
    const s = lengths[i - 1] || 0;
    return mix(path[i], path[i + 1], (d - s) / (lengths[i] - s || 1));
  };
}
// Survey a proposed track before committing either money or geography.
export function survey(cities, id, plan, junction = id + 1, restoring = false) {
  const { a, b, way, fast } = plan;
  if (
    typeof a !== 'string' ||
    !Object.hasOwn(cities, a) ||
    typeof fast !== 'boolean' ||
    !Array.isArray(way) ||
    way.length > 12 ||
    !way.every(coordinate)
  )
    return null;
  const station = Array.isArray(b);
  if (station) {
    // The new national station may be beside a previously purchased
    // junction. Its opening must never invalidate that company's save.
    if (
      !coordinate(b) ||
      elevation(b) < 0 ||
      Object.entries(cities).some(([name, p]) => !(restoring && name === 'Shibecha') && km(p, b) < 4)
    )
      return null;
  } else if (typeof b !== 'string' || !Object.hasOwn(cities, b) || a === b) return null;
  const end = station ? b : cities[b];
  const points = [cities[a], ...way, end];
  const direct = km(points[0], end);
  if (direct < 4 || distance(points) > Math.min(900, direct * 2.1 + 18)) return null;
  for (let i = 1; i < points.length; i++) if (km(points[i - 1], points[i]) < 1) return null;
  const path = smooth(points),
    length = Math.ceil(distance(path) * 1.04);
  const at = sample(path);
  let bridges = 0,
    tunnels = 0;
  for (let i = 0; i < length; i++) {
    const h = elevation(at((i + 0.5) / length));
    if (h < 0) bridges++;
    else if (h > (fast ? 260 : 420)) tunnels++;
  }
  const price =
    Math.ceil(27 + (fast ? 1.04 : 0.63) * length + 1.45 * bridges + 1.15 * tunnels + (station ? 15 : 0)) *
    1000;
  const riders = Math.round(((station ? 2700 : 7900) / (1 + length / 360)) * (fast ? 1.35 : 1));
  const market = fast
    ? 'Express'
    : bridges > length * 0.18
      ? 'Port'
      : tunnels > length * 0.12
        ? 'Scenic'
        : 'City';
  return {
    id,
    name: fast ? 'Custom high-speed line' : 'Custom regional line',
    a,
    b: station ? 'Junction ' + junction : b,
    plan: { a, b, way, fast },
    km: length,
    price,
    rail: Math.ceil(price / 24000),
    market,
    fast,
    platform: fast ? 105 : 85,
    goods: fast ? 0 : Math.round(1300 / (1 + length / 400)),
    riders,
    limit: fast ? 285 : 120,
    path,
    bridges,
    tunnels,
  };
}

// One continuous, distance-indexed trace for the 3D streaming renderer.
// Curvature is softened for driving. Heights are a regional terrain proxy,
// never a claim to reproduce the engineering survey of an actual alignment.
export function profile(route, reverse) {
  const path = reverse ? [...route.path].reverse() : route.path;
  const at = sample(path),
    count = Math.ceil((route.km * 1000) / 160),
    out = [];
  for (let i = 0; i <= count; i++) {
    const f = i / count,
      p = at(f),
      a = at(f - 0.006),
      b = at(f + 0.006);
    const h = elevation(p);
    const heading = Math.atan2(b[1] - a[1], 0.8 * (b[0] - a[0]));
    const border = Math.min(i, count - i);
    let type = 0;
    if (border > 6) {
      if (h < 0) type = 1;
      if (h > (route.fast ? 260 : 420)) type = 2;
      // Both directions use the Aomori end to locate the undersea bore.
      const fromA = (reverse ? count - i : i) / count;
      if (route.id === 12 && fromA > 0.26 && fromA < 0.66) type = 2;
      // A segment begins at its near end. Mirror the complete interval
      // when approaching the Inland Sea from Takamatsu.
      const metres = 160 * (reverse ? count - i - 1 : i);
      if (route.id === 41 && metres >= 30240 && metres < 44800) type = 3;
      // Snowbanks, floodplain and the short Kushiro span have their own
      // terrain. A coarse land cell cannot locate a watercourse here.
      if (route.id === winterLine) type = 0;
    }
    const flank = [p[0] - 0.022 * Math.sin(heading), p[1] + 0.017 * Math.cos(heading)];
    const other = [p[0] + 0.022 * Math.sin(heading), p[1] - 0.017 * Math.cos(heading)];
    // Shizuoka scenery band, independent of the train's direction. This
    // selects the farm treatment, not precise surveyed boundaries of farms.
    const tea =
      type === 0 && border > 19 && p[0] > 138.61 && p[0] < 138.784 && p[1] > 35.103 && p[1] < 35.198;
    out.push([Math.max(0, h), heading, type, elevation(flank), elevation(other), tea]);
  }
  return out;
}
