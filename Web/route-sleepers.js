import * as T from 'three';

// The shallow rectangular top is all that is visible down a line at
// long range. Match the casting's rail seat height and metre-scale UVs
// so changing detail does not change the concrete or its weathering.
function distantTop() {
  const geometry = new T.PlaneGeometry(0.226, 2.54);
  const { position, uv } = geometry.attributes;
  for (let i = 0; i < 4; i++) uv.setXY(i, position.getY(i), position.getX(i) + 0.113);
  return geometry.translate(0, 0, -0.191);
}

// One concrete casting and one pair of steel plates per scene. The stream
// owns the matrix buffers and releases them with the corresponding cell.
export function sleepers(core, model) {
  let template, top;
  return (group, id) => {
    if (!template) {
      template = model(core.world('sleeper', 0, 0)).children;
      top = distantTop();
    }
    // Copy the borrowed Wasm view before another native call reuses it.
    const frames = core.sleeperFrames(id);
    const road = group.userData.road;
    // From the middle sample allow 80 m of line, the adjacent track
    // and the projecting ends. Avoid unioning a thousand spheres per load.
    const bounds = new T.Sphere(new T.Vector3().fromArray(road, 1 + 10 * 6), 94);
    let plates, cast, full;
    for (const { geometry, material } of template) {
      const ties = new T.InstancedMesh(geometry, material, frames.length / 16);
      ties.instanceMatrix.array.set(frames);
      ties.userData.shared = true;
      ties.boundingSphere = bounds;
      ties.receiveShadow = ties.castShadow = true;
      group.add(ties);
      if (material.name === 'Sleeper') {
        cast = ties;
        full = geometry;
      } else plates = ties;
    }
    // Use the actual camera, including a trackside or flying camera.
    // Always measure to the near end, not to the centre of the cell.
    group.userData.ties = (eye, compact) => {
      const x = eye.x - group.position.x;
      const distance = Math.max(road[1] - x, x - road[1 + 20 * 6]);
      const close = distance < (compact ? 95 : 155);
      plates.visible = close;
      cast.geometry = close ? full : top;
    };
  };
}
