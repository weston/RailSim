import * as T from 'three';

// Two saddled peaks, a small cove and a granite skirt. The coordinates of
// each tree sample this same surface. The mesh is shared by all the islets.
const tau = 2 * Math.PI;
function relief(r, a) {
  const rim = 0.96 + 0.08 * Math.sin(3 * a) + 0.042 * Math.sin(7 * a + 2);
  const x = r * rim * Math.cos(a),
    y = r * rim * Math.sin(a);
  const crown = Math.exp(-4 * ((x - 0.31) ** 2 + y * y * 0.8));
  const spur = Math.exp(-7 * ((x + 0.54) ** 2 + (y + 0.11) ** 2));
  const spine = Math.sin(16 * x + 2.9 * y) + Math.cos(14 * y) + 0.55 * Math.sin(36 * x + 23 * y);
  const z = (0.19 + 0.74 * crown + 0.65 * spur + 0.043 * spine) * (1 - r ** 3) - 0.055;
  return [x, y, z];
}

export function islandMesh() {
  const positions = [],
    colors = [],
    triangles = [];
  const bands = 18,
    n = 48;
  const color = new T.Color();
  for (let j = 0; j <= bands; j++) {
    for (let i = 0; i < n; i++) {
      const p = relief(j / bands, (i * tau) / n);
      positions.push(...p);
      const z = p[2];
      color.setHex(z < 0.079 ? 0x948874 : z < 0.14 ? 0x676644 : z < 0.32 ? 0x455831 : 0x374f2c);
      color.multiplyScalar(0.87 + 0.23 * Math.sin(p[0] * 15 + p[1] * 14) + 0.14 * Math.sin(p[1] * 19));
      colors.push(color.r, color.g, color.b);
      if (!j) continue;
      const a = n * (j - 1) + i,
        b = n * (j - 1) + ((i + 1) % n);
      triangles.push(a, a + n, b + n);
      if (j > 1) triangles.push(a, b + n, b);
    }
  }
  const mesh = new T.BufferGeometry();
  mesh.setAttribute('position', new T.Float32BufferAttribute(positions, 3));
  mesh.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  mesh.setIndex(triangles);
  mesh.computeVertexNormals();
  return mesh;
}

export function crag(f, rx, ry, height, treeline = -1) {
  f.solid('rocky', 0, 0, 0, rx, ry, height, 0xffffff);
  const r = f.plot.fork(),
    stone = f.plot.random;
  const n = Math.ceil(rx * (f.plot.compact ? 1.8 : 3.9));
  for (let j = 0; j < n; j++) {
    const [x, y, z] = relief(0.86 * Math.sqrt(r()), r() * tau);
    const h = 4 + r() * Math.min(10, 0.11 * rx);
    // Leave the near slope clear of trees above the quay and stepped roofs.
    if (y >= treeline) f.tree(x * rx, y * ry, z * height - 1.54, h, j % 3);
  }
  for (let i = 0; i < 14; i++) {
    const [x, y] = relief(0.975, (i * tau) / 14);
    const a = rx * (0.021 + stone() * 0.044);
    f.oval(x * rx, y * ry, -0.23 * a, 1.26 * a, a, a * stone(), i % 3 === 0 ? 0x968e82 : 0x746f67);
  }
}

// The steel plates in container() close the top and bottom. Keep just
// the walls here so no two faces cover the same area of the lid.
export function cargoMesh() {
  const mesh = new T.BoxGeometry(1, 1, 1, 24, 1, 1);
  mesh.clearGroups();
  mesh.setIndex(Array.from(mesh.index.array).filter((i) => mesh.attributes.normal.getZ(i) === 0));
  const v = mesh.attributes.position;
  const rgb = [];
  for (let i = 0; i < v.count; i++) {
    const valley = Math.round((v.getX(i) + 0.5) * 24) % 2;
    v.setY(i, v.getY(i) * (1 - valley * 0.031));
    const k = valley ? 0.61 : 1.13;
    rgb.push(k, k, k);
  }
  mesh.setAttribute('color', new T.Float32BufferAttribute(rgb, 3));
  return mesh;
}

