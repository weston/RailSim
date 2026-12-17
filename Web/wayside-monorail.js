import { lit } from './wayside-light.js';
// Chiba Urban Monorail. An open Warren truss carries the paired
// suspended beams across the Sōbu tracks. All dimensions in metres.
const enamel = 0xe2edf1,
  zinc = 0x9faeb4,
  dark = 0x314354,
  glass = 0x315569;
const steel = 0x74818c,
  band = 0x1279ab,
  amber = 0xf4b73c;

function concourse(f) {
  f.box(0, 0, 4.27, 41, 18.2, 1.16, steel);
  f.box(0, 0, 6.38, 39.1, 16.74, 3.21, lit(glass, 0.27, 0xffc589));
  f.box(0, 0, 8.67, 41, 18.8, 1.41, enamel);
  f.box(0, 0, 17.63, 43, 19.8, 1.21, enamel);
  f.box(0, 0, 18.54, 32, 9.74, 1.46, zinc);
  for (const side of [-1, 1]) {
    f.box(0, side * 6.66, 9.76, 40, 5.02, 0.86, zinc);
    f.box(0, side * 4.66, 10.21, 40, 0.39, 0.07, amber);
    f.box(0, side * 8.72, 13.37, 41, 0.33, 7.5, lit(glass, 0.47, 0x9bc9ef));
    for (const h of [10.43, 15.68]) f.box(0, side * 8.97, h, 41.26, 0.38, 2.46, enamel);
    f.box(0, side * 9.21, 11.36, 41.26, 0.18, 0.49, band);
    for (let j = -6; j <= 6; j++) {
      const x = 3.21 * j;
      f.box(x, side * 8.94, 13.32, 0.17, 0.19, 5.4, zinc);
      f.box(x, side * 8.4, 6.5, 0.19, 0.21, 3.52, zinc);
      if (j % 2 === 0) f.box(x, side * 6.87, 5.26, 0.7, 0.74, 12.5, zinc);
    }
    for (const x of [-19, 19]) {
      f.box(x, side * 6.6, 15.63, 0.67, 5.32, 2.84, enamel);
      f.box(x, side * 6.55, 14.76, 0.71, 4.32, 0.49, band);
    }
    f.beam(-9, 11 * side, 4.27, 2, 11 * side, -0.55, 3.63, steel, 0.84);
    for (const d of [-1, 1])
      f.beam(-9, 11 * side + d * 1.65, 5.04, 2, 11 * side + d * 1.65, 0.22, 0.22, enamel, 1.63);
  }
}

function crossing(f) {
  for (const side of [-1, 1]) {
    const y = 5.52 * side;
    f.box(0, y, 13.69, 76.6, 0.61, 0.74, steel);
    f.box(0, y, 20.31, 76.6, 0.62, 0.92, enamel);
    for (let j = 0; j < 12; j++) {
      const x = (j * 76) / 12 - 38;
      f.beam(x, y, j % 2 ? 20.33 : 13.63, x + 76 / 12, y, j % 2 ? 13.63 : 20.33, 0.52, enamel, 0.53);
      if (j % 2 === 0) {
        f.box(x, 0, 19.97, 0.48, 11.52, 0.59, zinc);
        f.box(x, y, 16.92, 0.37, 0.44, 6.84, zinc);
        f.box(x, y, 13.81, 1.41, 0.84, 1.22, steel);
        f.beam(x, y, 15.73, x, side * 3.39, 15.73, 0.84, zinc, 0.89);
      }
    }
    for (let j = -8; j < 9; j++) f.box(j * 4.72, y, 14.28, 0.12, 0.12, 1.55, enamel);
    f.box(0, y, 15.06, 76, 0.1, 0.11, enamel);
  }
}

