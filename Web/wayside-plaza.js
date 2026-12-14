import { block } from './wayside-rail.js';
import { circle } from './wayside-kit.js';

const iron = 0x454643,
  stone = 0x868276,
  white = 0xfaf3e0,
  wood = 0x96452b,
  pane = 0x1c3945;
const dark = 0x222933,
  zinc = 0xb1b8b6,
  roof = 0x394553,
  gold = 0xd8a22b;

export function tsuzumi(p, s, side) {
  // The pillars twist in opposite directions like the lacing on a drum.
  const f = p.at(s, side * 30, -1, (side < 0 ? Math.PI : 0) - side * 0.68);
  for (const d of [-1, 1]) {
    const x = d * 8.46;
    f.drum(x, 0, 0.46, 2.82, 1, stone);
    for (let j = 0; j < 18; j++) {
      const a = (j * circle) / 18,
        b = a + d * 1.44;
      f.beam(
        x + 2.71 * Math.cos(a),
        2.71 * Math.sin(a),
        0.86,
        x + 5.38 * Math.cos(b),
        5.38 * Math.sin(b),
        13.54,
        0.54,
        j % 2 ? wood : 0x773c2c,
        0.81,
      );
    }
    for (let z = 1; z < 4; z++) f.drum(x, 0, 3.17 * z, 2.22 + 0.52 * z, 0.33, 0x5a3529);
    f.box(x, 0, 13.36, 11.57, 10.55, 0.79, iron);
  }
  const crown = (x) => 13.6 + 2.72 * (x / 17) ** 2;
  for (let x = -17; x < 17; x++) {
    const z = crown(x),
      z1 = crown(x + 1);
    f.beam(x, 0, z, x + 1, 0, z1, 12.34, wood, 1.08);
    f.beam(x, 0, z + 1.22, x + 1, 0, z1 + 1.22, 12.9, 0x473734, 0.5);
    for (const sign of [-1, 1]) {
      f.box(x, sign * 6.11, z + 0.38, 0.38, 1.4, 1.08, 0xbe8057);
      f.box(x, sign * 6.63, z - 0.71, 0.43, 1.24, 0.53, wood);
    }
  }
  for (let i = -3; i <= 3; i++) {
    const g = f.offset(i * 9, 32, 0);
    for (const d of [-1, 1]) {
      g.beam(0, 0, 21, 0, d * 17, 14, 8.92, 0x659098, 0.41);
      g.beam(-4.4, 0, 21.23, -4.4, d * 17, 14.27, 0.43, zinc, 0.31);
      g.box(-4.46, d * 17, 6.98, 0.43, 0.42, 14.11, zinc);
    }
  }
}

export function stationCourt(p) {
  const side = 1;
  for (let j = 0; j < 5; j++) {
    block(p.at(15 + j * 32, side * 33, -1), 29, 34, 5 + (j % 2) * 2, 0xc8bba9);
    for (const d of [-1, 1]) {
      const g = p.at(15 + j * 32, d * 11.31, -0.96);
      g.box(0, 0, 0.63, 32.27, 2.35, 1.41, stone);
      g.box(0, 0, 1.36, 32.28, 2.47, 0.14, white);
      if (d * side < 0) g.tree(2, 0, 1.38, 5.16, 2);
    }
  }
}

// A dark timber keep for Matsumoto and Kumamoto, white plaster for Himeji.
// Individual tiled hips, ridge ornaments and shuttered arrow slits.
function donjon(f, floors, body, scale = 1) {
  const black = body === dark;
  const s = scale;
  for (let i = 0; i < 6; i++) {
    const w = 29 - 1.41 * i;
    f.box(0, 0, (i + 0.5) * 1.29 * s, w * s, w * 0.82 * s, 1.32 * s, i % 2 ? stone : 0x68695e);
  }
  for (let level = 0; level < floors; level++) {
    const z = 7.78 + level * 5.36;
    const w = 10 - level * (4.23 / (floors - 1)),
      l = 0.8 * w;
    f.box(0, 0, (z + 2.62) * s, w * 2 * s, l * 2 * s, 5.31 * s, body);
    f.box(0, 0, (z + 3.36) * s, (w * 2 + 0.22) * s, (l * 2 + 0.2) * s, 1.81 * s, white);
    for (let side = 0; side < 4; side++) {
      const g = f.offset(0, 0, z * s, (side * Math.PI) / 2);
      const u = side % 2 ? l : w,
        v = side % 2 ? w : l;
      for (let i = -3; i <= 3; i++) {
        g.box(
          i * u * 0.253 * s,
          -(v + 0.13) * s,
          3.17 * s,
          0.74 * s,
          0.23 * s,
          1.38 * s,
          black ? iron : dark,
        );
        if (!level) g.box(i * u * 0.253 * s, -(v + 0.06) * s, 1.24 * s, 0.48 * s, 0.21 * s, 0.67 * s, dark);
      }
      for (let j = 0; j < 5; j++) {
        const y = v + 2.46 - j * 0.94;
        g.beam(
          0,
          -y * s,
          (4.19 + 0.106 * j * j) * s,
          0,
          (-y + 1.03) * s,
          (4.19 + 0.106 * (j + 1) ** 2) * s,
          2 * (u + 2.48 - j * 0.92) * s,
          roof,
          0.36 * s,
        );
      }
      g.box(0, -(v + 2.29) * s, 4.19 * s, (2 * u + 5) * s, 0.56 * s, 0.68 * s, roof);
      const h = level === floors - 1 ? 3.5 : 2.78;
      const width = level === floors - 1 ? u * 0.98 : u * 0.56;
      for (let k = 0; k < 6; k++)
        g.box(
          0,
          -(v + 0.97) * s,
          (4.38 + (h * k) / 6) * s,
          width * 2 * (1 - k / 6) * s,
          2.61 * s,
          0.67 * s,
          white,
        );
      for (const sign of [-1, 1]) {
        g.beam(
          0,
          -(v + 1.82) * s,
          (4.49 + h) * s,
          width * 1.18 * sign * s,
          -(v + 1.82) * s,
          4.41 * s,
          2.56 * s,
          roof,
          0.41 * s,
        );
        g.beam(
          u * 0.73 * sign * s,
          -(v + 2.27) * s,
          4.28 * s,
          (u + 2.94) * sign * s,
          -(v + 2.27) * s,
          4.99 * s,
          0.62 * s,
          roof,
          0.48 * s,
        );
      }
    }
    if (level === floors - 1) {
      for (const sign of [-1, 1]) {
        f.beam(0, sign * l * s, (z + 4.8) * s, 0, 0, (z + 9.11) * s, (2 * w + 1) * s, roof, 0.59 * s);
        f.oval(w * s * sign, 0, (z + 9.78) * s, 0.59 * s, 0.52 * s, 1.27 * s, gold);
      }
      f.box(0, 0, (z + 9.22) * s, (2 * w + 1.64) * s, 0.88 * s, 0.71 * s, roof);
    }
  }
}

