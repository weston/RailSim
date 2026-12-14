import * as T from 'three';
import { reflected } from './reflect.js';

// Metres from Okayama, initial lateral distance, velocity and type. Each
// lane stays in deep water throughout the visible run, in both directions.
export const lanes = [
  [37880, 280, -7.67, 0],
  [38166, -740, 8.52, 1],
  [39551, 112, -8.48, 1],
  [39868, -341, 7.31, 0],
];

export function shipping(core, model, shore) {
  const types = [0, 1].map((i) => model(core.world('vessel', i, 0)));
  const boats = lanes.map(([d, , speed, index]) => {
    const boat = types[index].clone();
    boat.children.forEach((mesh) => mesh.layers.enable(reflected));
    const group = new T.Group();
    group.add(boat, shore.wake(index ? 38 : 53));
    group.rotation.z = Math.sign(speed) * Math.PI * 0.5;
    group.position.x = d - 36000;
    shore.group.add(group);
    return { group, boat };
  });
  return function animate(time, wet) {
    for (let i = 0; i < lanes.length; i++) {
      const [, start, speed] = lanes[i];
      const { group, boat } = boats[i];
      const y = T.MathUtils.euclideanModulo(start + time * speed + 2900, 5800) - 2900;
      group.position.y = y;
      group.visible = Math.abs(y) < 2860;
      const roll = time * 1.08 + i * 16.5;
      boat.position.z = 0.18 * Math.cos(roll * 0.82);
      boat.rotation.x = (wet ? 0.028 : 0.011) * Math.sin(roll);
      boat.rotation.y = 0.005 * Math.sin(roll * 0.89);
    }
  };
}
