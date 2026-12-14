import { lit } from './wayside-light.js';
import { houses } from './wayside-town.js';
import { block } from './wayside-rail.js';

// Landmarks are small, self-contained 3D assemblies. The eaves curl up at
// the corners, so the tiers remain readable in silhouette in either cab.
const plaster = 0xf7f2dd,
  dark = 0x302d29,
  roof = 0x394857,
  wood = 0x723c2c,
  vermilion = 0xe04120;
const gold = 0xf0b832,
  stone = 0x86857a;

function eaves(f, half, rise, tone) {
  for (let k = 0; k < 4; k++) {
    const g = f.offset(0, 0, 0, k * Math.PI * 0.5);
    for (let j = 0; j < 8; j++) {
      const t = j / 8,
        d = half * (1 - t);
      const next = half * (1 - (j + 1) / 8);
      g.beam(0, d, rise * t * t, 0, next, rise * ((j + 1) / 8) ** 2, d * 2 + 0.11, tone, 0.42);
    }
    g.beam(-half, -half, 0.47, half, -half, 0.47, 0.64, tone);
    g.beam(-half, -half, 0.04, half, -half, 0.04, 0.32, lit(wood, 0.16, 0xff8527));
    for (const side of [-1, 1])
      g.beam(side * half * 0.69, -half, 0.45, side * half * 1.11, -half, 0.98, 0.61, tone);
  }
}

export function pagoda(p, s, side, toji = false) {
  const column = toji ? lit(0x54382b, 0.34, 0xf6ac53) : lit(vermilion, 0.26, 0xff581c);
  const panel = toji ? lit(0x967456, 0.58, 0xffc273) : lit(plaster, 0.25, 0xffbc62);
  const f = p.at(s, side * 33, -1, 0.23);
  f.box(0, 0, 0.64, 15, 15, 1.44, stone);
  for (let i = 0; i < 5; i++) {
    const h = i * 5.41 + 1.2,
      w = 10 - i * 0.92;
    f.box(0, 0, h + 2.46, w, w, 5.1, panel);
    for (let k = -1; k <= 1; k++)
      for (const d of [-1, 1]) {
        f.box(k * (w * 0.5 - 0.2), d * w * 0.5, h + 2.3, 0.56, 0.66, 4.71, column);
        f.box(d * w * 0.5, k * (w * 0.5 - 0.2), h + 2.3, 0.66, 0.56, 4.71, column);
      }
    f.box(0, 0, h + 0.88, w + 2, w + 2, 0.41, wood);
    f.box(0, 0, h + 1.69, w + 1.86, w + 1.86, 0.23, toji ? wood : vermilion);
    f.box(0, 0, h + 3.5, w + 2, w + 2, 1.03, wood);
    eaves(f.offset(0, 0, h + 4.07), w * 0.87, 2.8, roof);
  }
  f.drum(0, 0, 33, 0.23, 11, lit(gold, 0.54, 0xffbd51));
  for (let i = 0; i < 9; i++) f.drum(0, 0, 30 + i * 0.7, 1.14 - i * 0.069, 0.31, wood);
  f.oval(0, 0, 38, 0.56, 0.56, 0.72, gold);
}

export function gate(f, scale = 1, paint = vermilion) {
  const h = scale;
  for (const v of [-1, 1]) {
    f.drum(v * 3 * h, 0, 4.4 * h, 0.48 * h, 9 * h, paint);
    f.drum(v * 3 * h, 0, 0.8 * h, 0.56 * h, 1.6 * h, dark);
    f.box(v * 3 * h, 0, 8.45 * h, 1.76 * h, 1.39 * h, 0.42 * h, paint);
    f.beam(v * 4 * h, 0, 9.33 * h, v * 6.32 * h, 0, 9.72 * h, 0.84 * h, dark, 0.55 * h);
  }
  f.box(0, 0, 6.77 * h, 9.6 * h, 0.6 * h, 0.49 * h, paint);
  f.box(0, 0, 7.62 * h, 0.73 * h, 0.58 * h, 1.7 * h, paint);
  f.box(0, 0, 8.91 * h, 11.61 * h, 0.93 * h, 0.69 * h, paint);
  f.box(0, 0, 9.37 * h, 10 * h, 1.14 * h, 0.49 * h, dark);
}
export function torii(p, s, side) {
  gate(p.at(s, side * 19, -1, side < 0 ? 1.12 : -1.12), 1.17);
}