export function castle(f, black = false, floors = 5) {
  const body = black ? dark : white;
  donjon(f, floors, body);
  for (const d of [-1, 1]) {
    f.box(d * 19, 0, 4.2, 16, 9.4, 8.49, white);
    f.box(d * 19, 0, 8.59, 16.22, 10.36, 1.25, roof);
    f.box(d * 19, 0, 2.59, 16.62, 9.83, 5.34, stone);
    donjon(f.offset(d * 27, -3, 0), 2, body, 0.6);
  }
}

export function crowCastle(p, s, side) {
  // Asymmetrical silhouette. A secondary keep to one side, open red
  // balustrade on the moon-viewing pavilion at the other end.
  const f = p.at(s, side * 51, -0.34, (side < 0 ? Math.PI : 0) + 0.24);
  donjon(f, 5, dark, 0.92);
  f.box(16, 0, 5.52, 16, 8.31, 6.42, dark);
  f.box(16, 0, 3.2, 16, 9, 6.42, stone);
  f.box(16, 0, 9.08, 16.6, 10, 0.78, roof);
  donjon(f.offset(22, 0, 0), 3, dark, 0.71);
  const g = f.offset(-17, -0.17, 0);
  for (let i = 0; i < 4; i++) g.box(0, 0, i * 1.29 + 0.57, 17 - i, 17 - i, 1.4, i % 2 ? stone : 0x68695e);
  g.box(0, 0, 6.7, 12.2, 12.2, 3.21, dark);
  g.box(0, 0, 8.42, 16.5, 17.5, 0.52, white);
  g.box(0, 1, 10.43, 10.42, 9, 4.03, dark);
  for (let i = 0; i < 4; i++) {
    const a = g.offset(0, 0, 0, (Math.PI * i) / 2);
    a.box(0, -8, 9.54, 16.16, 0.22, 0.27, 0xc62f1b);
    a.box(0, -8, 8.86, 16.16, 0.16, 0.26, 0xc62f1b);
    for (let j = -4; j <= 4; j++) a.box(j * 2, -8, 9.23, 0.14, 0.21, 1.53, 0xc62f1b);
    for (let j = -2; j <= 2; j++) a.box(j * 3.4, -6.81, 10.52, 0.37, 0.41, 4.17, wood);
  }
  for (let i = 0; i < 6; i++) g.box(0, 0, 12.47 + 0.29 * i, 18.22 - 1.84 * i, 18.5 - 2.75 * i, 0.47, roof);
}

const hide = 0x77614b,
  belly = 0xb0926c,
  shadow = 0x503b2a;
function pedestal(f, width) {
  f.box(0, 0, 0.37, width, 7.7, 0.84, stone);
  f.box(0, 0, 0.93, width - 0.81, 7.02, 0.32, 0x697837);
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
  f.oval(0.81, 0, -0.17, 0.79, 0.47, 0.12, shadow);
  f.oval(0.77, 0, -0.31, 0.81, 0.46, 0.19, belly);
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
  for (let j = 0; j <= 21; j++) {
    const t = j / 21,
      x = 2.13 + 6.42 * t,
      z = 5.19 + 9.18 * Math.sin(1.75 * t);
    const r = 1.47 - 0.99 * t;
    f.oval(x, 0, z, r, r, r + 0.28, j % 2 ? hide : 0x725c46);
    f.oval(x + r * 0.71, 0, z, 0.43 * r, 0.78 * r, 0.92 * r, belly);
  }
  head(f.offset(9, 0, 14.21));
}
export function raptor(p, s, side) {
  const f = p.at(s, side * 12.74, -1, -side * 1.59);
  pedestal(f, 10);
  tail(f, -1.73, 0, 4.34, 0.84);
  f.oval(0, 0, 4.39, 2.61, 1.19, 1.37, 0x6e5d45);
  f.beam(1.48, 0, 4.33, 2.82, 0, 5.77, 1.32, hide, 1.69);
  head(f.offset(3.03, 0, 5.85));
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
    for (let i = 0; i < 4; i++)
      block(
        p.at(i * 40 + 20, d * (d > 0 ? 32 : 77), -1),
        29,
        25,
        3 + ((i + p.block) % 3),
        i % 2 ? 0xc2b19f : 0xaab3b6,
      );
    for (let i = 0; i < 12; i++) p.at(i * 13 + 8, d * 48, -1).tree(1, 0, 0, 6 + p.random() * 7, 2);
  }
}
