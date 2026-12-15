import { Box3, Vector3 } from 'three';
import { roomList, roomTour } from './rooms.js';

// Car 408 has three groups of six transverse seats. Use the actual
// cushion coordinates exported by the train builder, also on the ride.
function singles(car) {
  const seats = [];
  for (let i = 0; i < car.seats.length; i += 4) {
    const [along, lateral, height, facing] = car.seats.subarray(i, i + 4);
    if (Math.abs(Math.cos(facing)) < 0.9) continue;
    const x = along - car.offset,
      side = -lateral,
      sign = Math.sign(lateral);
    const eye = height + 0.741;
    const back = x - 0.23 * sign;
    const cushion = new Box3().setFromCenterAndSize(
      new Vector3(x, 1.638, side),
      new Vector3(0.556, 0.35, 0.586),
    );
    const rest = new Box3().setFromCenterAndSize(
      new Vector3(back, 2.056, side),
      new Vector3(0.246, 0.806, 0.568),
    );
    seats.push({ x, side, eye, sign, cushion, rest });
  }
  // Each pair faces different directions, on opposite sides of the aisle.
  seats.sort((a, b) => (Math.abs(a.x - b.x) < 0.08 ? a.side - b.side : b.x - a.x));
  for (const [i, s] of seats.entries()) {
    const { x, side, eye, sign } = s;
    const middle = seats[6 * Math.floor(i / 6) + 2];
    const yaw = Math.atan2(0.391 * sign, middle.x - x + 0.168 * sign);
    s.room = {
      car: 3,
      title: 'Seat ' + (i + 1),
      x,
      side,
      eye,
      yaw,
      tilt: -0.09,
      across: { x, side, eye },
      chair: true,
      lamp: { x, side: side * 0.51, eye: 3.327 },
    };
  }
  return seats;
}
export function osakaTour(cars) {
  const { rooms, stop } = roomList(cars);
  const car = cars[3],
    windowSeats = singles(car);
  stop(0, 'Aisle', 3.285, 2.651, -0.029, Math.PI - 0.026, -0.156);
  stop(0, 'USB counter', 16.714, 2.713, -0.429, -2.137, -0.378);
  stop(1, 'Priority seats', 2.026, 2.407, 0.192, 0.768, -0.169);
  stop(2, 'Green seats', 8.17, 2.627, 0.58, 2.331, -0.307);
  for (let j = 0; j < 3; j++) {
    const x = -car.offset - windowSeats[6 * j + 2].x;
    stop(3, ['Single seats', 'Middle row', 'Last row'][j], x - 1.725, 2.72, 0.105, Math.PI - 0.104, -0.304, {
      single: true,
      place: 6 * j + 2,
    });
  }
  stop(4, 'Open bay', 15.821, 2.48, 0.116, 2.535, -0.275);
  stop(5, 'Cab window', 15.498, 2.744, -0.526, Math.PI + 0.055, -0.178);
  const spot = new Vector3();
  return roomTour('Osaka 400', rooms, {
    windowSeats,
    pass: 'harbor',
    stopAt: 'single',
    seatAt(ray) {
      let distance = 6,
        selected;
      for (const [i, seat] of windowSeats.entries()) {
        for (const box of [seat.cushion, seat.rest]) {
          if (!ray.intersectBox(box, spot)) continue;
          const d = spot.distanceTo(ray.origin);
          if (d < distance && d > 0.118) {
            selected = i;
            distance = d;
          }
        }
      }
      return selected;
    },
  });
}

export function osakaWeave(name) {
  if (name === 'PlumWeave')
    return `
    vec2 st=vTuft.xy*vec2(2.64,2.24);
    float check=mod(floor(st.x)+floor(st.y),2.);
    vec2 p=abs(fract(st)-.5);
    float edge=length(fwidth(st));
    float square=(1.-smoothstep(.18,.81,edge))*(1.-smoothstep(.489,.5,max(p.x,p.y)));
    vec2 speck=(st+vec2(.28,.54))*72.;
    diffuseColor.rgb*=.896+.239*(check-.5)*square+.067*sin(speck.x*6.28)*sin(speck.y*6.28)*
      (1.-smoothstep(.18,.99,length(fwidth(speck))));
  `;
  const side = name === 'CharcoalWeave' ? 'vTuft.yxz' : 'vTuft.xyz';
  return `
    vec3 piece = ${side};
    vec2 t=vec2(piece.x,abs(piece.y)+piece.z)*vec2(97.,70.);
    float l=length(fwidth(t));
    float yarn=sin(6.283*t.x)*sin(3.14*(t.y+.521*t.x));
    diffuseColor.rgb*=(.769+.218*smoothstep(1.603,2.268,vTuft.z))*
      (1.+.226*yarn*(1.-smoothstep(.1,.92,l)));
  `;
}
