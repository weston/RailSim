import { roomList, roomTour } from './rooms.js';

// Follow a 1988 Yamanote train from the cooling ducts into the
// unconverted cars. The middle fan in car 5 is within reach on a phone.
export function yamanoteTour(cars) {
  const { rooms, stop } = roomList(cars);
  const fan = cars[4].fan;
  stop(0, 'Behind the driver', 4.391, 2.576, -0.093, -0.007, -0.036);
  stop(0, 'Blue benches', 4.307, 2.493, -0.306, Math.PI - 0.182, -0.109);
  stop(1, 'Window seat', 5.018, 2.464, -0.8, -1.259, -0.077);
  stop(2, 'Luggage racks', 7.15, 2.771, 0.325, 0.579, 0.142);
  stop(3, 'Travel posters', 5.072, 2.536, -0.144, -0.072, 0.233);
  stop(4, 'Ceiling fans', 0.564 - fan.centers[3], 2.7, 0.123, 0.204, 0.735, { fan: true });
  stop(4, 'Hanging rings', 7.128, 2.477, -0.32, 0.302, 0.073);
  stop(5, 'Fan car', 15.854, 2.418, 0.11, 0, 0.098);
  stop(6, 'Air cooling', 17.95, 2.36, -0.031, -0.074, 0.053);
  stop(7, 'Sliding doors', 12.129, 2.428, -0.541, 1.722, -0.096);
  stop(8, 'Silver seats', 2.972, 2.426, -0.32, -0.644, -0.186);
  stop(9, 'Back cab', 15.266, 2.439, 0.007, Math.PI, 0);
  return roomTour('Yamanote 70', rooms, { fans: true, stopAt: 'fan' });
}

export function ceilingFans({ centers, z, tilt, rotor }, shell, build) {
  const template = build(rotor);
  const units = centers.map((x, i) => {
    const blade = i ? template.clone() : template;
    blade.position.set(x, 0, z);
    blade.rotation.x = tilt;
    blade.name = 'Ceiling fan ' + (i + 1);
    shell.add(blade);
    return blade;
  });
  return {
    spin(angle) {
      for (const unit of units) unit.rotation.z = angle;
    },
    hit(ray) {
      // The gaps in the blade guard should also respond to a tap.
      return units.some((unit) => {
        const center = unit.position.clone().applyMatrix4(shell.matrixWorld);
        return ray.distanceToPoint(center) < 0.239;
      });
    },
  };
}
