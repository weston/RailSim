import * as T from 'three';
import { roomList, roomTour } from './rooms.js';

export function swallowTour(cars) {
  const { rooms, stop } = roomList(cars),
    pi = Math.PI;
  stop(1, 'Luggage room', 2.592, 2.569, 0, pi - 0.068, -0.19);
  stop(1, 'Guard’s desk', 1.496, 2.573, 0.177, -0.811, -0.486);
  stop(1, 'Third class', 17.946, 2.474, 0, 0.036, -0.121);
  stop(2, 'Blue seats', 17.92, 2.475, 0.031, -0.014, -0.142);
  stop(3, 'Window seat', 10.152, 2.388, -0.879, pi / 2, -0.024);
  stop(4, 'Third class', 9.113, 2.745, 0, pi + 0.032, -0.236);
  stop(5, 'Blue seats', 6.948, 2.497, 0.756, 0.706, -0.13);
  stop(6, 'Third class', 17.921, 2.863, 0, 0, -0.272);
  stop(7, 'Second class', 17.95, 2.518, 0, 0.024, -0.142);
  stop(8, 'Reclining seat', 10.695, 2.397, -0.913, -0.353, -0.185);
  // Leave the central window table free in the car mesh for the service.
  stop(9, 'Lunch', 6.809, 2.399, -0.833, 0.158, -0.707, { lunch: true });
  stop(9, 'Dining car', 10.58, 2.517, 0.191, 0.047, -0.177);
  stop(9, 'Kitchen', 18.21, 2.541, 0.778, 0.606, -0.23);
  stop(10, 'Green seats', 3.712, 2.451, 0, pi - 0.073, -0.146);
  stop(11, 'Second class', 8.409, 2.746, 0, -0.228, -0.324);
  stop(12, 'Window seat', 13.151, 2.368, 0.826, -1.494, -0.046);
  stop(13, 'First class', 3.463, 2.56, 0, pi - 0.027, -0.195);
  stop(13, 'Private booth', 11.056, 2.273, -0.916, 0.023, -0.481);
  stop(13, 'Lounge', 12.814, 2.401, -0.102, pi + 0.183, -0.17);
  stop(13, 'Observation', 14.501, 2.459, 0.003, pi - 0.032, -0.139, { deck: true });
  return roomTour('Tsubame', rooms, {
    firstNumber: 0,
    startCar: 1,
    pass: 'biwa',
    stopAt: 'deck',
    balcony: true,
    service: ['Omelet', 'Sandwiches', 'Beef stew'],
    dish: 0,
  });
}

