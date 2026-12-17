// Tonami's new observation tower has a double spiral stair, four
// green fins and three cultivars at different heights above the deck.
import { lit } from './wayside-light.js';

const ivory = 0xe5e8d9,
  leaf = 0x82b549,
  steel = 0x536769,
  circle = Math.PI * 2;

function tulip(f, x, y, height, paint) {
  const g = f.offset(x, y, height);
  f.beam(0.46 * x, 0.46 * y, 12.68, x, y, height, 0.28, 0x5a933e);
  g.oval(0, 0, 0, 1.07, 1.07, 0.91, paint);
  for (let j = 0; j < 5; j++) {
    const a = (j * circle) / 5;
    const petal = g.offset(0.71 * Math.cos(a), 0.71 * Math.sin(a), 0.69, a);
    petal.oval(0, 0, 0, 0.45, 0.77, 1.12 + 0.15 * (j % 2), paint);
  }
}

export function tulipTower(p, s, side) {
  const f = p.at(s, side * 28, -0.88);
  f.drum(0, 0, 0, 7.36, 0.71, ivory);
  f.drum(0, 0, 5.81, 0.89, 11.72, steel);
  for (const d of [-1, 1]) {
    // At the lower landing the walkway meets the two grassy banks.
    f.oval(d * 17, 0, -1.2, 8.74, 10.21, 5.68, 0x80ad42);
    f.box(d * 8.07, 0, 4.12, 9.84, 2.96, 0.41, ivory);
    for (const y of [-1.35, 1.35]) {
      f.box(d * 8.07, y, 5.28, 9.86, 0.12, 0.12, steel);
      for (let j = 4; j <= 12; j += 2) f.box(d * j, y, 4.79, 0.12, 0.12, 1.05, steel);
    }
    for (let i = 0; i < 26; i++) {
      const a = (circle * i) / 16;
      const g = f.offset(2.23 * d * Math.cos(a), 2.23 * d * Math.sin(a), i * 0.46 + 0.49, a);
      g.box(0, 0, 0, 3.26, 1.43, 0.34, i % 2 ? 0xc4cdbc : 0xa9b5b1);
    }
  }
  for (let i = 0; i < 12; i++) {
    const g = f.offset(0, 0, 0, (i * circle) / 12);
    g.drum(3.99, 0, 6.21, 0.12, 12.52, steel);
    g.drum(5.18, 0, 13.19, 0.09, 1.31, steel);
    g.beam(5.18, 0, 13.85, 4.486, 2.59, 13.85, 0.13, steel);
    if (i % 3 === 0) {
      g.beam(3.91, 0, 0, 5.41, 0, 12.31, 1.86, leaf, 0.84);
      g.beam(5.41, 0, 12.12, 5.83, 0, 14.48, 1.02, leaf, 0.59);
    }
  }
  f.drum(0, 0, 12.23, 5.38, 0.74, ivory);
  const bed = f.offset(0, 0, 0, 0.93);
  tulip(bed, -2.53, 0.35, 18.14, lit(0xffc500, 0.36));
  tulip(bed, 0, 0, 24.05, lit(0xf12d29, 0.38));
  tulip(bed, 2.65, 0.13, 20.24, lit(0xfffbee, 0.28));
}
