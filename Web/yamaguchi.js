import * as T from 'three';
import { coachBatches } from './coach.js';
import { roomList, roomTour } from './rooms.js';

// In the Tsuwano direction the ordinary observation coach runs beside
// the tender. Read the painted carriage numbers in descending order.
export function yamaguchiTour(cars) {
  const { rooms, stop: place } = roomList(cars);
  const { PI } = Math;
  const first = cars.length - 5;
  const turned = cars[first].coach35 === 1;
  function stop(car, title, d, h, side, yaw, tilt, details) {
    if (!turned) place(car, title, d, h, side, yaw, tilt, details);
    else place(first + 4 - (car - first), title, 20.8 - d, h, -side, yaw - PI, tilt, details);
  }
  stop(first, 'Wood saloon', 3.656, 2.427, 0, PI - 0.069, -0.147);
  stop(first, 'Window table', 6.269, 2.314, 0.149, PI - 0.988, -0.263);
  stop(first + 1, 'Blue saloon', 17.451, 2.441, 0.029, 0.052, -0.146);
  stop(first + 2, 'Museum', 14.644, 2.267, -0.047, 2.226, -0.136, { miniature: true });
  stop(first + 2, 'Steam controls', 12.403, 2.524, 0.333, 1.247, -0.178);
  stop(first + 2, 'Souvenirs', 17.484, 2.448, 0.137, PI - 0.965, -0.19);
  stop(first + 3, 'Table for four', 9.649, 2.358, 0.253, 1.657, -0.329);
  stop(first + 4, 'Green Car', 5.77, 2.5, -0.294, Math.PI - 0.009, -0.126);
  stop(first + 4, 'Box seats', 4.84, 2.422, -0.392, -1.29, -0.206);
  stop(first + 4, 'Observation', 15.517, 2.502, 0.035, PI - 0.031, -0.126, { deck: !turned });
  if (turned) {
    place(first + 4, 'Wood deck', 15.517, 2.516, 0.012, PI - 0.026, -0.133, { deck: true });
    rooms.sort((a, b) => a.car - b.car);
  }
  for (const r of rooms) r.number = cars[r.car].coach35;
  return roomTour('SL Yamaguchi', rooms, {
    balcony: true,
    turned,
    miniature: true,
    startCar: first,
    stopAt: 'deck',
    pass: 'hills',
  });
}

export function stepOutside(motion) {
  const { smootherstep } = T.MathUtils;
  const step = smootherstep(motion, 0.048, 1);
  const lean = smootherstep(step, 0.839, 1);
  return {
    distance: 4.503 * step,
    side: 0.281 * lean,
    rise: 0.175 * step,
    tilt: 0.113 * step,
    yaw: -0.641 * lean,
    slide: 0.849 * smootherstep(motion, 0, 0.312),
  };
}

// The case in the exhibition coach holds the actual engine in 1:14.7.
// Reuse the outer shell buffers, plus the same driver, valve and rod
// matrices. The small rig has its own bind space relative to the shelf.
export function workbench(cars, coaches, nodes, jacket, build, trash) {
  const car = cars.findIndex((c) => c.coach35 === 3);
  const stand = coaches[car].body;
  const parent = new T.Group();
  parent.name = 'Museum locomotive';
  parent.position.set(-15.479 + cars[0].span / 29.4, 0.924, 1.99);
  parent.scale.setScalar(1 / 14.7);
  const turned = cars.at(-1).coach35 === 5;
  if (turned) {
    parent.position.x = -20.8 - parent.position.x;
    parent.position.y *= -1;
    parent.rotation.z = Math.PI;
  }
  stand.add(parent);
  const lead = coaches[0].body;
  const caseBox = new T.Box3(new T.Vector3(-16.437, 0.64, 1.879), new T.Vector3(-14.514, 1.186, 2.392));
  const local = new T.Ray(),
    inverse = new T.Matrix4();
  let rig, parts;
  function mount() {
    rig = coachBatches(parent, build, false);
    trash.add(rig);
    const model = new T.Group();
    parent.add(model);
    for (const piece of lead.children)
      if (
        piece.isMesh &&
        !piece.isSkinnedMesh &&
        (!piece.material.transparent || piece.material.name === 'Glass')
      )
        model.add(piece.clone());
    const cover = jacket.clone();
    cover.visible = true;
    model.add(cover);
    parts = rig.parts(cars[0], 0, model);
    for (const piece of parts) {
      piece.matrixAutoUpdate = false;
      model.add(piece);
    }
    rig.finish();
  }
  return {
    update(active) {
      const change = parent.visible !== active;
      parent.visible = active;
      if (active) {
        if (!rig) mount();
        for (const [i, part] of parts.entries()) {
          part.matrix.copy(nodes[i + 1].matrix);
          part.matrixWorldNeedsUpdate = true;
        }
        rig.update();
      }
      return change;
    },
    hit(ray) {
      if (!parent.visible) return false;
      local.copy(ray).applyMatrix4(inverse.copy(stand.matrixWorld).invert());
      if (turned) {
        local.origin.x = -20.8 - local.origin.x;
        local.origin.y *= -1;
        local.direction.x *= -1;
        local.direction.y *= -1;
      }
      return local.intersectsBox(caseBox);
    },
  };
}
