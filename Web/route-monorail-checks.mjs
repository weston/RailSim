// Work from the actual beams and cars. A daytime screenshot cannot
// tell us whether the wheels ride the beam or the skirts cut through it.
import assert from 'node:assert/strict';
import * as T from 'three';
import { beamTrain } from './wayside-kokura.js';

export function checkMonorail(kit, reverse) {
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 1 + 6 * i);
  const plot = kit.plot(
    group,
    reverse ? 2 : 7,
    { tracks: 2, km: 1.6, seed: 49, reverse, scenery: { sections: Array(10).fill('kokura') } },
    true,
  );
  beamTrain(plot, 80);
  plot.finish();
  const matrix = new T.Matrix4(),
    size = new T.Vector3();
  const tracks = [];
  for (const mesh of group.children) {
    if (mesh.name !== 'box') continue;
    for (let i = 0; i < mesh.count; i++) {
      mesh.getMatrixAt(i, matrix);
      size.setFromMatrixScale(matrix);
      if (size.x < 200 || size.z > 0.18) continue;
      const a = new T.Vector3(-0.5, 0, 0.5).applyMatrix4(matrix);
      const b = new T.Vector3(0.5, 0, 0.5).applyMatrix4(matrix);
      tracks.push({ top: new T.Line3(a, b), half: size.y * 0.5 });
    }
  }
  assert.equal(tracks.length, 2);
  const car = group.children.find((m) => m.isGroup);
  const wheels = car.getObjectByName('drum');
  assert.equal(wheels.count, 8);
  const point = new T.Vector3(),
    foot = new T.Vector3();
  const nearest = (beam) => beam.top.closestPointToPoint(point, true, foot).distanceTo(point);
  const boxes = car.getObjectByName('box');
  let beam;
  for (let metres = -960; metres <= 320; metres += 8) {
    group.userData.motion[0](0, plot.travel(80) + metres);
    car.updateMatrixWorld(true);
    for (let i = 0; i < wheels.count; i++) {
      wheels.getMatrixAt(i, matrix);
      matrix.premultiply(car.matrixWorld);
      size.setFromMatrixScale(matrix);
      point.setFromMatrixPosition(matrix);
      point.z -= size.y;
      beam ??= tracks.find((t) => nearest(t) < 0.0001);
      assert.ok(beam && nearest(beam) < 0.0001, 'wheel off the Kokura beam');
      assert.ok(size.z / 2 <= beam.half);
    }
    let skirts = 0;
    for (let i = 0; i < boxes.count; i++) {
      boxes.getMatrixAt(i, matrix);
      matrix.premultiply(car.matrixWorld);
      size.setFromMatrixScale(matrix);
      point.setFromMatrixPosition(matrix);
      if (point.z - size.z / 2 >= beam.top.start.z - 0.0001) continue;
      point.z = beam.top.start.z;
      assert.ok(nearest(beam) > beam.half + size.y / 2, 'monorail skirt strikes beam');
      skirts++;
    }
    assert.equal(skirts, 8);
  }
  group.traverse((mesh) => {
    if (mesh.isInstancedMesh) mesh.dispose();
  });
}
