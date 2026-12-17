import * as T from 'three';
import { Sculpt } from './sculpt.js';
import { stationNames } from './wayfinding.js';

// A departing service can release its instance buffers while the
// renderer is still compiling the paint. Only those materials wait.
function releaseMaterial(material, retire) {
  if (retire) retire(material);
  else material.dispose();
}

// These untextured finishes are fixed across every livery. While a train
// is moving the rings, handles and seals on a given part never move
// relative to each other. Draw them once per lighting program. Keep
// transparent glass and decals out of the palettes. The painted panels
// use a second palette so their clear coat and reflection probe stay live.
const livery = new Set(['Paint', 'Ribbon', 'Body']);
const fittings = new Set([
  'Seal',
  'Bright',
  'Alloy',
  'Iron',
  'Tyre',
  'Porcelain',
  'Indigo',
  'Oxide',
  'Lamp',
  'Tail',
  'Display',
  'Oak',
  'Console',
  'Timber',
  'Plaster',
  'Carmine',
  'CabTurquoise',
  'CabGreen',
  'CabSlate',
  'CabBlue',
  'CabMist',
  'Copper',
  'Bronze',
  'BoilerBlack',
]);

function fittingMaterial(group, painted) {
  const first = group[0],
    n = group.length;
  const m = first.clone();
  m.name = painted ? 'Livery' : 'Fittings';
  m.customProgramCacheKey = () => first.customProgramCacheKey() + '/fittings/' + n;
  m.onBeforeCompile = function (shader, renderer) {
    first.onBeforeCompile.call(this, shader, renderer);
    shader.uniforms.uTrimColours = { value: group.map((p) => p.color) };
    shader.uniforms.uTrimPBR = {
      value: group.map((p) => new T.Vector3(p.roughness, p.metalness, painted ? 0 : p.emissiveIntensity)),
    };
    // All three corners of each face have the same material index.
    const varyings = 'flat varying vec3 vTrimColour; flat varying vec3 vTrimPBR;\n';
    shader.vertexShader =
      varyings +
      `uniform vec3 uTrimColours[${n}], uTrimPBR[${n}];\n` +
      shader.vertexShader.replace(
        '#include <begin_vertex>',
        `#include <begin_vertex>
        vTrimColour=uTrimColours[int(uv.x)];
        vTrimPBR=uTrimPBR[int(uv.x)];`,
      );
    shader.fragmentShader =
      varyings +
      shader.fragmentShader
        .replace('#include <color_fragment>', 'diffuseColor.rgb=vTrimColour;')
        .replace('#include <roughnessmap_fragment>', 'float roughnessFactor=vTrimPBR.x;')
        .replace('#include <metalnessmap_fragment>', 'float metalnessFactor=vTrimPBR.y;')
        .replace('#include <emissivemap_fragment>', 'totalEmissiveRadiance=vTrimColour*vTrimPBR.z;');
  };
  return m;
}

