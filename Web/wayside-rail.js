// Local rail engineering and the view down onto the adjacent town.
const silver = 0xb7c5c7,
  white = 0xf4f1e8,
  steel = 0x425363,
  pane = 0x16384b;
const red = 0xbc3f32,
  blue = 0x316981,
  teal = 0x169497;

export function block(f, length, width, floors, tone = white) {
  const h = floors * 3.34;
  f.solid('office', 0, 0, h * 0.5, length, width, h, tone);
  f.box(0, 0, h + 0.19, length + 0.49, width + 0.49, 0.45, silver);
  f.box(length * 0.22, 0, h + 1.54, 5, 4, 2.56, tone);
  f.box(-length * 0.31, -2, h + 0.91, 3.5, 2.65, 1.48, steel);
}

export function highTown(p) {
  for (const side of [-1, 1]) {
    for (let j = 0; j < 8; j++) {
      const s = 10 + j * 20;
      const f = p.at(s, side * 14.6, -10);
      f.box(0, 0, 0.15, 20.6, 12, 0.21, 0x575d60);
      f.box(0, 0, 0.27, 9, 0.19, 0.03, white);
      if (j % 4) {
        f.box(1.6, side * 2.5, 1.02, 4.8, 2.04, 1.18, j % 2 ? white : blue);
        f.box(1.82, side * 2.5, 1.83, 2.9, 1.83, 0.71, pane);
      }
      block(p.at(s, side * 33, -10), 15.7, 16, 2 + Math.floor(p.random() * 4), j % 2 ? 0xb7a598 : 0xd2cfbc);
      if (j % 2)
        block(p.at(s, side * (81 + p.random() * 32), -10), 32, 25, 8 + Math.floor(p.random() * 14), 0xc0c3c6);
    }
    for (let j = 0; j < 20; j++) {
      const f = p.at(j * 8 + 4, side * 5.37);
      f.box(0, 0, -0.41, 8.16, 0.19, 0.95, steel);
      f.box(0, 0, 0.57, 8.16, 0.13, 0.14, silver);
    }
  }
}

export function flyover(p, s) {
  const f = p.centre(s).offset(0, 0, 0, 1.13);
  f.box(0, 0, 11.64, 152, 10.43, 1.6, 0x888e93);
  f.box(0, 0, 12.55, 151.96, 10, 0.27, 0x535a5c);
  for (const side of [-1, 1]) {
    f.box(0, side * 4.9, 13.32, 152, 0.29, 1.67, 0xcdd0c8);
    f.box(0, side * 5.22, 11.34, 152, 0.43, 1.22, blue);
    for (const x of [23, 59]) {
      f.box(x * side, 0, -0.27, 3.1, 6.75, 22.63, 0x969591);
      f.box(x * side, 0, 9.75, 5.1, 10, 1.5, 0x9e9f98);
      for (const d of [-1, 1]) f.beam(x * side, 0, 6, x * side + d * 4, 0, 10, 3.45, silver, 1.46);
    }
  }
  for (let i = -2; i <= 2; i++) {
    const x = i * 17;
    f.box(x, 1, 13.48, 6.4, 2.53, 1.6, i % 2 ? white : 0xb45a42);
    f.box(x, 1, 14.71, 5, 2.2, 1.1, steel);
  }
}

