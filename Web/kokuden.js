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
