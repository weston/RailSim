// At Imagiriguchi the Hamana Bypass arches over the channel behind
// the tidal flat. Both Tokaido rides see the same layers from the
// north, with the conventional railway closer to the sea.
import { lit } from './wayside-light.js';
import { palm } from './wayside-coast.js';

const concrete = 0xc3c2b7,
  shadow = 0x737b7b,
  barrier = 0xdfded4,
  asphalt = 0x515556;
const sand = 0xddc79e,
  black = 0x303e46,
  white = 0xf1efe2,
  blue = 0x247ea3;
function bypass(p, id, sections, offset) {
  const name = sections[id],
    length = (sections.lastIndexOf(name) - sections.indexOf(name) + 1) * 160;
  const along = (id - sections.indexOf(name)) * 160;
  // Cross the high part of the hump only once. Long tickets have
  // longer approach viaducts, still in separate streamed sections.
  const height = (x) => {
    const d = Math.min(1, Math.abs(x - length / 2) / Math.min(length / 2, 394));
    return 8.54 + 20.1 * (1 - d * d * (3 - 2 * d));
  };
  const lamp = lit(0xe15446, 2.19, 0xff3724);
  function shoe(f, h, x) {
    if (x === 0 || x === length) {
      f.box(0, 0, h * 0.5 - 1, 8.63, 15, h + 1, shadow);
      f.oval(0, 0, -1.21, 21, 28, 8.82, sand);
      return;
    }
    f.box(0, 0, h * 0.5 - 2, 3.33, 7.86, h - 1, concrete);
    f.box(0, 0, 0.34, 6.75, 9.3, 1.73, shadow);
    f.box(0, 0, h - 2.57, 5.22, 10.43, 1.39, shadow);
    for (const end of [-1, 1]) {
      f.beam(0, 0, h - 5.66, end * 14, 0, height(x + end * 14) - 1.26, 8.31, concrete, 1.66);
      f.box(0, end * 5.78, h + 0.83, 0.61, 0.52, 0.5, lamp);
    }
  }
  for (let s = 0; s < 160; s += 20) {
    const a = p.water(s, offset),
      b = p.water(s + 20, offset);
    const h = height(along + s),
      k = height(along + s + 20);
    a.offset(0, 0, h - 1.13).join(b.offset(0, 0, k - 1.13), 10.32, concrete, 2.08);
    a.offset(0, 0, h).join(b.offset(0, 0, k), 12, asphalt, 0.36);
    for (const y of [-5.86, 5.86])
      a.offset(0, y, h + 0.36).join(b.offset(0, y, k + 0.36), 0.53, barrier, 1.65);
    if (s % 80 === 0) shoe(a, h, along + s);
    if (along + s + 20 === length) shoe(b, k, length);
  }
}

// Tidal-flat ferry launches. Canvas covers and the blue gunwale
// distinguish the open boats from the trawlers in the next harbour.
function launch(f, paint) {
  f.oval(0, 0, 0.19, 7.42, 1.97, 1.13, white);
  f.oval(0, 0, 0.58, 7.02, 1.95, 1.06, paint);
  f.box(0, 0, 1.43, 10.91, 3.17, 0.53, white);
  for (let i = -2; i <= 2; i++) f.box(1.94 * i, 0, 1.84, 0.62, 2.94, 0.36, paint);
  for (const x of [-4.62, 0, 4.62]) for (const y of [-1.4, 1.4]) f.drum(x, y, 2.57, 0.067, 2.22, black);
  f.box(0, 0, 3.64, 10.3, 3.34, 0.19, paint);
  f.box(-6.16, 0, 1.27, 1, 0.81, 1.38, black);
}

function tidalFlat(p, s, y) {
  const spit = p.water(s, y);
  spit.oval(-4, 2, -0.74, 48, 14, 1.64, sand);
  spit.oval(31, 5, -0.76, 27, 9, 1.54, 0xc6b38f);
  for (const end of [-1, 1]) {
    const x = end * 68;
    launch(spit.offset(x, 2, 0, end * 0.54), end > 0 ? blue : 0x258485);
    for (const v of [-1, 1]) spit.drum(x + v * 7, 2, 1, 0.16, 3.87, 0x746456);
  }
  // The red crown, cylindrical legs and short concrete footings are
  // particular to Bentenjima. There is no tiled shrine roof here.
  const f = spit.offset(0, 0, 0.55, -1.39);
  const red = lit(0xeb381e, 0.25, 0xff521e);
  for (const end of [-1, 1]) {
    const u = end * 6.4;
    f.drum(u, 0, 0.61, 1.61, 1.9, shadow);
    f.drum(u, 0, 9.47, 0.92, 16.93, red);
    for (const z of [1.6, 16.44]) f.drum(u, 0, z, 1.08, 0.42, red);
    f.beam(0, 0, 17.37, end * 11.56, 0, 17.76, 1.94, red, 1.03);
    f.beam(0, 0, 17.97, end * 12.71, 0, 18.49, 2.42, red, 0.53);
  }
  f.box(0, 0, 13.56, 22.31, 1.12, 1.09, red);
  f.box(0, 0, 15.44, 1.44, 1.1, 3.71, red);
}

