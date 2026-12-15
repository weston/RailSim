import * as T from 'three';
import { Sculpt } from './sculpt.js';

// Rows on SV01 are measured from the outside of the cab. The other
// four cars keep their orientation from the Kashikojima end.
export function islandTour(cars) {
  const rooms = [];
  function stop(car, title, d, eye, side, yaw, tilt, opposite, meal = null) {
    const x = -cars[car].offset - d;
    const lamp = { x: x + 0.84 * Math.cos(yaw), side: side - 0.72 * Math.sin(yaw), eye: eye + 0.47 };
    const across = { x: x + opposite[0], side: opposite[1], eye: opposite[2] ?? eye };
    rooms.push({ car, title, x, eye, side, yaw, tilt, lamp, across, meal });
  }
  stop(0, 'Observation', 4.321, 3.212, 0.063, 0.032, -0.125, [0.171, -0.211]);
  stop(0, 'High deck', 3.993, 3.281, -0.33, Math.PI + 0.049, -0.195, [-0.922, -0.329]);
  stop(1, 'Premium', 6.063, 2.731, -0.32, Math.PI + 0.112, -0.193, [-0.841, -0.33]);
  stop(2, 'Upper café', 5.315, 3.421, 0.025, -2.623, -0.177, [-1.384, 0.013], {
    x: -cars[2].offset - 6.223,
    side: 1.035,
    z: 2.946,
  });
  stop(2, 'Lower café', 9.219, 1.564, 0.231, -2.689, -0.212, [-1.368, 0.283], {
    x: -cars[2].offset - 10.495,
    side: 1.073,
    z: 1.085,
  });
  stop(3, 'Western suite', 3.143, 2.453, -0.347, -2.595, -0.303, [-1.819, -0.057]);
  stop(3, 'Japanese suite', 6.347, 2.548, -0.523, -2.522, -0.401, [-2.469, -0.461]);
  stop(3, 'Salon', 12.399, 2.536, -0.694, -1.632, -0.214, [-0.146, 0.035]);
  stop(4, 'Premium', 13.981, 2.609, -0.328, 0.138, -0.104, [0.961, -0.362]);
  stop(5, 'Observation', cars[5].span - 4.321, 3.212, -0.063, Math.PI + 0.032, -0.125, [-0.171, 0.211]);
  return {
    title: 'Inside',
    icon: 'coach',
    label: 'Explore Shimakaze',
    rooms,
    count: rooms.length,
    cafe: true,
    path(car) {
      const i = rooms.findIndex((r) => r.car === car),
        room = rooms[i];
      return { ...room, start: room.x, initial: Math.round((1000 * i) / (rooms.length - 1)) };
    },
  };
}

