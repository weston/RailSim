import * as T from 'three';

// Wasm supplies immutable, interleaved XYZ, normal and UV records. Find the
// same sphere Three uses for visibility while building the mesh, before its
// first frame. Reading the packed coordinates directly keeps a 160 m track
// section from spending several milliseconds in per-vertex accessors.
export function railGeometry({ vertices, indices, dynamic }) {
  const geometry = new T.BufferGeometry();
  const data = dynamic ?? new T.InterleavedBuffer(vertices, 8);
  geometry.setAttribute('position', new T.InterleavedBufferAttribute(data, 3, 0));
  geometry.setAttribute('normal', new T.InterleavedBufferAttribute(data, 3, 3));
  geometry.setAttribute('uv', new T.InterleavedBufferAttribute(data, 2, 6));
  geometry.setIndex(new T.BufferAttribute(indices, 1));
  if (!vertices.length) return geometry;
  let x0 = Infinity,
    y0 = Infinity,
    z0 = Infinity,
    x1 = -Infinity,
    y1 = -Infinity,
    z1 = -Infinity;
  for (let i = 0; i < vertices.length; i += 8) {
    x0 = Math.min(x0, vertices[i]);
    x1 = Math.max(x1, vertices[i]);
    y0 = Math.min(y0, vertices[i + 1]);
    y1 = Math.max(y1, vertices[i + 1]);
    z0 = Math.min(z0, vertices[i + 2]);
    z1 = Math.max(z1, vertices[i + 2]);
  }
  const center = new T.Vector3((x0 + x1) * 0.5, (y0 + y1) * 0.5, (z0 + z1) * 0.5);
  let squared = 0;
  for (let i = 0; i < vertices.length; i += 8) {
    const dx = vertices[i] - center.x,
      dy = vertices[i + 1] - center.y,
      dz = vertices[i + 2] - center.z;
    squared = Math.max(squared, dx * dx + dy * dy + dz * dz);
  }
  // A sliding leaf can move by 1.346 m along the car and .111 m out.
  geometry.boundingSphere = new T.Sphere(center, Math.sqrt(squared) + (dynamic ? 1.36 : 0));
  return geometry;
}

// Author one indexed model in railway coordinates, in metres. Index sharing
// around each continuous section smooths silhouettes without a runtime rig.
export class Sculpt {
  point = [];
  color = [];
  zone = [];
  uv = [];
  faces = [];
  rgb = new T.Color();
  vertex(p, tint, region, u = 0, v = 0, shade = 1) {
    const i = this.point.length / 3;
    this.point.push(...p);
    const c = this.rgb.setHex(tint);
    this.color.push(c.r * shade, c.g * shade, c.b * shade);
    this.zone.push(region);
    this.uv.push(u, v);
    return i;
  }
  grid(rows, columns, fn, loop = false, flip = false) {
    const base = this.point.length / 3;
    for (let i = 0; i < rows; i++) for (let j = 0; j < columns; j++) fn(i, j);
    for (let i = 0; i < rows - 1; i++)
      for (let j = 0; j < columns - (loop ? 0 : 1); j++) {
        const a = base + i * columns + j,
          b = base + i * columns + ((j + 1) % columns),
          c = b + columns,
          d = a + columns;
        if (flip) this.faces.push(a, d, b, b, d, c);
        else this.faces.push(a, b, d, b, c, d);
      }
  }
  // Dimensions include the roundover, so adjacent pieces can share a seam.
  box(at, size, tint, r = 0, tilt = 0, region = 0) {
    const h = size.map((v) => v * 0.5);
    r = Math.min(r, ...h.map((a) => a * 0.96));
    const steps = r ? 4 : 2;
    const cs = Math.cos(tilt),
      sn = Math.sin(tilt);
    const span = (k, i) => (i === 0 ? -h[k] : i === 1 && r ? -h[k] + r : i === 2 ? h[k] - r : h[k]);
    for (let k = 0; k < 3; k++)
      for (const side of [-1, 1]) {
        const f = (k + 1) % 3,
          g = (k + 2) % 3;
        this.grid(
          steps,
          steps,
          (i, j) => {
            const p = [0, 0, 0];
            p[k] = h[k] * side;
            p[f] = span(f, j);
            p[g] = span(g, i);
            const inner = p.map((v, n) => Math.max(-h[n] + r, Math.min(h[n] - r, v)));
            const offset = p.map((v, n) => v - inner[n]);
            const factor = r / (Math.hypot(...offset) || 1);
            const [x, y, z] = inner.map((v, n) => v + offset[n] * factor);
            const shade =
              1 - 0.09 * (k === 2 && side === -1) - 0.06 * (i === 0) - 0.047 * (j === 0 || j === steps - 1);
            this.vertex(
              [at[0] + x * cs + z * sn, at[1] + y, at[2] + z * cs - x * sn],
              tint,
              region,
              0.5 - y / size[1],
              0.5 - z / size[2],
              shade,
            );
          },
          false,
          side === -1,
        );
      }
  }
  // Rings are [height, fore, left, fore radius, lateral radius, shade].
  loft(rings, sides, tint, region = 0, shape = null) {
    this.grid(
      rings.length,
      sides,
      (i, j) => {
        const [z, x, y, a, b, shade = 1] = rings[i];
        const phi = (2 * Math.PI * j) / sides,
          co = Math.cos(phi),
          si = Math.sin(phi);
        const point = [x + a * co, y + b * si, z];
        if (shape) shape(point, co, si, i);
        this.vertex(point, tint, region, j / sides, i / (rings.length - 1), shade);
      },
      true,
    );
  }
  shell(center, radius, tint, region = 0, n = 8) {
    const profile = [];
    for (let i = 0; i <= n / 2; i++) {
      const a = (i * 2 * Math.PI) / n - Math.PI / 2,
        c = Math.max(0.002, Math.cos(a));
      profile.push([center[2] + radius[2] * Math.sin(a), center[0], center[1], radius[0] * c, radius[1] * c]);
    }
    this.loft(profile, n, tint, region);
  }
  finish() {
    const g = new T.BufferGeometry();
    for (const [name, arr, size] of [
      ['position', this.point, 3],
      ['color', this.color, 3],
      ['region', this.zone, 1],
      ['uv', this.uv, 2],
    ])
      g.setAttribute(name, new T.Float32BufferAttribute(arr, size));
    g.setIndex(this.faces);
    g.computeVertexNormals();
    g.computeBoundingSphere();
    return g;
  }
}