export function fittingBatches(materials, keep, service = null) {
  const groups = new Map(),
    byID = new Map();
  // The main game shades some metals differently in tunnels. The
  // inspection track has a single lighting rig for the whole train.
  materials.forEach((material, id) => {
    const painted = livery.has(material.name);
    if (!painted && !fittings.has(material.name)) return;
    const key = (painted ? 'coat/' : 'trim/') + material.customProgramCacheKey();
    if (!groups.has(key)) groups.set(key, { painted, palette: [] });
    const group = groups.get(key);
    byID.set(id, { group, slot: group.palette.length });
    group.palette.push(material);
  });
  return (parts) => {
    const result = [],
      sets = new Map();
    for (const part of parts) {
      const entry = byID.get(part.id);
      // Glass, fabric and other specialised finishes can only share a
      // buffer with the very same material. Keep their original UVs.
      const key = entry?.group ?? part.id;
      if (!sets.has(key)) sets.set(key, []);
      sets.get(key).push(part);
    }
    for (const [group, pieces] of sets) {
      if (pieces.length === 1 && !pieces[0].drive && pieces[0].joint === undefined) {
        result.push(pieces[0]);
        continue;
      }
      const palette = typeof group !== 'number';
      if (palette && group.id === undefined) {
        // A passing service reuses its fixed paints across rides. Cache
        // the combined finish in palette order, including the variant
        // used by repeated coaches. Keep all other finishes local.
        const key = service && group.painted ? group.palette.map((p) => p.id).join('/') : null;
        let m = key && service.liveries.get(key);
        if (!m) {
          m = fittingMaterial(group.palette, group.painted);
          if (key) {
            service.liveries.set(key, m);
            service.copies.set(m, null);
          } else keep(m);
        }
        group.id = materials.push(m) - 1;
      }
      const vertices = new Float32Array(pieces.reduce((n, p) => n + p.vertices.length, 0));
      let motion;
      const Index = vertices.length / 8 <= 65535 ? Uint16Array : Uint32Array;
      const indices = new Index(pieces.reduce((n, p) => n + p.indices.length, 0));
      let v = 0,
        i = 0;
      for (const p of pieces) {
        // Reuse the first unused texture coordinate. No additional GPU
        // attribute and no change in vertex stride, normals or precision.
        vertices.set(p.vertices, v);
        if (palette) {
          const slot = byID.get(p.id).slot;
          for (let j = v + 6; j < v + p.vertices.length; j += 8) vertices[j] = slot;
        }
        // Only the plain metal valve gear uses the second coordinate.
        if (p.joint !== undefined)
          for (let j = v + 7; j < v + p.vertices.length; j += 8) vertices[j] = p.joint;
        if (p.drive) {
          // All sliding parts follow the fixed vertices. Only this tail
          // of the buffer needs an upload, even after a frame off screen.
          motion ??= { data: new T.InterleavedBuffer(vertices, 8).setUsage(T.DynamicDrawUsage), start: v };
          p.drive.ranges.push({ motion, offset: v, source: p.vertices });
        }
        const base = v / 8;
        for (let j = 0; j < p.indices.length; j++) indices[i++] = base + p.indices[j];
        v += p.vertices.length;
      }
      result.push({ id: palette ? group.id : group, vertices, indices, dynamic: motion?.data });
    }
    return result;
  };
}

// Sliding doors translate and hinged leaves turn about the up axis. Append
// them to the matching body finishes once and upload just those ranges
// while a door moves. Shared coaches use the same leaf travel. A car
// with a different gate layout has a distinct parts array from Wasm.
export function slidingDoors(cars, materials) {
  const shells = new Map(),
    drives = [];
  let index = 0;
  const packed = cars.map((car, i) => {
    // The VSE and LSE have one truck per joint. The other saloons
    // put their doors directly after four wheelsets.
    const offset = car.doorPart ?? 4;
    const first = index + 1 + offset;
    index += car.parts.length + 1;
    const n = car.folding
      ? car.folding.length * 2
      : car.entries
        ? 2
        : (car.singleDoors?.length ?? 0) + Number(!!car.step);
    if (!n) return car;
    if (!shells.has(car.parts)) {
      const body = car.body.slice(),
        parts = car.parts.slice();
      for (let j = 0; j < n; j++) {
        const drive = {
          index: first + j,
          x: 0,
          y: 0,
          c: 1,
          s: 0,
          folding: !!car.folding || !!car.swing,
          ranges: [],
        };
        drives.push(drive);
        // Keep cab door windows independent of the windscreen's
        // interior visibility and rain treatment.
        parts[offset + j] = parts[offset + j].filter((p) => {
          if ((!i || i === cars.length - 1) && materials[p.id].transparent) return true;
          body.push({ ...p, drive });
          return false;
        });
      }
      shells.set(car.parts, { body, parts });
    }
    return { ...car, ...shells.get(car.parts) };
  });
  const changed = new Set();
  function update(nodes) {
    for (const drive of drives) {
      const frame = nodes[drive.index].matrix.elements;
      const x = frame[12],
        y = frame[13];
      const c = frame[0],
        s = frame[1];
      if (x === drive.x && y === drive.y && c === drive.c && s === drive.s) continue;
      drive.x = x;
      drive.y = y;
      drive.c = c;
      drive.s = s;
      for (const { motion, offset, source } of drive.ranges) {
        changed.add(motion);
        const dst = motion.data.array;
        if (drive.folding) {
          // Keep both panes and their reflections on the hinge. Use
          // the original normals on every frame to avoid angular drift.
          for (let i = 0; i < source.length; i += 8) {
            dst[offset + i] = source[i] * c - source[i + 1] * s + x;
            dst[offset + i + 1] = source[i] * s + source[i + 1] * c + y;
            dst[offset + i + 3] = source[i + 3] * c - source[i + 4] * s;
            dst[offset + i + 4] = source[i + 3] * s + source[i + 4] * c;
          }
          continue;
        }
        for (let i = 0; i < source.length; i += 8) {
          dst[offset + i] = source[i] + x;
          dst[offset + i + 1] = source[i + 1] + y;
        }
      }
    }
    for (const { data, start } of changed) {
      data.clearUpdateRanges();
      data.addUpdateRange(start, data.array.length - start);
      data.needsUpdate = true;
    }
    changed.clear();
  }
  return { cars: packed, update };
}