// A shared corrugated crop canopy. Points on the sides meet the soil,
// while identical ends hide the seams between planted rows.
export function cropMesh() {
  const mesh = new T.PlaneGeometry(1, 1, 18, 25);
  const v = mesh.attributes.position;
  const rgb = [];
  for (let i = 0; i < v.count; i++) {
    const x = v.getX(i),
      y = v.getY(i);
    const n = Math.sin(18 * Math.PI * x + 2.47) * Math.cos(94 * y) + Math.sin(53 * y + 17 * x) * 0.53;
    const e = Math.min(1, (0.5 - Math.abs(y)) * 22);
    const h = 1 + 0.15 * n - 0.09 * Math.cos(x * Math.PI * 18);
    v.setZ(i, h * e);
    const k = 0.77 + 0.16 * n;
    rgb.push(0.12 + (k - 0.12) * e, 0.49 + (k - 0.49) * e, k);
  }
  mesh.setAttribute('color', new T.Float32BufferAttribute(rgb, 3));
  mesh.computeVertexNormals();
  return mesh;
}

// Large, split granite blocks have a few broad planes with chipped edges.
// Vary their orientation and size at each bank rather than adding meshes.
export function graniteMesh() {
  const rock = new T.DodecahedronGeometry(1, 0);
  const v = rock.attributes.position;
  const base = (x) => Math.sign(x) * Math.abs(x) ** 0.58;
  for (let j = 0; j < v.count; j++) {
    const x = v.getX(j),
      y = v.getY(j),
      z = v.getZ(j);
    v.setXYZ(j, base(x) + 0.13 * z, base(y) + 0.11 * x, base(z) + 0.081 * Math.sin(7 * x + 5 * y));
  }
  rock.computeVertexNormals();
  return rock;
}

// Shared, stitched envelope for Saga. Alternating fabric panels narrow
// toward the burner, so a low balloon reads clearly against a hillside.
export function balloonMesh(patchwork = false) {
  const profile = [
    [0.14, 0],
    [0.16, 0.09],
    [0.26, 0.21],
    [0.46, 0.51],
    [0.75, 0.94],
    [0.94, 1.31],
    [1, 1.63],
    [0.94, 1.93],
    [0.79, 2.22],
    [0.56, 2.39],
    [0.29, 2.48],
    [0, 2.52],
  ];
  const envelope = new T.LatheGeometry(
    profile.map(([r, z]) => new T.Vector2(r, z)),
    24,
  );
  const mesh = envelope.rotateX(Math.PI / 2).toNonIndexed();
  envelope.dispose();
  const positions = mesh.attributes.position;
  const panels = [
    [1, 0.05, 0.04],
    [1, 0.88, 0.54],
    [1, 0.38, 0.017],
    [0.032, 0.23, 1],
    [1, 0.93, 0.66],
    [0.045, 0.68, 0.37],
  ];
  const colors = [];
  for (let i = 0; i < 24; i++)
    for (let j = 0; j < profile.length - 1; j++) {
      const panel = (Math.floor(i / 2) + (j === 5 || j === 6 ? 1 : 0)) % 2;
      const fabric = panel ? 1 : 0.38;
      // A slight tuck at the seam between gores gives the envelope
      // its scalloped outline without adding triangles.
      const tile = (Math.floor(i / 2) + j + (i % 4 < 2 ? 0 : 2)) % panels.length;
      const rgb = patchwork ? panels[tile] : [fabric, fabric, fabric];
      for (let n = 0; n < 6; n++) {
        const k = colors.length / 3;
        const x = positions.getX(k),
          y = positions.getY(k);
        const seam = Math.round((Math.atan2(y, x) * 12) / Math.PI) % 2 === 0;
        if (seam) positions.setXY(k, 0.954 * x, 0.954 * y);
        colors.push(...rgb);
      }
    }
  mesh.computeVertexNormals();
  mesh.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  return mesh;
}

