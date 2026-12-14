// Higashida's preserved ladle cars carried liquid iron between works.
// These vehicles are scenery on the plant siding. Each is set square
// to the rail at its own midpoint so the consist follows the curve.
const dark = 0x262c32,
  oxide = 0xab5340,
  cream = 0xe4e1d3,
  iron = 0x485461,
  yellow = 0xeeac30;

function chassis(f, length, paint) {
  f.box(0, 0, 1.26, length - 0.6, 2.94, 0.45, paint);
  f.box(0, 0, 1.19, length + 0.1, 0.51, 0.44, dark);
  for (const d of [-1, 1]) {
    const x = d * (length / 2 - 2.56);
    f.box(x, 0, 0.86, 3.68, 2.41, 0.59, dark);
    for (const dx of [-1.06, 1.06]) {
      f.axle(x + dx, 0, 0.76, 0.43, 1.88, dark);
      if (!f.plot.compact) f.axle(x + dx, 0, 0.76, 0.23, 2.47, iron);
    }
  }
}

function ladle(f) {
  chassis(f, 22, oxide);
  const tank = f.offset(0, 0, 3.45, Math.PI / 2);
  tank.axle(0, 0, 0, 2.28, 8.61, oxide);
  tank.oval(0, 0, 0, 2.56, 7.21, 2.56, oxide);
  for (const d of [-1, 1]) {
    tank.axle(0, d * 3.97, 0, 2.35, 0.24, 0x783523);
    tank.axle(0, d * 5.11, 0, 1.36, 2.87, oxide);
    tank.axle(0, d * 6.84, 0, 0.84, 1.16, iron);
    f.box(d * 7.28, 0, 2.51, 1.16, 2.48, 2.71, oxide);
    f.beam(d * 7, 0, 3.7, d * 9.4, 0, 1.42, 2.19, oxide, 0.39);
    for (const side of [-1, 1]) {
      f.box(d * 9.27, side * 1.33, 2.49, 2.63, 0.089, 0.1, cream);
      for (const x of [8, 10.51]) f.box(d * x, side * 1.33, 1.99, 0.09, 0.1, 1.07, cream);
    }
  }
  f.drum(0, 0, 6, 0.88, 0.55, oxide);
  f.drum(0, 0, 6.3, 0.73, 0.08, dark);
}

function switcher(f) {
  chassis(f, 13, dark);
  f.box(0, 0, 1.59, 12.53, 3.01, 0.36, yellow);
  f.box(-1.53, 0, 2.69, 8.62, 2.27, 2.21, 0xc94a21);
  f.box(2.86, 0, 2.33, 3.84, 3.08, 1.53, 0xc94a21);
  f.box(2.86, 0, 3.71, 3.68, 3.04, 1.41, 0x183046);
  for (const x of [1, 2.86, 4.72]) f.box(x, 0, 3.81, 0.22, 3.12, 1.61, cream);
  for (const d of [-1, 1]) {
    f.box(4.86, 0.71 * d, 3.74, 0.12, 1.08, 1.01, 0x183046);
    f.box(4.89, 0.96 * d, 2.33, 0.21, 0.41, 0.36, 0xc6c5c1);
    f.box(4.92, 0.96 * d, 2.33, 0.24, 0.32, 0.25, 0xac1e1f);
  }
  f.box(2.86, 0, 4.49, 4.38, 3.31, 0.33, cream);
  f.drum(-0.84, 0, 4.22, 0.29, 1.21, dark);
  for (let j = 0; j < 6; j++) f.box(-4.79 + j * 0.5, 0, 2.83, 0.21, 2.32, 1.3, iron);
  for (const d of [-1, 1]) {
    f.box(-2.45, d * 1.36, 2.68, 6.78, 0.1, 0.11, cream);
    for (let j = 0; j < 4; j++) f.box(-5.7 + j * 2.16, d * 1.36, 2.21, 0.1, 0.1, 0.95, cream);
    f.box(-5.91, d * 0.78, 3.24, 0.18, 0.47, 0.41, 0xffe28c);
  }
}

// A train can straddle two cells. Let the owner of each wagon's
// midpoint position it, instead of extrapolating around the bend.
export function plantCars(p) {
  const hot = p.sight('blastFurnace') - p.start - 24;
  const load = p.sight('coal') - p.start;
  for (const x of [hot - 22, hot, hot + 22]) {
    if (x >= 0 && x < 160) ladle(p.at(x, 13, -0.92));
  }
  const cab = hot + 39.5;
  if (cab >= 0 && cab < 160) switcher(p.at(cab, 13, -0.92));
  for (let i = -3; i <= 3; i++) {
    const x = load + i * 14;
    if (x < 0 || x >= 160) continue;
    const f = p.at(x, 13, -0.92);
    chassis(f, 14, dark);
    f.box(0, 0, 2.29, 12.61, 2.98, 1.69, iron);
    f.box(0, 0, 3.41, 13.21, 3.27, 1.16, 0x596060);
    for (let j = -2; j <= 2; j++) f.box(j * 2.8, 0, 2.85, 0.21, 3.41, 2.34, iron);
    f.oval(0, 0, 3.82, 6.36, 1.52, 0.91 + 0.34 * (i % 2), 0x282728);
  }
}

// Survey the rails in 16 m strips, including connections across cells.
// The two short industrial roads terminate at stop blocks inside the yard.
export function plantTrack(p, id, sections, y) {
  const first = sections[id - 1] !== sections[id],
    last = sections[id + 1] !== sections[id];
  let a = p.at(first ? 4 : 0, y, -0.92);
  function buffer(f, d) {
    f.box(0, 0, 1.33, 0.36, 2.45, 0.44, oxide);
    for (const r of [-0.74, 0.74]) {
      f.beam(d * 1.71, r, 0.24, 0, r, 1.3, 0.19, iron);
      f.box(0, r, 1.33, 0.42, 0.31, 0.41, cream);
    }
  }
  if (first) buffer(a, 1);
  for (let i = 1; i <= 10; i++) {
    const b = p.at(i === 10 && last ? 156 : i * 16, y, -0.92);
    a.offset(0, 0, -0.04).join(b.offset(0, 0, -0.04), 3.49, 0x726b64, 0.47);
    for (const r of [-0.74, 0.74]) a.offset(0, r, 0.26).join(b.offset(0, r, 0.26), 0.107, 0x9e9a91, 0.18);
    a = b;
  }
  if (last) buffer(a, -1);
}