// Tableware stays local to this stop. Build only the ordered dish and
// pack all the small, differently coloured ingredients into a single draw.
function kitchen(trash) {
  const unit = new T.SphereGeometry(1, 26, 15);
  const cube = new T.BoxGeometry();
  const cache = new Map();
  const colour = new T.Color();
  const form = new T.Object3D();
  const v = new T.Vector3();
  const n = new T.Vector3();
  const normals = new T.Matrix3();
  const material = new T.MeshStandardMaterial({ vertexColors: true, roughness: 0.432, side: T.DoubleSide });
  trash.add(unit);
  trash.add(cube);
  trash.add(material);

  function order(number) {
    if (cache.has(number)) return cache.get(number);
    const xyz = [],
      rgb = [],
      facing = [];
    function include(geometry, color, x, y, z, a = 1, b = 1, c = 1, angle = 0, tilt = 0) {
      form.position.set(x, y, z);
      form.rotation.set(0, angle, tilt);
      form.scale.set(a, b, c);
      form.updateMatrix();
      normals.getNormalMatrix(form.matrix);
      colour.setHex(color);
      const { position, normal } = geometry.attributes;
      for (let i = 0; i < (geometry.index?.count ?? position.count); i++) {
        const j = geometry.index ? geometry.index.getX(i) : i;
        v.fromBufferAttribute(position, j).applyMatrix4(form.matrix);
        n.fromBufferAttribute(normal, j).applyNormalMatrix(normals);
        xyz.push(v.x, v.y, v.z);
        facing.push(n.x, n.y, n.z);
        rgb.push(colour.r, colour.g, colour.b);
      }
      if (geometry !== unit && geometry !== cube) geometry.dispose();
    }
    const drop = (...p) => include(unit, ...p);
    function sprig(x, y, z) {
      for (let i = 0; i < 5; i++) {
        const angle = i * 1.2566;
        const r = 0.0089;
        drop(
          i % 2 ? 0x598323 : 0x76a429,
          x + Math.cos(angle) * r,
          y + i * 0.0008,
          z - Math.sin(angle) * r,
          0.014,
          0.003,
          0.0061,
          angle,
          0.228,
        );
      }
    }
    if (number === 2) {
      // A shallow bowl with a rolled rim. The roux comes up to the
      // shoulders of the vegetables and the cubes of braised beef.
      include(
        lathe([
          [0.001, 0.012],
          [0.051, 0.012],
          [0.078, 0.027],
          [0.097, 0.058],
          [0.101, 0.068],
          [0.099, 0.071],
          [0.094, 0.071],
          [0.091, 0.062],
          [0.077, 0.036],
          [0, 0.021],
        ]),
        0xefe3cb,
        0,
        0,
        0,
      );
      include(
        lathe([
          [0.101, 0.065],
          [0.101, 0.067],
        ]),
        0x295367,
        0,
        0,
        0,
      );
      drop(0x7b2c16, 0, 0.053, 0, 0.089, 0.009, 0.089);
      for (let i = 0; i < 13; i++) {
        const a = i * 2.39996,
          r = 0.021 * Math.sqrt(i);
        const x = Math.cos(a) * r,
          z = Math.sin(a) * r;
        if (i % 3 === 1) drop(0xe76616, x, 0.063, z, 0.014, 0.009, 0.009, a, 0.56);
        else if (i % 3 === 2) drop(0xfac968, x, 0.064, z, 0.015, 0.011, 0.013, a, 0.32);
        else include(cube, 0x953d17, x, 0.058, z, 0.026, 0.024, 0.026, a, 0.25);
      }
      for (let i = 0; i < 8; i++)
        drop(
          0x97a32e,
          0.066 * Math.sin(i * 1.899),
          0.063,
          0.073 * Math.cos(i * 1.899),
          0.0048,
          0.0048,
          0.0048,
        );
      sprig(0.019, 0.077, 0.002);
    } else {
      for (let i = 0; i < 8; i++) {
        const a = i * 0.615 - 1.641;
        drop(
          i % 2 ? 0x8daa32 : 0xbcce51,
          0.065 + 0.013 * Math.cos(a * 2.214),
          0.022 + i * 0.001,
          0.038 * Math.sin(a),
          0.028,
          0.008,
          0.016,
          a,
          0.294,
        );
      }
      for (const z of [-0.017, 0.018]) {
        drop(0xe42e19, 0.065, 0.044, z, 0.019, 0.017, 0.018);
        drop(0xa5200a, 0.065, 0.06, z, 0.003, 0.0013, 0.003);
      }
      if (number === 1) {
        const bread = (t) => {
          const shape = new T.Shape();
          shape.moveTo(-0.042, 0);
          shape.lineTo(0.042, 0);
          shape.lineTo(0, 0.065);
          shape.closePath();
          return new T.ExtrudeGeometry(shape, {
            depth: t,
            bevelEnabled: true,
            bevelSegments: 2,
            bevelSize: 0.0014,
            bevelThickness: 0.0007,
          });
        };
        for (let i = -1; i < 2; i++) {
          let z = 0.048 * i - 0.021;
          for (const [color, t] of [
            [0xffe8b8, 0.011],
            [0xc45741, 0.003],
            [0xe6a888, 0.003],
            [0xffcf68, 0.005],
            [0x719331, 0.004],
            [0xf6edce, 0.011],
          ]) {
            include(bread(t), color, -0.016, 0.014, z, 1, 1, 1, -0.159 * i);
            z += t + 0.0007;
          }
        }
        sprig(-0.077, 0.023, 0.008);
      } else {
        // Draw a line of sauce over the crown, following the curve
        // instead of crossing straight through the egg at its ends.
        drop(0xe68221, -0.022, 0.033, 0, 0.044, 0.026, 0.091);
        drop(0xffbf22, -0.021, 0.033, 0, 0.042, 0.032, 0.09);
        const path = [];
        for (let i = 0; i <= 48; i++) {
          const z = 0.142 * (i / 48 - 0.5);
          const x = 0.0156 * Math.sin(0.664 * i);
          const y = 0.033 + 0.032 * Math.sqrt(1 - (x / 0.042) ** 2 - (z / 0.09) ** 2);
          path.push(new T.Vector3(x - 0.021, y + 0.001, z));
        }
        include(new T.TubeGeometry(new T.CatmullRomCurve3(path), 56, 0.0038, 9, false), 0xc5210c, 0, 0, 0);
        sprig(0.001, 0.061, 0.038);
      }
    }
    const mesh = new T.BufferGeometry();
    for (const [key, array] of [
      ['position', xyz],
      ['normal', facing],
      ['color', rgb],
    ])
      mesh.setAttribute(key, new T.Float32BufferAttribute(array, 3));
    trash.add(mesh);
    const dish = new T.Mesh(mesh, material);
    dish.name = ['Tsubame omelet', 'Tsubame sandwiches', 'Tsubame beef stew'][number];
    dish.castShadow = dish.receiveShadow = true;
    cache.set(number, dish);
    return dish;
  }
  return order;
}

