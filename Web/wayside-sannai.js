// Sannai-Maruyama. The six post holes are two rows of three, set
// 4.2 m apart. Keep the spaces between the tiers open to the sky.
const bark = 0x78503c,
  post = 0x9a7053,
  knots = 0x543f33,
  straw = 0xbfa679;

function storehouse(f) {
  for (const x of [-3, 0, 3]) {
    for (const side of [-1, 1]) {
      f.drum(x, side * 1.97, 1.09, 0.24, 3.12, bark);
      f.drum(x, side * 1.97, 2.12, 0.55, 0.23, knots);
    }
  }
  f.box(0, 0, 2.52, 7.94, 5.16, 0.42, knots);
  f.box(0, 0, 3.66, 7.74, 4.98, 1.86, post);
  for (const d of [-1, 1]) {
    f.box(d * 3.88, 0, 3.76, 0.21, 1.27, 2.02, knots);
    f.beam(0, d * 3.65, 4, 0, 0, 7.44, 9.8, straw, 0.83);
    f.beam(0, d * 3.63, 3.69, 0, 0, 7.13, 9.71, bark, 0.59);
    for (let i = 0; i < 4; i++)
      f.box(d * 3.82, 0, 4.68 + i * 0.65, 0.29, 5.21 - i * 1.34, 0.68, i % 2 ? bark : post);
  }
  f.box(0, 0, 7.62, 9.16, 1.2, 0.47, 0x948057);
}

export function sannai(p, s, side) {
  const field = p.at(s, side * 20, -0.85, -0.12);
  field.oval(0, 4, -0.98, 23, 12.5, 1.25, 0xb7986c);
  const f = field.offset(0, 0, 0, 1.08);
  for (const x of [-4.2, 0, 4.2]) {
    for (const y of [-2.1, 2.1]) {
      f.drum(x, y, 7, 0.56, 16, x ? post : 0x876047);
      f.drum(x, y, 15, 0.46, 0.07, 0xd0ad83);
      f.drum(x, y, 0.35, 0.79, 0.88, knots);
    }
  }
  for (const z of [3.77, 8.06, 12.35]) {
    for (const x of [-4.2, 0, 4.2]) {
      f.axle(x, 0, z, 0.34, 7.16, bark);
      for (const y of [-2.1, 2.1]) {
        f.drum(x, y, z - 0.4, 0.63, 0.48, knots);
        f.drum(x, y, z + 0.72, 0.65, 0.39, knots);
        f.axle(x, y * 1.7, z, 0.28, 0.08, 0xc39b6e);
      }
    }
    for (const y of [-2.68, -1.47, 1.47, 2.68])
      f.offset(0, y, z + 0.39, Math.PI / 2).axle(0, 0, 0, 0.22, 11.66, bark);
    f.box(0, 0, z + 0.68, 10.49, 3.36, 0.21, 0xa48360);
  }
  storehouse(field.offset(13, 6, 0, 0.46));
  storehouse(field.offset(-8, 20, 0, -0.63));
}