// Share GPU draws across repeated coach shells and wheelsets. Restrict a
// batch to nearby cars so a cab or a shadow pass can still cull the rest.
// Each matrix is the physical pose of one car or one independently spinning
// axle. Keep windows as individual meshes for sorting and the rain shader.
export function coachBatches(train, build, manufacturing, shared) {
  const templates = new Map(),
    finishes = new Map(),
    batches = [],
    rigs = [],
    placed = new T.Sphere(),
    world = new T.Matrix4();
  // Keep separate program state for the instanced shader variant. The
  // original textures, reflection uniforms and tunnel lighting stay shared.
  function batchMaterial(material) {
    // Only the marked passing-train finishes outlive this group. All
    // other materials remain local, including the cab and saloon.
    const palette = shared?.has(material) ? shared : finishes;
    let copy = palette.get(material);
    if (!copy) {
      copy = material.clone();
      copy.onBeforeCompile = material.onBeforeCompile;
      copy.customProgramCacheKey = material.customProgramCacheKey;
      // Material.clone deep-copies userData. The repeated coaches
      // need the same live cloth setting as the cab car's shader.
      if (material.userData.originalFabric) copy.userData.originalFabric = material.userData.originalFabric;
      palette.set(material, copy);
    }
    return copy;
  }
  function batch(shape, poses) {
    const meshes = [],
      bounds = new T.Sphere(),
      local = new T.Sphere();
    for (const part of shape.children) {
      if (part.material.transparent) continue;
      if (poses.length === 1) {
        poses[0].node.add(part.clone());
        continue;
      }
      // Give each instance matrix a stable WebGL vertex array while reusing
      // the template's vertex and index buffers across the entire train.
      const geometry = new T.BufferGeometry();
      geometry.attributes = part.geometry.attributes;
      geometry.index = part.geometry.index;
      const mesh = new T.InstancedMesh(geometry, batchMaterial(part.material), poses.length);
      // All materials follow the same transforms. Cull them together using
      // the full shape, even after a move of the floating rail origin.
      if (!part.geometry.boundingSphere) part.geometry.computeBoundingSphere();
      geometry.boundingSphere = part.geometry.boundingSphere;
      local.union(part.geometry.boundingSphere);
      mesh.boundingSphere = bounds;
      mesh.castShadow = part.castShadow;
      mesh.receiveShadow = part.receiveShadow;
      if (meshes.length) mesh.instanceMatrix = meshes[0].instanceMatrix;
      else mesh.instanceMatrix.setUsage(T.DynamicDrawUsage);
      meshes.push(mesh);
      train.add(mesh);
    }
    if (meshes.length) batches.push({ poses, meshes, bounds, local });
  }
  function piece(parts, car, body) {
    let template = templates.get(parts);
    if (!template) {
      template = { shape: build(parts), copies: [] };
      templates.set(parts, template);
    }
    // The factory lifts each shell away from its trucks during assembly.
    if (manufacturing) return template.shape.clone();
    const node = new T.Group();
    for (const part of template.shape.children) if (part.material.transparent) node.add(part.clone());
    template.copies.push({ node, body, car });
    return node;
  }
  // A steam chassis has twenty differently shaped moving links, all
  // untextured metal. Give each vertex exactly one rigid transform.
  // The renderer uses the same bones in the shadow and colour passes.
  function motion(parts, body) {
    const bones = parts.map(() => new T.Bone());
    const skeleton = new T.Skeleton(bones);
    rigs.push(skeleton);
    // Carry a temporary joint number through the finish merge. As with
    // the door batches, don't write to the cached WebAssembly meshes.
    const sections = parts.flatMap((group, joint) => group.map((p) => ({ ...p, joint })));
    const pack = build(sections);
    for (const piece of pack.children) {
      const { geometry, material } = piece;
      const uv = geometry.getAttribute('uv');
      const joints = new T.BufferAttribute(new Uint8Array(4 * uv.count), 4);
      const weights = new T.BufferAttribute(new Uint8Array(4 * uv.count), 4, true);
      for (let i = 0; i < uv.count; i++) {
        joints.array[i * 4] = uv.getY(i);
        weights.array[i * 4] = 255;
      }
      geometry.setAttribute('skinIndex', joints);
      geometry.setAttribute('skinWeight', weights);
      const mesh = new T.SkinnedMesh(geometry, material);
      mesh.name = 'Valve gear';
      mesh.bind(skeleton, new T.Matrix4());
      mesh.castShadow = piece.castShadow;
      mesh.receiveShadow = piece.receiveShadow;
      // Includes the full sweep of the longest four-axle side rod.
      mesh.boundingSphere = new T.Sphere(new T.Vector3(-6, 0, 1), 5.72);
      body.add(mesh);
    }
    return bones;
  }
  return {
    piece,
    cargo(car, index, body) {
      // Reuse the steel box across the formation. Keep the local pose
      // separate for each bay, including the two on each low trailer.
      return car.bays.map((x, slot) => {
        const node = piece(car.cargo[slot], index, body);
        node.name = 'Container ' + index + '-' + slot;
        node.position.set(x, 0, car.deck);
        node.updateMatrix();
        body.add(node);
        return { node, x, deck: car.deck, car: index, slot };
      });
    },
    parts(car, index, body) {
      const { start = 0, end = 0 } = car.rods ?? {};
      const bones = end && motion(car.parts.slice(start, end), body);
      return car.parts.map((part, i) =>
        i >= start && i < end ? bones[i - start] : piece(part, index, body),
      );
    },
    finish() {
      for (const { shape, copies } of templates.values()) {
        for (let first = 0; first < copies.length; ) {
          // Leave the lead car separate to avoid drawing trailing wheelsets
          // when looking out the windscreen.
          const stop = copies[first].car === 0 ? 1 : copies[first].car + 4;
          let end = first + 1;
          while (end < copies.length && copies[end].car < stop) end++;
          batch(shape, copies.slice(first, end));
          first = end;
        }
      }
      templates.clear();
    },
    // The leading car has its own instance range, so a shunt can leave
    // the coaches behind without rebuilding wheelsets or running gear.
    engineOnly(isolate) {
      for (const { poses, meshes } of batches)
        for (const m of meshes) m.visible = !isolate || poses[0].car === 0;
    },
    update() {
      for (const { poses, meshes, bounds, local } of batches) {
        const batch = meshes[0];
        bounds.makeEmpty();
        for (let i = 0; i < poses.length; i++) {
          const { node, body } = poses[i];
          // A tilting car has a counter-rotated truck between the body
          // and its axles. Follow the same local frames as an unbatched
          // mesh. Stop before the shared train transform.
          let transform = node.matrix;
          if (body) {
            transform = world.copy(node.matrix);
            for (let p = node.parent; p && p !== train; p = p.parent) world.premultiply(p.matrix);
          }
          batch.setMatrixAt(i, transform);
          bounds.union(placed.copy(local).applyMatrix4(transform));
        }
        batch.instanceMatrix.needsUpdate = true;
      }
    },
    dispose(retire) {
      for (const rig of rigs) rig.dispose();
      for (const { meshes } of batches) for (const mesh of meshes) mesh.dispose();
      for (const material of finishes.values()) releaseMaterial(material, retire);
    },
  };
}