export function truss(p, color = red, arch = false) {
  // Two 80 m spans in each plot. Both outside uprights clear the
  // cantilevers above the second railway, even around a bend.
  const height = (x) => (arch ? 9.6 + 6.8 * (1 - (((x % 80) - 40) / 40) ** 2) : 10.4);
  for (let j = 0; j < 160; j += 8) {
    const f = p.centre(j),
      next = p.centre(j + 8);
    const z = height(j),
      h = height(j + 8);
    for (const side of [-1, 1]) {
      const y = side * 14.12;
      f.offset(0, y, z).join(next.offset(0, y, h), 0.59, color, 0.88);
      f.box(0, y, (z - 1) / 2, 0.48, 0.66, z + 1, color);
      f.offset(0, y, j % 16 ? z : -0.54).join(next.offset(0, y, j % 16 ? -0.54 : h), 0.42, color, 0.54);
      f.offset(0, y, -0.98).join(next.offset(0, y, -0.98), 1.04, color, 1.37);
      // Carry the walkway over the ends of the deck. Flush ends put the
      // fascia and the native iron girder on the same plane at the bank.
      const edge = side * 12.7;
      const start = f.offset(j === 0 ? -0.08 : 0, edge, -0.92);
      const finish = next.offset(j === 152 ? 0.08 : 0, edge, -0.92);
      start.join(finish, 2.89, steel, 0.23);
      f.box(0, y, z - 0.22, 1.42, 0.84, 1.19, color);
      if (j % 16 === 0) f.offset(0, y, z).join(next.offset(0, -y, h), 0.18, color, 0.28);
    }
    f.box(0, 0, z, 0.48, 28.65, 0.64, color);
    f.box(0, 0, -1.38, 0.78, 28.63, 0.74, color);
  }
  const end = p.centre(160);
  end.box(0, 0, height(160), 0.48, 28.65, 0.64, color);
  for (const y of [-14.12, 14.12]) end.box(0, y, (height(160) - 1) / 2, 0.48, 0.66, height(160) + 1, color);
}
// Companion bridge over the same channel. At 40 m pier spacing the
// trusses match at the exact 160 m survey boundaries, even on bends.
export function fujiSpan(p, s, side, [first, last]) {
  const offset = side * 56;
  for (let i = 0; i <= 20; i++) {
    const a = p.at(i * 8, offset);
    if ((i === 0 && p.block === first) || (i === 20 && p.block === last)) {
      const bottom = p.water(i * 8, offset).z - a.z - 1;
      const foot = a.offset(i === 0 ? 1.71 : -1.71, 0, 0);
      foot.box(0, 0, bottom / 2, 3.54, 9.91, -bottom, 0x8b8b82);
      foot.box(0, 0, 0.15, 3.68, 10.2, 0.36, silver);
    } else if (i % 5 === 0 && i !== 20) {
      const bottom = p.water(i * 8, offset).z - a.z - 1;
      a.drum(0, 0, (bottom - 1.3) / 2, 1.91, -bottom - 1.3, 0x8b8b82);
      a.box(0, 0, -1.48, 3.93, 8.89, 1.32, silver);
    }
    if (i === 20) break;
    const b = p.at((i + 1) * 8, offset);
    a.offset(0, 0, -0.38).join(b.offset(0, 0, -0.38), 8, steel, 1.25);
    for (const y of [-3.5, 3.5]) {
      a.offset(0, y, i % 2 ? 6.84 : 0.31).join(b.offset(0, y, i % 2 ? 0.31 : 6.84), 0.48, blue);
      a.offset(0, y, 6.84).join(b.offset(0, y, 6.84), 0.53, blue);
    }
    if (i % 2) a.box(0, 0, 6.84, 0.4, 7.1, 0.46, blue);
  }
}
export function siding(f, cars, color, freight = false) {
  const length = 17 * cars;
  const body = freight ? 0x48555e : 0xd4d9da;
  f.box(0, 0, 0.12, length, 3.42, 0.24, 0x746f68);
  for (const y of [-0.74, 0.74]) f.box(0, y, 0.31, length, 0.08, 0.18, steel);
  for (let j = 0; j < cars; j++) {
    const g = f.offset((j + 0.5) * 17 - length / 2, 0, 0);
    g.box(0, 0, 2.67, 16.6, 2.97, 3.38, body);
    g.box(0, 0, 3.25, 16.8, 3.02, 1.36, pane);
    g.box(0, 0, 2.18, 16.84, 3.07, 0.51, color);
    g.box(0, 0, 4.27, 16.26, 2.83, 0.4, silver);
    for (const x of [-5.37, 5.37]) {
      g.box(x, 0, 0.81, 3.57, 2.54, 0.94, 0x282f31);
      g.box(x, 0, 4.57, 3.59, 2.04, 0.36, steel);
      g.box(x, 0, 2.65, 1.96, 3.09, 3.2, body);
      g.box(x, 0, 3.19, 1.37, 3.11, 1.2, pane);
      for (const d of [-1, 1]) g.box(Math.sign(x) * 8.41, d * 0.99, 1.76, 0.05, 0.47, 0.26, 0xffdd85);
    }
    for (let k = -2; k <= 2; k++) g.box(k * 2.1, 0, 3.17, 0.17, 3.11, 1.53, body);
  }
}
export function depot(p, id, sections) {
  for (let i = 0; i < 3; i++) {
    // Keep each parked set straight but tie its inspection road to
    // the same survey frames as the next cell, including on a grade.
    const y = 19.8 + 5.6 * i;
    const cars = (id + i) % 3 === 0 ? 3 : 4;
    const half = 8.5 * cars;
    const centre = 80 + (i - 1) * (id % 2 ? 21 : -21);
    const f = p.at(centre, y, -0.94);
    siding(f, cars, [teal, 0xf39a29, blue][i]);
    f.box(0, 0, -0.45, half * 2, 3.39, 0.91, 0x746f68);
    for (const d of [-1, 1]) {
      const end = sections[id + d] !== sections[id];
      const station = 80 + d * (end ? 76 : 80);
      const a = f.offset(d * half, 0, 0);
      const b = p.at(station, y, -0.94);
      a.offset(0, 0, -0.32).join(b.offset(0, 0, -0.32), 3.42, 0x746f68, 1.12);
      for (const r of [-0.74, 0.74]) {
        a.offset(0, r, 0.31).join(b.offset(0, r, 0.31), 0.08, steel, 0.18);
        if (end) b.beam(-d * 1.93, r, 0.34, 0, r, 1.34, 0.17, steel);
      }
      if (end) {
        b.box(0, 0, 1.36, 0.35, 2.34, 0.37, red);
        b.box(0, 0, 1.37, 0.38, 1.94, 0.135, white);
      }
    }
  }
  for (let j = 0; j < 6; j++) {
    const g = p.at(13 + j * 26, 51, -1);
    block(g, 25, 23, 3, j % 2 ? white : 0xbbc5c4);
    g.box(0, 0, 10.46, 25, 21, 0.75, steel);
  }
}
export function trainshed(p, s, side) {
  const f = p.at(s, side * 36, -1);
  for (let k = -1; k <= 1; k++) {
    const g = f.offset(0, k * 13, 0);
    siding(g, 4, k ? 0x318ab6 : 0xf7b82e);
    for (const sign of [-1, 1]) {
      g.beam(0, 0, 13.7, 0, 6.65 * sign, 10.43, 59, steel, 0.31);
      for (let x = -28; x < 29; x += 8) {
        g.box(x, sign * 6.21, 5.26, 0.48, 0.47, 10.66, silver);
        g.beam(x, 0, 13.48, x, sign * 6.57, 10.19, 0.42, blue);
      }
    }
    for (const x of [-28, 28]) {
      g.box(x, 0, 9.02, 0.49, 12.42, 2.89, 0xd5cab3);
      g.box(x, 0, 10.05, 0.57, 11.8, 0.76, blue);
    }
  }
}
// Recess service pipes just inside each portal. The next open-air
// section can own a mast at the exact end of the survey cell.
export function conduit(p, id, sections, j) {
  const start = j === 0 && sections[id - 1] !== sections[id] ? 0.75 : 0;
  const end = j === 19 && sections[id + 1] !== sections[id] ? 0.75 : 0;
  const f = p.centre(j * 8 + 4 + (start - end) * 0.5);
  return [f, 8.1 - start - end];
}

export function gallery(p, s, side, concrete = false) {
  const column = 8.92 + p.spacing / 2;
  const tone = concrete ? 0xafb7b8 : 0x865039;
  const roof = concrete ? 0xd7dbd8 : 0x565553;
  for (let x = -30; x <= 30; x += 6) {
    const f = p.centre(s + x);
    f.box(0, 0, 9.63, 0.61, 2 * column + 0.35, 0.79, tone);
    for (const y of [-column, column]) {
      f.box(0, y, 4.33, 0.88, 0.9, 11.25, tone);
      f.beam(0, y, 7.86, 0, y * 0.72, 9.81, 0.54, tone);
    }
    if (x === 30) break;
    const next = p.centre(s + x + 6);
    // A projecting eave keeps the roof clear of the portal fascia.
    f.offset(-0.63, 0, 10.52).join(next.offset(0.63, 0, 10.52), 2 * column + 1.51, roof, 1.09);
    if (concrete)
      for (let i = 0; i < 3; i++) {
        const z = 1.36 + i * 2.75;
        f.offset(0, side * column, z).join(next.offset(0, side * column, z), 0.63, 0x7e8d9d, 1.31);
      }
  }
}