// Give each opening its own space in the wall. A second skin over
// the body can win or lose a depth test as the railway origin changes,
// most visibly looking back at the windows from the end of the yard.
function cabin(car, i, direction) {
  const body = direction > 0 ? 0x1d86ea : 0xe7eef1;
  const doors = direction > 0 ? 0x64c7eb : 0x9aafb5;
  const belt = direction > 0 ? 0xd1f2ff : 0x0076cb;
  const blue = 0x1a60ad;
  const pane = lit(0x163657, 0.62, 0xffcf86);
  const half = 7.385;
  car.box(0, 0, 10.23, 14.6, 2.78, 0.37, 0x193c78);
  car.box(0, 0, 13.19, 2 * half, 2.97, 0.28, body);
  car.box(0, 0, 13.51, 2 * half, 3, 0.36, lit(0x49c2fc, 1.21));
  // A centre bay and two end bays flank the sliding doors.
  function bay(x, width) {
    car.box(x, 0, 10.615, width, 2.97, 0.51, body);
    car.box(x, 0, 11.04, width, 3, 0.34, belt);
    const glassWidth = width / 2 - 0.09;
    car.box(x, 0, 12.13, 0.18, 3, 1.84, blue);
    for (const sign of [-1, 1])
      car.box(x + (sign * (glassWidth + 0.18)) / 2, 0, 12.13, glassWidth, 2.95, 1.84, pane);
  }
  bay(0, 4.74);
  for (const sign of [-1, 1]) {
    bay((sign * (half + 3.93)) / 2, half - 3.93);
    const x = sign * 3.15;
    car.box(x, 0, 10.87, 1.56, 3.03, 1.02, doors);
    car.box(x, 0, 12.965, 1.56, 3.03, 0.17, doors);
    car.box(x, 0, 12.13, 1.2, 3, 1.5, lit(glass, 0.45, 0xffd28f));
    for (const dx of [-0.69, 0.69]) car.box(x + dx, 0, 12.13, 0.18, 3.03, 1.5, doors);
    car.box(sign * 4.93, 0, 14.15, 1.44, 0.64, 1.43, dark);
  }
  car.box(i * 7.52, 0, 12.28, 0.27, 2.85, 2.18, 0x132642);
  car.box(i * 7.57, 0, 10.89, 0.37, 2.89, 0.6, 0x449fea);
  car.box(i * 7.69, 0, 12.92, 0.12, 0.8, 0.31, lit(0xfed489, 1.92));
  for (const side of [-1, 1])
    car.box(
      i * 7.79,
      0.87 * side,
      11.08,
      0.14,
      0.57,
      0.32,
      i === direction ? lit(0xffedb8, 2.43) : lit(0xbe2419, 2.14),
    );
}

export function hanging(p, s) {
  // The bogies run *inside* a paired box beam, with the floor clear of
  // the railway's contact wires. The direction of the crossing is oblique.
  // Roof of the local railway's tallest gantry is 8.26 m. Keep the
  // underside at 9 m so the hanging car is framed in the cab window.
  const drop = 1.03;
  const f = p.centre(s).offset(0, 0, -drop, 1.06);
  crossing(f);
  for (const side of [-1, 1]) {
    const stop = f.offset(side * 82, 0, 0, side < 0 ? Math.PI : 0);
    concourse(stop);
    const street = f.offset(side * 68, 0, drop - 0.92);
    street.box(0, 0, 0.18, 66, 10, 0.16, 0x4b5056);
    for (const d of [-1, 1]) {
      street.box(0, 4.28 * d, 0.28, 66, 0.19, 0.05, enamel);
      for (let i = -3; i <= 3; i++) {
        street.box(i * 9, 1.55 * d, 0.28, 4, 0.12, 0.04, enamel);
      }
    }
  }
  for (let j = -2; j <= 2; j++) {
    const x = j * 38;
    for (const y of [-2.4, 2.4]) {
      const end = Math.abs(j) === 2;
      const offset = end ? x + Math.sign(j) * 4 : x,
        length = end ? 46.05 : 38.05;
      f.box(offset, y, 15.6, length, 1.79, 2.39, 0xb9c2c3);
      f.box(offset, y, 14.36, length, 0.58, 0.16, 0x404e58);
      for (let k = -18; k < 19; k += 4) f.box(x + k, y, 15.56, 0.16, 2.04, 2.65, zinc);
    }
    if (j) {
      f.drum(x, 0, 6.55, 0.74, 16, 0x949b9f);
      f.box(x, 0, 17.56, 2.4, 10.5, 1.5, enamel);
      for (const side of [-1, 1]) f.box(x, side * 4.79, 15.87, 1.38, 1, 4.5, zinc);
    }
  }
  // A pair of two-car services pass above the railway on their way to
  // opposite platforms. The second follows through the view behind the cab.
  for (const direction of [-1, 1]) {
    const event = p.travel(s) - direction * 205;
    p.moving(
      f.offset(0, -direction * 2.4, 0),
      (g) => {
        for (const i of [-1, 1]) cabin(g.offset(i * 7.5, 0, 0), i, direction);
      },
      (node, time, a, position = event) => {
        const x = direction * 82 * Math.tanh((position - event) / 342);
        node.position.set(a.x + x * a.c, a.y + x * a.s, a.z);
      },
    );
  }
}
