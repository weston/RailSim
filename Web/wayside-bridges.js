import { lit } from './wayside-light.js';
import { crag } from './wayside-land.js';

const enamel = 0xe7ece9,
  underside = 0x59636b,
  steel = 0xa8b7bb,
  cable = 0xc5cfd2;
const stone = 0x898475,
  white = 0xe5dfcb,
  vermilion = 0xd24a29;

export function seto(p, id, sections) {
  const first = sections.indexOf('seto'),
    last = sections.lastIndexOf('seto');
  const span = (last - first + 1) * 160;
  const f = p.centre(0); // A single tangent between Kojima and Sakaide.
  const start = (id - first) * 160;
  const pier = Math.round((span * 0.185) / 16) * 16,
    mid = span / 2;
  const height = Math.min(139, span * 0.132);
  const catenary = (x) => {
    const d = Math.min(x, span - x);
    if (d < pier) return 13 + (height - 13) * (d / pier) ** 1.54;
    return 17 + (height - 17) * ((mid - d) / (mid - pier)) ** 2;
  };
  // White beads trace the cable against the sky from shore. From the
  // lower deck, see the blue-white steel and amber pools under the road.
  const w = 13.1;
  const flood = lit(enamel, 0.135, 0xc3dfff);
  const pin = lit(enamel, 2.9, 0xfff2d9);
  const deckLight = lit(white, 1.52, 0xffd597);
  const walkwayLight = lit(0xa88e55, 1.64, 0xffad38);
  // Open web between the lower railway and upper expressway.
  f.box(80, 0, 10.84, 160, 25.2, 1.05, underside);
  f.box(80, 0, 11.52, 160, 25, 0.39, 0x49515a);
  for (let k = -2; k <= 2; k++) f.box(80, k * 5, 10.03, 160, 0.37, 0.63, steel);
  for (const side of [-1, 1]) {
    const y = w * side;
    for (const z of [-1.58, 10.38]) f.box(80, y, z, 160, 1.1, 1.43, enamel);
    f.box(80, side * 12.55, 12.25, 160, 0.43, 1.43, enamel);
    for (let bay = 0; bay < 160; bay += 16) {
      const x = start + bay;
      // Recess the first and last bents behind the catenary on land.
      const i = x === 0 ? 3 : bay;
      const far = x + 16 === span ? bay + 13 : bay + 16;
      if (side === 1) f.box(i, 0, 9.81, 0.78, 27.1, 1.2, steel);
      if (x % 32 === 0) {
        f.box(i, side * 8.6, 9.09, 0.62, 1.46, 0.24, underside);
        f.box(i, side * 8.6, 8.93, 0.49, 1.25, 0.17, deckLight);
        f.box(i, y - side * 0.56, 2.87, 0.75, 0.36, 0.67, underside);
        f.box(i, y - side * 0.66, 2.84, 0.79, 0.38, 0.37, walkwayLight);
      }
      f.box(i, y, 4.69, 0.74, 0.95, 12.4, enamel);
      f.beam(i, y, x % 32 ? -1 : 10, far, y, x % 32 ? 10 : -1, 0.75, flood, 0.94);
      f.beam(i, y, 6.3, i, side * 9.8, 9.77, 0.62, steel, 0.54);
      f.box(i, y, 9.52, 1.91, 1.39, 1.73, enamel);
      const z = catenary(x),
        end = catenary(x + 16);
      f.beam(i, y, z, far, y, end, 0.91, cable);
      f.box((i + far) / 2, y, (z + end) / 2 + 0.43, 1, 1.11, 0.88, pin);
      f.box(i, y, (z + 11) / 2, 0.14, 0.15, z - 11, cable);
      if (x === pier || x === span - pier) {
        f.box(i, y * 1.21, -16, 19, 12, 22, stone);
        f.box(i, y * 1.21, -4, 13, 9, 4, enamel);
        f.beam(i, y * 1.21, -3, i, y, height + 6, 5.2, flood, 6.3);
        f.box(i, y, height + 5, 7.6, 6, 6, steel);
        f.box(i, y, height + 8, 1.34, 1.31, 1.67, lit(vermilion, 2.26, 0xff3018));
        for (const h of [0.22, 0.55, 0.88]) {
          if (side === 1) f.box(i, 0, height * h, 5.36, 29.8, 4.69, flood);
          f.beam(i, y, height * h - 12, i, side * 3, height * h, 2, enamel);
        }
      } else if (x % 160 === 0 && (x < pier || x > span - pier)) {
        f.box(i, y, -15, 5, 4, 31, steel);
        f.box(i, y, -4, 8, 6, 3.2, enamel);
      }
      if (x + 16 === span) {
        f.box(far, y, 4.69, 0.74, 0.95, 12.4, enamel);
        f.box(far, y, -15, 5, 4, 31, steel);
        f.box(far, y, -4, 8, 6, 3.2, enamel);
        f.box(far, y, 11.91, 0.63, 0.72, 2.44, cable);
      }
    }
  }
}

