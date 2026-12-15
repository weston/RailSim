import { lit } from './wayside-light.js';
import { terraces } from './wayside-mountain.js';

const wood = 0x5d3f31,
  iron = 0x4c5058,
  pale = 0xeceadc,
  grey = 0x9a9b90,
  roof = 0x41736b,
  brick = 0x98544a;
const lamp = lit(0xfbf2d8, 1.67, 0xffe8ab),
  glass = lit(0x273844, 0.47, 0xffe3af);

export function overlook(p, id, sections) {
  // Keep the same flooded steps below the through line. A screen of
  // wooded spurs rises behind the level shelf across the track.
  terraces(p, id, sections);
  for (let i = 0; i < 4; i++) {
    const f = p.at(i * 40 + 20, 114, -1);
    f.solid('rocky', 0, 0, -4, 64, 58, 28 + 13 * p.random(), 0xffffff);
    for (let t = -4; t <= 4; t++) f.tree(t * 5, -48 + p.random() * 8, 0, 16 + p.random() * 13, 0);
  }
}

function building(f) {
  const g = f.offset(-3, 15, 1.12);
  g.box(0, 0, 2.23, 24, 9, 4.5, pale);
  g.solid('attic', 0, 0, 5.68, 24, 9, 2.92, pale);
  g.box(0, 0, 1.41, 24.18, 9.12, 2.93, wood);
  for (const d of [-1, 1]) {
    g.beam(0, d * 5.1, 4.31, 0, 0, 7.29, 25.39, iron, 0.27);
    for (const x of [-8, -4, 0, 4, 8]) g.box(x, d * 4.59, 2.11, 3.37, 0.18, 1.76, glass);
    g.box(d * 12.03, 0, 4.31, 0.23, 9.22, 0.27, wood);
    g.box(d * 12.03, 0, 5.52, 0.22, 0.31, 3.15, wood);
    g.box(d * 12.21, 0, 2.36, 0.22, 3.61, 1.66, glass);
  }
}

function footbridge(f) {
  // An enclosed stairwell at either end of the glazed footbridge.
  const g = f.offset(33, 2.4, 0);
  g.box(0, 0, 7.38, 4.32, 16.2, 0.63, wood);
  g.box(0, 0, 10.71, 5.17, 16.81, 0.43, roof);
  for (const d of [-1, 1]) {
    g.box(d * 2, 0, 9.16, 0.26, 15.84, 2.91, glass);
    for (let j = -4; j <= 4; j++) g.box(d * 2.19, 1.91 * j, 9.14, 0.18, 0.21, 3.26, wood);
    const y = 6.53 * d;
    g.box(0, y, 4.28, 3.87, 2.84, 6.61, wood);
    g.beam(1.62, y, 7.41, 13.67, y, 1.15, 2.77, brick, 0.36);
    g.beam(1.62, y, 10.69, 13.67, y, 4.43, 3.43, roof, 0.29);
    for (const a of [-1, 1]) {
      g.beam(1.62, y + a * 1.38, 8.72, 13.67, y + a * 1.38, 2.46, 0.27, glass, 2.43);
      for (let i = 0; i <= 6; i++) g.box(1.62 + i * 2, y + a * 1.43, 9.07 - i * 1.04, 0.19, 0.28, 3.56, wood);
    }
  }
}

