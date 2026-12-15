import { MathUtils } from 'three';
import { roomList, roomTour } from './rooms.js';

export function sevenStarsTour(cars) {
  const { PI } = Math;
  const { rooms, stop } = roomList(cars);
  const board = cars[1].piano;
  stop(1, 'Blue Moon', 1.939, 2.685, -0.024, PI + 0.015, -0.109);
  stop(1, 'Window table', 5.486, 2.409, -0.325, 1.033, -0.547);
  stop(1, 'Piano', board.d - 0.188, board.height + 0.254, board.side, PI, -0.926, { keys: true });
  stop(2, 'Jupiter', 4.677, 2.597, -0.249, PI + 0.083, -0.191);
  stop(2, 'Tea room', 12.934, 2.452, 0.408, PI - 0.006, -0.307);
  stop(2, 'Tea bowls', 13.811, 2.273, 0.136, PI + 0.295, -0.545);
  stop(3, 'Suite 301', 4.367, 2.64, -1.377, -PI * 0.5, -0.338, { beds: true });
  stop(3, 'Window desk', 5.943, 2.383, 0.163, PI + 0.377, -0.258);
  stop(3, 'Gallery', 8.926, 2.542, -0.02, PI + 0.127, -0.151);
  stop(3, 'Counter', 12.612, 2.592, -0.329, PI + 0.431, -0.176);
  stop(4, 'Suite 402', 12.785, 2.647, -0.176, 0.063, -0.251);
  stop(4, 'Double bed', 13.242, 2.626, -0.153, PI - 0.142, -0.226);
  stop(5, 'Corridor', 2.144, 2.624, -1.073, PI - 0.014, -0.069);
  stop(5, 'Wash basin', 2.194, 2.486, -0.5, -1.551, -0.194);
  stop(5, 'Suite 503', 18.012, 2.627, 0.191, -0.087, -0.235);
  stop(6, 'Suite 603', 15.276, 2.389, 0.016, 0.613, -0.267);
  stop(7, 'Suite 702', 6.051, 2.623, 0.229, -0.073, -0.211);
  stop(7, 'Twin beds', 16.059, 2.662, 0.031, -0.167, -0.243);
  stop(7, 'Suite 701', 14.665, 2.522, 0.094, PI - 0.039, -0.134);
  stop(7, 'Picture window', 17.712, 2.431, 0, PI, -0.129);
  return roomTour('Seven Stars', rooms, {
    firstNumber: 0,
    startCar: 1,
    pass: 'beppu',
    board,
    beds: true,
    stopAt: 'keys',
  });
}

// Raw vehicle coordinates on the hinge groups. Both bases stay fixed
// while the backs fold toward one another across the central aisle.
export function sleeperBeds(car, shell, build) {
  const units = car.beds.map(({ d, y, z, mesh }, i) => {
    const group = build(mesh);
    group.name = 'Suite 301 bed ' + (i + 1);
    group.position.set(-d, y, z);
    group.scale.y = car.width;
    shell.add(group);
    return group;
  });
  let last;
  return {
    units,
    fold(t) {
      if (t === last) return false;
      last = t;
      const angle = ((1 - MathUtils.smootherstep(t, 0, 1)) * Math.PI) / 2;
      units[0].rotation.y = angle;
      units[1].rotation.y = -angle;
      return true;
    },
  };
}
