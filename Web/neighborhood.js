import { stations } from './route-stations.js';
import { districtAt } from './route-profile.js';

// Deterministic building lots in the same survey frame as the railway.
// One interleaved batch per city block, in metres, with no graphics API
// dependency. X along the local frontage and negative Y facing the street.
export const stride = 14;
const linear = Array.from({ length: 256 }, (_, i) =>
  i <= 10 ? i / 3294.6 : ((i / 255 + 0.055) / 1.055) ** 2.4,
);
export function citySeed(text) {
  let h = 2166136261;
  for (const ch of text) h = Math.imul(h ^ ch.codePointAt(0), 16777619);
  return h >>> 0;
}
function noise(seed) {
  let state = seed;
  return () => {
    state = (state + 0x6d2b79f5) | 0;
    let n = state;
    n = Math.imul(n ^ (n >>> 15), n | 1);
    n ^= n + Math.imul(n ^ (n >>> 7), n | 61);
    return ((n ^ (n >>> 14)) >>> 0) / 4294967296;
  };
}

const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
const scale = (a, v) => a.map((x) => x * v);
const unit = (a) => scale(a, 1 / Math.hypot(...a));
const iron = 0x47535c,
  trim = 0xabb1b2,
  slab = 0x847d74,
  plant = 0x888e8b;
const glass = [0x7796a8, 0x688694, 0x62798e, 0x8da2b6, 0x81a29e];
const tiles = [0x958171, 0xb3a58f, 0x767b80, 0xbebcb3, 0x92938f, 0x8b7776, 0xac9e91, 0x726963];
const pick = (rng, items) => items[Math.floor(rng() * items.length)];
const styles = {
  wall: 0,
  curtain: 1,
  office: 2,
  home: 3,
  shop: 4,
  grille: 5,
  lamp: 6,
  sign: 7,
  masonry: 8,
  fence: 9,
};

// Every corner contains position, normal, tint, facade coordinates,
// use, stable seed and occlusion. Derivatives keep fine lines antialiased.
class Block {
  vertices = [];
  indices = [];
  lights = [];
  buildings = 0;
  constructor(fittedSigns) {
    this.fittedSigns = fittedSigns;
  }
  frame(frames, s, y, side) {
    const f = s / 8,
      i = Math.min(19, Math.floor(f)),
      off = 1 + i * 6;
    const at = (k) => frames[off + k] + (frames[off + k + 6] - frames[off + k]) * (f - i);
    const lx = at(3),
      ly = at(4);
    this.x = at(0) + y * lx;
    this.y = at(1) + y * ly;
    this.z = at(2) - 1.06;
    this.a = ly * side;
    this.b = -lx * side;
  }
  vertex(x, y, z, nx, ny, nz, rgb, u, v, kind, seed, occlusion = 1) {
    const a = this.a,
      b = this.b;
    this.vertices.push(
      this.x + a * x - b * y,
      this.y + b * x + a * y,
      this.z + z,
      a * nx - b * ny,
      b * nx + a * ny,
      nz,
      linear[(rgb >> 16) & 255],
      linear[(rgb >> 8) & 255],
      linear[rgb & 255],
      u,
      v,
      kind,
      seed,
      occlusion,
    );
  }
  lamp(x, y, z, color, size) {
    const a = this.a,
      b = this.b;
    this.lights.push(
      this.x + a * x - b * y,
      this.y + b * x + a * y,
      this.z + z,
      linear[(color >> 16) & 255],
      linear[(color >> 8) & 255],
      linear[color & 255],
      size,
    );
  }
  quad(a, b, c, d, n, color, kind = 0, seed = 0, u = 1, v = 1, occlusion = 1) {
    const i = this.vertices.length / stride;
    this.vertex(...a, ...n, color, 0, 0, kind, seed, occlusion);
    this.vertex(...b, ...n, color, u, 0, kind, seed, occlusion);
    this.vertex(...c, ...n, color, u, v, kind, seed);
    this.vertex(...d, ...n, color, 0, v, kind, seed);
    this.indices.push(i, i + 1, i + 2, i, i + 2, i + 3);
  }