function platforms(f) {
  for (const d of [-1, 1]) {
    const y = 2.4 + d * 6.53;
    // Stagger the two awnings so the shunting end remains visible
    // when climbing from the valley side.
    const shift = d < 0 ? 8 : 0;
    f.box(9 + shift, y, 0.31, 81 - 2 * shift, 4.32, 1.3, grey);
    f.box(9 + shift, y, 1.04, 81.2 - 2 * shift, 4.45, 0.19, brick);
    f.box(9 + shift, y - d * 1.87, 1.153, 81 - 2 * shift, 0.32, 0.04, 0xf6c350);
    for (let x = -24 + shift * 2; x <= 24; x += 8) {
      f.box(x, y + d * 0.72, 3.15, 0.23, 0.23, 4.19, wood);
      f.box(x, y, 5.08, 0.26, 4.54, 0.26, wood);
      f.box(x, y, 4.9, 2.91, 0.26, 0.11, lamp);
    }
    for (const a of [-1, 1]) f.beam(shift, y, 5.88, shift, y + a * 2.31, 5.19, 54 - 2 * shift, roof, 0.25);
  }
  // Benches face the valley instead of the arriving local.
  for (const x of [-12, -2, 8, 18]) {
    f.box(x, -5.21, 1.64, 3.61, 0.67, 0.25, wood);
    f.box(x, -4.91, 1.93, 3.61, 0.14, 0.71, wood);
    for (const d of [-1, 1]) f.box(x + d * 1.26, -5.21, 1.37, 0.19, 0.53, 0.49, iron);
  }
  building(f);
  footbridge(f);
}

function roads(f) {
  // The level headshunt and both roads share a retaining wall. A single
  // crossover leads from the reversing track into the upper platform.
  f.box(-12, 7, -3.48, 166, 28, 6.43, 0x868679);
  f.box(-12, 7, -0.32, 166.14, 28.21, 0.18, 0x797264);
  for (let i = -93; i < 71; i += 4) {
    f.box(i, -7, -3.64, 0.58, 0.71, 6.69, grey);
    f.box(i, -6.88, 0.36, 0.11, 0.11, 1.48, iron);
    const growth = Math.sin(i * 2.12);
    if (growth > -0.69)
      f.oval(
        i + 0.41,
        -7.25,
        -3.29,
        2.63 + growth,
        1.03,
        2.14 + 0.62 * growth,
        growth > 0.3 ? 0x375a32 : 0x687742,
      );
  }
  for (const z of [0.57, 1.03]) f.box(-12, -6.88, z, 165, 0.09, 0.11, iron);
  for (const x of [-95, 71]) {
    f.box(x, 7, -0.42, 0.64, 28.45, 0.61, grey);
    for (let i = -6; i <= 20; i += 3) {
      f.box(x, i, -3.73, 0.56, 0.66, 6.61, grey);
      if (i % 9) f.oval(x, i, -3.35, 1.29, 2.45, 2.34 + 0.56 * Math.cos(i), 0x446639);
    }
  }
  for (let i = -92; i <= 68; i += 2) {
    f.box(i, 0, -0.21, 0.27, 2.74, 0.22, wood);
    if (i >= -70) f.box(i, 4.8, -0.21, 0.27, 2.74, 0.22, wood);
  }
  const branch = (x) => 2.4 - 2.4 * Math.cos((Math.PI * (x + 74)) / 40);
  for (const d of [-1, 1]) {
    f.box(-12, d * 0.75, -0.069, 165, 0.097, 0.14, iron);
    f.box(18, 4.8 + d * 0.75, -0.069, 104, 0.097, 0.14, iron);
    for (let x = -74; x < -34; x += 4)
      f.beam(x, branch(x) + d * 0.75, -0.069, x + 4, branch(x + 4) + d * 0.75, -0.069, 0.11, iron, 0.14);
  }
  for (const [x, y] of [
    [-92, 0],
    [68, 0],
    [68, 4.8],
  ]) {
    f.box(x, y, 0.44, 0.63, 2.82, 1.11, iron);
    for (let j = -2; j <= 2; j++) f.box(x, y + j * 0.56, 0.88, 0.74, 0.57, 0.45, j % 2 ? red : pale);
  }
  for (const x of [-81, -47, -31, 29, 56]) {
    for (const y of [-6.17, 11.41]) f.box(x, y, 3.17, 0.21, 0.21, 6.98, grey);
    f.box(x, 2.6, 6.48, 0.31, 17.86, 0.26, iron);
    for (const y of [0, 4.8]) if (!y || x >= -31) f.box(x, y, 5.92, 0.17, 0.11, 1.29, iron);
  }
  f.box(-12, 0, 5.29, 160, 0.057, 0.058, iron);
  f.box(17, 4.8, 5.29, 102, 0.057, 0.058, iron);
  for (let x = -74; x < -34; x += 8) f.beam(x, branch(x), 5.29, x + 8, branch(x + 8), 5.29, 0.058, iron);
}

