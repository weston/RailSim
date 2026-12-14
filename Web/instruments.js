// Original dashboard artwork shared by Vehicle, ClassicCab and SteamBoiler.
// The web player refreshes only the active cab. The other
// renderers can use a single atlas captured by instruments-build.mjs.
export function paintPanel(canvas, state = {}, displaysOnly = false) {
  const meters = displaysOnly === 'meters';
  const width = meters ? 448 : displaysOnly ? 512 : 1024;
  const height = meters ? 72 : displaysOnly ? 146 : 512;
  if (canvas.width !== width || canvas.height !== height) {
    canvas.width = width;
    canvas.height = height;
  }
  const c = canvas.getContext('2d', { alpha: false });
  const light = '#def3f4',
    dim = '#94abbd',
    amber = '#ffd466',
    green = '#60ffc0',
    blue = '#74dcff';
  const rect = (x, y, w, h, color) => {
    c.fillStyle = color;
    c.fillRect(x, y, w, h);
  };
  function text(value, x, y, size = 12, color = light, align = 'left', max = 243) {
    c.font = '650 ' + size + 'px "Helvetica Neue",system-ui,sans-serif';
    c.fillStyle = color;
    c.textAlign = align;
    c.fillText(String(value), x, y, max);
  }
  function round(x, y, r, color) {
    c.fillStyle = color;
    c.beginPath();
    c.arc(x, y, r, 0, Math.PI * 2);
    c.fill();
  }
  const speed = Math.round(state.speed || 0),
    rate = state.acceleration || 0;
  const code = state.code || 'KT',
    limit = state.limit || 0;
  const d = state.km || 1.28,
    km = Math.max(0, Math.min(d, state.position || 0)),
    complete = km / d;
  const from = state.from || 'Aobane',
    to = state.to || 'Hinode',
    cars = state.cars || 3;
  // Small analogue instruments for older cabs. These are visual estimates
  // driven by the acceleration, braking and door state of the actual train.
  // They don't introduce a second pneumatic or electrical simulation.
  function auxiliary(x, y) {
    const brake = Math.min(1, Math.max(0, -(rate + 0.02) / 1.28, state.open ? 0.58 : 0));
    const power = Math.min(1, Math.max(0, rate / 0.91 + (speed > 5 && rate >= 0 ? 0.07 : 0)));
    const rpm = 0.23 + power * 0.53 + Math.min(1, speed / 115) * 0.16;
    const values = [
      ['BC', 0.68 * brake, 10],
      ['MR', 0.86 - brake * 0.22, 10],
      ['kV', 0.83 - power * 0.041, 30],
      ['A', 0.03 + power * 0.82, 500],
      ['rpm', rpm, 2000],
    ];
    rect(x - 88, y, 448, 72, '#282e2e');
    const ink = '#232826';
    // Three moving strip meters on the locomotive desks. Keep the
    // pointers and scales in the same small upload as the round gauges.
    [3, 2, 1].forEach((field, i) => {
      const [unit, fraction, end] = values[field];
      const u = x - 86 + i * 29;
      rect(u, y + 2, 25, 68, '#f6edcf');
      rect(u + 16, y + 5, 2, 50, ink);
      for (let j = 0; j <= 10; j++) {
        const z = y + 54 - 4.8 * j;
        rect(u + 15 - (j % 5 ? 2 : 5), z, j % 5 ? 3 : 6, 1, ink);
        if (j % 5 === 0) text((j * end) / 10, u + 10, z + 2, 7, ink, 'right', 10);
      }
      text(unit, u + 12, y + 66, 9, ink, 'center', 22);
      rect(u + 11, y + 53 - 48 * fraction, 13, 2, '#d13b22');
    });
    values.forEach(([unit, fraction, end], i) => {
      c.save();
      c.translate(x + 36 + i * 72, y + 36);
      round(0, 0, 35, '#fff1cf');
      round(0, 0, 33.5, ink);
      round(0, 0, 32.4, '#f4e9d0');
      for (let tick = 0; tick <= 20; tick++) {
        const angle = (tick / 20 - 0.5) * 4.14;
        const mark = tick % 5 === 0;
        const color = tick >= 18 ? '#ae381e' : ink;
        c.save();
        c.rotate(angle);
        rect(mark ? -0.78 : -0.53, -32, mark ? 1.56 : 1.06, mark ? 5.8 : 3.1, color);
        c.restore();
        if (mark)
          text(
            Math.floor((tick * end) / 20),
            21.4 * Math.sin(angle),
            2.5 - 21.4 * Math.cos(angle),
            7.4,
            color,
            'center',
            14,
          );
      }
      text(unit, 0, 19, 10, ink, 'center');
      c.rotate((fraction - 0.5) * 4.14);
      rect(-1.1, -26, 2.2, 32, ink);
      round(0, 0, 3.1, ink);
      c.restore();
    });
  }
  if (meters) {
    auxiliary(88, 0);
    return canvas;
  }
  function display(i, title, label, paint) {
    c.save();
    c.translate(i * 256, 0);
    const bg = c.createLinearGradient(0, 0, 0, 146);
    bg.addColorStop(0, '#103146');
    bg.addColorStop(0.7, '#07131d');
    bg.addColorStop(1, '#0b1925');
    rect(0, 0, 256, 146, bg);
    rect(1, 0, 254, 23, '#1d5367');
    text(title, 9, 16, 13);
    text(label, 247, 16, 12, green, 'right', 107);
    paint();
    const sheen = c.createLinearGradient(0, 0, 78, 144);
    sheen.addColorStop(0, '#b1dcf83a');
    sheen.addColorStop(0.44, '#79b3e409');
    sheen.addColorStop(0.47, '#0c263e00');
    sheen.addColorStop(1, '#55799c18');
    rect(0, 0, 256, 146, sheen);
    for (let y = 1; y < 144; y += 3) rect(0, y, 256, 1, '#000a141a');
    c.restore();
  }
  rect(0, 0, width, height, '#10161a');
  // Looking forward, +Y is the left-hand side of the desk.
  display(0, '速度   SPEED', state.auto ? 'AUTO' : 'MANUAL', () => {
    text(speed, 107, 86, 62, light, 'right', 99);
    text('km/h', 116, 85, 14, dim);
    rect(171, 32, 74, 57, '#002b35');
    text(state.stop ? 'TARGET' : 'LIMIT', 208, 48, 12, green, 'center');
    text(state.stop ? (state.stop.entryKph < 0 ? 30 : 0) : limit || '—', 208, 80, 29, green, 'center');
    const braking = rate < -0.09;
    rect(10, 102, 236, 13, '#28394a');
    rect(128, 102, Math.min(1, Math.max(-1, rate / 1.35)) * 117, 13, braking ? amber : green);
    rect(127, 97, 2, 22, light);
    for (let k = 0; k <= 10; k++) rect(10 + 23.5 * k, 102, 1, 13, '#0c2033');
    text('BRAKE', 10, 135, 11, braking ? amber : dim);
    text('POWER', 246, 135, 11, rate > 0.08 ? green : dim, 'right');
    text((rate > 0 ? '+' : '') + rate.toFixed(2) + ' m/s²', 128, 135, 12, light, 'center');
  });
  display(1, '運行   ROUTE', code, () => {
    text(to, 12, 57, 26, light, 'left', 145);
    if (state.stop) {
      const q = state.stop;
      text(
        Math.abs(q.remaining).toFixed(Math.abs(q.remaining) < 10 ? 1 : 0) + ' m',
        246,
        56,
        18,
        amber,
        'right',
        95,
      );
      rect(10, 78, 236, 12, '#28394a');
      rect(10, 78, q.pressure * 236, 12, amber);
      const x = 10 + 236 * q.guide;
      rect(x - 3, 72, 6, 24, green);
      text('BRAKE', 10, 123, 15, dim);
      text(Math.round(q.pressure * 100) + '%', 246, 123, 18, light, 'right');
      return;
    }
    const remaining = state.arrived ? 0 : d - km;
    text(
      remaining < 1 ? Math.round(remaining * 1000) + ' m' : remaining.toFixed(1) + ' km',
      246,
      56,
      16,
      amber,
      'right',
      105,
    );
    rect(18, 88, 220, 5, '#506e80');
    rect(18, 88, 220 * complete, 5, green);
    for (let k = 0; k <= 6; k++) round(18 + (220 * k) / 6, 90, 3, k / 6 <= complete ? light : '#829fb4');
    for (let n of [18, 238]) {
      round(n, 90, 7, light);
      round(n, 90, 3, '#0c1f30');
    }
    const x = 18 + 220 * complete;
    c.fillStyle = green;
    c.beginPath();
    c.moveTo(x, 84);
    c.lineTo(x - 7, 70);
    c.lineTo(x + 7, 70);
    c.fill();
    text(from, 10, 125, 15, dim, 'left', 110);
    text(to, 246, 125, 15, blue, 'right', 110);
  });
  if (displaysOnly) return canvas;
  display(2, '車両   CONSIST', cars + ' CARS', () => {
    const door = state.open ? 'OPEN' : 'CLOSED';
    text(door, 11, 50, 17, state.open ? amber : green);
    text('DOORS', 246, 49, 13, dim, 'right');
    // Keep the car numbers legible on the longest Shinkansen sets.
    const twoRows = cars > 9;
    const columns = twoRows ? Math.ceil(cars / 2) : cars;
    const w = 234 / columns;
    const h = twoRows ? 21 : 34;
    for (let i = 0; i < cars; i++) {
      const x = 11 + (i % columns) * w;
      const y = twoRows ? 59 + 25 * Math.floor(i / columns) : 66;
      rect(x, y, w - 3, h, blue);
      rect(x + 2, y + 2, w - 7, h - 4, '#0b2434');
      rect(x + 3, y + 3, 4, h - 7, state.open && i === 0 ? amber : green);
      text(i + 1, x + w * 0.54, y + (twoRows ? 16 : 24), twoRows ? 14 : 18, light, 'center', w - 13);
    }
    text(state.freight ? 'CARGO' : 'ON BOARD', 10, 129, 13, dim);
    text(state.manifest || '—', 246, 129, 16, green, 'right', 130);
  });
  for (let scale = 0; scale < 2; scale++) {
    c.save();
    c.translate(896, 128 + scale * 256);
    const limit = scale ? 200 : 400;
    const shade = c.createRadialGradient(-12, -40, 16, 10, 0, 132);
    shade.addColorStop(0, '#2c3944');
    shade.addColorStop(0.76, '#10171d');
    shade.addColorStop(1, '#020508');
    round(0, 0, 128, shade);
    for (let i = 0; i <= 40; i++) {
      const angle = ((124 - (248 * i) / 40) * Math.PI) / 180;
      const x = -Math.sin(angle),
        y = -Math.cos(angle);
      if (i % 4 === 0) text((limit * i) / 40, x * 82, y * 82 + 6, 17, i >= 36 ? '#ffac87' : light, 'center');
    }
    text('km/h', 0, 66, 14, dim, 'center');
    text('K T', 0, 88, 10, dim, 'center');
    c.restore();
  }
  const groups = [
    ['PWR', 'BKE', 'ALS', 'STOP', 'RESET'],
    ['LINE', 'VIA', 'TIME', 'STOP', 'NEXT'],
    ['CAR', 'AIR', 'DOOR', 'TEST', 'SYS'],
  ];
  groups.forEach((labels, j) => {
    const x = j * 256;
    rect(x, 147, 256, 26, '#1d2429');
    labels.forEach((value, i) => text(value, x + 25 + 51 * i, 165, 15, light, 'center', 46));
  });
  // Stamped plate, test switch bank and illuminated annunciators.
  rect(0, 239, 760, 71, '#283137');
  rect(2, 242, 162, 65, '#111b1e');
  text('kaitrain2', 83, 265, 18, dim, 'center', 156);
  text(code, 83, 294, 22, light, 'center', 156);
  if (state.analogue !== false) auxiliary(256, 240);
  rect(622, 242, 138, 65, '#ffd467');
  text('1 号車', 691, 286, 30, '#161d21', 'center');
  // Service covers above the E233 and E235 windscreens.
  for (const [i, id] of ['E233', 'E235'].entries()) {
    const x = 149 * i;
    rect(x, 320, 149, 110, '#e0e3dd');
    text('クハ ' + id, x + 74, 356, 26, '#1d2528', 'center', 136);
    rect(x + 5, 365, 139, 58, '#151f24');
    text(i ? 'KT 02' : 'KT 01', x + 74, 410, 42, '#f2eee1', 'center', 128);
  }
  // Sliding scale for the first-generation driving desks. The pointer
  // travels between pixels 15 and 285 on a 600 mm enamel strip.
  const ivory = c.createLinearGradient(0, 434, 0, 512);
  ivory.addColorStop(0, '#988f73');
  ivory.addColorStop(0.28, '#f0e5c9');
  ivory.addColorStop(0.86, '#fff6dc');
  ivory.addColorStop(1, '#bdb399');
  rect(0, 434, 300, 78, ivory);
  const ink = '#282e2a';
  for (let i = 0; i <= 60; i++) {
    const x = 15 + 4.5 * i;
    const major = i % 10 === 0;
    const n = major ? 17 : i % 2 === 0 ? 11 : 6;
    rect(x - (major ? 1 : 0.5), 488 - n, major ? 2 : 1, n, ink);
    if (major) text(i * 5, x, 465, 14, ink, 'center', 23);
  }
  rect(14, 488, 272, 1, ink);
  text('km/h', 150, 503, 11, ink, 'center');
  // Engraved labels for the manual switch banks.
  ['制動', '電圧', '電流', '電源', '照明', '前灯', '扉', '非常', '開', '切', '閉', '予備'].forEach(
    (label, i) => {
      rect(i * 64, 175, 64, 24, '#efe3cd');
      text(label, i * 64 + 32, 194, 18, '#272e2e', 'center', 56);
    },
  );
  // Four horizontal bands of a printed working card, each with a gutter
  // to keep the small mip levels free of neighbouring instruments.
  if (state.analogue !== false) {
    const ink = '#283039',
      stamp = '#a32d23';
    for (let row = 0; row < 4; ++row) {
      c.save();
      c.translate(192 * row, 203);
      c.beginPath();
      c.rect(0, -2, 192, 36);
      c.clip();
      c.translate(0, -32 * row);
      rect(0, -2, 192, 132, '#eeeadd');
      text('乗 務 票', 14, 23, 13, ink);
      text(code, 177, 23, 13, stamp, 'right', 102);
      for (const y of [30, 63, 96, 120]) rect(10, y, 172, 1, ink);
      for (const x of [10, 51, 181]) rect(x, 30, 1, 90, ink);
      text('始発', 30, 51, 12, ink, 'center');
      text('終着', 30, 84, 12, ink, 'center');
      text(from, 62, 53, 18, ink, 'left', 111);
      text(to, 62, 86, 18, stamp, 'left', 111);
      text('km', 30, 112, 11, ink, 'center');
      text(d.toFixed(2), 114, 113, 14, ink, 'center', 110);
      c.restore();
    }
  }
  // Enamel faces below the switch bank. The needle in front of the
  // speedometer is a separate rotating part in all three renderers.
  for (const pressure of [false, true]) {
    c.save();
    c.translate(pressure ? 643 : 418, 410);
    const ink = '#20231e';
    const porcelain = c.createRadialGradient(-11, -15, 27, 0, 0, 97);
    porcelain.addColorStop(0, '#fef5d9');
    porcelain.addColorStop(0.85, '#ece0bc');
    porcelain.addColorStop(1, '#908068');
    round(0, 0, 97, porcelain);
    round(0, 0, 91, ink);
    round(0, 0, 89, porcelain);
    for (let i = 0; i <= 40; i++) {
      const a = ((124 - (248 * i) / 40) * Math.PI) / 180;
      const major = i % 4 === 0;
      const paint = i > (pressure ? 32 : 24) ? '#a73624' : ink;
      c.save();
      c.rotate(-a);
      rect(major ? -1.7 : -0.95, -89, major ? 3.4 : 1.9, major ? 13 : i % 2 ? 6 : 9, paint);
      c.restore();
      if (major) {
        text(i * (pressure ? 0.5 : 5), -61 * Math.sin(a), -61 * Math.cos(a) + 5, 14, paint, 'center', 24);
      }
    }
    text(pressure ? 'kg/cm²' : 'km/h', 0, 39, 16, ink, 'center');
    rect(-18, 49, 36, 1.5, ink);
    text('K T', 0, 66, 12, ink, 'center');
    c.restore();
  }
  return canvas;
}