// Tray, patent latch, two-piece shell, power socket and a draped linen
// headrest cover, all batched with the moquette into one instanced seat.
export function passengerChair(detail) {
  const c = new Sculpt();
  const shell = 0xe0d8c9,
    chrome = 0x939392;
  const fabric = 0xffffff;
  const r = detail ? 0.034 : 0;
  c.box([-0.008, 0, -0.326], [0.265, 0.113, 0.421], 0x363b41);
  c.box([0, 0, -0.141], [0.43, 0.439, 0.065], 0x89939a);
  c.box([0.023, 0, -0.062], [0.468, 0.452, 0.127], fabric, r, 0, 1);
  c.box([-0.235, 0, 0.345], [0.108, 0.462, 0.89], fabric, r, -0.137, 1);
  c.box([-0.316, 0, 0.372], [0.032, 0.444, 0.551], shell, r, -0.137);
  c.box([-0.357, 0, 0.49], [0.035, 0.422, 0.26], 0xe4dfd3, r * 0.47, -0.137);
  if (!detail) {
    c.box([-0.207, 0, 0.683], [0.091, 0.281, 0.236], 0xfffbf3, 0, -0.137);
    return c.finish();
  }
  for (const s of [-1, 1]) {
    c.box([-0.204, s * 0.181, 0.328], [0.093, 0.101, 0.793], fabric, 0.04, -0.134, 1);
    c.box([-0.019, s * 0.239, 0.144], [0.37, 0.043, 0.057], shell, 0.017, -0.026);
    c.box([-0.013, s * 0.239, 0.167], [0.341, 0.044, 0.017], 0xf4efe3, 0.008, -0.026);
    c.box([0.16, s * 0.239, 0.14], [0.016, 0.039, 0.04], 0xe0dacc, 0.006);
    c.box([0.169, s * 0.239, 0.14], [0.004, 0.028, 0.029], 0x373635);
    for (let k of [-1, 1]) c.box([0.172, s * 0.239 + k * 0.005, 0.142], [0.003, 0.003, 0.012], 0x070a0d);
    c.box([-0.112, s * 0.229, -0.004], [0.087, 0.055, 0.277], shell, 0.023, 0.27);
    c.box([-0.286, s * 0.225, 0.245], [0.027, 0.016, 0.32], chrome, 0.007, -0.137);
    c.box([-0.341, s * 0.212, 0.369], [0.019, 0.016, 0.035], chrome, 0.006);
  }
  c.box([-0.251, 0, 0.684], [0.155, 0.452, 0.198], fabric, 0.055, -0.12, 1);
  c.box([-0.24, 0, 0.782], [0.151, 0.283, 0.037], 0xfffbf5, 0.013, -0.13);
  c.grid(9, 18, (i, j) => {
    const u = j / 17 - 0.5,
      v = i / 8;
    const fold = 0.008 * Math.cos(9 * u + 3.1 * v) + 0.003 * Math.sin(36 * u - v);
    c.vertex(
      [-0.134 - 0.024 * v + fold, (0.284 + 0.015 * v) * u, 0.556 + 0.223 * v + 0.067 * u * u * (1 - v)],
      0xe0dfd7,
      0,
      u,
      v,
      0.79 + fold * 13 + 0.15 * v,
    );
  });
  c.box([-0.374, 0, 0.642], [0.024, 0.103, 0.074], 0x96978d, 0.012, -0.134);
  c.box([-0.392, 0, 0.649], [0.029, 0.022, 0.073], 0xf7f3e3, 0.011, 0.098);
  c.shell([-0.402, 0, 0.664], [0.01, 0.011, 0.011], chrome);
  c.box([-0.346, 0.148, 0.691], [0.012, 0.023, 0.049], shell, 0.006);
  // Folding table diagram. Positive Y appears on the left of a forward view.
  c.box([-0.375, 0, 0.485], [0.001, 0.319, 0.165], 0xffffff, 0, -0.137, 2);
  c.box([-0.315, 0, 0.238], [0.046, 0.379, 0.191], 0x263643, 0.02, -0.137);
  c.box([-0.332, 0, 0.228], [0.023, 0.354, 0.142], 0x506173, 0.009, -0.117, 3);
  c.box([-0.347, 0, 0.305], [0.016, 0.376, 0.017], 0x203447, 0.006);
  c.box([-0.097, 0, -0.505], [0.422, 0.397, 0.056], 0x575b5c, 0.014);
  return c.finish();
}

