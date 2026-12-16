import {
  pale,
  frame,
  steel,
  slate,
  dark,
  glass,
  sky,
  wood,
  copper,
  pane,
  storeys,
  porch,
  vault,
} from './approach-kit.js';
import { tram } from './approach-trams.js';

// South side with a covered pedestrian deck, lift shaft and a sheltered
// forecourt. The stairs sit at the street edge outside the traffic lanes.
export function Niigata(f) {
  storeys(f.offset(0, 2, 0), 109, 15, 3, 4.87, pale, glass, 1.2);
  f.box(-2, -6.54, 5.1, 103, 6.23, 0.83, frame);
  for (let i = -5; i <= 5; i++) {
    const x = i * 9.94;
    f.box(x, -8, 6, 0.61, 0.67, 12.51, pale);
    f.beam(x, -8, 9, x, -10.5, 11, 0.34, steel);
  }
  f.box(0, -7.71, 11, 106, 6.37, 0.51, pale);
  f.box(-21, -6.62, 6.17, 6.11, 6.22, 12.66, frame);
  f.windows(-21, -9.92, 6.05, 5.15, 0.45, 11.87, sky);
  f.box(-21, -6.3, 12.77, 7, 8, 0.52, pale);
  f.beam(14, -9.76, 5.2, 25, -9.76, 0.08, 3.41, frame, 0.59);
  for (const d of [-1, 1]) f.beam(14, -9.76 + d * 1.63, 5.81, 25, -9.76 + d * 1.63, 0.69, 0.21, pale, 1.33);
  for (const x of [-46, -29, -2, 37, 50]) f.tree(x, -10.18, 0, 7.2, 1);
}

export function Nagano(f) {
  // The long timber colonnade and lanterns at the Zenkōji exit.
  f.windows(0, 1.67, 8.52, 110, 14.6, 17.34, 0x334855);
  f.box(0, 0, 16.83, 113, 20.56, 0.5, wood);
  f.box(0, 0, 17.24, 113, 20.81, 0.46, slate);
  for (let i = -5; i <= 5; i++) {
    const x = i * 10.34;
    f.box(x, -7.31, 8.41, 1.06, 3.71, 17.14, wood);
    f.box(x, -9.21, 8.41, 0.5, 0.35, 16.93, copper);
    for (const s of [-1, 1]) f.beam(x, -8.82, 12.95, x + 4.68 * s, -8.82, 16.71, 0.43, wood, 0.67);
    f.box(x, -9.8, 6.31, 1.76, 1.83, 3.49, 0x4a2b21);
    f.oval(x, -10.14, 6.31, 1.07, 1, 1.36, 0xfff1d9);
  }
  for (let i = -19; i <= 19; i++) f.box(i * 2.87, -6.7, 16.38, 0.39, 8.4, 0.47, copper);
  for (const z of [3.93, 14.72]) f.box(0, -6.12, z, 109, 1, 0.76, wood);
}

export function Toyama(f) {
  // The north-south light rail passes right beneath the elevated station.
  f.box(0, 0.3, 8.21, 110, 18.5, 1.21, pale);
  f.windows(0, 1, 12.27, 107, 16, 7.43, sky);
  for (const s of [-1, 1]) f.box(47 * s, 0, 12.1, 11.3, 17.32, 8.71, pale);
  f.box(0, 0.4, 16.52, 112, 19, 0.86, frame);
  for (let i = -5; i <= 5; i++) {
    const x = i * 10.51;
    f.box(x, -3.2, 4, 0.88, 0.87, 8.72, pale);
    f.box(x, -7.44, 12.5, 0.41, 1.15, 7.7, frame);
    if (Math.abs(i) < 4) f.box(x, -6.41, 7.55, 7.81, 0.51, 0.21, 0xfff0c8);
  }
  pane(f, 0, -3.64, 3.38, 102, 6.61, 22, 1, glass, steel);
  tram(f.offset(0, -8.32, 0), 'Toyama');
}

export function Kanazawa(f) {
  // The glass shell of the Motenashi Dome continues beyond the drum gate
  // on the inbound Toyama ride. Repeated diamond braces catch the sun.
  vault(f, 74, 17, 10.71, 11.14, sky);
  for (let j = -4; j <= 4; j++) {
    const x = j * 7.84;
    const h = 19.51 - 7.07 * (j / 4) ** 2;
    for (const s of [-1, 1]) {
      f.beam(x, -9.56, 2.1, x + 4.21 * s, -9.56, h, 0.37, 0xe4eeef);
      f.beam(x, -9.56, 2.1, x + 4.21 * s, -9.56, 11.14, 0.29, steel);
    }
  }
  for (const d of [-1, 1]) {
    storeys(f.offset(d * 47.65, 0, 0), 18.3, 15, 3, 5.03, frame, sky, 2.3);
    f.box(47.65 * d, -8.84, 5, 18.63, 3.26, 0.57, steel);
  }
}