  // A clipped footprint gives towers a second reflective face at their
  // corners. Foundation and roof use different tones to anchor the shell.
  shell(x, y, z, w, d, h, color, kind = 0, seed = 0, levels = 1, pitch = 2.6, cut = 0, ao = 0.78) {
    const l = x - w * 0.5,
      r = x + w * 0.5,
      f = y - d * 0.5,
      k = y + d * 0.5,
      top = z + h;
    const path = cut
      ? [
          [l + cut, f],
          [r - cut, f],
          [r, f + cut],
          [r, k - cut],
          [r - cut, k],
          [l + cut, k],
          [l, k - cut],
          [l, f + cut],
        ]
      : [
          [l, f],
          [r, f],
          [r, k],
          [l, k],
        ];
    const num = path.length;
    for (let i = 0; i < num; i++) {
      const [x1, y1] = path[i],
        [x2, y2] = path[(i + 1) % num];
      const dx = x2 - x1,
        dy = y2 - y1,
        len = Math.hypot(dx, dy);
      const columns = kind === styles.sign ? 1 : Math.max(1, Math.round(len / pitch));
      const tone = kind === styles.sign || kind === styles.lamp ? seed : seed + i * 7;
      this.quad(
        [x1, y1, z],
        [x2, y2, z],
        [x2, y2, top],
        [x1, y1, top],
        [dy / len, -dx / len, 0],
        color,
        kind,
        tone,
        columns,
        levels,
        ao,
      );
    }
    const offset = this.vertices.length / stride;
    for (const [a, b] of path)
      this.vertex(a, b, top, 0, 0, 1, color, a / 2, b / 2, kind === styles.lamp ? kind : 0, seed, 0.87);
    for (let i = 1; i + 1 < num; i++) this.indices.push(offset, offset + i, offset + i + 1);
  }
  // On short rides the artwork is the face of the sign. A metal panel
  // just 6 mm behind it would flicker from the far end of the station.
  sign(x, y, z, w, d, h, shop, offset) {
    const projecting = w < d,
      l = x - w / 2,
      r = x + w / 2,
      front = y - d / 2,
      back = y + d / 2,
      top = z + h;
    const label = (a, b, c, e, normal) => this.quad(a, b, c, e, normal, 0xffffff, styles.sign, shop);
    const panel = (a) => label([l, a, z], [r, a, z], [r, a, top], [l, a, top], [0, -1, 0]);
    const blade = (p, a, b, high, side) =>
      label([p, a, high], [p, a, z], [p, b, z], [p, b, high], [side, 0, 0]);

    // Keep the original box and inset decals on the full survey.
    if (!this.fittedSigns) {
      this.shell(x, y, z, w, d, h, iron);
      if (!projecting) return panel(front - offset);
      for (const s of [-1, 1]) blade(x + s * (w / 2 + offset), back - 0.02, front + 0.02, top - 0.02, s);
      return;
    }
    this.quad([l, front, top], [r, front, top], [r, back, top], [l, back, top], [0, 0, 1], iron);
    this.quad([r, back, z], [l, back, z], [l, back, top], [r, back, top], [0, 1, 0], iron);
    if (projecting) {
      // Lettering runs down the blade. Wind the opposite faces in
      // opposite directions so both can be read from a passing train.
      blade(l, back, front, top, -1);
      blade(r, front, back, top, 1);
      this.quad([l, front, z], [r, front, z], [r, front, top], [l, front, top], [0, -1, 0], iron);
    } else {
      panel(front);
      this.quad([l, back, z], [l, front, z], [l, front, top], [l, back, top], [-1, 0, 0], iron);
      this.quad([r, front, z], [r, back, z], [r, back, top], [r, front, top], [1, 0, 0], iron);
    }
  }
  bar(a, b, width, color, kind = 0) {
    const forward = unit([b[0] - a[0], b[1] - a[1], b[2] - a[2]]);
    const right = unit(cross(forward, Math.abs(forward[2]) > 0.9 ? [0, 1, 0] : [0, 0, 1]));
    const up = cross(forward, right);
    const axes = [right, up, scale(right, -1), scale(up, -1)];
    const point = (origin, n, q) => [0, 1, 2].map((i) => origin[i] + (n[i] + q[i]) * width * 0.5);
    for (let i = 0; i < 4; i++) {
      const n = axes[i],
        next = axes[(i + 1) % 4],
        prior = axes[(i + 3) % 4];
      this.quad(point(a, n, prior), point(a, n, next), point(b, n, next), point(b, n, prior), n, color, kind);
    }
  }
  finish() {
    return {
      vertices: new Float32Array(this.vertices),
      indices:
        this.vertices.length / stride > 65535 ? new Uint32Array(this.indices) : new Uint16Array(this.indices),
      lights: new Float32Array(this.lights),
      buildings: this.buildings,
    };
  }
}

