import * as T from 'three';
import { beds, panel } from './route-profile.js';

// The shallow rectangular top is all that is visible down a line at
// long range. Match the casting's rail seat height and metre-scale UVs
// so changing detail does not change the concrete or its weathering.
function distantTop() {
  const geometry = new T.PlaneGeometry(0.226, 2.54);
  const { position, uv } = geometry.attributes;
  for (let i = 0; i < 4; i++) uv.setXY(i, position.getY(i), position.getX(i) + 0.113);
  return geometry.translate(0, 0, -0.191);
}

// Reuse the original vertex buffer and UVs. At long range keep only the
// level top of the timber or slab, including both openings on a frame.
// A raised cap or a recessed vertical face is then smaller than a pixel.
function distantCasting(geometry) {
  const far = new T.BufferGeometry();
  for (const [key, value] of Object.entries(geometry.attributes)) far.setAttribute(key, value);
  const { position } = geometry.attributes;
  const at = (n) => geometry.index.getX(n);
  const top = (n) => Math.abs(position.getZ(at(n)) + 0.191) < 0.0001;
  const faces = [];
  for (let n = 0; n < geometry.index.count; n += 3)
    if (top(n) && top(n + 1) && top(n + 2)) faces.push(at(n), at(n + 1), at(n + 2));
  return far.setIndex(faces);
}

// Keep a single casting of each type. Stone and direct fixation share
// the concrete sleeper. Each cell owns just the placement buffers.
export function sleepers(core, model) {
  const templates = new Map();
  const distant = new Map([[beds.stone, distantTop()]]);
  return (group, id, bed) => {
    const key = bed === beds.direct ? beds.stone : bed;
    if (!templates.has(key)) templates.set(key, model(core.world('sleeper', key, 0)).children);
    const slabs = panel(bed);
    const road = group.userData.road;
    // From the middle sample allow 80 m of line, the adjacent track
    // and the projecting ends. Avoid unioning a thousand spheres per load.
    const bounds = new T.Sphere(new T.Vector3().fromArray(road, 1 + 10 * 6), 94);
    let plates, cast, full;
    // Copy before the next Wasm call reuses the scratch space. Steel
    // seats and individual sleepers share a placement buffer for the
    // lifetime of this cell. Slab panels have their own five-metre pitch.
    const seats = new T.InstancedBufferAttribute(core.sleeperFrames(id).slice(), 16);
    const supports = slabs ? new T.InstancedBufferAttribute(core.panelFrames(id).slice(), 16) : seats;
    const template = templates.get(key);
    for (const { geometry, material } of template) {
      const support = material.name !== 'Iron';
      const ties = new T.InstancedMesh(geometry, material, 0);
      ties.instanceMatrix = support ? supports : seats;
      ties.count = ties.instanceMatrix.count;
      ties.userData.shared = true;
      ties.boundingSphere = bounds;
      ties.receiveShadow = ties.castShadow = true;
      group.add(ties);
      if (support) {
        cast = ties;
        full = geometry;
        if (!distant.has(key)) distant.set(key, distantCasting(full));
      } else plates = ties;
    }
    // Use the actual camera, including a trackside or flying camera.
    // Always measure to the near end, not to the centre of the cell.
    group.userData.ties = (eye, compact) => {
      const x = eye.x - group.position.x;
      const distance = Math.max(road[1] - x, x - road[1 + 20 * 6]);
      const close = distance < (compact ? 95 : 155);
      plates.visible = close;
      cast.geometry = close ? full : distant.get(key);
    };
  };
}
