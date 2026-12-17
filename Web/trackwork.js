import * as T from 'three';
import { beds } from './route-profile.js';

// Embed clusters of angular stone on top of the scanned gravel. Model only
// the exposed faces. Four sleeper pitches make up a repeat in the close LOD.
function chips() {
  const points = [],
    colors = [];
  let seed = 119;
  function unit() {
    seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
    return seed / 4294967296;
  }
  for (let i = 0; i < 696; i++) {
    const at = Math.floor(i / 174),
      side = unit() > 0.5 ? -1 : 1;
    const y = side * unit() * 1.904;
    const x =
      at * 0.64 + (i % 5 < 3 ? (0.12 + unit() * 0.086) * (unit() < 0.5 ? -1 : 1) : unit() * 0.64 - 0.32);
    const z = -0.248 - Math.max(0, Math.abs(y) - 1.53) * 0.158;
    const length = 0.019 + unit() * 0.032,
      width = 0.014 + unit() * 0.023,
      height = 0.016 + unit() * 0.017;
    const color = 0.085 + 0.104 * unit() ** 1.5,
      warmth = unit() * 0.28 - 0.11;
    const top = [x + (unit() - 0.5) * length, y + (unit() - 0.5) * width, z + height];
    if (Math.abs(x - 0.64 * at) < 0.13 && Math.abs(y) < 1.265) continue;
    const n = 4 + Math.round(unit() * 2);
    const angle = unit() * Math.PI;
    const ring = [];
    for (let j = 0; j < n; j++) {
      const a = (j * Math.PI * 2) / n + angle;
      ring.push([x + Math.cos(a) * length, y + Math.sin(a) * width, z + unit() * 0.014]);
    }
    for (let j = 0; j < n; j++) {
      points.push(...ring[j], ...ring[(j + 1) % n], ...top);
      for (const scale of [0.41, 0.41, 1]) {
        const k = color * scale;
        colors.push(k * (1 + warmth), k * 0.947, k * (0.9 - warmth));
      }
    }
  }
  const geometry = new T.BufferGeometry();
  geometry.setAttribute('position', new T.Float32BufferAttribute(points, 3));
  geometry.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  geometry.computeVertexNormals();
  return geometry;
}

// The rail and sleeper are in every chunk. Full 3D springs, bolt heads and
// insulating pads share one mesh per finish, only around the current camera.
export function trackwork(core, root, model, tunnelLight) {
  const stone = new T.MeshStandardMaterial({ name: 'Ballast', roughness: 0.91, vertexColors: true });
  tunnelLight.apply(stone);
  const rocks = new T.InstancedMesh(chips(), stone, 24);
  rocks.frustumCulled = false;
  rocks.visible = false;
  rocks.receiveShadow = true;
  root.add(rocks);
  const regular = model(core.world('clamp', 0, 0)).children;
  let dual;
  const meshes = regular.map(({ geometry, material }) => {
    const group = new T.InstancedMesh(geometry, material, 192);
    group.instanceMatrix.setUsage(T.DynamicDrawUsage);
    group.visible = false;
    group.frustumCulled = false;
    group.receiveShadow = true;
    group.castShadow = true;
    root.add(group);
    return group;
  });
  let origin, start, route, size;
  return (s, eye, frame, compact) => {
    const close = !!s.shift && Math.abs(eye.z - frame[17]) < (compact ? 7 : 13);
    rocks.visible = close && !compact;
    for (const m of meshes) m.visible = close;
    if (!close) return;
    const count = compact ? 48 : 96;
    const offset = (eye.x - frame[15]) * frame[3] + (eye.y - frame[16]) * frame[4];
    const pitch = s.shift.railPitch ?? 0.64;
    const first = Math.floor((s.position + offset) / (pitch * 4)) * 4 - count / 2;
    const index = Math.floor(s.position / 160);
    if (route === s.shift && start === first && origin === index && size === count) return;
    // Keep the same instanced draws and placement buffers. Swap the
    // reusable clamp geometry only when changing gauge arrangements.
    if (route !== s.shift) {
      const shared = s.shift.profile?.[0]?.[9] === beds.dual;
      if (shared && !dual) dual = model(core.world('clamp', beds.dual, 0)).children;
      const parts = shared ? dual : regular;
      meshes.forEach((mesh, i) => {
        mesh.geometry = parts[i].geometry;
      });
    }
    const frames = core.fasteningFrames(first, count);
    if (!frames) {
      rocks.visible = false;
      for (const m of meshes) m.visible = false;
      return;
    }
    if (rocks.visible) {
      const tracks = frames.length / (16 * count);
      rocks.count = 0;
      for (let i = 32; i < 65; i += 4) {
        if (s.shift.scenery) {
          const profile = s.shift.profile;
          const cell = Math.floor(((first + i) * pitch) / 160);
          const bed = profile[Math.max(0, Math.min(cell, profile.length - 1))][9];
          if (bed !== beds.stone && bed !== beds.timber) continue;
        }
        for (let j = 0; j < tracks; j++) {
          const k = (i * tracks + j) * 16;
          const dst = 16 * rocks.count++;
          rocks.instanceMatrix.array.set(frames.subarray(k, k + 16), dst);
          if (pitch !== 0.64) for (let a = 0; a < 3; a++) rocks.instanceMatrix.array[dst + a] *= pitch / 0.64;
        }
      }
      rocks.instanceMatrix.needsUpdate = true;
    }
    for (const m of meshes) {
      m.count = frames.length / 16;
      m.instanceMatrix.array.set(frames);
      m.instanceMatrix.needsUpdate = true;
    }
    start = first;
    size = count;
    origin = index;
    route = s.shift;
  };
}