// Lift machine rooms, suspended chillers, copper ducts and edge beacons.
function rooftop(b, rng, w, d, h, high, detail) {
  const width = w * (0.26 + 0.22 * rng()),
    depth = d * 0.42;
  const height = high ? 6 + rng() * 6 : 1.9 + rng() * 2;
  b.shell(-w * 0.14, 1, h, width, depth, height, high ? iron : plant, styles.grille);
  b.shell(-w * 0.14, 1, h + height, width + 0.46, depth + 0.44, 0.28, trim);
  if (!detail) return;
  const units = Math.max(1, Math.floor((d * 0.73) / 3.5));
  for (let i = 0; i < units; i++) {
    const y = 2.97 * i - d * 0.33;
    b.shell(w * 0.27, y, h, w * 0.22, 2.4, 1.58, trim, styles.grille);
    b.shell(w * 0.27, y, h + 1.58, w * 0.14, 1.75, 0.13, iron);
  }
  if (high) {
    b.bar([-1, 1, h + height], [-1, 1, h + height + 6], 0.23, plant);
    for (const side of [-1, 1]) {
      b.shell(side * (w / 2 - 2), 1, h, 0.22, 0.22, 1.6, iron);
      b.shell(side * (w / 2 - 2), 1, h + 1.6, 0.33, 0.33, 0.44, 0xff3124, styles.lamp);
      b.lamp(side * (w / 2 - 2), 1, h + 2.06, 0xff2b1c, 2.8);
    }
  }
}

function tower(b, rng, width, d, levels, detail) {
  const family = rng(),
    wall = pick(rng, tiles),
    seed = Math.floor(237 * rng());
  const surface = pick(rng, glass);
  const curtain = family > 0.39;
  const crown = rng() > 0.42;
  const lobby = 5.2,
    base = 7.9;
  const cut = curtain && rng() > 0.4 ? Math.min(width * 0.11, 2.4) : 0;
  const step = curtain ? 3.84 : 3.65;
  const real = levels * step,
    roof = real + base;
  b.buildings++;
  b.shell(0, 0, -1, width + 2, d + 2, 1.35, slab);
  b.shell(0, 0, 0.35, width, d, lobby, surface, styles.shop, seed, 1, 2.25, cut, 0.48);
  b.shell(0, 0, lobby + 0.35, width + 1, d + 1, base - lobby - 0.35, wall, styles.grille, seed, 1, 2, cut);
  b.shell(
    0,
    0,
    base,
    width,
    d,
    real,
    curtain ? surface : wall,
    curtain ? styles.curtain : styles.office,
    seed,
    levels,
    curtain ? 1.85 : 2.2,
    cut,
    0.44,
  );
  if (detail && rng() > 0.52) {
    const fins = Math.max(4, Math.round((width - 2 * cut) / 5));
    for (let f = 0; f <= fins; f++) {
      const x = (f / fins - 0.5) * (width - 2 * cut - 0.45);
      b.shell(x, -d * 0.5 - 0.05, base, 0.34, 0.55, real + 0.2, trim);
    }
  } else if (detail || levels > 25) {
    for (let j = 9; j < levels; j += 10)
      b.shell(0, 0, base + j * step - 0.9, width + 0.56, d + 0.56, 1.1, iron, styles.grille, seed, 1, 2, cut);
  }
  b.shell(0, 0, roof, width + 0.4, d + 0.4, 0.58, trim, 0, seed, 1, 1, cut);
  if (crown) {
    const top = levels > 22 ? 6 : 3.2;
    b.shell(0, 0, roof + 0.58, width - 0.1, d - 0.1, top, iron, styles.grille, seed, 1, 3, cut);
    b.shell(
      0,
      0,
      roof + top + 0.58,
      width,
      d,
      0.53,
      rng() > 0.5 ? 0xffbe74 : 0xc7ebff,
      styles.lamp,
      2,
      1,
      2,
      cut,
    );
  }
  rooftop(b, rng, width, d, roof + 0.6, levels > 17, detail);
}

