import * as T from 'three';
import { alders } from './alder.js';

// The marsh repeats species, never a whole landscape. The crown and reed
// views are grown from individual stems, baked once when the first
// Hokkaido train is opened, then lit in the same space as the snowpack.
function stream(seed) {
  let state = seed | 0;
  return () => ((state = (Math.imul(1664525, state) + 1013904223) | 0) >>> 0) / 4294967296;
}
function willow(ctx, id, random) {
  const pale = id % 3 === 1,
    reedBed = id > 6;
  const base = pale ? [94, 87, 78] : [53, 46, 44];
  const trunk = (x, y, r, len, angle, depth) => {
    const off = random() - 0.5;
    const lean = (random() - 0.5) * (0.42 + depth * 0.05);
    const ex = x + Math.sin(angle + lean) * len,
      ey = y - Math.cos(angle + lean) * len;
    const bend = len * (random() - 0.5) * 0.28;
    const lum = off * 24 + depth * 2;
    const stroke = (width, lift, color) => {
      ctx.lineWidth = width;
      ctx.strokeStyle = color;
      ctx.beginPath();
      ctx.moveTo(x, y - lift);
      ctx.quadraticCurveTo((x + ex) * 0.5 + bend, (y + ey) * 0.5 - lift, ex, ey - lift);
      ctx.stroke();
    };
    stroke(Math.max(0.69, r), 0, 'rgb(' + base.map((c) => Math.floor(c + lum)).join(',') + ')');
    if (r > 1.7) {
      stroke(r * 0.29, 0.24 * r, 'rgba(148,136,128,.7)');
      if (Math.abs(angle + lean) > 0.56 && random() < 0.63)
        stroke(Math.max(1, r * 0.55), 0.53 * r, '#d3d6dc');
    }
    if (depth <= 0) return;
    const forks = depth >= 6 ? 3 : 2 + Number(random() < 0.42);
    for (let i = 0; i < forks; i++) {
      const sign = i % 2 ? -1 : 1;
      const dir =
        i === 0 ? angle * 0.84 : (angle + sign * (0.29 + random() * 0.77)) * (0.78 + 0.11 * random());
      trunk(ex, ey, r * (i === 0 ? 0.765 : 0.606), len * (0.585 + 0.255 * random()), dir, depth - 1);
    }
  };
  const n = reedBed ? 9 : 1 + (id % 3);
  for (let k = 0; k < n; k++) {
    const a = (k - (n - 1) * 0.5) / n;
    trunk(
      256 + a * (reedBed ? 285 : 27),
      499,
      reedBed ? 6 : 9 + 10 * random(),
      (reedBed ? 69 : 88) + random() * 28,
      a * 1.81,
      reedBed ? 5 : 7,
    );
  }
}
function sedge(ctx, id, r) {
  const hue = id % 4;
  for (let j = 0; j < 170; j++) {
    const x = 256 + 245 * (r() - 0.5);
    const alpha = r() * 0.46 + 0.54;
    const y = 486 - 27 * r();
    const length = 49 + 368 * r() * (1 - (0.82 * Math.abs(x - 246)) / 147);
    const dx = (((x - 242) * 0.55 + (r() - 0.46) * 172) * length) / 329;
    const shade = Math.floor(37 * r()) + hue * 9;
    ctx.strokeStyle = `rgba(${91 + shade},${72 + shade},${47 + shade},${alpha})`;
    ctx.lineWidth = 0.9 + 1.3 * r();
    ctx.beginPath();
    ctx.moveTo(x, y);
    ctx.quadraticCurveTo(x + dx * 0.04, y - length * 0.6, x + dx, y - length);
    ctx.stroke();
    for (let k = 0; k < 5; k++) {
      const t = 0.2 + r() * 0.65,
        stand = x + dx * t * t,
        top = y - length * t;
      const lean = (r() - 0.5) * 75;
      ctx.beginPath();
      ctx.moveTo(stand, top);
      ctx.quadraticCurveTo(stand + lean * 0.3, top - length * 0.12, stand + lean, top - length * 0.08);
      ctx.quadraticCurveTo(stand + lean * 0.3, top - length * 0.06, stand, top + 13);
      ctx.fillStyle = ctx.strokeStyle;
      ctx.fill();
    }
    if (r() > 0.52) continue;
    for (let k = 0; k < 15; k++) {
      const t = r(),
        h = y - length - 57 * t,
        w = (1 - t) * 12 + 2;
      const px = x + dx + (r() - 0.5) * w + 14 * t;
      ctx.lineWidth = 1 + r() * 3;
      ctx.strokeStyle = 'rgba(203,183,147,.79)';
      ctx.beginPath();
      ctx.moveTo(px, h);
      ctx.lineTo(px + 4 + r() * 7, h - 11);
      ctx.stroke();
    }
  }
}
function canopy() {
  const c = document.createElement('canvas');
  c.width = c.height = 2048;
  const ctx = c.getContext('2d');
  const rng = stream(31583);
  for (let i = 0; i < 16; i++) {
    ctx.save();
    ctx.translate((i % 4) * 512, (i >> 2) * 512);
    ctx.beginPath();
    ctx.rect(3, 3, 506, 506);
    ctx.clip();
    ctx.lineJoin = ctx.lineCap = 'round';
    if (i < 12) willow(ctx, i, rng);
    else sedge(ctx, i, rng);
    ctx.restore();
  }
  const atlas = new T.CanvasTexture(c);
  atlas.colorSpace = T.SRGBColorSpace;
  atlas.flipY = false;
  atlas.anisotropy = 4;
  return atlas;
}
const vertexShader = `
  attribute vec3 anchor;
  attribute vec4 growth;
  uniform float uTime;
  varying vec2 leaf;
  varying vec3 tint;
  varying float depth,reed;
  void main(){
    vec3 base=(modelMatrix*vec4(anchor,1.)).xyz;
    reed=step(12.,growth.z);
    vec2 look=normalize(cameraPosition.xz-base.xz+vec2(.00001));
    vec2 axis=vec2(look.y,-look.x);
    float x=position.x;
    float y=position.y;
    float rustle=.048*sin(uTime*2.+base.z*.54+growth.w*3.)+.016*sin(uTime*3.3+base.z);
    vec3 p=base+vec3(0.,growth.x*(y-.079),0.);
    p.xz+=axis*(x*growth.y+rustle*y*y*(1.+reed*.91));
    float cell=floor(growth.z);
    leaf=(vec2(mod(cell,4.),floor(cell*.25))+.007+vec2(x+.5,1.-y)*.986)*.25;
    tint=mix(vec3(.56,.63,.8),vec3(1.33,1.16,1.03),growth.w)*(.61+.68*y);
    vec4 view=viewMatrix*vec4(p,1.);
    depth=length(view.xyz);
    gl_Position=projectionMatrix*view;
  }
`;
const fragmentShader = `
  uniform sampler2D uAtlas;
  uniform float uDistance;
  uniform vec3 uLight,uFog;
  varying vec2 leaf;
  varying vec3 tint;
  varying float depth,reed;
  void main(){
    vec4 twig=texture2D(uAtlas,leaf,-.49);
    float alpha=twig.a;
    float coverage=mix(.125,.046,min(1.,depth/130.));
    alpha=smoothstep(coverage,.76,alpha);
    if(alpha<.037)discard;
    float fog=smoothstep(14.,uDistance,depth);
    vec3 color=mix(twig.rgb*tint*uLight*mix(1.0,.64,reed),uFog,.87*fog);
    gl_FragColor=vec4(color,alpha*(1.-smoothstep(.77*uDistance,uDistance,depth)));
    #include <tonemapping_fragment>
    #include <colorspace_fragment>
  }
`;

