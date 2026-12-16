import { roomList, roomTour } from './rooms.js';

export function maxTour(cars, code) {
  const { rooms, stop } = roomList(cars);
  let green;
  for (const [car, c] of cars.entries()) {
    const tail = car === cars.length - 1 || (c.maxUnit === 1 && car === 7);
    const dir = tail ? -1 : 1;
    const [lower, upper, flat] = c.maxFloors;
    if (green == null && !upper.style) green = car;
    // Use the first row as the datum. On the two levels the aisle
    // changes sides to meet the hands of the two flights of stairs.
    function look(zone, up) {
      const d = -c.seats[zone.start * 4] - 0.287 * dir;
      const side = zone.style <= 1 ? 0 : (up ? 0.224 : -0.224) * dir;
      stop(
        car,
        !zone.style ? 'Green Car' : zone.style === 1 ? 'Six across' : up ? 'Upstairs' : 'Downstairs',
        d,
        up ? 3.508 : 1.841,
        side,
        tail ? 0 : Math.PI,
        -0.112,
        { level: up ? 1 : 0 },
      );
    }
    look(upper, true);
    look(lower, false);
    // Pair window seats at the midpoint of the two decks. When moving
    // between floors, face the same side of the line on both levels.
    function windowSeat(zone, up) {
      const side = car % 2 ? -1 : 1;
      const start = zone.start * 4;
      const end = (zone.start + zone.count - 1) * 4;
      const middle = (c.seats[start] + c.seats[end]) / 2;
      let index = start,
        nearest = Infinity;
      for (let i = start; i <= end; i += 4) {
        const delta = Math.abs(c.seats[i] - middle);
        if (c.seats[i + 1] * side > 1 && delta < nearest) {
          nearest = delta;
          index = i;
        }
      }
      stop(
        car,
        up ? 'Upper window' : 'Lower window',
        -c.seats[index] + 0.051 * dir,
        up ? 3.448 : 1.734,
        -side * 1.026,
        (Math.PI / 2 - dir * 0.29) * side,
        -0.213,
        { level: up ? 1 : 0, byGlass: true },
      );
    }
    windowSeat(upper, true);
    windowSeat(lower, false);
    if (flat)
      stop(car, 'Level seats', -c.seats[flat.start * 4] - 0.408, 2.588, -0.713, -2.033, -0.361, {
        level: 2,
      });
    if (c.kioskAt) stop(car, 'Snack bar', c.kioskAt, 2.807, 1.126, Math.PI / 2, -0.149, { kiosk: true });
    if (c.lift)
      stop(car, 'Snack lift', c.lift.sill - 1.849, 2.461, 0, Math.PI, 0, {
        lift: { ...c.lift, x: -c.offset - c.lift.sill },
      });
  }
  return roomTour(code === 'Max16' ? 'E4 Max Toki + Tanigawa' : code + ' Max', rooms, {
    bothDecks: true,
    cart: cars.some((c) => c.lift),
    topCar: green,
    stopAt: 'level',
    pass: 'kitakami',
  });
}

// A woven field of broken coloured dashes on E1. E4's green room has
// larger stepped tiles in a contrasting yellow thread.
export function maxCloth(name, e4) {
  const green = name === 'RiverWeave';
  if (!green && !['CharcoalWeave', 'IndigoWeave', 'CocoaWeave', 'PlumWeave'].includes(name)) return '';
  const a =
    green && e4
      ? 'vec3(.696,.461,.076)'
      : green
        ? 'vec3(.021,.069,.217)'
        : name === 'CocoaWeave' || name === 'PlumWeave'
          ? 'vec3(.177,.113,.194)'
          : 'vec3(.51,.118,.122)';
  const b = green && e4 ? 'vec3(.056,.128,.084)' : green ? 'vec3(.079,.109,.26)' : 'vec3(.029,.294,.367)';
  return `
    vec2 q=vec2(vTuft.y,vTuft.z+vTuft.x*.958)*${green && e4 ? 'vec2(16.,36.)' : 'vec2(68.,94.)'};
    q.x+=floor(q.y)*.363;
    vec2 tile=floor(q);
    float seed=fract(12.574*sin(dot(tile,vec2(29.512,6.453))));
    vec2 f=abs(fract(q)-.5);
    float strength=1.-smoothstep(.081,.92,length(fwidth(q.yx)));
    float line=(1.-smoothstep(.138,.238,f.y))*(1.-smoothstep(.288,.49,f.x));
    vec3 yarn=mix(${a},${b},step(.47,seed));
    diffuseColor.rgb=mix(diffuseColor.rgb,yarn,line*strength*step(.236,seed)*${green && e4 ? '.958' : '.65'});
    diffuseColor.rgb*=.91+.093*seed*strength+.023*strength*cos(q.y*9.43);
  `;
}