// Mixed-use frontage. The storefront signs share an atlas with hotels,
// small clinics and cafes. The glass is recessed behind balcony slabs.
function frontage(b, rng, w, d, levels, detail, retail) {
  const wall = pick(rng, tiles),
    seed = Math.floor(137 * rng()),
    style = rng();
  const step = 3.17,
    first = 3.88,
    h = first + levels * step,
    front = -d / 2;
  const shop = Math.floor(rng() * 16),
    hotel = style > 0.77;
  const residents = !hotel && style > 0.2;
  const awning = pick(rng, [0xad362f, 0x244566, 0x264639, 0x5a3130, 0xa0643e]);
  b.buildings++;
  b.shell(0, 0, -1.4, w + 0.18, d + 0.12, 1.6, slab);
  b.shell(
    0,
    0,
    0.2,
    w,
    d,
    first - 0.2,
    retail ? 0x839193 : wall,
    retail ? styles.shop : styles.office,
    seed,
    1,
    2.75,
    0,
    0.57,
  );
  b.shell(
    0,
    0,
    first,
    w,
    d,
    levels * step,
    wall,
    residents ? styles.home : styles.office,
    seed,
    levels,
    hotel ? 3.25 : 2.58,
    0,
    0.51,
  );
  b.shell(0, 0, h, w + 0.47, d + 0.48, 0.42, trim);
  if (detail) {
    if (retail) {
      const cover = Math.min(13, w - 0.36);
      b.shell(0, front - 0.61, 3.41, w + 0.05, 1.4, 0.27, awning);
      b.sign(0, front - 0.41, 2.76, cover, 0.83, 1.11, shop, 0.015);
      if (rng() > 0.52) {
        const x = w / 2 - 0.45,
          z = first + levels * step * 0.26;
        b.sign(x, front - 0.78, z - 2, 0.32, 1.46, 5.1, shop, 0.006);
      }
    }
    for (const side of [-1, 1]) {
      b.shell(side * (w / 2 - 0.24), front - 0.14, 0, 0.42, 0.55, h, wall);
      b.shell(side * (w / 2 + 0.16), 2, 0.28, 0.18, 0.22, h - 0.5, plant);
    }
    if (residents) {
      const pale = rng() > 0.47;
      for (let j = 0; j < levels; j++) {
        const floor = first + j * step;
        b.shell(0, front - 0.57, floor - 0.15, w, 1.34, 0.21, trim);
        b.shell(0, front - 1.17, floor, w, 0.11, 0.9, pale ? 0xbab6ac : 0x617282);
        b.shell(0, front - 1.17, floor + 1, w, 0.09, 0.085, iron);
      }
    }
    if (hotel) {
      b.shell(w * 0.27, front - 0.15, first, w * 0.16, 0.46, levels * step, iron, styles.grille);
      b.shell(0, 0, h + 0.3, w * 0.9, d * 0.95, 0.31, iron);
    }
    if (levels > 2 && rng() > 0.46) {
      const width = Math.min(w * 0.82, 12),
        height = width * 0.3;
      const y = front + 1.4;
      for (const side of [-1, 1]) b.shell(side * width * 0.37, y, h, 0.28, 0.19, 1.28, iron);
      b.sign(0, y, h + 0.84, width, 0.38, height, shop, 0.02);
    }
  }
  rooftop(b, rng, w, d, h + 0.42, false, detail && levels >= 3);
}