function diagram(cars, code) {
  const canvas = document.createElement('canvas');
  canvas.width = 768;
  canvas.height = 384;
  const ctx = canvas.getContext('2d');
  ctx.fillStyle = '#f5f0dd';
  ctx.fillRect(0, 0, 768, 384);
  const print = (txt, x, y, size, weight = 550, fill = '#263142') => {
    ctx.font = weight + ' ' + size + 'px system-ui,sans-serif';
    ctx.fillStyle = fill;
    ctx.fillText(txt, x, y);
  };
  print(code + '   車内のご案内', 23, 43, 30, 680);
  print('Train guide', 392, 42, 25);
  ctx.fillStyle = '#274f78';
  ctx.fillRect(22, 56, 723, 5);
  const width = 714 / cars;
  for (let i = 0; i < cars; i++) {
    const x = 26 + i * width;
    ctx.strokeStyle = '#393e43';
    ctx.lineWidth = 3;
    ctx.strokeRect(x, 88, width - 7, 88);
    ctx.fillStyle = '#42556c';
    ctx.fillRect(x + 4, 94, 17, 75);
    ctx.fillRect(x + width - 29, 94, 17, 75);
    ctx.fillRect(x - 4, 131, 8, 5);
    print(i + 1 + ' 号車', x + (width - 76) / 2, 141, 23);
  }
  print('← 先頭車   FRONT', 24, 213, 21, 630);
  print('後方   REAR →', 560, 213, 21, 630);
  print('■', 21, 259, 23, 650, '#2a76a4');
  print('通話はデッキでお願いします。', 56, 257, 19);
  print('Please use the vestibule for calls.', 365, 257, 17);
  print('■', 21, 300, 23, 650, '#dd8142');
  print('手荷物は荷物棚へ。', 56, 298, 19);
  print('Place bags on the overhead shelf.', 365, 298, 17);
  ctx.fillStyle = '#263142';
  ctx.fillRect(22, 322, 724, 1.6);
  print('kaitrain2', 25, 361, 22, 680);
  print('Enjoy your journey', 548, 361, 19, 510);
  const t = new T.CanvasTexture(canvas);
  t.colorSpace = T.SRGBColorSpace;
  t.flipY = false;
  t.anisotropy = 4;
  return t;
}
function velvet(rgb, label) {
  const m = new T.MeshStandardMaterial({ vertexColors: true, roughness: 0.79, side: T.DoubleSide });
  m.customProgramCacheKey = () => 'moquette';
  m.onBeforeCompile = (shader) => {
    shader.uniforms.uFabric = { value: new T.Color(rgb) };
    shader.uniforms.uGuide = { value: label };
    const vars = 'varying vec3 vHere; varying vec2 vGuide; varying float vZone; varying float vBank;\n';
    shader.vertexShader =
      vars +
      'attribute float region;\n' +
      shader.vertexShader.replace(
        '#include <begin_vertex>',
        `#include <begin_vertex>
       vHere=position;vZone=region;vGuide=uv;vBank=abs(instanceMatrix[3].y);`,
      );
    shader.fragmentShader =
      vars +
      'uniform vec3 uFabric;uniform sampler2D uGuide;\n' +
      shader.fragmentShader
        .replace(
          '#include <color_fragment>',
          `#include <color_fragment>
       if(vZone>.5 && vZone<1.5){
          vec2 p=vec2(vHere.y,vHere.z+vHere.x*.091);
          vec2 dist=fwidth(p);
          float coarse=1.-smoothstep(.002,.025,dist.y);
          float fine=1.-smoothstep(.0003,.005,dist.y);
          float thread=sin(p.y*3390.)+sin(p.x*2780.)+sin(p.y*2222.-p.x*22.);
          float band=sin(p.y*492.+p.x*2.)*.3+sin(133.*p.y)+.47*cos(756.*p.y-p.x*6.);
          float stripe=step(.86,cos(p.y*209.))*(.28+.72*smoothstep(.32,.7,sin(p.x*167.)));
          diffuseColor.rgb*=uFabric*(.82+coarse*(.18*band+.41*stripe)+.137*fine*thread);
          diffuseColor.rgb+=vec3(.005,.009,.011);
       }else if(vZone>1.5 && vZone<2.5){
          diffuseColor.rgb*=texture2D(uGuide,vGuide).rgb;
       }else if(vZone>2.5) {
          vec2 p=(vHere.y+vec2(vHere.z,-vHere.z))*1134.;
          float quality=1.-smoothstep(1.,4.,length(fwidth(p)));
          diffuseColor.rgb*=.71+quality*.28*(sin(p.x)+cos(p.y));
       }
       // Soft light from the two roof strips, with contact shading below
       // the cushion and the folded table. Stay readable in a tunnel.
       float up=smoothstep(-.47,.83,vHere.z);
       float ao=1.-.26*(1.-smoothstep(-.31,.045,vHere.z));
       diffuseColor.rgb*=ao;
       totalEmissiveRadiance+=diffuseColor.rgb*vec3(1.,.916,.802)*(.21+.286*up);`,
        )
        .replace(
          '#include <opaque_fragment>',
          `
          float top=smoothstep(-.14,.76,vHere.z);
          float head=1.-smoothstep(.114,.195,abs(vHere.y));
          float pocket=1.-smoothstep(.10,.26,abs(vHere.z-.238));
          float shadow=1.-.27*(1.-smoothstep(.0,.14,abs(vHere.x+.115)))*(1.-top);
          if(vZone<1.5 && vHere.x<-.3)shadow*=1.-.38*pocket;
          if(vZone>.5 && vZone<1.5 && vHere.x>-.243 && vHere.z>.4)
            shadow*=1.-head*(.31*smoothstep(.471,.561,vHere.z));
          float falloff=mix(.28,.73,top);
          float glint=.085*smoothstep(.98,1.38,vBank);
          outgoingLight*= (falloff+glint)*shadow*vec3(1.,.968,.90);
          #include <opaque_fragment>
        `,
        );
  };
  return m;
}
// The four mechanisms are shared by every seat. Only change their
// local matrices on a tilt, keeping the same instances as the car moves.
export function recliners(batches, car, index, body, core) {
  const seats = [];
  const local = new T.Matrix4();
  for (let i = 0; i < car.seats.length; i += 4) {
    const [x, y, z, yaw] = car.seats.subarray(i, i + 4);
    const base = new T.Matrix4().makeRotationZ(yaw).setPosition(x, y, z);
    const pieces = car.recliner.map((part) => {
      const node = batches.piece(part, index, body);
      node.matrixAutoUpdate = false;
      body.add(node);
      return node;
    });
    seats.push({ base, pieces });
  }
  return (fraction) => {
    const poses = core.recline(fraction);
    for (const { base, pieces } of seats) {
      pieces.forEach((node, i) => {
        node.matrix.multiplyMatrices(base, local.fromArray(poses, i * 16));
        node.matrixWorldNeedsUpdate = true;
      });
    }
  };
}

