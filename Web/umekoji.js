import * as T from 'three';
import { roomTour, roomList } from './rooms.js';

// The aisle passes one long bench at a time. The last landing has
// both the inward-facing seats and the guard's reversing controls.
export function kyotoTour(cars) {
  const { rooms, stop } = roomList(cars),
    pi = Math.PI;
  stop(1, 'Wooden seats', 1.156, 2.556, -0.953, pi + 0.163, -0.203);
  stop(1, 'Open air', 7.191, 2.542, 0.277, -1.021, 0.096, { screen: true });
  stop(1, 'Ocean waves', 5.418, 2.218, 0.304, -0.091, -0.317);
  stop(1, 'Window seat', 11.283, 2.479, 0.873, -1.136, 0.077);
  stop(1, 'Carriage lamps', 15.99, 2.751, -0.71, -0.135, 0.258);
  stop(2, 'Swallows', 14.379, 2.422, 0.096, -0.062, -0.339);
  stop(2, 'Open carriage', 2.026, 2.651, -0.708, pi + 0.145, -0.291);
  stop(2, 'Folding seats', 15.327, 2.433, 0.368, pi + 0.061, -0.402, { tip: true });
  stop(2, 'Guard’s cab', 16.431, 2.791, -0.89, pi + 0.057, -0.456);
  stop(2, 'Rear deck', 17.122, 2.721, 0.462, pi - 0.039, -0.052);
  return roomTour('Kyoto Steam Train', rooms, {
    tip: true,
    screen: true,
    pass: 'pagoda',
    stopAt: 'tip',
    startCar: 1,
    firstNumber: 0,
  });
}

// The hinges are fixed in coach space, with both seats pivoting up
// toward their own backrests. Keep the swappable panels pickable.
export function deckSeats(car, shell, build) {
  const seats = car.tipSeats.map(({ axis, level, seat, side }) => {
    const group = new T.Group(),
      pan = build(seat);
    group.position.set(0, axis, level);
    group.name = 'Deck bench ' + side;
    pan.position.copy(group.position).negate();
    group.add(pan);
    shell.add(group);
    return { side, group };
  });
  return {
    fold(t) {
      const a = 1.493 * t * t * (3 - 2 * t);
      for (const { group, side } of seats) group.rotation.x = -side * a;
    },
    hit(ray) {
      if (seats.some(({ group }) => ray.intersectObject(group, true).length)) return true;
      const local = ray.ray.clone().applyMatrix4(shell.matrixWorld.clone().invert());
      // Also let a tap on a stationary flower in the slatted back
      // unfold a seat when only its edge is facing the camera.
      return car.tipSeats.some(({ axis }) =>
        local.intersectsBox(
          new T.Box3(new T.Vector3(-17.372, axis - 0.109, 1.52), new T.Vector3(-16.291, axis + 0.116, 2.16)),
        ),
      );
    },
  };
}