// A windward slope and a sharper lee face. Vertex tint emphasizes the
// crest without aligning a texture to the passing train.
export function duneMesh() {
  const mesh = new T.PlaneGeometry(2, 2, 34, 25);
  const v = mesh.attributes.position,
    rgb = [];
  const color = new T.Color();
  for (let i = 0; i < v.count; i++) {
    const x = v.getX(i),
      y = v.getY(i);
    const q = y + 0.16 * Math.sin(x * 3.63) + 0.1 * Math.cos(x * 7.09);
    const rim = Math.min(1, (1 - Math.abs(y)) * 4);
    const shape = (1 - x * x) ** 1.42 * Math.max(0, 1 - Math.abs(q) * (q >= 0 ? 1.31 : 0.84)) * rim;
    const z = shape * (0.93 + 0.11 * Math.sin(x * 8.69) + 0.022 * Math.cos(x * 16 + y * 21)) - 0.05;
    v.setZ(i, z);
    color.setHex(0xe2b878).multiplyScalar(0.82 + 0.12 * z + 0.07 * Math.cos(x * 7 + y * 8));
    rgb.push(color.r, color.g, color.b);
  }
  mesh.setAttribute('color', new T.Float32BufferAttribute(rgb, 3));
  mesh.computeVertexNormals();
  return mesh;
}

// A section of a flat grape pergola. Give the two edges drooping leaves
// with a patchwork of light through the top. End vertices meet their
// neighbours on the next trellis. Instances share these 76 triangles.
export function vineMesh() {
  const geo = new T.BoxGeometry(1, 1, 1, 4, 3, 1);
  const v = geo.attributes.position,
    colors = [];
  for (let i = 0; i < v.count; i++) {
    const x = v.getX(i),
      y = v.getY(i),
      z = v.getZ(i);
    const n = Math.sin(x * 11 + y * 9) * Math.cos(y * 15 - x * 19);
    const droop = 4 * y * y * (0.28 + 0.63 * Math.abs(n));
    const shade = 0.76 + 0.29 * z + 0.27 * n;
    v.setXYZ(i, x, y * (1 + 0.14 * n), z + 0.45 * n - droop);
    colors.push(shade, shade * (1.01 - 0.12 * n), shade * 0.84);
  }
  geo.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  geo.computeVertexNormals();
  return geo;
}

// One instance per cluster including all the individual berries.
export function bunchMesh() {
  const balls = new T.OctahedronGeometry(1),
    points = [],
    colors = [];
  const vertex = balls.attributes.position;
  for (let row = 0; row < 3; row++) {
    const count = [4, 3, 1][row],
      radius = [0.49, 0.45, 0.37][row];
    for (let j = 0; j < count; j++) {
      const a = (tau * j) / count + row,
        offset = [0.51, 0.34, 0][row];
      for (let k = 0; k < vertex.count; k++) {
        const up = vertex.getZ(k);
        points.push(
          offset * Math.cos(a) + radius * vertex.getX(k),
          offset * Math.sin(a) + radius * vertex.getY(k),
          0.47 - row * 0.56 + up * radius,
        );
        const light = 0.74 + up * 0.42 + 0.16 * Math.cos(a * 3);
        colors.push(light, light, light);
      }
    }
  }
  const geo = new T.BufferGeometry();
  geo.setAttribute('position', new T.Float32BufferAttribute(points, 3));
  geo.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  geo.computeVertexNormals();
  balls.dispose();
  return geo;
}

// One row of transplanted rice. The short, radial fans show water
// between groups of seedlings. Repeat the entire row as one instance.
export function riceMesh() {
  const geo = new T.BufferGeometry(),
    points = [],
    colors = [];
  for (let i = -6; i <= 6; i++) {
    const y = i / 13;
    for (let j = 0; j < 11; j++) {
      const a = j * 2.4 + i * 0.3,
        b = a + 0.38;
      const tip = 0.27 + 0.13 * Math.sin(a * 4.3 + i);
      points.push(
        0.11 * Math.cos(a),
        y + 0.006 * Math.sin(a),
        0,
        tip * Math.cos(b),
        y + 0.061 * tip * Math.sin(b),
        0.94 - 0.24 * Math.cos(b * 3),
        0.11 * Math.cos(a + 1.5),
        y + 0.006 * Math.sin(a + 1.5),
        0,
      );
      colors.push(0.35, 0.54, 0.21, 1.17, 1.13, 0.87, 0.39, 0.55, 0.32);
    }
  }
  geo.setAttribute('position', new T.Float32BufferAttribute(points, 3));
  geo.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  geo.computeVertexNormals();
  return geo;
}
