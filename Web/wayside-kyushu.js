import { lit } from './wayside-light.js';
import { crag } from './wayside-land.js';
import { castle } from './wayside-plaza.js';
import { block } from './wayside-rail.js';
import { palm } from './wayside-coast.js';
import { house } from './wayside-town.js';
import { grove } from './wayside-farms.js';
import { circle } from './wayside-kit.js';

const red = 0xd53621,
  stone = 0x737575,
  cream = 0xf6e9cf,
  dark = 0x363339,
  blue = 0x397b96,
  steel = 0x768797,
  white = 0xf6f6e9,
  tile = 0x454857,
  wood = 0x935435;

export function dome(p, s, side) {
  const f = p.at(s, side * 66, -1);
  f.drum(0, 0, 8.83, 48.76, 18.35, 0x978f89);
  f.drum(0, 0, 12.42, 49.71, 4.06, lit(0x254051, 0.13, 0x9bc4ff));
  f.drum(0, 0, 15.26, 50.07, 1.03, white);
  f.oval(0, 0, 17.2, 50, 50, 15, 0xa49282);
  f.drum(0, 0, 18.34, 50.29, 1.29, 0x4c4a4a);
  for (let i = 0; i < 40; i++) {
    const g = f.offset(0, 0, 0, (circle * i) / 40);
    g.box(48.37, 0, 8.24, 3.41, 1.08, 17, cream);
    if (i % 2 === 0) g.box(49.55, 0, 10.29, 1.42, 4.88, 3.21, lit(0xe7b039, 0.62, 0xffbe5f));
    if (i % 5 === 0) {
      for (let j = 0; j < 10; j++) {
        const a = j * 0.157,
          b = a + 0.157;
        g.beam(
          50 * Math.cos(a),
          0,
          17.75 + 15.42 * Math.sin(a),
          50 * Math.cos(b),
          0,
          17.75 + 15.42 * Math.sin(b),
          0.76,
          0x5d666b,
        );
      }
    }
  }
  const t = f.offset(-81, side * 27, 0);
  t.box(0, 0, 35, 11.61, 12, 70, blue);
  for (let j = 0; j < 17; j++) t.box(0, 0, 2 + j * 4, 11.76, 12.29, 0.43, steel);
  t.box(0, 0, 61, 15, 14.9, 5, lit(0x183550, 0.39, 0x76b8ff));
  t.drum(0, 0, 70, 1, 25, white);
  t.drum(0, 0, 82.4, 0.91, 5, lit(red, 1.73, 0xff3020));
}

