// A station has a 120 m street frontage, centred on the six reserved
// lots opposite the tracks. Local -Y is the public face of the building.
// Boxes, columns and glazing use the cell's existing instanced batches.
export const pale = 0xece9dd,
  frame = 0xb7c0c1,
  steel = 0x586773,
  slate = 0x354151,
  dark = 0x272f39,
  glass = 0x345c70,
  sky = 0x6592a4,
  wood = 0x86472a,
  copper = 0xc28e5c;

export function pane(f, x, y, z, w, h, cols, rows = 1, tint = glass, trim = frame) {
  f.windows(x, y, z, w, 0.19, h, tint);
  for (let i = 0; i <= cols; i++) f.box(x + (i / cols - 0.5) * w, y - 0.14, z, 0.2, 0.24, h, trim);
  for (let i = 0; i <= rows; i++) f.box(x, y - 0.16, z + (i / rows - 0.5) * h, w, 0.24, 0.23, trim);
}

// Windows continue around the corners. From a train the first thing
// you see is the end wall, long before you see the front doors.
export function storeys(f, w, d, floors, step, wall, windows = glass, gap = 1.42) {
  const h = floors * step;
  f.floors(w, d, floors, step, wall, windows, gap);
  for (const side of [-1, 1]) {
    for (const y of [-0.49, -0.24, 0.05, 0.29, 0.49])
      f.box(side * w * 0.5, y * d, h * 0.5, 0.3, 0.37, h, wall);
    f.box(side * (w * 0.5 - 0.33), -d * 0.5, h * 0.5, 0.74, 0.42, h, wall);
  }
  f.box(0, 0, h, w + 0.68, d + 0.65, 0.61, wall);
}

export function porch(f, x, y, width, h, n, color = pale) {
  f.box(x, y, h, width, 4.3, 0.5, color);
  f.box(x, y - 2.14, h - 0.18, width, 0.19, 0.22, steel);
  for (let i = 0; i <= n; i++) {
    const s = x + (i / n - 0.5) * (width - 2);
    f.drum(s, y - 1.4, h * 0.47, 0.22, h, color);
    f.beam(s, y - 1.4, h - 1.55, s, y + 0.78, h - 0.26, 0.21, frame);
  }
}

export function dial(f, x, y, z, r, face = pale, hands = dark) {
  f.oval(x, y, z, r * 1.12, 0.26, r * 1.12, hands);
  f.oval(x, y - 0.13, z, r, 0.24, r, face);
  for (let i = 0; i < 12; i++) {
    const a = (i * Math.PI) / 6,
      dx = Math.cos(a) * r,
      dz = Math.sin(a) * r;
    f.beam(
      x + dx * 0.77,
      y - 0.4,
      z + dz * 0.77,
      x + dx * 0.95,
      y - 0.4,
      z + dz * 0.95,
      0.12,
      hands,
      0.057 * r,
    );
  }
  for (const [dx, dz] of [
    [-0.59, 0.35],
    [0.58, 0.51],
  ])
    f.beam(x, y - 0.43, z, x + dx * r, y - 0.43, z + dz * r, 0.15, hands, 0.09 * r);
}

// A standing seam barrel vault with a separate arched street elevation.
export function vault(f, w, d, h, rise, cladding) {
  const z = (x) => h + rise * Math.sqrt(Math.max(0, 1 - ((2 * x) / w) ** 2));
  f.windows(0, 0, h * 0.5, w, d, h, glass);
  f.solid('arch', 0, 0, h, w * 0.5, d, rise, glass);
  for (let i = 0; i < 16; i++) {
    const p = (Math.PI * i) / 16,
      q = (Math.PI * (i + 1)) / 16;
    const a = (w * Math.cos(p)) / 2,
      b = (w * Math.cos(q)) / 2;
    f.beam(a, 0, z(a), b, 0, z(b), d + 1.6, cladding, 0.54);
    f.beam(a, -d * 0.5 - 0.87, z(a), b, -d * 0.5 - 0.87, z(b), 0.5, frame, 0.66);
  }
  for (let i = -5; i <= 5; i++) {
    const x = (i * w) / 10;
    f.box(x, -d * 0.5 - 0.24, z(x) * 0.5, 0.26, 0.42, z(x), frame);
  }
  for (let i = 1; i <= 3; i++) f.box(0, -d * 0.5 - 0.31, (h * i) / 3, w, 0.35, 0.27, frame);
  for (const s of [-1, 1]) {
    // Keep the strip of side windows between the two metal panels.
    // These end walls face the cab throughout the approach.
    const x = s * w * 0.5,
      sill = h * 0.55 - 1.8,
      lintel = sill + 3.6,
      top = h * 0.92;
    f.box(x, 0, sill / 2, 0.46, d + 0.25, sill, cladding);
    f.windows(x, 0, sill + 1.8, 0.49, d + 0.38, 3.6, glass);
    f.box(x, 0, (top + lintel) / 2, 0.46, d + 0.25, top - lintel, cladding);
  }
}