export function island(bank, radius) {
  const r = bank.plot.random;
  // Worn rock fringe, tree-covered saddles and tiny waterside roofs.
  crag(bank, radius, radius * 0.66, radius * (0.55 + 0.19 * r()));
  bank.box(0, -radius * 0.57, 1, radius * 0.69, 12, 3, stone);
  for (let j = -2; j <= 2; j++) {
    bank.box(j * 9, -radius * 0.57, 4.43, 7.33, 5, 4, white);
    bank.box(j * 9, -radius * 0.57, 6.81, 8.1, 6, 0.89, j % 2 ? 0x4f5861 : 0xa65b3a);
    bank.box(
      j * 9,
      -radius * 0.57 - 2.55,
      4.76,
      5,
      0.18,
      1.35,
      j % 2 ? 0x384a4b : lit(0x384a4b, 0.7, 0xffbd75),
    );
  }
  const beacon = bank.offset(radius * 0.35, -radius * 0.57, 2.53);
  beacon.drum(0, 0, 5, 1.42, 10, enamel);
  beacon.drum(0, 0, 9, 1.47, 2.8, vermilion);
  beacon.drum(0, 0, 10.5, 1.86, 0.38, enamel);
  beacon.drum(0, 0, 11.3, 0.69, 1.4, lit(vermilion, 2.7, 0xff4e2f));
}

export function tama(p, id, sections) {
  // Alongside Rokugo, a separate green line skims the floodplain.
  const f = p.at(0, -38);
  for (const side of [-1, 1]) {
    if (sections[id + side] === 'tama') continue;
    // Seat the end span on the levee. Return the wing walls into the
    // bank and stop the contact wire on a final portal over the joint.
    const x = side < 0 ? 0 : 160;
    f.box(x, 0, -4.79, 5.11, 11.27, 7.51, stone);
    f.box(x, 0, -1.41, 5.39, 11.57, 0.87, steel);
    for (const edge of [-1, 1]) {
      f.box(x + side * 1.7, edge * 5.17, -1.39, 7.6, 0.77, 3.01, stone);
      f.box(x, edge * 4.4, 3.33, 0.17, 0.21, 8, underside);
      f.box(x, edge * 1.88, 6.21, 0.087, 0.085, 1.45, underside);
    }
    f.box(x, 0, 7, 0.21, 9.1, 0.31, underside);
  }
  for (let j = 0; j < 5; j++) {
    const x = 16 + j * 32;
    f.drum(x, 0, -4.6, 2.08, 8.8, 0x948f7f);
    f.box(x, 0, -1.61, 4.08, 11, 1.19, 0xb2ada5);
    f.box(x, 0, -0.67, 32, 9, 0.75, 0x477867);
    for (const y of [-4.4, 4.4]) {
      f.box(x, y, -0.71, 32, 0.53, 1.77, 0x438e79);
      f.box(x, y, 3.33, 0.17, 0.21, 8, underside);
    }
    f.box(x, 0, 7, 0.21, 9.1, 0.31, underside);
    for (const sign of [-1, 1]) {
      f.beam(x, sign * 4.4, 5.38, x, sign * 3.16, 7, 0.16, underside);
      f.box(x, sign * 1.88, 6.21, 0.087, 0.085, 1.45, underside);
      f.drum(x, sign * 1.88, 6.61, 0.16, 0.46, enamel);
    }
  }
  for (const y of [-1.88, 1.88]) {
    f.box(80, y, 5.5, 160, 0.039, 0.038, underside);
    // Recessed concrete under the rails touches the green crossbeams.
    f.box(80, y, -0.18, 160, 2.64, 0.26, underside);
    for (const d of [-0.59, 0.59]) f.box(80, y + d, 0.055, 160, 0.115, 0.22, steel);
  }
  // A narrow service walk stands just behind each girder.
  for (const y of [-4.4, 4.4]) {
    f.box(80, y, 0.95, 160, 0.074, 0.083, steel);
    f.box(80, y, 0.56, 160, 0.061, 0.064, steel);
    for (let x = 2; x < 160; x += 4) f.box(x, y, 0.54, 0.083, 0.091, 0.85, steel);
  }
  for (const side of [-1, 1]) {
    const g = p.water(80, side * 187);
    g.oval(0, 0, -0.43, 105, 65, 2.42, 0x74803b);
    for (let i = 0; i < 16; i++)
      g.tree((p.random() - 0.5) * 151, (p.random() - 0.5) * 50, 0.5, 4 + p.random() * 6, 2);
  }
}
