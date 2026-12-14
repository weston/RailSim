// The three mechanical dinosaurs outside Fukui Station. The heads and
// necks pivot on the plinths while the feet stay planted on the plaza.
import { block } from './wayside-rail.js';
const stone = 0x868276,
  dark = 0x222933,
  gold = 0xd8a22b;
const hide = 0x77614b,
  belly = 0xb0926c,
  shadow = 0x503b2a;
function pedestal(f, width) {
  f.box(0, 0, 0.37, width, 7.7, 0.84, stone);
  f.box(0, 0, 0.87, width - 0.81, 7.02, 0.37, 0x906550);
  const count = Math.ceil(width / 1.5);
  for (const sign of [-1, 1]) {
    for (let i = 0; i < count; i++) {
      const x = ((i + 0.5) / count - 0.5) * (width - 0.5);
      f.solid(
        'granite',
        x,
        sign * 3.26,
        0.63,
        0.91,
        0.83,
        0.72 + 0.23 * Math.sin(i * 1.31),
        i % 2 ? 0x9b6e57 : 0xac8064,
      );
    }
    f.beam(0.18 * width, sign * 3.22, 1.64, 0.18 * width, sign * 4.29, 0.71, 1.05, 0xebe1cf, 0.11);
  }
}
function tail(f, x, y, z, size) {
  for (let j = 0; j < 13; j++) {
    const t = j / 12;
    const u = x - size * 9 * t,
      v = y + size * 2.2 * t * t,
      h = z - size * 1.36 * Math.sin(t * 2.41);
    const r = size * (0.84 - 0.765 * t);
    f.oval(u, v, h, 0.65 * size, r, r * 1.09, j % 2 ? hide : 0x695542);
  }
}
function head(f) {
  f.oval(0.11, 0, 0.16, 0.89, 0.52, 0.61, hide);
  f.oval(0.82, 0, 0.09, 0.78, 0.48, 0.34, hide);
  f.oval(0.81, 0, -0.19, 0.79, 0.47, 0.16, 0x522823);
  f.oval(0.75, 0, -0.44, 0.81, 0.46, 0.16, belly);
  for (const d of [-1, 1]) {
    f.oval(0.24, d * 0.48, 0.39, 0.15, 0.09, 0.14, gold);
    f.oval(0.27, d * 0.55, 0.39, 0.091, 0.04, 0.11, dark);
    f.oval(1.31, d * 0.32, 0.14, 0.12, 0.081, 0.068, dark);
  }
}

export function longNeck(p, s, side) {
  const f = p.at(s, side * 17.9, -1, -side * 1.38);
  pedestal(f, 18);
  f.oval(-0.5, 0, 4.7, 4.62, 1.94, 2.37, hide);
  f.oval(0, 0, 3.98, 3.47, 1.93, 1.66, belly);
  for (const x of [-2.51, 2.06])
    for (const d of [-1, 1]) {
      const g = f.offset(x + d * 0.31, d * 1.16, 0);
      g.oval(0, 0, 3.81, 0.94, 0.93, 1.88, hide);
      g.drum(0.13, 0, 2.13, 0.63, 2.42, hide);
      g.oval(0.23, 0, 1.39, 0.77, 0.81, 0.48, shadow);
      for (let k = -1; k <= 1; k++) g.oval(0.83, k * 0.34, 1.29, 0.22, 0.21, 0.23, belly);
    }
  tail(f, -3.86, 0, 5.16, 1.37);
  p.moving(
    f.offset(2.13, 0, 5.19),
    (g) => {
      for (let j = 0; j <= 18; j++) {
        const t = j / 18,
          x = 6.57 * t,
          z = 6.21 * Math.sin(1.83 * t);
        const r = 1.47 - 0.99 * t;
        g.oval(x, 0, z, r, r, r + 0.28, j % 2 ? hide : 0x725c46);
        g.oval(x + r * 0.71, 0, z, 0.43 * r, 0.78 * r, 0.92 * r, belly);
      }
      head(g.offset(6.91, 0, 5.84));
    },
    (node, time, a) => {
      node.rotation.order = 'ZYX';
      node.rotation.y = 0.03 + 0.099 * Math.sin(time * 1.17);
      node.rotation.z = a.angle + 0.16 * Math.sin(time * 0.93);
    },
  );
}