export function bentenjima(p, s) {
  tidalFlat(p, s, 25);
}
export function distantGate(p, s) {
  tidalFlat(p, s, 53);
}

export function hamana(p, id, sections) {
  bypass(p, id, sections, 61);
  const f = p.water(80, -159);
  f.oval(0, 0, -1.44, 91, 37, 4.61, 0xd2bb88);
  for (let j = 0; j < 8; j++) palm(f.offset(j * 14 - 49, 10, 1.29), 7 + p.random() * 6);
}

export function benten(p, id, sections) {
  bypass(p, id, sections, 91);
  // The older line is on the seaward side of the Shinkansen.
  for (let s = 0; s < 160; s += 20) {
    const a = p.water(s, 20),
      b = p.water(s + 20, 20);
    a.offset(0, 0, 6.37).join(b.offset(0, 0, 6.37), 8.67, 0x51675f, 1.31);
    a.offset(0, 0, 7.13).join(b.offset(0, 0, 7.13), 8.71, concrete, 0.24);
    for (const d of [-1, 1]) {
      for (const rail of [-0.7, 0.7])
        a.offset(0, d * 1.99 + rail, 7.38).join(b.offset(0, d * 1.99 + rail, 7.38), 0.17, 0x68534c, 0.26);
      a.offset(0, d * 4.29, 7.47).join(b.offset(0, d * 4.29, 7.47), 0.15, white, 0.68);
      a.offset(0, d * 1.99, 12.87).join(b.offset(0, d * 1.99, 12.87), 0.057, black);
    }
    if (s % 40 === 0) {
      a.drum(0, 0, 2.6, 1.81, 6.49, concrete);
      a.box(0, 0, 5.51, 4.25, 8.81, 1.5, shadow);
      for (const y of [-4.06, 4.06]) a.drum(0, y, 10.77, 0.17, 7.51, shadow);
      a.box(0, 0, 14.36, 0.32, 8.5, 0.52, black);
      for (const y of [-1.99, 1.99]) a.drum(0, y, 13.65, 0.081, 1.63, black);
    }
  }
}

// A short orange-striped local on the adjacent bridge. From the
// Shinkansen the passenger sees its tail, overtakes, then sees the cab.
function localCars(f) {
  const metal = 0xc5cece,
    orange = 0xed792d;
  const glass = lit(0x213c47, 0.42, 0xffd294);
  for (let i = -1; i <= 1; i++) {
    const car = f.offset(i * 19.5, 0, 0);
    car.box(0, 0, 2.32, 19.12, 2.91, 3.04, metal);
    car.box(0, 0, 3.84, 18.92, 2.66, 0.31, white);
    car.box(0, 0, 2.6, 19.18, 2.96, 1.23, glass);
    car.box(0, 0, 1.77, 19.23, 3, 0.31, orange);
    car.box(0, 0, 0.79, 18, 2.48, 0.32, shadow);
    car.box(0, 0, 0.52, 8.15, 2, 0.59, black);
    car.box(0, 0, 4.11, 7.43, 1.69, 0.36, shadow);
    for (const x of [-5.27, -2.1, 2.1, 5.27]) car.box(x, 0, 2.6, 0.19, 3.01, 1.34, metal);
    for (const x of [-7.16, 0, 7.16]) {
      car.box(x, 0, 2.21, 1.95, 3.01, 2.55, metal);
      car.box(x, 0, 2.6, 1.41, 3.06, 1.23, glass);
      car.box(x, 0, 2.17, 0.12, 3.08, 2.35, black);
    }
    for (const end of [-1, 1]) {
      car.box(end * 6.47, 0, 0.56, 3.84, 2.46, 0.65, black);
      for (const wheel of [-1, 1]) car.axle(end * 6.47 + wheel * 1.16, 0, 0.43, 0.43, 2.18, black);
    }
    if (!i) {
      car.box(0, 0, 1.97, 20.29, 2.14, 2.75, black);
      car.beam(6, 0, 4, 4.97, 0, 4.68, 0.12, black);
      car.beam(4.97, 0, 4.68, 6.26, 0, 5.29, 0.12, black);
      car.box(6.26, 0, 5.31, 0.26, 1.8, 0.09, black);
    } else {
      car.box(i * 9.46, 0, 2.22, 0.62, 2.96, 2.82, white);
      car.box(i * 9.72, 0, 2.74, 0.18, 2.73, 1.41, black);
      car.box(i * 9.74, 0, 1.8, 0.17, 2.91, 0.39, orange);
      car.box(i * 9.84, 0, 3.13, 0.13, 1.14, 0.28, lit(0xffd393, 1.31));
      for (const d of [-1, 1]) car.box(i * 9.8, d, 1.39, 0.16, 0.45, 0.24, lit(white, 1.78));
    }
  }
}
export function localService(p, s) {
  const event = p.travel(s);
  const direction = p.travel(s + 1) - event;
  const range = Math.min(106, 0.05 * p.length - 34);
  // Stay on the straight, level section. Use distance so seeking or
  // stopping an outing never leaves the model on dry land.
  p.moving(p.water(s, 18.01, 0, 7.51), localCars, (node, time, f, position = event) => {
    const x = direction * range * Math.tanh(((position - event) * 0.37) / range);
    node.position.set(f.x + f.c * x, f.y + f.s * x, f.z);
  });
}
