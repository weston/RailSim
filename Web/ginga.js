import * as T from 'three';
import { roomList, roomTour } from './rooms.js';

// The pattern on each coach shows up again inside car 1. These are
// illustrated star figures, not an ephemeris of the real night sky.
const paths = [
  [
    [
      [-0.81, 0.33],
      [-0.66, 0.16],
      [-0.68, -0.094],
    ],
    [
      [-0.66, 0.16],
      [-0.421, 0.193],
      [-0.229, 0.139],
      [0.07, -0.016],
      [0.177, -0.243],
      [0.379, -0.482],
      [0.647, -0.43],
      [0.827, -0.228],
      [0.76, -0.046],
      [0.594, -0.092],
    ],
  ],
  [
    [
      [-0.67, 0.562],
      [0.138, 0.33],
      [0.427, -0.037],
      [0.413, -0.338],
      [0.219, -0.681],
    ],
    [
      [0.219, -0.681],
      [-0.416, -0.221],
      [-0.67, 0.562],
    ],
    [
      [-0.693, -0.362],
      [-0.416, -0.221],
      [0.272, 0.161],
      [0.783, 0.508],
    ],
    [
      [0.501, 0.487],
      [0.783, 0.508],
      [0.631, 0.24],
    ],
  ],
  [
    [
      [-0.866, 0.383],
      [-0.47, 0.326],
      [-0.104, 0.093],
      [0.242, 0.356],
      [0.816, 0.42],
    ],
    [
      [-0.104, 0.093],
      [0.071, -0.318],
      [0.261, -0.587],
    ],
    [
      [-0.187, 0.391],
      [-0.104, 0.093],
      [0.048, -0.09],
    ],
    [
      [-0.47, 0.326],
      [-0.509, 0.003],
    ],
    [
      [0.242, 0.356],
      [0.39, 0.026],
    ],
  ],
  [
    [
      [-0.694, -0.466],
      [-0.244, -0.096],
      [0.083, 0.091],
      [0.542, 0.48],
    ],
    [
      [-0.421, 0.613],
      [-0.126, 0.294],
      [0.083, 0.091],
      [0.314, -0.188],
      [0.714, -0.46],
    ],
  ],
];
export function gingaTour(cars) {
  const { rooms, stop } = roomList(cars);
  const pi = Math.PI;
  stop(1, 'Star car', 9.813, 2.524, 0.007, pi - 0.022, -0.133);
  stop(1, 'Moon gallery', 8.182, 2.407, -0.218, -0.642, -0.107);
  stop(1, 'Planetarium', 5.468, 2.388, 0.389, 0, 0.069, { planet: true });
  stop(2, 'Library', 2.942, 2.342, 0.258, 1.01, -0.16);
  stop(2, 'Box seats', 7.368, 2.297, -0.025, 1.589, -0.112);
  stop(2, 'Stained glass', 10.537, 3.043, -0.082, -1.569, 0.028);
  stop(3, 'Gallery', 2.982, 2.439, 0.052, 0.56, -0.088);
  stop(3, 'Lanterns', 3.696, 2.438, 0.026, pi - 0.022, 0.037);
  stop(4, 'Swan car', 2.454, 2.463, 0.088, pi - 0.04, -0.15);
  stop(4, 'Gift shop', 10.118, 2.493, -0.409, -2.364, -0.074);
  stop(4, 'Lounge', 14.359, 2.371, 0.039, 0.552, -0.21);
  return roomTour('SL Ginga', rooms, {
    planetarium: ['Planetarium', 'Scorpius', 'Sagittarius', 'Aquila', 'Cygnus'],
    startCar: 1,
    firstNumber: 0,
    pass: 'kitakami',
    stopAt: 'planet',
  });
}

function random() {
  let x = 19240125;
  return () => (x = (Math.imul(x, 1664525) + 1013904223) >>> 0) / 4294967296;
}
function shine(ctx, x, y, r, hue, points) {
  const grad = ctx.createRadialGradient(x, y, 0, x, y, r * 5.7);
  grad.addColorStop(0, hue);
  grad.addColorStop(0.23, hue + '4c');
  grad.addColorStop(1, hue + '00');
  ctx.fillStyle = grad;
  ctx.fillRect(x - 6 * r, y - 6 * r, 12 * r, 12 * r);
  ctx.beginPath();
  ctx.arc(x, y, r * 0.755, 0, Math.PI * 2);
  ctx.fillStyle = '#fffdeb';
  ctx.fill();
  if (!points) return;
  ctx.beginPath();
  for (let i = 0; i < 8; i++) {
    const a = i * Math.PI * 0.25,
      k = i % 2 ? r * 0.312 : r * 4.55;
    ctx.lineTo(x + k * Math.cos(a), y + k * Math.sin(a));
  }
  ctx.closePath();
  ctx.fill();
}