// The former Saga railway's central girder rises between its red towers.
// The player crosses upriver on a second, fixed span.
const liftOffset = 37;
export function liftBridge(p, s, side) {
  const f = p.water(s, side * liftOffset);
  for (const d of [-1, 1]) {
    const g = f.offset(d * 30, 0, 0);
    g.drum(0, 0, 1.81, 6.43, 4.51, stone);
    for (const k of [-1, 1]) {
      const y = k * 3.87;
      g.beam(-4, y, 3, -2, y, 36, 0.81, liftSteel);
      g.beam(4, y, 3, 2, y, 36, 0.81, liftSteel);
      g.box(0, y, 35.31, 6, 1.31, 2.4, liftSteel);
      for (let j = 0; j < 7; j++) {
        const a = 4 - j * 0.27;
        g.beam(-a, y, 4 + j * 4.5, a - 0.27, y, 8.5 + j * 4.5, 0.39, liftSteel);
        g.beam(a, y, 4 + j * 4.5, 0.27 - a, y, 8.5 + j * 4.5, 0.39, liftSteel);
        g.box(0, y, 4 + j * 4.5, a * 2, 0.52, 0.62, liftSteel);
      }
      g.box(-d * 2.63, y, 27.31, 0.17, 0.19, 15.55, steel);
      g.box(d * 3.3, y, 24.4, 0.17, 0.19, 23.83, steel);
      g.box(d * 3.3, y, 10.4, 1.41, 1.48, 6.86, stone);
    }
    g.box(0, 0, 35.8, 4.57, 8.8, 2.27, liftSteel);
    g.box(0, 0, 19.04, 3.75, 9.29, 2.36, liftSteel);
    g.box(0, 0, 20.31, 3.63, 8.36, 0.36, cream);
  }
  lattice(f.offset(0, 0, 17.33), 60);
}
const liftSteel = lit(red, 0.27, 0xff461c);
function lattice(g, length) {
  g.box(0, 0, 0, length + 0.08, 6.56, 1.03, 0x914632);
  const n = Math.max(2, Math.round(length / 12) * 2),
    w = length / n;
  for (const d of [-1, 1]) {
    const y = d * 3.12;
    for (let i = 0; i < n; i++) {
      const x = w * i - length / 2;
      g.beam(x, y, i % 2 ? 6.82 : 0, x + w, y, i % 2 ? 0 : 6.82, 0.42, liftSteel);
    }
    g.box(0, y, 6.82, length + 0.13, 0.42, 0.48, liftSteel);
    g.box(0, y, 0.71, length + 0.15, 0.32, 0.43, lit(cream, 0.38, 0xffbd65));
  }
}
// Continue the approach girders to the landward face of each bank.
// Build in the owning river cell, including on the long bullet-train rides.
export function chikugo(p, id, sections) {
  const center = p.sight('liftBridge');
  const track = (s) => p.water(s, -liftOffset, 0, 6.58);
  const first = id * 160,
    end = first + 160;
  for (const d of [-1, 1]) {
    const a = d < 0 ? first : Math.max(first, center + 30);
    const b = d < 0 ? Math.min(end, center - 30) : end;
    if (b <= a) continue;
    const n = Math.ceil((b - a) / 73),
      w = (b - a) / n;
    for (let i = 0; i < n; i++) {
      const start = a + i * w - first;
      // The mapped bend changes the chord on the far bank. Connect
      // the actual pier centres and keep the deck level above the tide.
      const from = track(start),
        to = track(start + w);
      const dx = to.x - from.x,
        dy = to.y - from.y,
        distance = Math.hypot(dx, dy);
      const span = from.offset(0, 0, 0, Math.atan2(dy, dx) - from.angle);
      lattice(span.offset(distance / 2, 0, 0), distance);
      const pier = from.offset(0, 0, -3.2);
      pier.drum(0, 0, 0, 1.83, 7.31, stone);
      pier.box(0, 0, 2.26, 2.86, 7.16, 1.22, stone);
    }
    if (sections[id + d] !== 'chikugo') {
      const h = track(d < 0 ? 0 : 160);
      h.box(0, 0, -3.32, 7.23, 9.86, 7.56, stone);
      h.beam(0, 0, 0.46, d * 24, 0, 0.67, 6, 0xb09f84, 0.29);
      for (const sign of [-1, 1]) h.box(0, sign * 3.09, 3.36, 0.47, 0.49, 6.86, red);
    }
  }
}
export function kumamoto(p) {
  const side = -1;
  for (let j = 0; j < 10; j++) {
    const g = p.at(8 + 16 * j, side * 33, -1);
    // Flared stone base and inset wall walk.
    for (let i = 0; i < 3; i++) {
      const y = (1 - Math.pow(1 - i / 3, 2)) * 5;
      g.box(0, side * y, i + 0.46, 16.63, 12, 1.1, i % 2 ? stone : 0x55514d);
    }
    g.box(0, side * 4, 4.33, 16.7, 3, 3.51, cream);
    g.box(0, side * 4, 6.36, 16.8, 4.23, 0.59, tile);
    for (let i = -2; i <= 2; i++) g.box(i * 3.12, side * 4, 4.32, 0.68, 3.15, 1.18, dark);
    if (j % 4 === 0) g.tree(2, -side * 16, 0, 7, 1, 1);
    g.box(0, -side * 22, 0.02, 16.4, 4, 0.19, 0xb39f84);
    g.box(0, -side * 17, 0.58, 16.29, 2.1, 1.27, 0x597032);
  }
  grove(p, -side, 51);
  grove(p, side, 134);
}
export function musha(p, s, side) {
  const f = p.at(s, side * 66, -1, (side < 0 ? Math.PI : 0) - 0.19);
  for (let j = 0; j < 6; j++) f.box(0, 0, j + 1, 82 - j, 44 - j, 2.24, stone);
  castle(f.offset(0, 0, 6), true, 5);
  for (const d of [-1, 1]) {
    f.box(d * 30, -14, 11, 17, 9, 10, dark);
    f.box(d * 30, -14, 13.6, 17.16, 9.28, 2.23, cream);
    f.box(d * 30, -14, 16, 18.48, 10.32, 0.89, tile);
  }
}
export function fiesta(p) {
  for (const side of [-1, 1]) {
    for (let i = 0; i < 8; i++) {
      const f = p.at(i * 20 + 10, side * 14, -0.97);
      f.box(0, 0, 0.52, 20.16, 0.11, 0.09, cream);
      f.box(0, 0, 0.89, 0.13, 0.15, 1.97, red);
      if (i % 2 === 0) f.box(0, 0, 2.2, 0.14, 0.98, 0.79, i % 4 ? red : blue);
      if (side > 0) {
        const g = f.offset(0, side * 15, 0);
        for (const d of [-1, 1]) {
          g.beam(0, d * 4, 3.22, 0, 0, 5, 12.82, i % 2 ? cream : red, 0.16);
          for (const sign of [-1, 1]) g.box(sign * 6.19, d * 4, 1.63, 0.16, 0.16, 3.32, steel);
        }
        g.box(0, side * 3.71, 1.62, 12.21, 0.14, 3.26, lit(white, 0.17, 0xffc882));
      }
    }
    grove(p, side, 187);
  }
}
export function balloons(p, s, side) {
  // Tie-downs close to the line, rising envelopes farther across the field.
  for (const [x, y, h, r, color] of [
    [-92, 46, 0.56, 7.6, 0xee6336],
    [-46, 104, 8, 12, white],
    [3, 23, 0.72, 8, 0xffb02a],
    [59, 77, 5, 8, 0x8351b7],
    [89, 131, 18, 11, 0xed465b],
    [122, 41, 0.45, 7.8, white],
    [-37, -71, 5, 9, white],
    [23, -95, 13, 11, 0xba3036],
    [116, -134, 30, 10, 0x1977b0],
  ]) {
    const f = p.at(s, side * 4).offset(x, side * y, h - 1);
    // Night mooring in Saga. Keep the three tethered envelopes bright
    // and let the distant ones recede into the unlit countryside.
    const patchwork = color === white;
    const glow = lit(color, h < 4 ? 1.27 : h < 10 ? 0.48 : 0.23, patchwork ? 0xffe7b6 : color);
    f.solid(patchwork ? 'patchwork' : 'balloon', 0, 0, 4, r, r, r, glow);
    f.box(0, 0, 0.71, 2.23, 1.87, 1.47, wood);
    f.box(0, 0, 1.39, 2.42, 2.06, 0.28, dark);
    f.drum(0, 0, 2.57, 0.48, 0.61, steel);
    f.oval(0, 0, 3.51, 0.41, 0.41, 1.18, lit(0xffad26, 2.85, 0xffac29));
    for (const d of [-1, 1])
      for (const k of [-1, 1]) f.beam(1.02 * d, 0.91 * k, 1.31, 1.3 * d, 1.15 * k, 4.52, 0.073, steel);
    if (h < 4)
      for (const d of [-1, 1]) {
        f.beam(0, d * r * 0.96, r * 1.6 + 4, 5, d * 11, -h, 0.091, cream);
        f.box(5, d * 11, 0.32 - h, 0.71, 0.68, 0.74, wood);
      }
  }
}

