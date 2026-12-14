import { highwayCoach } from './wayside-traffic.js';
import { lit } from './wayside-light.js';

const red = 0xd43425,
  blue = 0x24509b,
  yellow = 0xf4b229,
  dark = 0x493438,
  limestone = 0xc7bba9,
  white = 0xe9ebdd,
  copper = 0x387262;

// Gamesan Park at the south end of Shin-Yatsushiro. The pavilion recalls
// the layered parasols on the local festival floats.
function pavilion(f) {
  for (let i = 0; i < 8; i++) {
    const a = f.offset(0, 0, 0, (i * Math.PI) / 4);
    a.box(4.11, 0, 2.54, 0.55, 0.55, 5.14, limestone);
    for (const z of [1.21, 3.78]) a.box(4.11, 0, z, 0.59, 0.59, 0.18, dark);
    a.box(4.59, 0, 5.1, 0.59, 3.97, 0.97, dark);
    a.box(4.94, 0, 5.1, 0.09, 2.89, 0.53, lit(0x947656, 0.36, 0xffcc72));
    a.beam(5.32, 0, 5.61, 1.99, 0, 6.62, 2.71, red, 0.31);
    a.box(1.93, 0, 7.3, 0.36, 1.72, 1.52, dark);
    a.drum(1.92, 0, 7.27, 0.49, 1.06, lit(0xe4c290, 0.52, 0xffc35f));
    a.beam(2.62, 0, 8.06, 1.07, 0, 8.45, 1.59, red, 0.21);
  }
  f.drum(0, 0, 5.44, 5.02, 0.64, dark);
  f.drum(0, 0, 6.11, 3.26, 0.62, red);
  f.drum(0, 0, 8.52, 1.84, 0.87, dark);
  f.oval(0, 0, 9.13, 2.32, 2.32, 0.9, red);
  f.drum(0, 0, 10.33, 0.21, 1.14, dark);
  f.oval(0, 0, 10.85, 0.44, 0.44, 0.44, yellow);
}

function slides(f) {
  f.oval(0, 0, 0.04, 16.72, 8.18, 0.11, 0xc48064);
  for (const d of [-1, 1]) {
    for (const y of [-1.74, 1.74]) f.box(d * 3, y, 3.42, 0.19, 0.19, 6.84, blue);
    f.box(0, 0, 3.05 + d * 1.66, 6.14, 3.54, 0.28, red);
    f.box(0, d * 1.71, 5.39, 5.93, 0.16, 0.14, yellow);
    for (let j = -5; j <= 5; j++) f.box(j * 0.5, d * 1.71, 5.1, 0.074, 0.093, 0.66, blue);
    const paint = d > 0 ? blue : yellow;
    const h = d > 0 ? 4.81 : 1.56;
    const x = d > 0 ? 10.32 : 7.16;
    f.beam(3 * d, 0, h, x * d, 0, 0.5, 1.61, paint, 0.29);
    for (const e of [-0.78, 0.78]) f.beam(3 * d, e, h + 0.21, x * d, e, 0.71, 0.16, paint, 0.36);
    f.box((x + 1.11) * d, 0, 0.41, 2.51, 1.64, 0.21, paint);
  }
  f.box(0, 0, 6.41, 2.13, 2.13, 3.67, white);
  for (let i = 0; i < 3; i++) f.box(0, 1.09, 5.43 + i * 0.89, 1.86, 0.08, 0.79, [red, blue, yellow][i]);
  f.oval(0, 0, 8.2, 1.42, 1.42, 0.9, red);
  f.drum(0, 0, 9.71, 0.075, 1.33, blue);
}

// A small bronze dragon-turtle on a square plinth faces the path.
function kida(f) {
  f.box(0, 0, 0.91, 2.12, 1.89, 1.84, limestone);
  f.box(0, 0, 1.71, 2.19, 1.95, 0.66, dark);
  f.oval(0, 0, 2.47, 1.18, 0.83, 0.61, copper);
  f.beam(0.71, 0, 2.54, 1.15, 0, 3.9, 0.52, copper, 0.63);
  f.oval(1.26, 0, 3.91, 0.54, 0.35, 0.31, copper);
  for (const d of [-1, 1]) {
    f.beam(1, d * 0.19, 4.03, 0.79, d * 0.46, 4.62, 0.13, copper);
    for (const x of [-0.72, 0.72]) f.oval(x, 0.61 * d, 2.22, 0.32, 0.26, 0.24, copper);
  }
}

function busStop(f) {
  f.box(0, 0, -0.41, 116, 24, 0.96, 0x777877);
  for (const d of [-1, 1]) {
    for (let i = -4; i < 5; i++) f.box(i * 12, d * 7.52, 0.09, 5.89, 0.14, 0.027, white);
    const bay = f.offset(d * 32, 0, 0.08);
    bay.box(0, -4.95, 0.18, 27.41, 4.71, 0.36, limestone);
    bay.box(0, -4.87, 4.18, 24.76, 4.47, 0.26, white);
    bay.box(0, -2.71, 3.91, 24.71, 0.12, 0.29, lit(white, 0.78, 0xffd393));
    for (let i = -2; i <= 2; i++) bay.box(i * 5.83, -5.84, 2.18, 0.17, 0.21, 3.99, dark);
    bay.box(-10.19, -4.62, 2.88, 2.45, 0.17, 1.16, dark);
    highwayCoach(bay.offset(0, -0.62, 0, Math.PI), d < 0 ? red : white, d < 0 ? white : red);
  }
  for (let i = -5; i <= 5; i++) {
    f.oval(i * 10, 11.71, 0.29, 5.11, 1.44, 0.83, 0x49632f);
    f.tree(i * 10 + 2, 14, 0, 6 + (i % 3), 1);
  }
}

export function gamesanPark(p, s, side) {
  busStop(p.at(s, -side * 32, -0.94));
  const f = p.at(s, side * 55, -1);
  f.box(0, 0, 4.37, 117, 16, 8.83, 0xb7c3c5);
  f.box(0, 0, 5.76, 117.23, 16.21, 3.71, 0x426479);
  f.box(0, 0, 9.13, 119, 18, 0.72, 0x363e4a);
  for (let i = -6; i <= 6; i++) f.box(i * 9.14, 0, 4.49, 0.6, 16.3, 8.97, white);
  const yard = p.at(s, side * 28, -0.94);
  yard.box(0, 0, -0.2, 112, 30, 0.47, 0x849552);
  yard.box(-12, 0, -0.21, 39, 24, 0.63, 0xcfae86);
  pavilion(yard.offset(-12, 0, 0.12));
  kida(yard.offset(-11, 8, 0.13, Math.PI * 0.59));
  slides(yard.offset(28, 0, 0.1));
  for (let i = -5; i <= 5; i++) {
    const x = i * 10;
    yard.tree(x, -12, 0, 5.19 + p.random() * 3, 1);
    yard.drum(x, 13, 1.39, 0.1, 2.68, dark);
    yard.oval(x, 13, 2.77, 0.41, 0.41, 0.44, lit(white, 0.73, 0xffd393));
  }
}
