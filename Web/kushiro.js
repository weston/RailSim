import * as T from 'three';
import { roomList, roomTour } from './rooms.js';

// Each counter and passage is on the river side. The boxed seating in
// the two observation cars sits on a separate, raised wooden platform.
export function winterTour(cars) {
  const { rooms, stop } = roomList(cars);
  const { PI } = Math;
  const stove = (car) => {
    const p = cars[car].grill;
    const x = p.x - cars[car].offset;
    stop(car, 'Coal stove', -p.x - 0.384, 2.837, -0.146, 2.077, -0.802, {
      grill: { x, y: p.height, z: -p.side },
    });
  };
  stop(1, 'Tancho car', 5.204, 2.514, 0.027, PI - 0.076, -0.117);
  stop(1, 'River counter', 7.784, 2.341, -0.716, 1.691, -0.048);
  stop(1, 'Lookout', 4.846, 2.228, -0.479, 0.429, -0.199);
  stop(2, 'Café', 11.193, 2.39, -0.051, 0.028, -0.142);
  stop(2, 'Counter', 13.781, 2.488, -0.982, -2.178, 0.028);
  stove(2);
  stop(3, 'Blue saloon', 2.178, 2.556, 0, PI - 0.054, -0.157);
  stove(3);
  stop(4, 'Box seats', 8.79, 2.291, -0.083, -0.961, -0.197);
  stove(4);
  stop(5, 'Raised seats', 7.052, 2.48, -0.061, -2.026, -0.284);
  stop(5, 'Lookout', 15.959, 2.064, -0.41, PI - 0.916, -0.303);
  return roomTour('SL Winter Marsh', rooms, {
    firstNumber: 0,
    startCar: 1,
    grill: true,
    stopAt: 'grill',
    pass: 'kushiro',
  });
}

// A flattened, split dried squid. Each tentacle curls independently.
// Wavy edges and surface colours follow the bend as the heat rises.
function surume(trash) {
  const positions = [],
    indices = [],
    tint = [],
    curls = [];
  function point(x, y, z, colour, curve) {
    positions.push(x, y, z);
    tint.push(...colour);
    curls.push(x, y + curve, z);
  }
  function quad(a, b, c, d) {
    indices.push(a, b, c, a, c, d);
  }
  const sides = 32,
    length = 36,
    step = sides + 1;
  for (let i = 0; i <= length; i++) {
    const t = i / length;
    const x = -0.188 + 0.269 * t;
    const width = 0.021 + 0.056 * Math.sin(Math.PI * Math.pow(t, 0.732)) + 0.012 * t;
    const fin = 0.026 * Math.exp(-Math.pow((t - 0.248) * 7.32, 2));
    for (let j = 0; j <= sides; j++) {
      const u = (j / sides) * 2 - 1,
        edge = Math.abs(u);
      const z = (width + fin) * u;
      const rim = T.MathUtils.smoothstep(edge, 0.76, 1);
      const toast =
        0.114 * Math.sin(i * 2.13 + 0.415 * Math.cos(j * 0.389)) + 0.055 * Math.sin(j * 3.7 + i * 0.971);
      const shell = 0.062 * Math.sin(u * 4.41 + 0.8) * t;
      const striation = 1 + toast + shell - 0.229 * rim;
      point(
        x + 0.005 * Math.cos(u * 3.4 + t * 3.63),
        0.005 + 0.002 * Math.sin(t * 26 + u * 0.5) + 0.0027 * edge,
        z,
        [1 * striation, (0.776 - 0.34 * rim) * striation, (0.522 - 0.314 * rim) * striation],
        0.013 * edge * edge + 0.024 * Math.exp(-t * 17) + 0.004 * (1 + Math.sin(t * 15.7 + u * 0.61)),
      );
      const a = i * step + j;
      if (i && j) quad(a - step - 1, a - 1, a, a - step);
    }
  }
  for (let j = 0; j < 10; j++) {
    const sign = j % 2 ? 1 : -1;
    const spread = (Math.floor(j / 2) + 0.47) / 5;
    const begin = positions.length / 3;
    const len = 0.102 + 0.026 * Math.cos(j * 5.1) - 0.011 * spread;
    for (let i = 0; i <= 16; i++) {
      const t = i / 16;
      const x = 0.064 + t * len;
      const z = sign * (0.028 + 0.063 * t) * spread + 0.004 * Math.sin(j * 7.2 + t * 6.23);
      for (let k = 0; k <= 6; k++) {
        const angle = (k * Math.PI) / 3;
        const r = 0.0057 * (1 - 0.841 * t);
        const sucker = k === 1 && i % 2;
        point(
          x,
          0.006 + r * Math.sin(angle),
          z + r * Math.cos(angle),
          sucker ? [1, 0.77, 0.565] : [0.804, 0.368 + t * 0.091, 0.177 + t * 0.086],
          (0.029 + 0.016 * Math.sin(j * 0.95)) * t * t +
            0.017 * (1 + 0.52 * Math.cos(j)) * Math.sin(4 * t) ** 2,
        );
        const a = begin + i * 7 + k;
        if (i && k) quad(a - 8, a - 1, a, a - 7);
      }
    }
  }
  const part = new T.BufferGeometry();
  part.setAttribute('position', new T.Float32BufferAttribute(positions, 3));
  part.setAttribute('color', new T.Float32BufferAttribute(tint, 3));
  part.morphAttributes.position = [new T.Float32BufferAttribute(curls, 3)];
  part.setIndex(indices);
  part.computeVertexNormals();
  const material = new T.MeshStandardMaterial({
    vertexColors: true,
    side: T.DoubleSide,
    metalness: 0,
    roughness: 0.625,
  });
  const mesh = new T.Mesh(part, material);
  mesh.castShadow = mesh.receiveShadow = true;
  mesh.name = 'Dried squid';
  trash.add(part);
  trash.add(material);
  return mesh;
}