export function chairs(renderer, code, fabric, coaches, seats) {
  if (!coaches.some((c) => c.chairs && c.anchors)) return;
  const texture = diagram(coaches.length, code);
  renderer.initTexture(texture);
  const mat = velvet(fabric, texture);
  const green = code === 'E7' && coaches.length === 12 ? velvet(0x134369, texture) : null;
  const rich = passengerChair(true),
    simple = passengerChair(false);
  const targets = [];
  const pose = new T.Object3D(),
    centre = new T.Vector3();
  coaches.forEach(({ body, chairs, width }, car) => {
    if (!chairs || !seats[car].length) return;
    const list = seats[car];
    const instances = new T.InstancedMesh(simple, green && car === 10 ? green : mat, list.length);
    let mid = 0;
    list.forEach(({ x, y, z, yaw }, id) => {
      pose.position.set(x, y, z);
      pose.rotation.z = yaw;
      pose.scale.set(1, width, 1);
      pose.updateMatrix();
      instances.setMatrixAt(id, pose.matrix);
      mid += x;
    });
    body.add(instances);
    instances.receiveShadow = true;
    instances.computeBoundingSphere();
    instances.boundingSphere.radius += 0.4;
    const lcd = code === 'N700S' ? overhead(body, list, car, car === coaches.length - 1) : null;
    targets.push({ instances, car, mid: mid / list.length, body, lcd });
  });
  return {
    update(eye, interior, compact, s) {
      for (const { instances, car, mid, body, lcd } of targets) {
        const d = centre.set(mid, 0, 2.5).applyMatrix4(body.matrix).distanceTo(eye);
        const high = d < (compact ? 15 : 24) || interior === car;
        instances.visible = d < 115;
        instances.geometry = high ? rich : simple;
        lcd?.paint(s, interior >= 0 && d < 37);
      }
    },
    dispose(pending) {
      for (const { instances, body, lcd } of targets) {
        body.remove(instances);
        instances.dispose();
        lcd?.dispose(pending);
      }
      releaseMaterial(mat, pending);
      if (green) releaseMaterial(green, pending);
      texture.dispose();
      rich.dispose();
      simple.dispose();
    },
  };
}

