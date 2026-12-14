// Reproduce the shader's bilinear Mercator lookup and the diagonal of
// each terrain triangle. Lots and roots stay attached to the streamed bed.
const smooth = (a, b, t) => {
  const f = Math.max(0, Math.min(1, (t - a) / (b - a)));
  return f * f * (3 - 2 * f);
};
const mix = (a, b, f) => a + (b - a) * f;
export function heights({ data, width, height }) {
  function read(x, y) {
    const at = 2 * (Math.min(width - 1, Math.max(0, x)) + width * Math.min(height - 1, Math.max(0, y)));
    return data[at] * 256 + data[at + 1];
  }
  function bed(x, y) {
    const u = 386.9 + 0.00424 * x + 0.03146 * y,
      v = 460.7 + 0.03146 * x - 0.00424 * y;
    const i = Math.floor(u),
      j = Math.floor(v);
    const h = mix(
      mix(read(i, j), read(i + 1, j), u - i),
      mix(read(i, j + 1), read(i + 1, j + 1), u - i),
      v - j,
    );
    const rail =
      35 + Math.min(37, Math.max(0, (x + 2800) * 0.01)) - Math.min(37, Math.max(0, (x - 4800) * 0.01));
    const safe = mix(Math.min(h, rail - 10), h, smooth(25, 239, Math.abs(y)));
    const bank = (1 - smooth(37, 254, Math.abs(y))) * (1 - smooth(10, 500, Math.min(x + 5760, 8800 - x)));
    return mix(safe - 1.65 * Math.exp(-h * 0.47), rail - 1.15, bank);
  }
  // Sector boundaries are multiples of 160 m so the same vertices are
  // sampled on the outbound and inbound legs.
  const rows = 127,
    cache = new Float32Array(501 * rows).fill(NaN);
  function vertex(i, j) {
    const id = (i + 195) * rows + j + 63;
    if (i < -195 || i > 305 || j < -63 || j > 63) return bed(i * 32, j * 32);
    if (Number.isNaN(cache[id])) cache[id] = bed(i * 32, j * 32);
    return cache[id];
  }
  return (x, y) => {
    const i = Math.floor(x / 32),
      j = Math.floor(y / 32);
    const u = x / 32 - i,
      v = y / 32 - j;
    const a = vertex(i, j),
      c = vertex(i + 1, j + 1);
    return u > v
      ? a * (1 - u) + vertex(i + 1, j) * (u - v) + c * v
      : a * (1 - v) + vertex(i, j + 1) * (v - u) + c * u;
  };
}

// Each terrace sits on a local street. Shed lots are restricted to the
// low industrial shore south of the shipping lanes.
export function islands(floor) {
  const patches = [];
  let seed = 307615;
  const rng = () => ((seed = (Math.imul(seed, 1664525) + 1013904223) | 0) >>> 0) / 4294967296;
  const quay = (x, y) => x > 4750 && x < 7720 && y > 58 && y < 1000;
  function flat(x, y, h, w, d) {
    return (
      Math.abs(floor(x - w, y) - h) < 1.5 &&
      Math.abs(floor(x + w, y) - h) < 1.5 &&
      Math.abs(floor(x, y - d) - h) < 1.5 &&
      Math.abs(floor(x, y + d) - h) < 1.5
    );
  }
  for (let x0 = -5760; x0 < 8800; x0 += 640) {
    const positions = [],
      values = [],
      lots = [];
    for (let x = x0 + 16; x < x0 + 640; x += 19) {
      for (let y = -920; y <= 920; y += 16) {
        const village = Math.sin(x * 0.024 + y * 0.016) + Math.cos(y * 0.027);
        if (Math.abs(y) < 58 || quay(x, y) || village < -0.14 || rng() < 0.5 || x > 8740) continue;
        const h = floor(x, y);
        if (h < 2.1 || h > 12 || !flat(x, y, h, 8, 6)) continue;
        const kind = Math.floor(rng() * 3);
        lots.push([x + rng() * 1.5, y + rng() * 1.5, h - 0.22, kind, rng() < 0.5 ? 0 : Math.PI]);
        for (const side of [-1, 1]) {
          const u = x + side * 7.75;
          for (let j = 0; j < 3; j++) {
            const v = y + j * 3 - 3;
            const size = 2.2 + rng() * 3.42;
            positions.push(u, v, floor(u, v) - 0.29);
            values.push(size, size * 0.86, 4 + Math.floor(rng() * 4), rng());
          }
        }
      }
    }
    if (x0 + 640 > 4750 && x0 < 7720) {
      for (let x = x0 + 32; x < x0 + 640; x += 64) {
        for (let y = 84; y < 1000; y += 43) {
          const h = floor(x, y);
          if (quay(x, y) && h > 2.1 && h < 8 && flat(x, y, h, 27, 16) && rng() > 0.2)
            lots.push([x, y, h - 0.44, 3, 0]);
        }
      }
    }
    for (let i = 0; i < 13200; i++) {
      const x = x0 + rng() * 640,
        y = (rng() - 0.5) * 2850;
      if (Math.abs(y) < 35 || x > 8650) continue;
      const h = floor(x, y);
      if (h < 13.1 || h > 173 || (h < 18 && rng() < 0.67)) continue;
      const species = rng() > 0.52 ? 1 : rng() > 0.16 ? 2 : 0;
      const size = 7.7 + rng() * 10.8 + (species === 0 ? 4 : 0);
      positions.push(x, y, h - 0.85);
      values.push(
        size,
        size * (species === 0 ? 0.46 : species === 1 ? 1.05 : 1.29),
        species * 4 + Math.floor(rng() * 4),
        rng(),
      );
    }
    if (positions.length || lots.length) patches.push({ x0, positions, values, lots });
  }
  return patches;
}
