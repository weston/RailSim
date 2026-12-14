import * as T from 'three';
import { snowing } from './weather.js';

// A moving window of a seeded three-dimensional field. The origin shift
// is cancelled modulo the cell size, so a stationary flake keeps its
// place when the railway streams the next 160 metres into view.
const vertexShader = `
  attribute vec2 variant;
  uniform float uOrigin,uHeight,uTime,uNight,uStorm;
  uniform vec3 uLead,uAxis;
  varying float brightness,alpha;
  varying vec2 direction;
  void main(){
    float large=variant.x*variant.x;
    float seed=variant.y;
    float fall=.54+.91*large+seed*.42;
    float flicker=sin(uTime*1.28+seed*93.);
    float drift=uTime*(1.47+uStorm*1.68+seed);
    vec3 wind=vec3(.51*drift+flicker*.33,-uTime*fall,drift+cos(uTime*.97+seed*215.)*.51);
    vec3 cells=vec3(54.,28.,54.);
    vec3 local=mod(position+wind-vec3(uOrigin,0.,0.)-cameraPosition+.5*cells,cells)-.5*cells;
    vec3 p=cameraPosition+local;
    float proximity=length(local);
    float fade=(1.-smoothstep(17.,27.,proximity))*smoothstep(.49,1.65,proximity);
    vec3 delta=p-uLead;
    float along=dot(delta,uAxis);
    float side=abs(dot(delta.xz,vec2(-uAxis.z,uAxis.x)));
    // Leave the cab and vestibules clear as the camera walks along the aisle.
    float shell=1.-smoothstep(1.63,1.95,side);
    float room=(1.-smoothstep(-.6,.6,along))*(1.-smoothstep(4.,4.36,delta.y));
    float lamp=(1.-smoothstep(1.,5.,length(vec2(side,delta.y-2.9))))*
               smoothstep(-1.,2.,along)*(1.-smoothstep(12.,35.,along));
    fade*=1.-shell*room;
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
const fragmentShader = `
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
export function flurries(scene) {
  const n = 24000;
  let state = 447;
  const random = () => ((state = (Math.imul(1664525, state) + 1013904223) | 0) >>> 0) / 4294967296;
  const geometry = new T.BufferGeometry();
  geometry.setAttribute(
    'position',
    new T.BufferAttribute(
      Float32Array.from({ length: n * 3 }, (_, i) => random() * (i % 3 === 1 ? 28 : 54)),
      3,
    ),
  );
  geometry.setAttribute('variant', new T.BufferAttribute(Float32Array.from({ length: n * 2 }, random), 2));
  const uniforms = {
    uTime: { value: 0 },
    uNight: { value: 0 },
    uStorm: { value: 0 },
    uHeight: { value: 0 },
    uOrigin: { value: 0 },
    uLead: { value: new T.Vector3() },
    uAxis: { value: new T.Vector3() },
  };
  const material = new T.ShaderMaterial({
    name: 'Snow flurries',
    vertexShader,
    fragmentShader,
    uniforms,
    transparent: true,
    depthWrite: false,
  });
  const snow = new T.Points(geometry, material);
  snow.renderOrder = 4;
  snow.visible = false;
  snow.frustumCulled = false;
  scene.add(snow);
  const size = new T.Vector2();
  snow.onBeforeRender = (renderer) => (uniforms.uHeight.value = renderer.getDrawingBufferSize(size).y);
  return {
    hide: () => (snow.visible = false),
    update(shift, elapsed, compact, position, pose) {
      const storm = snowing(shift);
      snow.visible = true;
      geometry.setDrawRange(
        0,
        Math.floor((compact ? 0.56 : 1) * (storm ? n : shift.sky === 2 ? 4140 : 1680)),
      );
      uniforms.uOrigin.value = (Math.floor(position / 160) * 160) % 54;
      uniforms.uTime.value = elapsed;
      uniforms.uNight.value = shift.sky === 2 ? 1 : 0;
      uniforms.uStorm.value = storm ? 1 : 0;
      uniforms.uLead.value.set(pose[15], pose[17], -pose[16]);
      uniforms.uAxis.value.set(pose[3], pose[5], -pose[4]);
    },
  };
}