const projected = `
  attribute vec3 anchor;
  attribute vec4 growth;
  attribute vec2 grade;
  uniform vec2 uLean;
  varying vec2 leaf;
  varying vec2 plane;
  varying float coverage;
  void main(){
    vec3 base=(modelMatrix*vec4(anchor,1.)).xyz;
    vec2 axis=normalize(vec2(uLean.y,-uLean.x));
    float h=growth.x;
    float cell=growth.z;
    vec2 p=position.xy;
    vec2 shift=h*uLean*p.y+axis*p.x*growth.y;
    float d=distance(base,cameraPosition);
    plane=p;
    vec3 world=base+vec3(shift.x,.015+dot(shift,grade),shift.y);
    vec2 uv=vec2(p.x+.5,1.-p.y);
    leaf=(vec2(mod(cell,4.),floor(cell*.25))+.007+uv*.986)*.25;
    coverage=(1.-smoothstep(104.,198.,d));
    gl_Position=projectionMatrix*viewMatrix*vec4(world,1.);
  }
`;
const shadow = `
  uniform sampler2D uAtlas;
  uniform float uCast;
  varying vec2 leaf,plane;
  varying float coverage;
  void main(){
    float root=max(0.,1.-length(plane*vec2(2.8,4.6)));
    float twig=texture2D(uAtlas,leaf,.69).a;
    float contact=coverage*(twig*(1.-.47*plane.y)+root*.65);
    if(contact<.04)discard;
    gl_FragColor=vec4(.155,.228,.347,contact*uCast);
  }
`;