// The Tokaido approaches on a viaduct. Compress the far side of the
// station into the visible corridor so the observation deck can still
// be seen above the concourse through the top of the windscreen.
export function kyotoTower(p, s, side) {
  const f = p.at(s, side * 31, -1);
  const white = lit(plaster, 0.62, 0xfff8e7);
  const orange = lit(vermilion, 0.85, 0xff4514);
  f.box(0, 0, 4.88, 32, 18, 9.96, plaster);
  for (let i = 0; i < 3; i++) f.box(0, 0, 1.9 + 3.17 * i, 32.19, 18.29, 1.65, lit(0x547280, 0.23, 0xffc785));
  for (let i = 0; i < 12; i++) f.drum(0, 0, 10.62 + 1.56 * i, 4.27 - 2.38 * Math.sqrt(i / 11), 1.71, white);
  f.drum(0, 0, 29.52, 4.91, 3.75, orange);
  f.drum(0, 0, 30.04, 5.1, 1.46, lit(roof, 0.53, 0xffcc89));
  for (const z of [28.31, 30.93, 31.69]) f.drum(0, 0, z, 5.23, 0.38, white);
  f.drum(0, 0, 33.84, 1.47, 4.62, orange);
  for (let i = 0; i < 8; i++) f.drum(0, 0, 36.46 + i, 0.44, 1.06, i % 2 ? white : orange);
}

export function brickStation(p, s, side) {
  const f = p.at(s, side * 36, -0.94, (side < 0 ? Math.PI : 0) - side * 0.39);
  stationSquare(f);
  const brick = lit(0xa6442b, 0.115, 0xed5926);
  const arch = lit(0x172b39, 0.43, 0xffc986);
  f.box(0, 0, 5, 67, 13.1, 10.4, brick);
  for (const z of [0.6, 5.2, 9.9]) f.box(0, 0, z, 68, 13.46, 0.36, plaster);
  f.box(0, 0, 10.61, 68, 13.95, 0.96, roof);
  for (let i = -7; i <= 7; i++) {
    const x = i * 4.47;
    for (const z of [2.65, 7.42]) {
      f.box(x, -6.68, z, 2.92, 0.31, 3.44, plaster);
      f.box(x, -6.85, z, 2.51, 0.13, 3.17, i % 3 === 0 && z > 4 ? 0x213344 : lit(0x213344, 0.27, 0xffcf88));
      f.box(x, -6.99, z, 0.12, 0.12, 3.13, plaster);
    }
  }
  for (const x of [-29, 0, 29]) {
    const h = x ? 11.62 : 15.4;
    f.box(x, 0, h * 0.5, 11, 17, h, brick);
    f.box(x, 0, h, 12, 18, 0.64, plaster);
    f.oval(x, 0, h, 5.77, 8.42, x ? 2.37 : 5.86, roof);
    for (const d of [-1, 1]) f.box(x + d * 4.92, -8.6, h * 0.5, 0.61, 0.6, h, plaster);
    if (x) {
      const edge = x + Math.sign(x) * 5.56;
      for (const y of [-6, -2, 2, 6]) {
        f.box(edge, y, 5.74, 0.21, 0.37, 11.52, plaster);
        if (y < 6)
          for (const z of [3, 8]) {
            f.box(edge, y + 2, z, 0.17, 2.71, 3.83, plaster);
            f.box(edge, y + 2, z, 0.28, 2.15, 3.42, lit(roof, 0.32, 0xffbf83));
            f.box(edge, y + 2, z, 0.31, 0.094, 3.59, plaster);
          }
      }
    }
    f.box(x, -8.59, 3.24, 7.2, 0.32, 6.5, arch);
    f.oval(x, -8.6, 6.34, 3.56, 0.33, 3.18, arch);
    for (let j = 0; j < 10; j++) {
      const a = (j * Math.PI) / 10,
        b = ((j + 1) * Math.PI) / 10;
      f.beam(
        x + 3.8 * Math.cos(a),
        -8.85,
        6.26 + 3.5 * Math.sin(a),
        x + 3.8 * Math.cos(b),
        -8.85,
        6.26 + 3.5 * Math.sin(b),
        0.32,
        plaster,
        0.51,
      );
    }
  }
  f.oval(0, -8.71, 12.34, 2.02, 0.43, 2.02, dark);
  f.oval(0, -8.88, 12.34, 1.75, 0.49, 1.75, lit(plaster, 0.74, 0xffebc8));
  f.beam(0, -9.43, 12.33, 0, -9.43, 13.74, 0.14, dark);
  f.beam(0, -9.43, 12.33, 0.91, -9.43, 11.92, 0.17, dark);
}

