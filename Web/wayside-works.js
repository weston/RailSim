import { lit } from './wayside-light.js';
import { stack } from './wayside-hokkaido.js';
import { block } from './wayside-rail.js';
import { plantCars, plantTrack } from './wayside-yahata.js';

const iron = 0x424955,
  pipe = 0xc6c5bc,
  cement = 0x94989d,
  clear = 0xf4f3e9,
  rust = 0xa74a2a,
  safety = 0xf49c2c,
  seaBlue = 0x158cb4;

function walkway(f, x, height, length, side) {
  f.box(x, 0, height, length, 2.63, 0.36, iron);
  f.box(x, side * 1.26, height + 1.28, length, 0.16, 0.15, safety);
  for (const d of [-1, 0, 1])
    f.box(x + d * length * 0.37, side * 1.28, height - 0.23, 0.84, 0.34, 0.38, lit(clear, 1.48, 0xffd680));
  for (let j = -2; j <= 2; j++)
    f.box(x + j * length * 0.234, side * 1.26, height + 0.68, 0.12, 0.17, 1.34, pipe);
}

// Higashida No. 1 is preserved. Its three white hot-blast stoves
// have round shoulders and a common row of valves at ground level.
function hotStoves(f) {
  const enamel = lit(0xe5e4de, 0.19, 0xffdfac);
  for (const x of [12, 20, 28]) {
    const g = f.offset(x, 0, 0);
    g.drum(0, 0, 8.68, 2.96, 17.46, enamel);
    g.oval(0, 0, 17.32, 2.97, 2.97, 2.38, enamel);
    g.drum(0, 0, 1.05, 3.16, 2.23, cement);
    g.drum(0, 0, 19.67, 0.43, 0.23, iron);
    g.axle(0, 2.99, 5.87, 0.55, 0.26, cement);
    for (const h of [5.04, 16.97]) g.drum(0, 0, h, 3.02, 0.14, 0xc3beb0);
    g.axle(0, 4, 2.26, 0.85, 5.88, pipe);
    g.drum(0, 5.4, 3.18, 0.48, 3.87, iron);
    for (const h of [3.13, 4.34]) g.drum(0, 5.4, h, 0.77, 0.22, cement);
  }
  f.offset(20, 6.94, 2.26, Math.PI / 2).axle(0, 0, 0, 0.91, 20, pipe);
  f.drum(35, -1, 12.75, 1.32, 25.5, pipe);
  f.drum(35, -1, 25.38, 1.4, 0.37, iron);
}