// A pair of clear rain curtains crosses each open bay. One instanced
// draw carries all the pleats, seams and beads on the nearest side.
export function rainCurtains(scene, cars, trash) {
  const mesh = new T.PlaneGeometry(1, 1, 48, 1);
  const fabric = new T.ShaderMaterial({
    uniforms: { time: { value: 0 }, night: { value: 0 } },
    transparent: true,
    side: T.DoubleSide,
    depthWrite: false,
    vertexShader: `
      varying vec2 bay;
      varying vec2 cell;
      void main(){
        vec3 p=position;
        p.z+=.007*sin(uv.x*75.398);
        bay=uv;
        vec4 anchor=instanceMatrix*vec4(p,1.);
        cell=anchor.xy;
        gl_Position=projectionMatrix*modelViewMatrix*anchor;
      }
    `,
    fragmentShader: `
      varying vec2 bay;
      varying vec2 cell;
      uniform float time;
      uniform float night;
      float rand(vec2 p) {return fract(sin(dot(p,vec2(16.345,25.71)))*14613.33);}
      void main(){
        float fold=sin(75.398*bay.x);
        vec2 cloth=abs(fract(bay*vec2(57.,116.))-.5);
        float seam=1.-smoothstep(.012,.036,min(bay.x,1.-bay.x));
        float grid=1.-smoothstep(.035,.123,min(cloth.x,cloth.y));
        grid*=1.-smoothstep(.25,.81,length(fwidth(bay*vec2(57.,116.))));
        float hem=1.-smoothstep(.016,.018,min(bay.y,1.-bay.y));
        // Seed each column independently so the lines of drops never
        // jump between cells as the clear panels slide into place.
        vec2 uv=cell*vec2(25.,13.);
        float run=rand(vec2(floor(uv.x),1.));
        uv.y+=time*(.36+run*run*3.62)+49.*run;
        float a=rand(floor(uv));
        vec2 d=fract(uv)-.5;
        d.x+=.28*sin(a*53.);
        d.y+=.29*cos(a*41.);
        float r=.034+a*a*.124;
        float drop=1.-smoothstep(r*.72,r+.043,length(d));
        float glint=1.-smoothstep(.015,.059,length(d-vec2(-.037,.036)));
        float edge=max(seam,hem);
        vec3 glow=mix(vec3(.72,.832,.903),vec3(.172,.27,.392),night);
        vec3 wet=glow*(.781+.171*fold-.414*drop)+.68*glint;
        gl_FragColor=vec4(mix(wet,vec3(.20,.25,.287),edge),min(1.,.146+.079*fold+.143*grid+.618*drop+.653*glint+.714*edge));
        #include <colorspace_fragment>
      }
    `,
  });
  const pieces = new T.InstancedMesh(mesh, fabric, 18);
  pieces.name = 'Kyoto rain curtains';
  pieces.visible = false;
  pieces.frustumCulled = false;
  scene.add(pieces);
  for (const item of [mesh, fabric, pieces]) trash.add(item);
  const base = -cars[1].offset;
  const matrix = new T.Matrix4();
  return {
    draw(active, t, night) {
      pieces.visible = !!active && t > 0;
      if (!pieces.visible) return;
      fabric.uniforms.time.value = t;
      fabric.uniforms.night.value = Number(night);
      const width = 0.836 * T.MathUtils.smootherstep(t, 0, 0.746) + 0.014;
      let j = 0;
      for (const x of cars[1].singleDoors)
        for (const k of [-1, 1]) {
          matrix.makeScale(width, 1.956, 1);
          matrix.setPosition(base + x + k * (0.85 - width * 0.5), 2.925, 1.324);
          pieces.setMatrixAt(j++, matrix);
        }
      pieces.instanceMatrix.needsUpdate = true;
    },
    hit(ray) {
      const { origin, direction } = ray;
      if (direction.z <= 0.05) return false;
      const pt = ray.at((1.324 - origin.z) / direction.z, new T.Vector3());
      return pt.x < base && pt.x > base - 17.5 && pt.y > 1.897 && pt.y < 4.051;
    },
  };
}

const samples = new WeakMap();
export function rainSound(ctx) {
  if (samples.has(ctx)) return samples.get(ctx);
  const rate = ctx.sampleRate,
    result = ctx.createBuffer(1, Math.ceil(rate * 2.74), rate);
  const data = result.getChannelData(0);
  let seed = 31;
  function rnd() {
    seed = (Math.imul(1664525, seed) + 1013904223) >>> 0;
    return seed / 4294967296;
  }
  for (let j = 0; j < 724; j++) {
    const time = rnd() * 2.67;
    const hz = 870 + rnd() * 2460;
    const at = Math.floor(time * rate);
    const level = (0.143 * rnd() ** 4 + 0.007) * Math.min(1, time * 3, 2.67 - time);
    for (let i = 0; i < 0.039 * rate; i++) {
      const t = i / rate;
      data[at + i] +=
        level * Math.exp(-183 * t) * (0.54 * (rnd() - 0.5) + 0.42 * Math.sin(6.283 * hz * t * (1 + 12 * t)));
    }
  }
  samples.set(ctx, result);
  return result;
}