export function Tsuruga(f) {
  // Layered, elevated transfer station and the folded mountain eaves.
  f.windows(0, 1, 10.65, 105, 16, 21.41, glass);
  for (const z of [5.8, 10.27, 15.14, 20.81]) f.box(0, 0.4, z, 108, 17.58, 1.19, frame);
  for (const x of [-51, -31, 31, 51]) f.box(x, -7.66, 10.52, 1.42, 2.6, 21.35, pale);
  for (const s of [-1, 1]) {
    f.beam(0, 0, 19.35, s * 55, 0, 24.32, 20.27, pale, 0.97);
    f.beam(0, -10.2, 19.13, s * 54, -10.2, 23.91, 0.74, steel, 0.3);
    f.beam(0, -8.32, 8.81, 47 * s, -8.32, 6.02, 5.47, sky, 0.65);
    for (let j = 0; j < 7; j++) f.box(s * (j * 8 + 3.3), -7.46, 16.72, 0.46, 1.11, 6.32 + 0.65 * j, steel);
  }
  porch(f, 0, -9.31, 100, 4.62, 9);
}

export function Matsumoto(f) {
  // Alpine facade. The wide stepped ramps climb to a glass lantern.
  f.windows(0, 0, 7, 27, 16, 14.11, 0x679692);
  for (let i = -5; i <= 5; i++) f.box(i * 2.46, -8.38, 7, 0.29, 0.78, 14.45, pale);
  f.box(0, 0, 14.33, 31.21, 19.65, 0.67, pale);
  f.box(0, -8.73, 6.68, 27, 1.1, 2.16, pale);
  for (const s of [-1, 1]) {
    const wing = f.offset(29 * s, 0.41, 0);
    wing.box(0, 0, 2.77, 31, 13, 5.74, frame);
    wing.windows(0, -6.8, 2.55, 30, 0.24, 4.7, slate);
    for (let j = 0; j < 10; j++)
      f.windows((15 + j * 3.23) * s, 0.38, 5.51 + (9.5 - j) * 0.37, 3.27, 14.3, (9.72 - j) * 0.74, glass);
    f.beam(s * 13, 0, 13.12, s * 49, 0, 5.45, 16.7, pale, 0.76);
    f.beam(s * 13, -8.81, 6.34, s * 46, -8.81, 0.19, 4.07, steel, 0.67);
    f.beam(s * 13, -10.86, 7.1, s * 46, -10.86, 0.96, 0.3, pale, 1.55);
    f.tree(s * 51, -6, 0, 6.84);
  }
}

export function Shizuoka(f) {
  const ceramic = 0xd4d3ca;
  // The end of the concourse is visible across the tea fields. Stack
  // the ceramic, glass and brown bands so a wall behind the glass
  // cannot flash through it as the cab approaches from Nebukawa.
  const wall = (bottom, top) => f.box(0, 0, (bottom + top) / 2, 109, 16, top - bottom, ceramic);
  wall(-0.19, 1.13);
  f.windows(0, 0, 4.045, 109.21, 16.4, 5.83, glass);
  for (const z of [7.81, 16.34]) f.box(0, 0, z, 109.57, 16.72, 1.7, 0x574138);
  wall(8.66, 15.49);
  wall(17.19, 21.47);
  for (const x of [-49, 29]) {
    f.box(x, 0, 12.31, 12, 17, 24.79, pale);
    f.box(x, -8.61, 13.44, 8, 0.51, 2.17, steel);
    for (const d of [-1, 1]) f.box(x + 4 * d, -8.53, 13, 0.27, 0.35, 21.61, frame);
  }
  pane(f, -10, -8.17, 11.82, 28, 7.46, 9, 2);
  for (const x of [-36, -31, 14, 41, 47]) f.tree(x, -8.51, 0, 7.68, 1, 3);
  porch(f, -4, -9.31, 53, 5.26, 6, 0x634b3e);
}

export function Nagoya(f) {
  // The low podium of JR Central Towers seen between two rounded bays.
  // The much taller pair already appears on the Tokaido approaches.
  f.windows(0, 1, 10.12, 95, 16, 20.5, glass);
  for (const s of [-1, 1]) {
    const g = f.offset(45 * s, 0, 0);
    g.drum(0, 0, 10.6, 9.46, 21.53, sky);
    for (let j = 0; j < 14; j++) {
      const r = g.offset(0, 0, 0, (j * Math.PI) / 7);
      r.box(9.44, 0, 10.71, 0.44, 0.44, 21.5, pale);
    }
    for (let j = 1; j <= 5; j++) g.drum(0, 0, 4.19 * j, 9.75, 0.67, pale);
  }
  for (let i = -8; i <= 8; i++) f.box(4.33 * i, -7.54, 10.32, 0.33, 0.71, 20.91, frame);
  for (let j = 1; j <= 5; j++) f.box(0, 0.52, 4.19 * j, 89, 16.52, 0.68, pale);
  f.box(0, -8.72, 5.35, 66, 5.14, 0.69, frame);
  for (let i = -3; i <= 3; i++) f.box(10.32 * i, -9.19, 2.43, 0.82, 0.84, 5.62, steel);
}
