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

export function chuoTour(cars) {
  const { rooms, stop } = roomList(cars);
  stop(0, 'Seven seats', 6.418, 2.432, 0.537, 0.876, -0.232);
  stop(0, 'Cab windows', 4.185, 2.583, 0.416, 0.19, -0.066);
  stop(1, 'Aisle', 1.614, 2.504, 0.101, Math.PI + 0.083, -0.096);
  stop(2, 'By the door', 7.165, 2.562, 0.703, -1.47, -0.144);
  stop(3, 'Long bench', 10.164, 2.269, 0.612, 1.313, -0.157);
  stop(4, 'Afternoon light', 4.946, 2.34, -0.772, -1.922, -0.018);
  stop(5, 'Straps', 12.012, 2.571, 0.023, -0.436, 0.128);
  stop(6, 'Window seat', 14.833, 2.474, -0.763, -1.648, -0.03);
  stop(7, 'Air conditioning', 15.61, 2.753, -0.246, -0.105, 0.08);
  stop(8, 'Priority seats', 16.503, 2.376, -0.218, Math.PI + 0.568, -0.232);
  stop(9, 'Rear cab', 15.198, 2.561, 0.037, Math.PI, -0.033);
  return roomTour('Chūō T101', rooms, { cloth: true });
}

// The original 3+1+3 covers are separate pieces of cloth. During
// refurbishment the two colours gave way to a blue chequered pattern.
export function chuoCloth(name) {
  if (name === 'SafflowerWeave')
    return `
    float diag=fract((vTuft.z+vTuft.x)*4.18);
    diffuseColor.rgb*=.681+.33*smoothstep(.49,.528,diag);
  `;
  if (!['CocoaWeave', 'GoldWeave'].includes(name)) return '';
  return `
    vec2 p=vec2(vTuft.x/.437,(vTuft.z-2.022)/.531);
    vec2 edge=abs(fract(p+vec2(.53,.5))-.5);
    float checker=(1.-smoothstep(.148,.355,edge.y))*(1.-smoothstep(.147,.344,edge.x));
    float side=smoothstep(1.35,1.44,max(abs(vTuft.y),1.2));
    vec3 seat=mix(vec3(.021,.155,.229),vec3(.161,.456,.531),.64+sin(vTuft.x*3.2)*.051);
    float back=smoothstep(1.812,1.849,vTuft.z);
    seat+=back*checker*vec3(.127,.146,.129);
    float crease=1.-smoothstep(.002,.018,edge.x);
    seat*=.939+.095*smoothstep(.06,.18,abs(vTuft.z-1.802))-.018*crease-.14*side;
    diffuseColor.rgb=mix(seat,diffuseColor.rgb,originalFabric);
  `;
}

// The six-door trailer is the second-to-last vehicle. Take the shortcut
// to a bench at arm's length or continue from the adjacent motor car.
export function yate25Tour(cars) {
  const { rooms, stop } = roomList(cars);
  stop(0, 'Cab windows', 4.159, 2.619, 0.318, 0.169, -0.117);
  stop(1, 'Drop windows', 5.591, 2.343, -0.772, -1.701, -0.069);
  stop(2, 'Long seats', 11.901, 2.388, 0.347, Math.PI - 0.653, -0.209);
  stop(3, 'Hand straps', 2.716, 2.634, 0.06, Math.PI - 0.271, 0.137);
  stop(4, 'Platform doors', 7.381, 2.438, 0.637, -1.498, -0.132);
  stop(5, 'Window seat', 9.539, 2.315, 0.87, 1.531, -0.08);
  stop(6, 'Luggage rack', 8.755, 2.562, 0.316, 0.747, 0.136);
  stop(7, 'End of the car', 14.522, 2.45, 0.282, Math.PI - 0.247, -0.151);
  stop(8, 'Next car', 17.327, 2.573, -0.021, Math.PI, -0.096);
  stop(9, 'Folding seats', 10.459, 2.326, 0.482, 1.106, -0.369, { tip: true });
  stop(9, 'Six doors', 1.145, 2.515, -0.288, Math.PI - 0.149, -0.202, { tip: true });
  stop(9, 'Standing room', 16.237, 2.435, 0.304, 0.324, -0.104, { tip: true });
  stop(10, 'Rear cab', 15.479, 2.634, 0.504, Math.PI - 0.163, -0.093);
  return roomTour('Yamanote 25', rooms, { tip: true, stopAt: 'tip' });
}

export function tipUpSeats(car, shell, build) {
  const { centers, hinge, z, pan } = car.tipUp;
  const template = build(pan),
    units = [];
  for (const x of centers)
    for (const k of [1, -1]) {
      const unit = units.length ? template.clone() : template;
      unit.name = 'Folding bench ' + (units.length + 1);
      unit.position.set(x, k * hinge * car.width, z);
      unit.rotation.order = 'ZXY';
      unit.rotation.z = k < 0 ? Math.PI : 0;
      shell.add(unit);
      units.push(unit);
    }
  function fold(t) {
    // Match the shell width used by sizeBody after rotating the pad
    // about its local X axis. Keep the hinge fixed at both ends.
    const angle = 1.54 * t * t * (3 - 2 * t);
    for (const unit of units) {
      unit.rotation.x = angle;
      unit.updateMatrix();
      for (const i of [1, 5, 9]) unit.matrix.elements[i] *= car.width;
      unit.matrixAutoUpdate = false;
      unit.matrixWorldNeedsUpdate = true;
    }
  }
  fold(0);
  return {
    fold,
    hit(ray) {
      if (ray.intersectObjects(units, true).length) return true;
      // The three fixed backrests remain good targets while the pan
      // is stowed. Cast in coach coordinates on either side of the aisle.
      const r = ray.ray.clone().applyMatrix4(shell.matrixWorld.clone().invert());
      const t = (Math.sign(r.direction.y) * 1.245 * car.width - r.origin.y) / r.direction.y;
      if (!(t > 0 && t < 3)) return false;
      const p = r.at(t, r.origin.clone());
      return p.z >= 1.768 && p.z <= 2.088 && centers.some((x) => Math.abs(p.x - x) < 0.672);
    },
  };
}