export function romon(p, s, side) {
  const f = p.at(s, side * 31, -1, side < 0 ? 1.93 : -1.21);
  for (const d of [-1, 1])
    for (const y of [-3, 3]) {
      f.drum(d * 4.46, y, 4.51, 0.59, 9.42, red);
      f.drum(d * 9.21, y, 4.46, 0.43, 9.16, red);
      f.box(d * 6.83, y, 6.21, 4.58, 0.57, 4.31, lit(cream, 0.36, 0xffdd91));
    }
  for (let j = 0; j < 2; j++) {
    const g = f.offset(0, 0, j * 7.92);
    g.box(0, 0, 8.06, 21, 8.34, 1.51, lit(red, 0.32, 0xff581c));
    for (const d of [-1, 1]) {
      g.beam(0, 6.12 * d, 8.97, 0, 0, 11.82, 25, tile, 0.66);
      g.beam(10 * d, 0, 9.11, 14 * d, 0, 10.13, 12.36, tile, 0.67);
    }
    for (let k = -5; k <= 5; k++) g.box(k * 2, 0, 8.5, 0.72, 11.82, 0.61, red);
  }
  f.box(0, 0, 12.41, 19, 7.69, 6.12, lit(cream, 0.37, 0xffd588));
  for (let k = -5; k <= 5; k++) f.box(k * 1.83, 0, 12.61, 0.35, 7.93, 5.67, red);
  f.box(0, 0, 12.48, 6.91, 8.06, 3.92, red);
  f.box(0, 0, 12.49, 5.03, 8.23, 3.18, dark);
  f.box(0, 0, 10.87, 21, 10, 0.46, red);
  for (const d of [-1, 1]) f.box(d * 15, 0, 2.59, 10, 1.31, 5.22, cream);
}
export function bayIslets(p, s, side) {
  for (let j = -1; j <= 1; j++) {
    const f = p.water(s, side * 53).offset(j * 54, side * (j ? 37 : 0), 0, 0.38);
    crag(f, 35 + 8 * j, 22, 31 + 8 * j);
  }
}
// A double-ended car ferry in the bay below Sakurajima. The two bridges
// and raked pink supports are based on the city's Sakura Angel.
export function kagoFerry(p, s, side) {
  const f = p.water(s, side * 42, 0.67);
  const pink = lit(0xbd2869, 0.18, 0xfb3483);
  const windows = lit(0x183544, 0.56, 0xffcf85);
  f.box(0, 0, 0.54, 56.9, 13.53, 2.1, 0x144880);
  f.box(0, 0, 3.68, 57.07, 13.57, 4.74, white);
  f.box(0, 0, 2, 57.13, 13.65, 0.32, pink);
  f.box(0, 0, 8.74, 33.6, 9.68, 6.43, white);
  for (let k = 0; k < 3; k++) {
    const z = 6.09 + 2.84 * k;
    const length = 53 - 5.1 * k;
    f.box(0, 0, z, length, 13.94, 0.45, k ? pink : white);
    f.box(0, 0, z + 1.52, length - 5.6, 10.72, 1.64, windows);
    for (const d of [-1, 1]) {
      const y = d * 6.72;
      f.box(0, y, z + 1.04, length, 0.13, 0.14, white);
      for (let j = -4; j <= 4; j++) f.box(j * length * 0.11, y, z + 1.55, 0.19, 0.19, 2.86, white);
    }
  }
  f.box(0, 0, 14.54, 42.59, 13.86, 0.47, pink);
  for (const d of [-1, 1]) {
    // Vehicle gates, wheelhouse glazing, running lights and paired masts.
    f.box(d * 28.59, 0, 3.76, 0.23, 10.67, 4.59, 0xc3d3da);
    f.box(d * 27.51, 0, 6.27, 2.59, 10.67, 0.31, dark);
    f.box(d * 19.21, 0, 12.96, 3.48, 12.81, 2.36, white);
    f.box(d * 19.21, 0, 13.42, 3.83, 13.15, 1.19, windows);
    f.drum(d * 14.58, 0, 19.18, 0.24, 9.12, white);
    f.drum(d * 14.58, 0, 23.69, 0.34, 0.39, lit(white, 2.73));
    f.box(d * 14.58, 0, 20.72, 0.26, 4.93, 0.21, white);
    const y = d * 6.89;
    for (let i = -8; i <= 8; i++) {
      if (Math.abs(i) < 1) continue;
      f.box(i * 3.21, y, 4.36, 2.68, 0.19, 1.93, windows);
    }
    for (let i = -2; i <= 2; i++) {
      f.axle(i * 10.17, d * 6.82, 1.42, 0.5, 0.41, dark);
      f.axle(i * 10.17, d * 6.82, 1.42, 0.23, 0.49, 0x174771);
    }
    f.box(0, d * 5.57, 12.13, 3.86, 2.56, 6.88, pink);
    f.box(0, d * 5.57, 15.92, 4.19, 2.87, 0.92, dark);
    for (const end of [-1, 1]) {
      f.beam(end * 24.31, y, 6.12, end * 16.3, y, 8.91, 0.32, pink, 1.37);
      f.beam(end * 16.3, y, 8.91, end * 13.74, y, 14.54, 0.32, pink, 1.37);
      f.box(end * 20.57, y, 14.85, 0.49, 0.37, 0.39, lit(d > 0 ? 0xff2a1a : 0x13cd75, 2.31));
    }
  }
}