function canvasMap(w, h, draw) {
  const canvas = document.createElement('canvas');
  canvas.width = w;
  canvas.height = h;
  draw(canvas.getContext('2d'));
  return new T.CanvasTexture(canvas);
}
// One atlas for the four projected pictures. A radial flash glides over
// the paths as the projector changes slides. No per-frame texture uploads.
function slides() {
  return canvasMap(1536, 1536, (ctx) => {
    paths.forEach((lines, index) => {
      const ox = 384 + (index % 2) * 768,
        oy = 384 + Math.floor(index / 2) * 768;
      const luminous = new Map();
      for (const path of lines) {
        ctx.beginPath();
        for (const [x, y] of path) {
          const at = [ox + x * 362, oy - y * 362];
          luminous.set(x + ',' + y, at);
          ctx.lineTo(...at);
        }
        ctx.lineWidth = 2.6;
        ctx.lineCap = 'round';
        ctx.strokeStyle = '#ffe7ac';
        ctx.lineJoin = 'round';
        ctx.shadowBlur = 11;
        ctx.shadowColor = '#ffb55b';
        ctx.stroke();
      }
      ctx.shadowBlur = 0;
      ctx.globalCompositeOperation = 'lighter';
      let j = 0;
      for (const [x, y] of luminous.values()) {
        shine(ctx, x, y, j % 4 === 2 ? 8 : 5.2, j % 3 === 0 ? '#ffad5d' : '#9accff', true);
        j++;
      }
    });
  });
}
function stars() {
  const rand = random();
  return canvasMap(2048, 1024, (ctx) => {
    ctx.fillStyle = '#000';
    ctx.fillRect(0, 0, 2048, 1024);
    ctx.globalCompositeOperation = 'lighter';
    for (let i = 0; i < 8657; i++) {
      const x = rand() * 2048;
      const y = (Math.acos(1 - 2 * rand()) * 1024) / Math.PI;
      if (i % 47 === 0) shine(ctx, x, y, 0.58 + rand(), i % 5 ? '#c5daff' : '#fac986', i % 9 === 0);
      else {
        ctx.fillStyle = i % 4 ? '#c2e7ff' : '#ffdfb8';
        ctx.globalAlpha = 0.144 + 0.771 * rand();
        const r = 0.389 + rand() * 0.853;
        ctx.fillRect(x, y, r, r);
        ctx.globalAlpha = 1;
      }
    }
  });
}
function grain() {
  const values = new Uint8Array(256 * 256);
  const rand = random();
  for (let i = 0; i < values.length; i++) values[i] = Math.floor(256 * rand());
  const noise = new T.DataTexture(values, 256, 256, T.RedFormat);
  noise.wrapT = noise.wrapS = T.RepeatWrapping;
  noise.magFilter = noise.minFilter = T.LinearFilter;
  noise.needsUpdate = true;
  return noise;
}