// The smaller herbivore faces the return cab from the opposite side.
export function fukuisaurus(p, s, side) {
  const f = p.at(s, side * 14.6, -1, -side * 1.27);
  const olive = 0xb39855;
  pedestal(f, 11.52);
  f.oval(0, 0, 3.05, 2.86, 1.16, 1.56, olive);
  f.oval(0, 0, 2.64, 2.25, 1.07, 1.23, belly);
  tail(f, -1.86, 0, 3.38, 0.69);
  for (const sign of [-1, 1]) {
    for (const x of [-1.19, 1.41]) {
      f.oval(x, sign * 0.69, 2.24, x < 0 ? 0.67 : 0.38, 0.42, 1.16, olive);
      f.oval(x + 0.07, sign * 0.69, 1.28, 0.46, 0.43, 0.28, shadow);
    }
    for (let i = -2; i <= 2; i++)
      f.oval(i * 0.76, sign * 0.84, 3.79 - 0.11 * i * i, 0.18, 0.28, 0.53, 0x48462a);
  }
  p.moving(
    f.offset(1.9, 0, 3.11),
    (g) => {
      g.oval(0.43, 0, 0.54, 0.9, 0.71, 0.86, olive);
      g.oval(1.17, 0, 0.92, 0.94, 0.61, 0.64, olive);
      g.oval(1.94, 0, 0.63, 0.58, 0.56, 0.32, belly);
      for (const d of [-1, 1]) {
        g.oval(1.41, 0.53 * d, 1.04, 0.13, 0.13, 0.14, gold);
        g.oval(1.43, 0.61 * d, 1.04, 0.077, 0.071, 0.089, dark);
      }
    },
    (node, time, a) => {
      node.rotation.order = 'ZYX';
      node.rotation.y = 0.24 * Math.sin(time * 1.64);
      node.rotation.z = a.angle + 0.29 * Math.sin(time * 1.21);
    },
  );
}

export function raptor(p, s, side) {
  const f = p.at(s, side * 13.74, -1, -side * 1.39);
  pedestal(f, 10);
  tail(f, -1.73, 0, 4.34, 0.84);
  f.oval(0, 0, 4.39, 2.61, 1.19, 1.37, 0xa45e38);
  f.oval(0, 0, 4.03, 2.29, 1.22, 0.94, belly);
  for (const d of [-1, 1])
    for (let j = -2; j <= 2; j++) f.oval(j * 0.61, d * 0.83, 5.04 - 0.1 * j * j, 0.19, 0.23, 0.57, 0x543d34);
  p.moving(
    f.offset(1.45, 0, 4.39),
    (g) => {
      g.oval(0.68, 0, 0.79, 0.95, 0.78, 1.01, 0xa45e38);
      head(g.offset(1.56, 0, 1.53));
    },
    (node, time, a) => {
      node.rotation.order = 'ZYX';
      node.rotation.y = 0.2 * Math.sin(1.83 * time);
      node.rotation.z = a.angle + 0.31 * Math.sin(time * 1.12);
    },
  );
  for (const d of [-1, 1]) {
    const x = d * 0.49;
    f.oval(-0.44 + x, d * 0.89, 3.69, 0.89, 0.71, 1.63, hide);
    f.beam(x, d * 0.86, 3.19, x - 0.72, d * 0.91, 2.5, 0.67, hide, 0.68);
    f.beam(x - 0.72, d * 0.91, 2.5, x - 0.42, d * 0.94, 1.3, 0.41, shadow, 0.44);
    f.oval(x, d * 0.94, 1.24, 0.87, 0.32, 0.24, shadow);
    for (let i = -1; i <= 1; i++) f.oval(0.71 + x, d * 0.94 + i * 0.19, 1.22, 0.46, 0.095, 0.116, stone);
    f.beam(1.6, d * 0.68, 4.52, 2.04, d * 1.07, 3.47, 0.31, belly);
    f.beam(2.04, d * 1.07, 3.47, 2.68, d * 0.96, 3.92, 0.28, hide);
  }
}
export function dinosaurPark(p) {
  for (const d of [-1, 1]) {
    // A path around each raised rock garden and a screen of timber
    // slats like those between the exhibits and the shopping centre.
    for (let j = 0; j < 8; j++) {
      for (const y of [9.71, 25.2]) {
        const a = p.at(j * 20, d * y, -0.93);
        a.join(p.at(j * 20 + 20, d * y, -0.93), 3.8, 0xc1ad90, 0.11);
      }
      const x = j * 20 + 10;
      if (!['raptor', 'longNeck', 'fukuisaurus'].some((kind) => p.near(kind, x, 24))) continue;
      const f = p.at(x, d * 30.4, -1);
      f.box(0, 0, 1.36, 19.62, 0.38, 2.86, 0x483935);
      for (let i = -12; i <= 12; i++) f.box(i * 0.78, 0, 1.41, 0.64, 0.54, 2.96, 0x715345);
    }
    for (let i = 0; i < 4; i++)
      block(
        p.at(i * 40 + 20, d * (d > 0 ? 45 : 77), -1),
        29,
        25,
        3 + ((i + p.block) % 3),
        i % 2 ? 0xc2b19f : 0xaab3b6,
      );
    for (let i = 0; i < 12; i++) p.at(i * 13 + 8, d * 64, -1).tree(1, 0, 0, 6 + p.random() * 7, 2);
  }
}