// Use the four vertices of each snow patch. The banks may be slanted and
// have a different width at either end. Avoid the river and the track itself.
export function wetlands() {
  let material, shade, grove, winter;
  const uniforms = {
    uTime: { value: 0 },
    uDistance: { value: 690 },
    uLight: { value: new T.Color() },
    uFog: { value: new T.Color() },
    uAtlas: { value: null },
  };
  function prepare() {
    if (!material) {
      uniforms.uAtlas.value = canopy();
      uniforms.uCast = { value: 0.3 };
      uniforms.uLean = { value: new T.Vector2() };
      shade = new T.ShaderMaterial({
        name: 'Winter shadows',
        uniforms,
        vertexShader: projected,
        fragmentShader: shadow,
        depthWrite: false,
        transparent: true,
        forceSinglePass: true,
        side: T.DoubleSide,
      });
      grove = alders(stream(49615));
      material = new T.ShaderMaterial({
        name: 'Winter willows',
        uniforms,
        vertexShader,
        fragmentShader,
        alphaToCoverage: true,
        side: T.DoubleSide,
      });
      winter = { atlas: uniforms.uAtlas.value, bark: grove.bark, willows: material, shade };
    }
    return winter;
  }
  function add(group, id, small, shortRide, halt) {
    if (group.userData.road[0]) return;
    const ground = group.children.find((mesh) => mesh.material?.name === 'Snow');
    if (!ground) return;
    prepare();
    const p = ground.geometry.attributes.position;
    const random = stream(Math.imul(id + 115, 1924531));
    const points = [],
      traits = [],
      slopes = [],
      roots = [[], [], []];
    const road = group.userData.road;
    // Thin reeds only on the short platform and the feeding ground
    // opposite. Project onto the local rail so this works on a curve,
    // at a cell boundary and with the journey reversed.
    const nearHalt = Math.abs(id * 160 + 80 - halt) < 139;
    function cleared(x, y) {
      if (!nearHalt) return false;
      const j = Math.max(0, Math.min(20, Math.round((x - road[1]) / 8)));
      const k = 1 + 6 * j,
        dx = x - road[k],
        dy = y - road[k + 1];
      const along = id * 160 + j * 8 + dx * road[k + 4] - dy * road[k + 3];
      return Math.abs(along - halt) < 45 && Math.abs(dx * road[k + 3] + dy * road[k + 4]) < 18;
    }
    let near, isTree;
    function plant(i, t, v, style, h, w) {
      const u = Math.min(t, v),
        a = t - u,
        b = v - u,
        c = 1 - Math.max(t, v);
      const x = c * p.getX(i) + a * p.getX(i + 1) + u * p.getX(i + 2) + b * p.getX(i + 3);
      const y = c * p.getY(i) + a * p.getY(i + 1) + u * p.getY(i + 2) + b * p.getY(i + 3);
      const z = c * p.getZ(i) + a * p.getZ(i + 1) + u * p.getZ(i + 2) + b * p.getZ(i + 3);
      if (isTree && style < 7 && h >= 4 && random() < (small ? 0.3 : 0.52)) {
        const angle = random() * 6.283;
        if (!cleared(x, y)) roots[style % 3].push(x, y, z, h * 0.94, angle);
        return;
      }
      const m = t > v ? i + 1 : i + 3;
      const ax = p.getX(i + 2) - p.getX(i),
        ay = p.getY(i + 2) - p.getY(i),
        az = p.getZ(i + 2) - p.getZ(i);
      const bx = p.getX(m) - p.getX(i),
        by = p.getY(m) - p.getY(i),
        bz = p.getZ(m) - p.getZ(i);
      const det = ax * by - ay * bx;
      if (Math.abs(det) < 0.0001) return;
      const tone = random();
      if (cleared(x, y)) return;
      slopes.push((az * by - bz * ay) / det, (bx * az - ax * bz) / det);
      points.push(x, y, z);
      traits.push(h, h * w, style, tone);
    }
    for (let i = 0; i < p.count; i += 4) {
      const low = p.getZ(i),
        high = p.getZ(i + 3);
      const width = Math.abs(p.getY(i) - p.getY(i + 3));
      if (width < 1.86 || high > -1.05 || low < -1.81) continue;
      const x = id * 160 + p.getX(i),
        y = p.getY(i);
      const j = Math.max(0, Math.min(20, Math.round((p.getX(i) - road[1]) / 8)));
      const offset = Math.abs(y - road[2 + 6 * j]);
      near = offset < 74;
      isTree = offset < 41 && width < 85;
      const forest =
        Math.sin(0.0092 * x + y * 0.021) +
        0.58 * Math.cos(x * 0.038 + y * 0.122) +
        0.23 * Math.sin(x * 0.082 + y * 0.481);
      const grasses = 0.59 + 0.39 * Math.sin(x * 0.134 + y * 0.12) + 0.41 * Math.cos(x * 0.082 - y * 0.04);
      if (width < 3.94) {
        for (let k = 0; k < grasses * (small ? 5 : 11); k++)
          plant(i, random(), random(), 12 + Math.floor(4 * random()), 0.23 + random() ** 2 * 0.73, 1.09);
        continue;
      }
      if (width > 115 || high < -1.8) {
        for (let k = 0; k < 3 + 11 * random() + Math.max(0, forest * 14); k++) {
          plant(i, random(), random(), Math.floor(random() * 11), 4.2 + 10 * random(), 1.12 + random() * 0.3);
        }
        continue;
      }
      if (near) {
        for (let k = 0; k < grasses * (small ? 5 : 9); k++) {
          const center = random(),
            clump = random(),
            height = 0.29 + 0.87 * clump;
          for (let n = 0; n < 3; n++)
            plant(
              i,
              random(),
              center + (random() - 0.5) * 0.043,
              12 + Math.floor(4 * random()),
              height * (0.26 + random()),
              1.04 + random(),
            );
        }
      }
      if ((!shortRide || offset > 29) && (forest > 0.33 || random() < 0.061)) {
        const count = Math.max(1, Math.floor(forest * 2.6));
        const v = 0.18 + random() * 0.64;
        for (let k = 0; k < count; k++)
          plant(
            i,
            random(),
            v + (random() - 0.5) * 0.25,
            Math.floor(random() * 7),
            3.1 + random() * 7.7,
            0.68 + random() * 0.54,
          );
      }
      for (let k = 0; k < Math.max(0, forest + grasses) * 2; k++)
        plant(
          i,
          random(),
          random(),
          7 + Math.floor(random() * 5),
          1.2 + random() * 3.4,
          1.22 + random() * 0.6,
        );
    }
    if (!points.length) return;
    const geometry = new T.InstancedBufferGeometry();
    geometry.setAttribute(
      'position',
      new T.Float32BufferAttribute([-0.5, 0, 0, 0.5, 0, 0, 0.5, 1, 0, -0.5, 1, 0], 3),
    );
    geometry.setIndex([0, 1, 2, 0, 2, 3]);
    geometry.setAttribute('anchor', new T.InstancedBufferAttribute(new Float32Array(points), 3));
    geometry.setAttribute('growth', new T.InstancedBufferAttribute(new Float32Array(traits), 4));
    geometry.setAttribute('grade', new T.InstancedBufferAttribute(new Float32Array(slopes), 2));
    geometry.instanceCount = points.length / 3;
    const mesh = new T.Mesh(geometry, material);
    const cast = new T.Mesh(geometry, shade);
    cast.userData.shared = true;
    geometry.computeBoundingSphere();
    const bounds = new T.Box3().setFromBufferAttribute(geometry.attributes.anchor);
    bounds.getBoundingSphere(geometry.boundingSphere);
    geometry.boundingSphere.radius += 46;
    group.add(mesh, cast);
    grove.add(group, roots);
    group.userData.cast = cast;
  }
  function light(shift, time, sky, scene, sun, chunks, sector) {
    if (!material) return;
    uniforms.uTime.value = time;
    const dir = sun.position,
      target = sun.target.position;
    uniforms.uLean.value
      .set(target.x - dir.x, target.z - dir.z)
      .multiplyScalar(1 / Math.max(27, dir.y - target.y));
    uniforms.uCast.value = Math.min(0.45, sun.intensity * 0.18);
    chunks.forEach((group, id) => {
      if (group.userData.cast) group.userData.cast.visible = Math.abs(id - sector) < 2 && sky !== 2;
    });
    uniforms.uDistance.value = scene.fog.far;
    uniforms.uLight.value
      .copy(sun.color)
      .multiplyScalar(sun.intensity * 0.41)
      .addScalar(sky === 2 ? 0.051 : 0.28);
    uniforms.uFog.value.copy(scene.fog.color).multiplyScalar(0.6);
  }
  return { add, light, prepare };
}