function overhead(body, list, car, tail) {
  const canvas = document.createElement('canvas');
  canvas.width = 1024;
  canvas.height = 128;
  const ctx = canvas.getContext('2d');
  const map = new T.CanvasTexture(canvas);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  const material = new T.MeshBasicMaterial({ map, toneMapped: false });
  const display = new T.Group();
  const positions = list.map((s) => s.x);
  const centre = tail ? -0.233 : 0.233;
  for (const sign of [1, -1]) {
    const edge = sign > 0 ? Math.max(...positions) : Math.min(...positions);
    const x = edge + sign * ((tail ? -1 : 1) * sign > 0 ? 0.478 : 0.296);
    const board = new T.Mesh(new T.PlaneGeometry(1.232, 0.154), material);
    board.rotation.order = 'ZXY';
    board.rotation.x = Math.PI / 2;
    board.rotation.z = (-sign * Math.PI) / 2;
    board.position.set(x, centre, 3.249);
    display.add(board);
  }
  body.add(display);
  let last;
  return {
    paint(s, near) {
      display.visible = near;
      if (!near) return;
      const station =
        s.shift?.destination ?? s.towns[s.trains[s.active]?.destination ?? 1]?.name ?? 'kaitrain2';
      const speed = Math.round(s.speed / 5) * 5;
      const key = station + speed + !!s.shift?.done;
      if (key === last) return;
      last = key;
      ctx.fillStyle = '#0e151e';
      ctx.fillRect(0, 0, 1024, 128);
      ctx.fillStyle = '#f1f2f4';
      ctx.fillRect(2, 6, 111, 116);
      ctx.fillStyle = '#141b22';
      ctx.font = 'bold 100px system-ui';
      ctx.textAlign = 'center';
      ctx.fillText(String(car + 1), 56, 99);
      ctx.fillStyle = '#72e7d2';
      ctx.font = '650 33px system-ui';
      ctx.textAlign = 'left';
      ctx.fillText(s.shift?.done ? '到着  Arrived' : '次は  Next', 148, 48);
      ctx.fillStyle = '#f3f6f2';
      ctx.font = '670 52px system-ui';
      ctx.fillText((stationNames[station] ?? '') + '   ' + station, 148, 109, 592);
      ctx.textAlign = 'right';
      ctx.font = '600 56px system-ui';
      ctx.fillStyle = '#ffdc7b';
      ctx.fillText(speed + ' km/h', 995, 83, 240);
      map.needsUpdate = true;
    },
    dispose(pending) {
      releaseMaterial(material, pending);
      map.dispose();
    },
  };
}