// Keep the same lots at a terminal regardless of which route the player
// rides in on. A block is indexed away from the platform in either view.
export function neighborhood(frames, run, id, light = false) {
  if (!frames?.[0]) return null;
  const end = run.km * 1000;
  const reverse = id * 160 + 80 > end * 0.5;
  const station = reverse ? run.destination : run.origin;
  const district = districtAt(run, id);
  const density = district === 'town' ? 1 : reverse ? run.end : run.start;
  const industrial = run.industry?.[+reverse] || 0;
  const b = new Block(!!run.scenery);
  const origin = reverse ? end - id * 160 : 0;
  const blocks = reverse ? [Math.floor(origin / 160) - 1, Math.floor(origin / 160)] : [id];
  const industrialBlock = reverse ? Math.floor(end / 160) - id : id;
  for (const side of [-1, 1]) avenues(b, frames, side, run.tracks > 1 && side === 1 ? 12 : 0, light, id);
  // Low houses and windbreaks on the two rural approaches use the
  // same instancing as the rest of the northern countryside.
  if (district === 'hamlet') return b.finish();
  for (const block of blocks) {
    const inTown = Math.abs(block) < 3 + 2 * density;
    const rank = inTown ? density : Math.min(1, density);
    const scale = Math.max(0, 1 - Math.abs(block) / Math.max(4, 5 + rank * 1.5));
    const hub = ['Tokyo', 'Osaka', 'Nagoya', 'Yokohama'].includes(station);
    const busy = rank > 2 && scale > 0.25;
    const peak = busy && scale > 0.45;
    const cityHash = citySeed(inTown ? station : station + run.seed);
    for (const side of [-1, 1]) {
      const parity = reverse ? -side : side;
      const seed = cityHash ^ Math.imul(block + 1, 98741) ^ Math.imul(parity, 0x6372ff37);
      const pad = run.tracks > 1 && side === 1 ? 12 : 0;
      const mill = run.works?.[+reverse] ?? 0;
      const index = industrialBlock - (mill ? 2 : 0);
      const yard = side === -1 && ((mill && block === 0) || (index >= 0 && index < industrial));
      const anchor = (s, y) => {
        const x = reverse ? origin - (block * 160 + s) : s;
        if (x < 0 || x >= 160) return false;
        b.frame(frames, x, side * (pad + y), side);
        return true;
      };
      const lots = 8;
      const forecourt = run.scenery && block === 0 && stations[station]?.[0] === parity;
      for (let i = 0; i < lots && !yard; i++) {
        if (forecourt && i >= 2) continue;
        const rng = noise(seed ^ Math.imul(i + 1, 0x5f3729ce));
        const w = 160 / lots,
          d = 10 + rng() * 5;
        const centre = (i + 0.5) * w;
        if (!anchor(centre, 27.8 + d / 2 + rng() * 1.6)) continue;
        const floors = 1 + Math.floor(rng() * (2 + rank * 0.86));
        if (peak && i % 3 === 0 && rng() > 0.44) {
          tower(b, rng, w - 4, d, floors + 3, !light);
        } else {
          frontage(b, rng, w * (0.61 + rng() * 0.3), d, floors, true, rank > 1 || rng() > 0.42);
        }
      }
      // Inner streets and a further ring of towers. The foreground and
      // skyline share a batch even though each has different detail levels.
      for (let row = 0; row < (peak ? 4 : busy ? 3 : rank > 0 ? 2 : 1); row++) {
        if (yard && row < 2) continue;
        const industrialFringe = mill && side === -1 && Math.abs(block) <= 1;
        if (industrialFringe && block === 0 && row === 2) continue;
        const count = [5, 4, 3, 2][row];
        for (let i = 0; i < count; i++) {
          const rng = noise(seed ^ Math.imul(18 + row * 8 + i, 0xa511e9b3));
          const w = 160 / count;
          const high = peak && row >= 1 && rng() < 0.44 + scale * 0.32;
          const levels = industrialFringe
            ? 2 + Math.floor(rng() * 4)
            : high
              ? Math.floor((5 + rng() * 22) * scale + (hub ? 12 : 3))
              : 1 + Math.floor(rng() * (2 + rank * 1.81));
          const d = [18, 25, 35, 40][row] * (0.86 + rng() * 0.23);
          if (!anchor((i + 0.5) * w, [59, 97, 152, 224][row] + rng() * 4)) continue;
          const width = w * (0.59 + rng() * 0.24);
          if ((!industrialFringe && high) || (busy && levels >= 6))
            tower(b, rng, width, d, levels, !light && row < 2);
          else frontage(b, rng, width, d, levels, false, false);
        }
      }
    }
  }
  return b.finish();
}

