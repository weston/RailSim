// Work from the actual beams and cars. A daytime screenshot cannot
// tell us whether the wheels ride the beam or the skirts cut through it.
import assert from 'node:assert/strict';
import * as T from 'three';
import { beamTrain } from './wayside-kokura.js';
import { hanging } from './wayside-monorail.js';

function sample(kit, reverse, build, section, seed) {
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 1 + 6 * i);
  const plot = kit.plot(
    group,
    reverse ? 2 : 7,
    { tracks: 2, km: 1.6, seed, reverse, scenery: { sections: Array(10).fill(section) } },
    true,
  );
  build(plot, 80);
  plot.finish();
  return { group, plot };
}

function checkHanging(group, plot) {
  const cars = group.children.filter((n) => n.isGroup);
  assert.equal(cars.length, 2);
  const box = new T.Box3(new T.Vector3(-0.5, -0.5, -0.5), new T.Vector3(0.5, 0.5, 0.5));
  const m = new T.Matrix4();
  const shapes = (mesh) =>
    Array.from({ length: mesh.count }, (_, i) => {
      mesh.getMatrixAt(i, m);
      return box.clone().applyMatrix4(m);
    });
  const steel = group.children.find((o) => o.name === 'box');
  const girders = [];
  for (let i = 0; i < steel.count; i++) {
    steel.getMatrixAt(i, m);
    const size = new T.Vector3().setFromMatrixScale(m);
    if (size.x > 37 && size.y > 1 && size.y < 2 && size.z > 2.3) girders.push(m.clone().invert());
  }
  assert.equal(girders.length, 10);
  for (const car of cars) {
    const parts = shapes(car.getObjectByName('box'));
    // A cross-section through each window should reach the far side
    // without another wall behind the glass. Check the sliding doors too.
    const belt = parts
      .filter((b) => b.min.z < 12.13 && b.max.z > 12.13 && b.max.y > 1.44)
      .sort((a, b) => a.min.x - b.min.x);
    assert.ok(belt.length > 20);
    let gaps = 0;
    for (let i = 1; i < belt.length; i++) {
      const space = belt[i].min.x - belt[i - 1].max.x;
      assert.ok(space > -0.001, 'overlapping panels on the Chiba monorail');
      if (space > 0.001) gaps++;
    }
    assert.equal(gaps, 1, 'only the coupling should interrupt the window band');
    assert.ok(
      parts.every((b) => b.min.z + car.position.z >= 9),
      'floor below wire clearance',
    );
    const bogies = parts.filter((b) => b.max.z > 14.4);
    assert.equal(bogies.length, 4);
    const point = new T.Vector3();
    for (let d = -1000; d <= 1000; d += 10) {
      group.userData.motion.forEach((move) => move(0, plot.travel(80) + d));
      car.updateMatrixWorld(true);
      for (const b of bogies) {
        b.getCenter(point);
        point.z = b.max.z;
        point.applyMatrix4(car.matrixWorld);
        assert.ok(
          girders.some((inv) => box.containsPoint(point.clone().applyMatrix4(inv))),
          'car missed overhead beam',
        );
      }
    }
  }
}

function checkKokura(group, plot) {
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
}

export function checkMonorail(kit, reverse) {
  for (const [build, section, seed, check] of [
    [beamTrain, 'kokura', 49, checkKokura],
    [hanging, 'monorail', 3, checkHanging],
  ]) {
    const { group, plot } = sample(kit, reverse, build, section, seed);
    check(group, plot);
    group.traverse((mesh) => {
      if (mesh.isInstancedMesh) mesh.dispose();
    });
  }
}