function lathe(profile) {
  return new T.LatheGeometry(
    profile.map(([x, y]) => new T.Vector2(x, y)),
    56,
  );
}

function makeService(center, scene, trash) {
  const cover = new T.Group(),
    place = new T.Group();
  place.name = 'Tsubame lunch';
  cover.name = 'Silver cloche';
  place.position.copy(center);
  place.add(cover);
  scene.add(place);
  const order = kitchen(trash);
  function add(target, geometry, color, metalness, roughness) {
    const material = new T.MeshStandardMaterial({ color, metalness, roughness, side: T.DoubleSide });
    const part = new T.Mesh(geometry, material);
    part.castShadow = part.receiveShadow = true;
    target.add(part);
    trash.add(geometry);
    trash.add(material);
    return part;
  }
  // The plate stands on a raised foot just inside the gold line.
  add(
    place,
    lathe([
      [0, 0.003],
      [0.061, 0.003],
      [0.061, 0],
      [0.066, 0],
      [0.066, 0.004],
      [0.108, 0.006],
      [0.124, 0.012],
      [0.137, 0.016],
      [0.137, 0.019],
      [0.134, 0.021],
      [0.13, 0.021],
      [0.116, 0.019],
      [0.102, 0.012],
      [0, 0.012],
    ]),
    0xfff4df,
    0.093,
    0.232,
  );
  add(
    place,
    lathe([
      [0.125, 0.0207],
      [0.128, 0.021],
    ]),
    0x0e6d7a,
    0.33,
    0.169,
  );
  add(
    place,
    lathe([
      [0.132, 0.0211],
      [0.134, 0.0211],
    ]),
    0xcd9025,
    0.59,
    0.191,
  );
  add(
    cover,
    lathe([
      [0.12, 0.02],
      [0.124, 0.021],
      [0.124, 0.024],
      [0.118, 0.027],
      [0.117, 0.049],
      [0.113, 0.063],
      [0.106, 0.078],
      [0.094, 0.091],
      [0.075, 0.103],
      [0.056, 0.109],
      [0.024, 0.115],
      [0, 0.115],
    ]),
    0xe0e4e2,
    0.837,
    0.201,
  );
  add(
    cover,
    lathe([
      [0.1184, 0.034],
      [0.1184, 0.038],
    ]),
    0xe6ae58,
    0.714,
    0.177,
  );
  add(
    cover,
    lathe([
      [0.026, 0.114],
      [0.023, 0.119],
      [0.01, 0.12],
      [0.008, 0.126],
      [0.013, 0.131],
      [0.017, 0.134],
      [0.016, 0.14],
      [0.012, 0.144],
      [0, 0.145],
    ]),
    0xecc076,
    0.737,
    0.241,
  );
  return { place, cover, order };
}

export function diningService(cars, scene, trash) {
  const center = new T.Vector3(-cars[9].offset - 6.316, 1.931, -0.926);
  const target = new T.Sphere(center.clone().add(new T.Vector3(0, 0.056, 0)), 0.193);
  const smooth = T.MathUtils.smootherstep;
  let props, current, previous;
  return {
    serve(active, t, index) {
      if (!props && !active) return false;
      props ??= makeService(center, scene, trash);
      const { place, cover, order } = props;
      const changed = place.visible !== !!active || previous !== t;
      place.visible = !!active;
      if (!active) return changed;
      const selected = order(index);
      if (!changed && current === selected) return false;
      if (current !== selected) {
        if (current) place.remove(current);
        current = selected;
        place.add(current);
      }
      previous = t;
      // Lift clear of the handle and silverware before carrying to the aisle.
      const rise = smooth(t, 0, 0.656),
        across = smooth(t, 0.331, 0.984);
      cover.position.set(0.013 * rise, 0.238 * rise, 0.719 * across);
      cover.rotation.x = 0.413 * across;
      cover.visible = t < 0.962;
      current.visible = t > 0.039;
      return true;
    },
    hit(ray) {
      return props?.place.visible && ray.intersectsSphere(target);
    },
  };
}

const chimes = new WeakMap();
export function chinaSound(ctx) {
  if (chimes.has(ctx)) return chimes.get(ctx);
  const rate = ctx.sampleRate;
  const result = ctx.createBuffer(1, Math.ceil(rate * 0.86), rate);
  const samples = result.getChannelData(0);
  for (const [start, hz, decay, volume] of [
    [0.109, 1374, 19, 0.161],
    [0.111, 3172, 16, 0.053],
    [0.185, 1678, 9, 0.096],
    [0.19, 2563, 12, 0.053],
  ]) {
    for (let i = Math.floor(rate * start); i < samples.length; i++) {
      const t = i / rate - start;
      samples[i] += volume * Math.sin(2 * Math.PI * hz * t) * Math.min(1, 2700 * t) * Math.exp(-decay * t);
    }
  }
  chimes.set(ctx, result);
  return result;
}