// Follow the surveyed sidewalk all the way across a streaming seam.
// Wires sag between spans. Road lights use the matching 32 m UV phase.
function avenues(b, frames, side, pad, light, id) {
  const rgb = 0xb8bec0;
  for (let i = 0; i < 20; i++) {
    const s = i * 8;
    b.frame(frames, s, 0, side);
    const y = pad + 10;
    if (i % 4 === 0) b.lamp(0, pad + 13.55, 8.73, 0xffe2bd, 3.5);
    if (i % 4 === 2) {
      // Utility mast outside the traffic lanes, with arms, insulators,
      // distribution switchboard and a transformer canister.
      const pole = pad + 21.43;
      b.shell(0, pole, 0.24, 0.33, 0.33, 10.64, 0x83817e);
      b.shell(0, pole, 8.1, 0.17, 2.28, 0.13, iron);
      b.shell(0, pole, 10.33, 0.17, 2.38, 0.14, iron);
      b.shell(0.27, pole - 0.73, 6.2, 0.68, 0.64, 1.33, plant, styles.grille);
      b.shell(0.27, pole - 0.73, 7.53, 0.74, 0.7, 0.12, trim);
      if (!light) {
        for (let j = 0; j < 3; j++) b.shell(0, pole + (j - 1) * 0.91, 10.47, 0.17, 0.17, 0.33, trim);
        b.shell(0, pole - 0.25, 1.65, 0.44, 0.17, 1.44, 0xb8ac8e);
      }
    }
    if (i % 5 === 1) {
      b.shell(-1.12, y - 1.1, 0.15, 0.85, 0.6, 1.87, 0x859090);
      b.shell(-1.12, y - 1.1, 2.01, 0.94, 0.71, 0.095, trim);
      b.shell(-1.12, y - 1.41, 1.31, 0.61, 0.03, 0.37, iron, styles.grille);
      b.shell(0, y - 0.23, 1.09, 0.64, 0.04, 0.48, 0xf7cc56);
      b.shell(0, y - 0.26, 1.26, 0.48, 0.02, 0.12, 0x382e24);
    }
    if (!light && i % 3 === 0) b.shell(0, pad + 20.81, 0.249, 1.38, 0.29, 0.025, iron, styles.grille);
    const local = (x, dy, h) => {
      const t = x / 8,
        j = Math.min(19, Math.floor(t)),
        offset = j * 6 + 1;
      const at = (k) => frames[offset + k] + (frames[offset + k + 6] - frames[offset + k]) * (t - j);
      return [at(0) + at(3) * side * (pad + dy), at(1) + at(4) * side * (pad + dy), at(2) + h];
    };
    Object.assign(b, { x: 0, y: 0, z: 0, a: 1, b: 0 });
    const path = (dy, z, w, col, off = 0) => b.bar(local(s, dy, z), local(s + 8, dy, z + off), w, col);
    path(9.85, 0.75, 0.11, iron);
    path(9.85, 1.91, 0.08, rgb);
    if (!light) path(9.85, 1.21, 0.037, trim);
    for (let j = 0; j < 8; j += light ? 4 : 2)
      b.bar(local(s + j, 9.85, 0.58), local(s + j, 9.85, 1.94), 0.065, trim);
    for (const height of [7.12, 9.78]) {
      const sag = (k) => 0.46 * Math.sin((Math.PI * ((k + 2) % 4)) / 4);
      for (const dy of light ? [21.43] : [20.52, 21.43, 22.34]) {
        const z = height - sag(i);
        path(dy, z, 0.021, 0x303436, sag(i) - sag(i + 1));
      }
    }
    // Curb, gutter and pedestrian guard rail. Leave gaps at driveways.
    path(21.02, -0.74, 0.18, rgb);
    if ((id * 20 + i + 45) % 5) {
      path(21.16, 0.07, 0.082, trim);
      for (let j = 0; j < 8; j += 4)
        b.bar(local(s + j, 21.16, -0.76), local(s + j, 21.16, 0.08), 0.075, iron);
    }
  }
}
