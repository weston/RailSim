// The Horikawa canal irrigates the plain above the Chikugo. The
// three wheels share a current but the smaller wheels turn faster.
const timber = 0x75482d,
  iron = 0x393a35,
  pine = 0xcc9451,
  bank = 0x858470;

export function asakura(p) {
  // Low bunds, water and transplants. Keep the near corner of each
  // flooded plot open for the diagonal intake and the raised flume.
  for (let i = 0; i < 10; i++) {
    const s = i * 16 + 8;
    for (const side of [-1, 1]) {
      const intake = side > 0 && p.near('waterwheels', s, 24);
      const f = p.at(s, side * 27, -0.81);
      f.box(0, 0, -0.22, 16.17, 32, 0.44, i % 3 ? 0x619c9a : 0x72a8b2);
      for (const d of [-1, 1]) f.box(0, d * 16, -0.11, 16.39, 0.71, 0.66, 0x788548);
      if (!intake) {
        f.box(-7.89, 0, -0.08, 0.76, 32, 0.48, 0x91903a);
        for (let j = -6; j <= 6; j += 2) {
          if (p.compact && j % 4 === 0) continue;
          f.solid('rice', j, 0, -0.03, 1.45, 29.8, 0.47, 0xa4c343);
        }
      }
      const far = p.at(s, side * 62, -0.91);
      far.box(0, 0, -0.21, 16.31, 31, 0.57, 0x889836);
      for (let j = -2; j <= 2; j++)
        far.box(3 * j, 0, 0.11, 0.62, 30.57, 0.41, i % 3 ? 0xb7b542 : 0xaab957);
    }
  }
}

// One instanced box batch per rotor. The double rims sandwich the
// bucket boards. A bucket over the crown tips into the high trough.
function rotor(f, r) {
  const n = 16;
  for (let i = 0; i < n; i++) {
    const a = (i * 2 * Math.PI) / n;
    const b = ((i + 1) * 2 * Math.PI) / n;
    const x = Math.cos(a),
      z = Math.sin(a);
    for (const d of [-0.64, 0.64]) {
      f.beam(0, d, 0, x * r, d, z * r, 0.13, timber, 0.14);
      f.beam(x * r, d, z * r, r * Math.cos(b), d, r * Math.sin(b), 0.2, iron, 0.19);
    }
    f.beam(x * (r - 0.4), 0, z * (r - 0.4), x * (r + 0.22), 0, z * (r + 0.22), 1.44, pine, 0.16);
    f.beam(x * r, 0, z * r, x * r - z * 0.28, 0, z * r + x * 0.28, 1.44, timber, 0.14);
    if (i < 4) f.beam(-0.39 * x, 0, -0.39 * z, 0.39 * x, 0, 0.39 * z, 1.72, timber, 0.34);
  }
}

export function waterwheels(p, s, side) {
  const f = p.at(s, side * 24, -0.18, -0.71);
  f.box(0, 0, -0.67, 29, 3.18, 1.34, 0x3b8892);
  for (const d of [-1, 1]) {
    f.box(0, d * 1.76, -0.49, 29.5, 0.62, 1.47, bank);
    f.box(0, d * 1.76, 0.29, 29.61, 0.81, 0.19, 0xc2bda3);
    for (let i = 0; i < 4; i++) {
      const x = (10.9 + i) * d;
      f.box(x, i * 0.61 - 0.91, 0.03, 1.62, 0.12, 0.09, 0x8ecdc6);
    }
  }
  for (const [x, r] of [
    [-6.67, 3.08],
    [0.26, 2.75],
    [6.52, 2.43],
  ]) {
    const h = r - 0.16;
    f.axle(x, 0, h, 0.23, 4.31, iron);
    for (const d of [-1, 1]) {
      const y = d * 1.78;
      f.box(x, y, h / 2, 0.39, 0.36, h, timber);
      for (const k of [-1, 1]) f.beam(x + k * 1.56, y, 0.28, x, y, h, 0.18, timber, 0.23);
    }
    p.moving(
      f.offset(x, 0, h),
      (wheel) => rotor(wheel, r),
      (node, time) => {
        node.rotation.order = 'ZYX';
        node.rotation.y = (time * 0.94) / r;
      },
    );
  }
  // Water leaves the chute for the higher fields behind the wheels.
  f.box(0, 1.08, 3.37, 21.6, 0.62, 0.38, timber);
  f.box(0, 1.08, 3.6, 21.61, 0.41, 0.1, 0x76bebe);
  for (let i = -2; i <= 2; i++) f.box(i * 5, 1.11, 1.55, 0.23, 0.24, 3.37, timber);
  f.beam(-10.62, 1.08, 3.35, -10.62, 6.91, 0.11, 0.85, timber, 0.39);
  f.beam(-10.62, 1.08, 3.58, -10.62, 6.91, 0.34, 0.58, 0x78bbcb, 0.15);
}
