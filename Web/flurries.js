import * as T from 'three';
import { raining, snowing } from './weather.js';
import { bands } from './underground.js';

// A moving window of a seeded three-dimensional field. The origin shift
// is cancelled modulo the cell size, so a stationary flake keeps its
// place when the railway streams the next 160 metres into view.
const carLimit = 6;
const field = `
  attribute vec2 variant;
  uniform float uOrigin,uHeight,uTime,uNight,uStorm;
  uniform vec3 uLead,uAxis;
  uniform float uMetres,uSpeed;
  uniform vec2 uHoles[15],uShape;
  uniform int uCount;
  uniform mat4 uRooms[${carLimit}];
  varying float brightness,alpha;
  vec3 localPoint(vec3 wind){
    vec3 cells=vec3(54.,28.,54.);
    return mod(position+wind-vec3(uOrigin,0.,0.)-cameraPosition+.5*cells,cells)-.5*cells;
  }
  float exposure(vec3 p){
    float along=uMetres+dot(p-uLead,uAxis);
    int band=int(clamp(floor(along/160.)+7.,0.,14.));
    vec2 portal=uHoles[band];
    float depth=min(along-portal.x,portal.y-along);
    float visible=1.-smoothstep(-1.,.35,depth);
    // Convert back to the Z-up railway frame, then into each coach.
    vec4 rail=vec4(p.x,-p.z,p.y,1.);
    for(int i=0;i<${carLimit};++i){
      if(i>=uCount) break;
      vec3 q=(uRooms[i]*rail).xyz;
      float end=max(q.x,-uShape.x-q.x)-.31;
      float shell=max(end,max(abs(q.y)-uShape.y,q.z-4.32));
      visible*=smoothstep(-.05,.18,shell);
    }
    return visible;
  }
`;
const snowVertex =
  field +
  `
  varying vec2 direction;
  void main(){
    float large=variant.x*variant.x;
    float seed=variant.y;
    float fall=.54+.91*large+seed*.42;
    float flicker=sin(uTime*1.28+seed*93.);
    float drift=uTime*(1.47+uStorm*1.68+seed);
    vec3 wind=vec3(.51*drift+flicker*.33,-uTime*fall,drift+cos(uTime*.97+seed*215.)*.51);
    vec3 local=localPoint(wind);
    vec3 p=cameraPosition+local;
    float proximity=length(local);
    float fade=(1.-smoothstep(17.,27.,proximity))*smoothstep(.49,1.65,proximity);
    vec3 delta=p-uLead;
    float along=dot(delta,uAxis);
    float side=abs(dot(delta.xz,vec2(-uAxis.z,uAxis.x)));
    float lamp=(1.-smoothstep(1.,5.,length(vec2(side,delta.y-2.9))))*
               smoothstep(-1.,2.,along)*(1.-smoothstep(12.,35.,along));
    fade*=exposure(p);
    alpha=(.43+.38*large+.12*flicker)*fade;
    brightness=(.91+large*.35)*mix(1.,.18,uNight)+lamp*uNight;
    vec4 view=viewMatrix*vec4(p,1.);
    gl_Position=projectionMatrix*view;
    float pixels=(.011+.032*large)*uHeight*projectionMatrix[1][1]/max(1.,-view.z);
    gl_PointSize=clamp(pixels,1.1,17.);
    alpha*=smoothstep(.1,1.45,pixels);
    direction=normalize(vec2(.63+.31*flicker,-fall));
  }
`;
const snowFragment = `
  varying float brightness,alpha;
  varying vec2 direction;
  void main(){
    vec2 off=gl_PointCoord*2.-1.;
    float across=dot(direction,off);
    float d=dot(off,off)+across*across*1.56;
    float fall=alpha*(1.-smoothstep(.16,.95,d));
    if(fall<.014)discard;
    gl_FragColor=vec4(vec3(.93,.975,1.)*brightness,fall);
    #include <tonemapping_fragment>
    #include <colorspace_fragment>
  }
`;
const rainVertex =
  field +
  `
  void main(){
    float seed=variant.x;
    float head=variant.y;
    vec3 wind=vec3(1.38+seed, -9.3-3.7*seed, 1.95);
    vec3 local=localPoint(uTime*wind);
    float distanceToEye=length(local);
    float fade=smoothstep(.7,2.8,distanceToEye)*(1.-smoothstep(16.,27.,distanceToEye));
    vec3 p=cameraPosition+local;
    // A short exposure gives drops a horizontal streak as the train
    // passes them. Limit the length at high speed and near the glass.
    vec3 relative=wind-uAxis*uSpeed;
    float shutter=min(.022,(.16+.032*distanceToEye)/length(relative));
    p+=relative*(head-.5)*shutter;
    alpha=(.12+.29*seed)*fade*(.42+.58*head)*exposure(p);
    brightness=.89+.33*seed;
    gl_Position=projectionMatrix*viewMatrix*vec4(p,1.);
  }
`;
const rainFragment = `
  varying float brightness,alpha;
  void main(){
    if(alpha<.009)discard;
    gl_FragColor=vec4(vec3(.72,.835,1.)*brightness,alpha);
    #include <tonemapping_fragment>
    #include <colorspace_fragment>
  }
`;