// The gantry and downcomer flank the dark lattice. Turn the works
// towards the line so the three stoves separate on both approaches.
export function blastFurnace(p, s, side) {
  const f = p.at(s, side * 50.5, -1, 1.09);
  hotStoves(f);
  // The shed stays parallel to its own siding and in front of the
  // elevated pipes, independently of the furnace's angle.
  const shed = p.at(s, side * 54, -1);
  shed.box(-25, -2, 3.86, 26, 13, 7.83, 0xcebf9e);
  for (let j = -3; j <= 3; j++)
    shed.box(-25 + 3.45 * j, -2, 5.02, 2.93, 13.26, 2.39, j % 3 ? 0x3c5363 : lit(0x3c5363, 0.14, 0xffedca));
  for (const d of [-1, 1]) shed.beam(-25, -2 + d * 7.21, 7.8, -25, -2, 10.56, 27, pipe, 0.44);
  f.drum(0, 0, 6.4, 3.88, 12.9, iron);
  f.drum(0, 0, 14.42, 3.13, 5.17, iron);
  f.drum(0, 0, 19.71, 2.13, 5.68, iron);
  f.box(0, 0, 24.8, 4.38, 4.39, 4.87, iron);
  for (let j = 0; j < 4; j++) {
    const g = f.offset(0, 0, 0, (j * Math.PI) / 2);
    for (let k = 0; k < 7; k++) {
      const a = 5.34 - Math.max(0, k - 3) * 0.71;
      const b = 5.34 - Math.max(0, k - 2) * 0.71;
      const z = k * 3.86;
      g.beam(-a, a, z, -b, b, z + 3.86, 0.36, iron);
      g.beam(a, a, z, -b, b, z + 3.86, 0.27, iron);
      g.beam(-a, a, z, b, b, z + 3.86, 0.25, iron);
      g.box(0, a, z, a * 2 + 0.39, 0.36, 0.31, cement);
    }
    g.drum(2.5, 2.5, 27.7, 0.33, 8.38, iron);
    g.beam(2.5, 2.5, 28.7, 0, 0, 31.08, 0.89, pipe);
    g.box(0, 3.03, 23.18, 6.51, 0.44, 2.09, clear);
  }
  for (const z of [9.6, 15.44, 19.3]) walkway(f.offset(0, 5.49, 0), 0, z, 12, 1);
  f.beam(0, -2.4, 30.45, 12, -8.7, 14.9, 1.43, pipe);
  f.drum(12, -8.7, 7.58, 0.86, 15.29, pipe);
  for (const d of [-1, 1]) f.beam(d * 1.86, 2.57, 22.28, d * 1.86, 16.63, 0, 0.47, iron);
  for (let i = 0; i <= 11; ++i) f.box(0, 2.57 + 1.24 * i, 22.28 - 1.96 * i, 3.86, 0.62, 0.36, cement);
  for (const x of [-35, -27, -20]) shed.tree(x, 10, -0.1, 3.6 + p.random() * 2, 1);
  for (const x of [7, 13, 21]) f.tree(x, 10, -0.1, 3.6 + p.random() * 2, 1);
}
export function yahata(p, id, sections) {
  plantTrack(p, id, sections, -14);
  plantTrack(p, id, sections, 13);
  plantCars(p);
  for (let i = 0; i < 10; i++) {
    const f = p.at(i * 16 + 8, -8, -1);
    f.box(0, 0, 0.59, 16.45, 0.33, 1.38, 0x737475);
    f.box(0, 0, 1.4, 16.51, 0.42, 0.25, 0xc69831);
    if (i % 2) f.tree(0, -1.9, 0.07, 3.6, 2);
  }
  for (let j = 0; j < 8; j++) {
    const f = p.at(10 + j * 20, -14, -1);
    // Short slag cars on the narrow siding beside the preserved works.
    if (j % 4 !== 3 && !p.near('blastFurnace', 10 + j * 20, 58)) {
      f.box(0, 0, 1.18, 12.91, 2.87, 0.43, iron);
      for (const sign of [-1, 1]) {
        f.box(sign * 4.83, 0, 0.89, 2.31, 2.02, 0.94, 0x272831);
        f.box(sign * 3.41, 0, 1.76, 1.93, 2.23, 1.81, rust);
      }
      f.drum(0, 0, 1.63, 1.91, 1.36, 0x634738);
      f.drum(0, 0, 2.64, 2.41, 0.87, 0x8c5037);
      f.drum(0, 0, 3.19, 2.54, 0.41, iron);
      f.drum(0, 0, 3.43, 1.98, 0.1, 0x443a32);
    }
    const g = f.offset(0, -55, 0);
    g.box(0, 0, 5.18, 20.37, 3.51, 1.41, 0x68594d);
    g.box(0, 0, 6.01, 20.51, 3.68, 0.33, pipe);
    for (const sign of [-1, 1]) g.box(0, sign * 1.53, 2.49, 0.4, 0.39, 5.16, iron);
    if (j % 2) {
      const hall = g.offset(-10, -26, 0);
      block(hall, 34, 24, 3, 0x9d5945);
      for (const d of [-1, 1]) hall.beam(0, 0, 15, 0, d * 13, 10, 36, iron, 0.67);
    }
  }

  for (let j = 0; j < 4; j++) block(p.at(20 + j * 40, 47, -1), 33, 22, j % 2 ? 4 : 2, 0xb4ae9c);
}
export function refinery(p) {
  for (let i = 0; i < 8; i++) {
    const f = p.at(10 + 20 * i, -12, -0.96);
    for (let k = 0; k < 3; k++) f.box(0, 0, 1.13 + k * 0.62, 20.81, 0.55, 0.57, [pipe, rust, pipe][k]);
    f.box(0, 0, 1.27, 0.37, 1.18, 2.63, iron);
    f.box(0, -6, 0.18, 20.36, 9, 0.43, 0x666462);
    f.box(0, -6, 0.44, 10, 0.17, 0.07, clear);
    if (i % 3 === 1) {
      f.box(0, -2, 4.76, 0.23, 0.21, 9.52, cement);
      f.beam(0, -2, 9.51, 0, -5, 10.03, 0.23, pipe);
      f.box(0, -5, 9.93, 1.46, 0.63, 0.32, safety);
    }
    const g = p.at(10 + i * 20, -(89 + (i % 2) * 21), -1);
    if (i % 3 === 0) {
      for (let k = -4; k <= 4; k++) g.tree(k * 3, p.random() * 13, 0, 6 + p.random() * 7, 1);
      continue;
    }
    const h = i % 2 ? 11 : 7;
    g.drum(0, 0, h, 9.61, h * 2, 0x94978d);
    g.drum(0, 0, h * 2, 9.87, 0.63, clear);
    g.drum(0, 0, h * 2 + 0.55, 8.72, 0.89, cement);
    for (const z of [1.34, h * 2 - 3.42]) g.drum(0, 0, z, 9.82, 1.29, i % 2 ? seaBlue : rust);
    for (const d of [-1, 1]) g.box(d * 0.53, 10, h, 0.16, 0.21, h * 2 + 1, safety);
    for (let k = 1; k < h * 2; k++) g.box(0, 10, k, 1.19, 0.19, 0.16, iron);
    for (let k = -2; k <= 2; k++) g.tree(k * 3, 23, 0, 5 + p.random() * 7, 2);
  }
}
export function oilTanks(p, s, side) {
  const f = p.at(s, side * 38, -1);
  for (let j = -1; j <= 1; j++) {
    const g = f.offset(j * 33, 0, 0);
    g.oval(0, 0, 10.8, 9.76, 9.76, 9.76, j ? 0xdcdbc9 : 0x79b1be);
    g.drum(0, 0, 10.95, 9.93, 0.85, j ? 0x286277 : 0xa13a26);
    for (const d of [-1, 1]) g.box(d * 0.61, -side * 10.36, 10.92, 0.17, 0.16, 22, safety);
    for (let k = 1; k < 22; k++) g.box(0, -side * 10.36, k, 1.39, 0.16, 0.16, iron);
    g.drum(0, 0, 20.61, 2.16, 1.72, cement);
    for (let i = 0; i < 10; i++) {
      const h = g.offset(0, 0, 0, (i * Math.PI) / 5);
      h.box(9.11, 0, 5.36, 0.67, 0.69, 11.48, iron);
      h.beam(9.11, 0, 0, 7.37, 5.35, 10, 0.31, rust);
    }
    g.box(0, 0, 24, 0.68, 0.69, 8, iron);
  }
}
export function distillation(p, s, side) {
  const f = p.at(s, side * 45, -1);
  for (let j = -4; j <= 4; j++) {
    const h = 17 + 21 * p.random();
    const g = f.offset(j * 12, p.random() * 14, 0);
    g.drum(0, 0, h * 0.5, 3.19, h, lit(pipe, 0.12, j % 2 ? 0xffba68 : 0x91baef));
    g.oval(0, 0, h, 3.2, 3.22, 2.47, cement);
    for (let k = 0; k < 7; k++) {
      g.drum(0, 0, 1.23 + (h * k) / 7, 3.83, 0.62, iron);
      const angle = k * 1.52;
      g.box(
        3.64 * Math.cos(angle),
        3.64 * Math.sin(angle),
        1.06 + (h * k) / 7,
        0.87,
        0.89,
        0.53,
        lit(clear, 1.74, k % 2 ? 0xffc45e : 0xd9f4ff),
      );
      g.drum(0, 0, 2.28 + (h * k) / 7, 3.71, 0.31, k % 3 === 0 ? safety : rust);
    }
    g.drum(3.46, 0, h * 0.5, 0.31, h, rust);
    if (j % 2) p.plume(g.offset(0, 0, h + 2.23), 19, 5.41, 6);
  }
  for (const x of [-66, 66]) {
    const g = f.offset(x, 0, 0);
    stack(g, 61, 3.84);
    p.plume(g.offset(0, 0, 61), 31, 9.2, 17);
  }
  for (let k = 0; k < 3; k++) {
    const g = f.offset(0, -side * 13, k * 5);
    walkway(g, 0, 7, 113, -side);
    g.box(0, 0, 6.06, 113, 1, 1.42, pipe);
    for (let j = -4; j <= 4; j++) g.box(j * 13, 0, 3.49, 0.51, 0.51, 6.98, iron);
  }
}
