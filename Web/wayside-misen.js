// A crossing from Miyajimaguchi. The Misen Maru is double-ended with
// matching loading ramps and a raised, orange-framed passenger deck.
import { lit } from './wayside-light.js';
import { sail } from './wayside-tourboat.js';

const white = 0xfff9ef,
  black = 0x1e2931,
  rail = 0xf54912,
  steel = 0xabbfc3,
  foam = 0xd6f4ee,
  glass = lit(0x182f40, 0.45, 0xffd387),
  lamp = lit(0xfffae2, 2, 0xffd787);

function misen(f) {
  // The red waterline and deep windows run between the two ramps.
  f.box(0, 0, -0.08, 31, 10.13, 1.13, 0xb72823);
  f.box(0, 0, 1.07, 32.49, 10.31, 1.28, white);
  f.box(0, 0, 2.64, 18.86, 10.16, 1.88, glass);
  f.box(0, 0, 3.74, 33.61, 10.4, 0.48, black);
  f.box(0, 0, 4.08, 31.72, 10.5, 0.34, rail);
  // Two open promenades wrap the cabin and the wheelhouses.
  f.box(0, 0, 5.34, 20.33, 6.65, 2.34, glass);
  f.box(0, 0, 6.44, 25.73, 10.23, 0.46, white);
  f.box(0, 0, 7.75, 21.6, 6.69, 2.21, glass);
  f.box(0, 0, 8.96, 23.88, 9.81, 0.31, white);
  for (const d of [-1, 1]) {
    f.box(d * 13.18, 0, 2.64, 7.56, 10.32, 1.91, white);
    f.beam(d * 16.12, 0, 0.49, d * 18.28, 0, 3.93, 9.58, white, 0.64);
    f.box(d * 18.06, 0, 3.99, 0.86, 9.7, 0.25, black);
    f.box(d * 9.3, 0, 7.74, 4.25, 8.71, 2.22, glass);
    f.box(d * 11.47, 0, 6.78, 0.24, 8.78, 0.58, white);
    for (let j = -2; j <= 2; j++) f.box(d * 11.47, 2.09 * j, 7.9, 0.18, 0.19, 2.11, white);
    f.box(d * 4.23, 0, 10.21, 0.19, 0.19, 2.41, white);
    f.box(d * 4.23, 0, 10.62, 0.23, 2.46, 0.24, white);
    f.box(d * 4.23, 0, 11.48, 0.36, 0.36, 0.42, lamp);
    // Orange shoulders rise diagonally from each end of the car deck.
    f.box(0, d * 5.07, 6.72, 19.67, 0.42, 0.97, rail);
    for (const end of [-1, 1])
      f.beam(end * 13.82, d * 5, 4.01, end * 9.36, d * 5, 6.79, 0.51, rail, 1.19);
    for (let i = -3; i <= 3; i++) {
      f.box(i * 2.91, d * 4.92, 6.55, 0.19, 0.16, 4.64, steel);
      f.box(i * 2.91, d * 5.11, 2.64, 0.24, 0.26, 1.86, 0xb6875d);
    }
    f.box(0, d * 5.03, 5.07, 24.37, 0.14, 0.16, white);
    f.box(0, d * 4.94, 7.61, 18.47, 0.14, 0.16, white);
    // A short split wake. Keep even the outer tips in the bay.
    f.beam(15, d * 4.88, 0.16, 2, d * 6.69, 0.11, 0.57, foam, 0.19);
    f.beam(-4, d * 5.44, 0.1, -29, d * 9.42, 0.15, 0.79, foam, 0.17);
    f.beam(-14, d * 2.54, 0.18, -26, d * 3.17, 0.09, 1.81, foam, 0.21);
  }
}

export function miyajimaFerry(p, s, side) {
  sail(p, s, p.water(s, side * 73, side * 1.26), misen);
}
