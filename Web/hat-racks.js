import * as T from 'three';

// The display train sits on straight track. Share a draw call per finish
// across all 2+2 or 2+1 saloons, with the actual hinge and row pitch.
export function hatRacks(train, cars, make) {
  const groups = new Map();
  for (const [i, car] of cars.entries()) {
    const { hinge, hingeHeight, start, pitch, span, rows, lid } = car;
    if (!groups.has(lid)) groups.set(lid, { hinges: [], panels: [] });
    const { hinges } = groups.get(lid);
    for (let j = 0; j < rows; j++) {
      const center = start + j * pitch;
      const x = (i === cars.length - 1 ? center - span : -center) - car.offset;
      for (const k of [-1, 1]) hinges.push(new T.Vector3(x, hinge * k * car.width, hingeHeight));
    }
  }
  for (const [lid, { hinges, panels }] of groups) {
    for (const { geometry, material } of make(lid).children) {
      const mesh = new T.InstancedMesh(geometry, material, hinges.length);
      mesh.name = 'Overhead bin';
      mesh.castShadow = mesh.receiveShadow = true;
      if (panels.length) mesh.instanceMatrix = panels[0].instanceMatrix;
      panels.push(mesh);
      train.add(mesh);
    }
  }
  const matrix = new T.Matrix4();
  const scale = new T.Matrix4().makeScale(1, cars[0].width, 1);
  const turn = new T.Matrix4().makeRotationZ(Math.PI);
  return (value) => {
    const angle = -2.248 * value * value * (3 - 2 * value);
    for (const { hinges, panels } of groups.values()) {
      for (const [i, axis] of hinges.entries()) {
        matrix.makeRotationX(angle);
        if (axis.y < 0) matrix.premultiply(turn);
        matrix.premultiply(scale);
        matrix.setPosition(axis);
        panels[0].setMatrixAt(i, matrix);
      }
      panels[0].instanceMatrix.needsUpdate = true;
    }
  };
}