// At harvest the cut rice hangs over long poles to dry. Keep the
// racks on the upper edge of the terraces, above the flooded plots.
export function hasagake(p, s, side) {
  const straw = [0xe7a635, 0xf6cf69, 0xd6922f, 0xe8ba4a];
  for (let row = -2; row <= 2; row++) {
    const f = p.at(s + row * 18.7, side * (row % 2 ? 12.63 : 10.38), -1.06, 0.063 * row);
    f.box(0, 0, -1.58, 15.41, 3.76, 3.08, 0x77734c);
    f.box(0, 0, -0.07, 15.67, 3.92, 0.25, 0x8a943c);
    for (let k = -2; k <= 2; k++) {
      const x = k * 3.27;
      for (const d of [-1, 1]) f.beam(x, d * 1.16, 0, x, -d * 0.17, 2.38, 0.13, wood);
    }
    f.box(0, 0, 2.02, 14.41, 0.17, 0.15, wood);
    for (let j = -9; j <= 9; j++) {
      if (j === row * 2) continue;
      const x = j * 0.69,
        h = 0.73 + 0.19 * Math.sin(3 * j + row);
      const tone = straw[(j + row + 12) % 4];
      for (const d of [-1, 1]) {
        f.beam(x, 0, 2.11, x, d * 0.61, h, 0.63, tone, 0.29);
        f.beam(x, d * 0.14, 1.89, x, d * 0.21, 1.77, 0.66, 0x9b6c35, 0.37);
      }
      f.oval(x, 0, 2.13, 0.32, 0.29, 0.23, tone);
    }
  }
}

const red = 0xad3926;
function local(f) {
  for (const d of [-1, 1]) {
    const g = f.offset(d * 9.56, 0, 0, d === 1 ? 0 : Math.PI);
    g.box(0, 0, 2.27, 18.83, 2.91, 2.94, 0xbfc9c7);
    g.box(0, 0, 1.2, 18.87, 2.98, 0.76, 0x2297bb);
    g.box(0, 0, 1.62, 18.9, 3, 0.17, 0x72bd95);
    g.box(0, 0, 0.77, 17.8, 2.4, 0.6, iron);
    g.box(0, 0, 3.82, 18.57, 2.81, 0.3, grey);
    g.box(0, 0, 4.11, 8.46, 1.98, 0.33, iron);
    for (const x of [-6.15, 6.15]) g.box(x, 0, 0.39, 3.63, 2.54, 0.78, 0x293336);
    for (const e of [-1, 1]) {
      for (let x = -7; x <= 7; x += 2) g.box(x, e * 1.46, 2.71, 1.9, 0.06, 1.21, glass);
      g.box(9.42, e * 0.86, 2.73, 0.14, 1.09, 1.59, glass);
      g.box(9.51, e * 1.14, 3.61, 0.14, 0.39, 0.24, d > 0 ? lamp : lit(red, 1.91, 0xff330b));
    }
    g.box(9.51, 0, 2.11, 0.19, 0.87, 3.14, grey);
    g.box(9.62, 0, 2.6, 0.08, 0.66, 1.29, glass);
  }
}

export function switchback(p, s, side) {
  const f = p.at(s, side * 18, 2.04);
  roads(f);
  platforms(f);
  // A cab can see the two-car local run out along the level lead,
  // pause and reverse beside the waiting room. The through line falls
  // continuously. Its driver never needs to switch ends.
  const stop = p.travel(s) - 176;
  p.moving(f, local, (node, t, a, position = stop) => {
    const u = Math.tanh(Math.max(0, Math.abs(position - stop) - 62) / 112);
    const x = -67 + 83 * u * u;
    // Both halves are identical apart from the head and tail lamps.
    // Change ends while both cars are standing still on the lead.
    node.rotation.z = a.angle + (position < stop ? Math.PI : 0);
    node.position.set(a.x + x * a.c, a.y + x * a.s, a.z);
  });
}