function particles(scene, uniforms, wet) {
  const n = wet ? 7900 : 24000,
    stride = wet ? 2 : 1;
  const points = new Float32Array(n * stride * 3);
  const variants = new Float32Array(n * stride * 2);
  let state = 447;
  const random = () => ((state = (Math.imul(1664525, state) + 1013904223) | 0) >>> 0) / 4294967296;
  for (let i = 0; i < n * stride; i += stride) {
    const x = random() * 54,
      y = random() * 28,
      z = random() * 54,
      size = random();
    for (let j = 0; j < stride; j++) {
      const p = i + j;
      points[3 * p] = x;
      points[3 * p + 1] = y;
      points[3 * p + 2] = z;
      variants[2 * p] = size;
      variants[2 * p + 1] = wet ? j : random();
    }
  }
  const geometry = new T.BufferGeometry();
  geometry.setAttribute('position', new T.BufferAttribute(points, 3));
  geometry.setAttribute('variant', new T.BufferAttribute(variants, 2));
  const material = new T.ShaderMaterial({
    name: wet ? 'Rain showers' : 'Snow flurries',
    vertexShader: wet ? rainVertex : snowVertex,
    fragmentShader: wet ? rainFragment : snowFragment,
    uniforms,
    transparent: true,
    depthWrite: false,
  });
  const mesh = wet ? new T.LineSegments(geometry, material) : new T.Points(geometry, material);
  mesh.renderOrder = 4;
  mesh.frustumCulled = false;
  scene.add(mesh);
  const size = new T.Vector2();
  if (!wet)
    mesh.onBeforeRender = (renderer) => (uniforms.uHeight.value = renderer.getDrawingBufferSize(size).y);
  return mesh;
}

export function flurries(scene) {
  const rooms = Array.from({ length: carLimit }, () => new T.Matrix4());
  const center = new T.Vector3();
  const uniforms = {
    uTime: { value: 0 },
    uNight: { value: 0 },
    uStorm: { value: 0 },
    uHeight: { value: 0 },
    uOrigin: { value: 0 },
    uMetres: { value: 0 },
    uSpeed: { value: 0 },
    uLead: { value: new T.Vector3() },
    uAxis: { value: new T.Vector3() },
    uHoles: { value: new Float32Array(30) },
    uShape: { value: new T.Vector2() },
    uRooms: { value: rooms },
    uCount: { value: 0 },
  };
  let rain, snow;
  return (shift, elapsed, compact, pose, coaches, eye) => {
    const wet = raining(shift),
      storm = snowing(shift),
      icy = storm || (!wet && shift?.wetland);
    if (rain) rain.visible = false;
    if (snow) snow.visible = false;
    if (!pose || (!wet && !icy)) return;
    const mesh = wet
      ? (rain ??= particles(scene, uniforms, true))
      : (snow ??= particles(scene, uniforms, false));
    mesh.visible = true;
    const count = mesh.geometry.attributes.position.count;
    const density = wet || storm ? count : shift.sky === 2 ? 4140 : 1680;
    mesh.geometry.setDrawRange(0, 2 * Math.floor(((compact ? 0.56 : 1) * density) / 2));
    const index = Math.floor(pose[1] / 160);
    bands(shift.profile, index, uniforms.uHoles.value);
    uniforms.uOrigin.value = (index * 160) % 54;
    uniforms.uMetres.value = pose[1] - index * 160;
    uniforms.uSpeed.value = pose[2];
    uniforms.uTime.value = elapsed;
    uniforms.uNight.value = shift.sky === 2 ? 1 : 0;
    uniforms.uStorm.value = storm ? 1 : 0;
    uniforms.uLead.value.set(pose[15], pose[17], -pose[16]);
    uniforms.uAxis.value.set(pose[3], pose[5], -pose[4]);
    // Only the carriages intersecting the 27 m particle field are needed.
    // All cars in a consist share the same profile and length.
    let nearby = 0;
    for (const car of coaches) {
      const matrix = car.body.matrix;
      center.set(-car.length * 0.5, 0, 2).applyMatrix4(matrix);
      if (center.distanceToSquared(eye) > (28 + car.length * 0.5) ** 2) continue;
      rooms[nearby++].copy(matrix).invert();
      uniforms.uShape.value.set(car.length, car.width * 1.65);
      if (nearby === carLimit) break;
    }
    uniforms.uCount.value = nearby;
  };
}