// Green globe lamps, covered pick-up lane and a small community bus
// beside the red station. Keep the clock and all three arches visible.
function stationSquare(f) {
  const green = 0x30564d,
    cream = 0xede7da;
  f.box(0, 0, 0.02, 72.36, 20.6, 0.44, 0xa37561);
  f.box(0, -12.04, 0.03, 15.53, 6.31, 0.41, 0x937765);
  for (const x of [-4, 4]) {
    f.drum(x, -13.62, 2.21, 0.21, 4.22, green);
    f.drum(x, -13.62, 0.66, 0.38, 0.98, green);
  }
  for (let j = -5; j < 5; j++) {
    const x = j * 1.09;
    f.beam(
      x,
      -11.82,
      5.06 - 0.038 * x * x,
      x + 1.09,
      -11.82,
      5.06 - 0.038 * (x + 1.09) ** 2,
      7.34,
      green,
      0.27,
    );
  }
  for (const x of [-15, 13, 26]) {
    const lamp = f.offset(x, -12.41, 0);
    lamp.box(0, 0, 0.31, 4.35, 2.69, 0.67, 0xa6442b);
    lamp.oval(0, 0, 0.69, 2.18, 1.29, 0.53, 0x577332);
    lamp.drum(0, 0, 2.62, 0.109, 5.57, green);
    lamp.drum(0, 0, 1.07, 0.25, 2.14, green);
    for (const d of [-1, 1]) {
      lamp.beam(0, 0, 3.72, d * 0.72, 0, 4.79, 0.14, green);
      lamp.oval(d * 0.72, 0, 4.98, 0.29, 0.29, 0.43, lit(plaster, 2.08, 0xffd892));
    }
    lamp.oval(0, 0, 5.61, 0.38, 0.38, 0.52, lit(plaster, 2.08, 0xffd892));
  }
  const bus = f.offset(18, -19.18, 0.16);
  const lime = 0x82bf3a;
  bus.box(0, 0, -0.14, 14.6, 5.84, 0.35, 0x686565);
  bus.box(0, 0, 0.89, 8.9, 2.69, 1.24, lime);
  bus.box(0, 0, 2.31, 8.93, 2.72, 1.53, lit(0x203643, 0.23, 0xb2e5f6));
  bus.box(0, 0, 3.14, 8.92, 2.76, 0.21, lime);
  bus.box(-0.58, 0, 3.34, 3.61, 1.79, 0.27, cream);
  bus.box(0, 0, 1.29, 8.97, 2.76, 0.17, cream);
  for (const x of [-2.88, 2.88]) {
    bus.axle(x, 0, 0.49, 0.49, 2.86, dark);
    bus.axle(x, 0, 0.49, 0.27, 2.91, stone);
  }
  for (let k = -2; k <= 2; k++) bus.box(k * 1.73, 0, 2.3, 0.13, 2.75, 1.58, lime);
  for (const d of [-1, 1]) {
    bus.box(4.46, d * 1.04, 0.83, 0.069, 0.43, 0.24, lit(plaster, 1.69, 0xffe8a7));
    bus.box(2.61, d * 1.39, 1.69, 1.27, 0.09, 2.43, roof);
  }
}

export function bricktown(p) {
  houses(p, 1);
  for (let i = 0; i < 10; i++) {
    const a = p.at(i * 16, -11.7, -0.88);
    const b = p.at((i + 1) * 16, -11.7, -0.88);
    a.join(b, 6.94, 0x696b6d, 0.08);
    a.offset(3, 0, 0.065).join(b.offset(-3, 0, 0.065), 0.17, plaster, 0.024);
    a.offset(0, 3.23, 0.079).join(b.offset(0, 3.23, 0.079), 0.29, stone, 0.096);
    const x = 8 + 16 * i;
    if (!p.near('brickStation', x, 48)) {
      const g = p.at(x, -24, -0.96);
      g.box(0, 0, 0.21, 13, 7.65, 0.52, 0xa6442b);
      g.tree(0, 0, 0.27, 6.17 + (i % 3), 0);
      g.oval(0, 0, 0.69, 6.43, 3.79, 0.87, 0x587238);
      block(g.offset(0, -18, 0), 14, 21, 3, 0xb8a18c);
    }
    if (i % 2 === 0)
      block(p.at(x + 5, -76, -1.45), 24, 24, ((p.block + i) % 5) + 4, i % 4 ? 0xb48677 : 0xd1d1ca);
  }
}