// The projection sits just inside the four walls and ceiling. The
// screen follows the car, so turning to look at it doesn't move the stars.
function projection(scene, trash, projector) {
  const diagrams = slides(),
    light = stars(),
    noise = grain();
  light.wrapS = T.RepeatWrapping;
  const program = new T.ShaderMaterial({
    uniforms: {
      pictures: { value: diagrams },
      sky: { value: light },
      grain: { value: noise },
      time: { value: 0 },
    },
    vertexShader: `
      varying vec3 ray;
      void main(){
        ray=position+vec3(.982,-.195,0.);
        gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);
      }`,
    fragmentShader: `
      varying vec3 ray;
      uniform float time;
      uniform sampler2D pictures,sky,grain;
      float clouds(vec2 p){
        vec2 d=p/256.;
        float value=0.;
        mat2 spin=mat2(1.69,-1.18,1.18,1.69);
        float strength=.532;
        for(int n=0;n<6;n++){
          value+=texture2D(grain,d).r*strength;
          d=spin*d+.427;
          strength*=.508;
        }
        return value;
      }
      void main(){
        vec3 v=normalize(ray);
        float t=clamp(time,0.,4.);
        float launch=smoothstep(.015,.534,t);
        vec2 uv=vec2(atan(v.z,v.x)*.159155,asin(v.y)*.31831);
        vec3 pin=texture2D(sky,uv+.5).rgb;
        vec2 q=vec2(v.z-.41*v.x,.852*v.y-.522*v.x);
        float cloud=clouds(q*11.21);
        float ash=clouds(q*52.3+9.);
        float ridge=abs(v.y*.831-v.z*.473-v.x*.254+(cloud-.47)*.517);
        float band=exp(-ridge*4.2);
        vec3 c=mix(vec3(.011,.012,.059),vec3(.015,.083,.174),cloud);
        c+=vec3(.079,.024,.095)*pow(1.-abs(v.y),6.);
        c+=mix(vec3(.021,.156,.378),vec3(.271,.127,.27),ash)*band*
           (.236+1.39*ash)*smoothstep(.16,.606,cloud);
        c+=vec3(.36,.406,.519)*band*band*max(0.,(ash-.436)*2.9);
        c*=.312;
        c+=pin*pin*1.66+pin*.294;
        vec3 center=vec3(.88233,.47063,0.);
        vec3 rise=vec3(-.47063,.88233,0.);
        vec2 slide=vec2(v.z,dot(v,rise))/max(.01,dot(v,center))*1.61;
        if(max(abs(slide.x),abs(slide.y))<.499){
          float i=max(0.,ceil(t)-1.);
          float progress=t-i;
          vec2 tile=vec2(mod(i,2.),1.-floor(i*.5));
          vec4 a=texture2D(pictures,(tile+slide+.5)*.5);
          float sweep=progress*1.68-.65-slide.x;
          float bloom=exp(-abs(sweep)*12.);
          c+=a.rgb*a.a*smoothstep(-.176,.128,sweep)*(1.68+bloom*1.56);
          c+=vec3(.63,.266,.116)*bloom*(.017+pin.r);
        }
        gl_FragColor=vec4(c,launch*smoothstep(-.578,-.123,ray.y));
        #include <colorspace_fragment>
      }`,
    transparent: true,
    depthWrite: false,
    side: T.BackSide,
    toneMapped: false,
  });
  const box = new T.Mesh(new T.BoxGeometry(2.601, 1.604, 1.491), program);
  box.name = 'Ginga night sky';
  box.position.copy(projector);
  box.position.y = 2.367;
  // Soft spill around the real lens, visible when looking down through
  // the light in the room. It shares the fade of the slide projector.
  const halo = canvasMap(128, 128, (ctx) => {
    const glow = ctx.createRadialGradient(64, 64, 0, 64, 64, 64);
    glow.addColorStop(0, '#f2fdff');
    glow.addColorStop(0.087, '#b4eaffcf');
    glow.addColorStop(0.231, '#72bdff86');
    glow.addColorStop(0.52, '#3584e13d');
    glow.addColorStop(1, '#4074cc00');
    ctx.fillStyle = glow;
    ctx.fillRect(0, 0, 128, 128);
  });
  const lens = new T.Sprite(
    new T.SpriteMaterial({
      map: halo,
      transparent: true,
      depthWrite: false,
      blending: T.AdditiveBlending,
      toneMapped: false,
    }),
  );
  lens.position.set(0, 0.249, 0);
  lens.renderOrder = 2;
  lens.scale.set(0.373, 0.373, 1);
  box.add(lens);
  scene.add(box);
  trash.add(halo);
  trash.add(lens.material);
  for (const resource of [diagrams, light, noise, program, box.geometry]) trash.add(resource);
  return box;
}

export function starlight(scene, trash, cars) {
  const eye = new T.Vector3(-cars[1].offset - 4.486, 2.354, 0.389);
  const target = new T.Sphere(eye, 0.249);
  let dome;
  return {
    show(active, t, ceiling, downlight) {
      if (active && t > 0) dome ??= projection(scene, trash, eye);
      if (dome) {
        dome.visible = !!active && t > 0;
        dome.material.uniforms.time.value = t;
        dome.children[0].material.opacity = T.MathUtils.smoothstep(t, 0, 0.36);
      }
      if (!active) return 0;
      const s = T.MathUtils.smootherstep(t, 0, 1);
      ceiling.intensity *= 1 - 0.844 * s;
      scene.environmentIntensity *= 1 - 0.956 * s;
      downlight.position.copy(eye);
      downlight.position.y += 0.476;
      downlight.intensity = 0.102 - 0.085 * s;
      return s;
    },
    hit(ray) {
      return dome?.visible || ray.intersectsSphere(target);
    },
  };
}