export function grillService(scene, trash) {
  const { smootherstep: s } = T.MathUtils;
  const hearth = new T.Group();
  hearth.name = 'Daruma stove';
  const fire = new T.PointLight(0xff8639, 0, 0.81, 2);
  fire.position.set(0, 0.059, 0);
  hearth.add(fire);
  scene.add(hearth);
  let snack,
    last = -1;
  const sphere = new T.Sphere(new T.Vector3(), 0.322);
  const brown = new T.Color(0xb3542d);
  return {
    serve(grill, t) {
      const change = hearth.visible !== !!grill || (grill && last !== t);
      hearth.visible = !!grill;
      if (!grill) return change;
      hearth.position.copy(grill);
      sphere.center.copy(grill);
      sphere.center.y -= 0.071;
      if (!snack) {
        snack = surume(trash);
        hearth.add(snack);
      }
      snack.visible = t > 0;
      last = t;
      const drop = s(t, 0, 0.268),
        turn = s(t, 1, 1.458),
        heat = s(t, 0.281, 1),
        second = s(t, 1.331, 2);
      const toss = Math.sin(Math.PI * turn);
      const curl = heat * (1 - turn) + second;
      snack.position.set(
        0.277 * (1 - drop),
        0.002 + 0.397 * (1 - drop) + 0.178 * toss + 0.017 * turn,
        0.483 * (1 - drop),
      );
      snack.rotation.set(Math.PI * turn, -0.48 + 0.338 * turn, 0.123 * (1 - drop), 'YXZ');
      snack.scale.set(1 - 0.053 * heat, 1, 1 - 0.044 * second);
      snack.morphTargetInfluences[0] = curl * (1 - turn) - second;
      snack.material.color.set(0xfff2d6).lerp(brown, 0.38 * heat + 0.49 * second);
      fire.intensity = 0.046 + 0.009 * Math.sin(29 * t) ** 2;
      return change;
    },
    hit(ray) {
      return hearth.visible && ray.intersectsSphere(sphere);
    },
  };
}