export function kagoPalms(p, s, side) {
  for (let j = -6; j <= 6; j++) palm(p.at(s + j * 12, side * 15, -1), 9.41 + p.random() * 3);
}
export function springs(p) {
  const side = -1;
  for (let i = 0; i < 8; i++) {
    const s = i * 20 + 10;
    const basin = p.at(s, side * 12.21, -0.99);
    basin.box(0, 0, 0.72, 20.53, 0.19, 0.19, wood);
    for (const x of [-7.5, -2.5, 2.5, 7.5]) basin.box(x, 0, 0.46, 0.12, 0.16, 1.42, wood);
    if (i % 2 === 0) {
      basin.oval(0, 4.82 * side, 0, 8, 3, 0.53, i % 4 ? 0x328f9e : 0x3a7168);
      for (let k = 0; k < 12; k++) {
        const a = (k * Math.PI) / 6;
        basin.solid(
          'granite',
          7.71 * Math.cos(a),
          side * (4.82 + 2.92 * Math.sin(a)),
          0.31,
          1.87 + p.random() * 0.67,
          1.17,
          0.55 + p.random() * 0.61,
          k % 2 === 0 ? 0x70645a : 0x978562,
        );
      }
      p.plume(
        basin.offset(p.random() * 6 - 3, side * 4.82, 0.36),
        4 + p.random() * 7,
        3 + p.random() * 3,
        2.18,
      );
    } else {
      basin.tree(0, side * 3.42, 0, 5, 1);
      basin.tree(2, side * 3.04, 0, 4, 2);
    }
    const g = p.at(i * 20 + 10, side * 58, -0.97, side < 0 ? Math.PI : 0);
    house(g, p.random, false);
    if (i % 2 === 0) {
      const v = g.offset(7, -4, 0);
      v.drum(0, 0, 3.06, 0.68, 6.33, stone);
      v.drum(0, 0, 6.03, 0.81, 0.61, dark);
      p.plume(v.offset(0, 0, 6.24), 21 + p.random() * 12, 8.63, 8);
    }
    if (i % 2) block(g.offset(0, 27, 0), 27, 15, 4 + Math.floor(p.random() * 4), cream);
  }
  grove(p, side, 111);
}
export function bathhouse(p, s, side) {
  const f = p.at(s, side * 37, -1, (side < 0 ? Math.PI : 0) + 0.73);
  f.box(0, 0, 3.71, 32, 14, 7.67, wood);
  for (const d of [-1, 1]) {
    f.beam(0, d * 8, 7.31, 0, 0, 11.42, 34, tile, 0.54);
    f.box(0, d * 6.94, 4.73, 31, 0.29, 2.76, lit(cream, 0.42, 0xffb46a));
    for (let j = -5; j <= 5; j++) f.box(j * 2.97, d * 7.11, 4.12, 0.29, 0.53, 6, wood);
    f.drum(d * 7, -7.63, 3.16, 0.48, 1.39, lit(red, 1.22, 0xff4623));
    const vent = f.offset(d * 18, -2, 0);
    vent.drum(0, 0, 4.51, 0.91, 9.06, 0x944b31);
    p.plume(vent.offset(0, 0, 9), 21, 7.12, 10);
  }
  for (let j = -3; j <= 3; j++) {
    const x = j * 1.79;
    f.box(x, -7.19, 1.83, 1.76, 0.41, 3.62, dark);
    f.box(x, -7.77, 2.98, 1.69, 0.26, 2.58, j < 0 ? red : blue);
    f.oval(x, -7.97, 3.28, 0.27, 0.12, 0.27, white);
  }
}
export function ryokan(p, s, side) {
  const f = p.at(s, side * 36, -0.96, 0.52);
  block(f, 23, 13, 4, 0xb9a383);
  for (const d of [-1, 1]) f.beam(0, d * 7.61, 13.43, 0, 0, 17.19, 26.48, tile, 0.56);
  for (let j = -2; j <= 2; j++) {
    const g = f.offset(j * 5, -side * 11, 0);
    g.box(0, 0, 1.22, 3.66, 3.41, 2.54, stone);
    g.drum(0, 0, 3.73, 0.81, 3.21, wood);
    for (const d of [-1, 1]) g.box(d * 1.3, -side * 1.73, 1.83, 0.44, 0.23, 0.52, lit(cream, 1.17, 0xffc67e));
    p.plume(g.offset(0, 0, 5.42), 10, 4.12, 4);
  }
}