// One indexed draw for the dessert service. Cold plates sit on a dark
// lacquer tray. The hot teacup has its own saucer and a real open handle.
function dessert() {
  const s = new Sculpt();
  const porcelain = 0xfff8e9,
    chocolate = 0x573125,
    gold = 0xd6a751,
    cream = 0xffeed5;
  const spin = (x, y, profile, c, n = 32) =>
    s.loft(
      profile.map(([z, r, light]) => [z, x, y, r, r, light]),
      n,
      c,
    );
  s.box([0, 0, 0.011], [0.431, 0.269, 0.018], chocolate, 0.008);
  s.box([0, 0, 0.022], [0.427, 0.266, 0.008], gold, 0.003);
  s.box([0, 0, 0.027], [0.422, 0.26, 0.009], 0x43302c, 0.004);
  s.box([-0.012, 0, 0.033], [0.393, 0.24, 0.004], 0xe8d4ac, 0.001);
  const plate = [
    [0.035, 0],
    [0.035, 0.063],
    [0.04, 0.086],
    [0.045, 0.099],
    [0.048, 0.1],
    [0.048, 0.087],
    [0.04, 0.071],
    [0.04, 0],
  ];
  const x = 0.081,
    y = 0.004;
  spin(x, y, plate, porcelain, 48);
  spin(
    x,
    y,
    [
      [0.047, 0.094],
      [0.049, 0.095],
      [0.049, 0.098],
      [0.047, 0.097],
    ],
    gold,
    48,
  );
  for (let j = 0; j < 2; j++) {
    const z = 0.041 + 0.038 * j;
    spin(
      x,
      y,
      [
        [z, 0.057],
        [z + 0.007, 0.061],
        [z + 0.027, 0.061],
        [z + 0.028, 0.057],
      ],
      0xefbb6c,
    );
    spin(
      x,
      y,
      [
        [z + 0.026, 0.055],
        [z + 0.028, 0.063],
        [z + 0.037, 0.063],
        [z + 0.039, 0],
      ],
      cream,
    );
    if (!j)
      for (let i = 0; i < 12; i++) {
        const a = (Math.PI * i) / 6;
        s.shell(
          [x + 0.056 * Math.cos(a), y + 0.056 * Math.sin(a), z + 0.032],
          [0.008, 0.009, 0.006],
          0xad2931,
        );
      }
  }
  for (let j = 0; j < 10; j++) {
    const a = (Math.PI * j) / 5;
    s.shell([x + 0.046 * Math.cos(a), y + 0.046 * Math.sin(a), 0.125], [0.016, 0.015, 0.011], porcelain);
  }
  for (let i = 0; i < 3; i++) {
    const a = (2 * Math.PI * i) / 3,
      u = x + 0.021 * Math.cos(a),
      v = y + 0.021 * Math.sin(a);
    spin(
      u,
      v,
      [
        [0.117, 0],
        [0.119, 0.014],
        [0.133, 0.017],
        [0.148, 0.01],
        [0.157, 0.004],
        [0.158, 0.001],
      ],
      0xd71c28,
      14,
    );
    for (let k = 0; k < 6; k++) {
      const q = (k * Math.PI) / 3;
      s.shell(
        [u + 0.0163 * Math.cos(q), v + 0.0163 * Math.sin(q), 0.135],
        [0.001, 0.001, 0.0017],
        0xf6b34a,
        6,
      );
    }
  }
  spin(
    -0.106,
    -0.012,
    plate.map(([z, r]) => [z, 0.821 * r]),
    porcelain,
  );
  spin(
    -0.106,
    -0.012,
    [
      [0.04, 0.026],
      [0.049, 0.039],
      [0.065, 0.046],
      [0.124, 0.052],
      [0.126, 0.05],
      [0.121, 0.049],
      [0.101, 0.046],
    ],
    porcelain,
  );
  spin(
    -0.106,
    -0.012,
    [
      [0.119, 0.052],
      [0.121, 0.0523],
      [0.122, 0.052],
    ],
    gold,
  );
  spin(
    -0.106,
    -0.012,
    [
      [0.114, 0.049],
      [0.112, 0.045],
      [0.112, 0],
    ],
    0x8d4621,
  );
  s.grid(
    23,
    10,
    (i, j) => {
      const a = -Math.PI * 0.72 + (i / 22) * Math.PI * 1.44,
        b = (j * Math.PI) / 5;
      s.vertex(
        [
          -0.156 - (0.026 + 0.0057 * Math.cos(b)) * Math.cos(a),
          -0.012 + 0.006 * Math.sin(b),
          0.089 + (0.027 + 0.0057 * Math.cos(b)) * Math.sin(a),
        ],
        porcelain,
        0,
      );
    },
    true,
  );
  s.box([-0.109, 0.091, 0.041], [0.137, 0.006, 0.005], 0xccbaa2, 0.002);
  s.shell([-0.035, 0.091, 0.042], [0.022, 0.012, 0.005], 0xd7d6c9, 0, 12);
  return s.finish();
}
export function trayService(scene, trash) {
  let tray;
  return (meal, t) => {
    if (!meal || !t) {
      if (tray) tray.visible = false;
      return;
    }
    if (!tray) {
      const mat = new T.MeshStandardMaterial({ vertexColors: true, side: T.DoubleSide, roughness: 0.416 });
      trash.add(mat);
      tray = new T.Mesh(dessert(), mat);
      tray.name = 'Dessert service';
      tray.rotation.x = -Math.PI / 2;
      tray.castShadow = tray.receiveShadow = true;
      scene.add(tray);
    }
    const slide = t * t * (3 - 2 * t);
    tray.position.set(meal.x - 0.515 * (1 - slide), meal.z + 0.147 * (1 - slide), meal.side);
    tray.scale.setScalar(1 - (1 - Math.min(t * 4, 1)) ** 2);
    tray.visible = true;
  };
}
