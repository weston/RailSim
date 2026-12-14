import * as T from 'three';
import { mirror, reflected } from './reflect.js';

// Local XY are metres from the 36 km point looking south. The raster
// follows the slight bearing of the crossing and stays fixed on return.
const common = `
uniform sampler2D uTide;
uniform vec2 uSize;
uniform float uTime,uNight,uWet,uGold,uMist,uCentre,uAlong,uTracks;
uniform vec3 uSun,uLight,uFog;
varying vec3 vPoint,vEye;
float hash(vec2 p){
  vec3 q=fract(p.xyx*vec3(.1031,.11369,.13787));
  q+=dot(q,q.yzx+19.19);
  return fract((q.x+q.y)*q.z);
}
float noise2(vec2 p){
  vec2 i=floor(p),f=fract(p);
  f=f*f*(3.-2.*f);
  return mix(mix(hash(i),hash(i+vec2(1.,0.)),f.x),
     mix(hash(i+vec2(0.,1.)),hash(i+1.),f.x),f.y);
}
float shore(vec2 p){
  vec2 coord=vec2(387.4,461.2)+vec2(.00424,.03146)*p.x+vec2(.03146,-.00424)*p.y;
  vec2 dem=texture2D(uTide,coord/uSize).rg;
  return dot(dem,vec2(65280.,255.));
}
float rail(float x){
  return 35.+clamp((x+2800.)*.01,0.,37.)-clamp((x-4800.)*.01,0.,37.);
}
float underDeck(vec2 p,float surface){
  float skew=(rail(p.x)+11.-surface)*.4375;
  float lateral=abs(p.y-uAlong*(skew+uTracks));
  float shadow=1.-smoothstep(10.,16.,lateral);
  return shadow*smoothstep(-5760.,-5730.,p.x)*(1.-smoothstep(8770.,8800.,p.x))*(1.-.82*uWet);
}
float heightAt(vec2 p){
  float h=shore(p);
  float cover=rail(p.x);
  float radius=abs(p.y);
  float coast=smoothstep(25.,239.,radius);
  float ends=1.-smoothstep(10.,500.,min(p.x+5760.,8800.-p.x));
  float safe=min(h,cover-10.);
  float lift=mix(safe,h,coast);
  float bank=(1.-smoothstep(37.,254.,radius))*ends;
  return mix(lift-1.65*exp(-h*.47),cover-1.15,bank);
}
`;
const project = `
  vec4 world=modelMatrix*vec4(pos,1.);
  vEye=cameraPosition-world.xyz;
  gl_Position=projectionMatrix*viewMatrix*world;
`;
const landVertex =
  common +
  `
void main(){
  vec3 pos=position;
  vec2 p=pos.xy+vec2(uCentre,0.);
  pos.z=heightAt(p)-580.*smoothstep(3600.,5540.,length(pos.xy));
  vPoint=vec3(p,pos.z);
` +
  project +
  '}';
const waterVertex =
  common +
  `
uniform mat4 uReflect;
varying vec4 vProjected;
void main(){
  vec3 pos=position;
  vPoint=pos+vec3(uCentre,0.,0.);
  vProjected=uReflect*modelMatrix*vec4(pos,1.);
` +
  project +
  '}';
const finish = `
  gl_FragColor=vec4(color,1.);
  #include <tonemapping_fragment>
  #include <colorspace_fragment>
}
`;

const air = `
float haze(float d){
  float reach=mix(mix(9840.,3150.,uWet),458.,uMist);
  return 1.-exp(-d/reach);
}
vec3 shaded(vec3 color,vec3 n){
  vec3 ambient=mix(vec3(.29,.37,.48),vec3(.35,.25,.21),uGold);
  return color*(uLight*max(0.,dot(uSun,n)) + ambient*(1.-.93*uNight));
}
`;
const landFragment =
  common +
  air +
  `
uniform sampler2D uFields,uStones,uRoad,uDistricts;
void main(){
  vec2 p=vPoint.xy;
  vec3 n=normalize(cross(dFdx(vEye),dFdy(vEye)));
  float h=vPoint.z;
  float b=noise2(p*.0187);
  float shrubby=noise2(p*.178);
  float rocky=noise2(p*.071);
  float forest=.44*b+.34*shrubby+.22*rocky;
  float steep=1.-n.y;
  vec3 green=mix(vec3(.026,.061,.032),vec3(.099,.139,.064),smoothstep(.16,.91,forest));
  vec3 stone=mix(vec3(.146,.122,.119),vec3(.31,.284,.227),rocky);
  vec3 grass=texture2D(uFields,p*.064).rgb;
  vec3 sand=texture2D(uStones,p*.092).rgb;
  vec3 asphalt=texture2D(uRoad,p*.074).rgb;
  float waterline=max(1.-smoothstep(.57,2.1+1.9*b,h),smoothstep(.16,.46,steep+.1*rocky));
  vec3 albedo=mix(green*(.51+grass*2.7),stone*(.62+1.5*sand),waterline);
  albedo*=.64+.3*shrubby+.32*noise2(p*.55)+.2*noise2(p*1.3);
  float district=texture2D(uDistricts,(p+vec2(6144.,2048.))/vec2(16384.,4096.)).r;
  float shops=step(4750.,p.x)*(1.-step(7720.,p.x))*step(58.,p.y)*(1.-step(1000.,p.y));
  vec2 field=vec2(mod(p.x+5760.,640.)-6.5,p.y);
  vec2 lanes=mix(vec2(19.,16.),vec2(64.,43.),shops);
  vec2 offset=mix(field,vec2(p.x,p.y-62.5),shops);
  vec2 street=abs(fract(offset/lanes+.5)-.5)*lanes;
  float corner=min(street.x,street.y);
  float pavement=1.-smoothstep(1.7,2.4,corner*(1.-.27*shops));
  vec3 earth=mix(vec3(.095,.124,.061),vec3(.22,.202,.158),rocky)*(.55+grass*2.);
  vec3 yard=mix(earth,vec3(.146,.158,.153)+.56*sand,shops);
  yard=mix(yard,asphalt*.6+vec3(.057,.061,.067),pavement);
  float contact=smoothstep(0.,3.4+shops,corner);
  yard*=1.-.48*smoothstep(.81,.97,district)*contact;
  float coverage=smoothstep(.16,.48,district)*smoothstep(.29,1.4,h)*(1.-smoothstep(11.,16.,h));
  albedo=mix(albedo,yard,coverage);
  albedo*=1.-underDeck(p,h)*.48;
  albedo*=.56+.44*smoothstep(.15,1.7,h);
  float breaker=1.-smoothstep(.037,.31+.15*sin(uTime*1.7+p.x*.11+p.y*.07),h);
  albedo+=vec3(.18,.2,.19)*breaker*(.15+.85*shrubby);
  vec3 color=shaded(albedo,n);
  color=mix(color,uFog,haze(length(vEye)));
` +
  finish;

const waterFragment =
  common +
  air +
  `
uniform sampler2D uSeaFrame;
uniform float uMirror;
varying vec4 vProjected;
void main(){
  vec2 p=vPoint.xy;
  float d=length(vEye);
  vec3 viewDir=normalize(vEye);
  float wind=uTime;
  float amplitude=1.+.65*uWet;
  float wide=noise2(p*vec2(.012,.034)+wind*.04);
  float small=noise2(p*vec2(.089,.261)+vec2(.023,-.29)*wind);
  float fine=noise2(p*vec2(.63,.93)+vec2(.19,-.31)*wind);
  float w=(small-.5)*.26+(wide-.5)*.24;
  float ripples=(fine-.5)*.25*(1.-smoothstep(220.,1750.,d));
  vec2 wave=vec2(w*.51+ripples*.37, (wide-.53)*.12+(small-.5)*.25+ripples);
  vec3 n=normalize(vec3(wave.x*amplitude*uAlong,1.,-wave.y*amplitude*uAlong));
  vec3 reflection=reflect(-viewDir,n);
  float falloff=clamp(dot(n,viewDir),0.,1.);
  float fresnel=.032+.82*pow(1.-falloff,4.3);
  float spec=max(dot(uSun,reflection),.00001);
  float broad=pow(spec,22.);
  float sun=pow(spec,390.)+3.1*pow(spec,2400.);
  float shallows=smoothstep(.03,2.1,shore(p));
  vec3 water=mix(vec3(.004,.026,.051),vec3(.009,.116,.143),.23*wide+.11*small+shallows*.65);
  water*=.76+wide*.31+small*.16;
  float shadow=underDeck(p,0.);
  water*=mix(1.,.37,shadow);
  vec3 deep=shaded(water,n);
  vec3 sky=mix(uFog,vec3(.087,.247,.464)*(1.-.94*uNight),smoothstep(-.06,.75,reflection.y));
  if(uMirror>.5 && vProjected.w>0.){
    vec2 screen=vProjected.xy/vProjected.w*.5+.5;
    vec2 nearEdge=min(screen,1.-screen);
    float border=smoothstep(0.,.037,min(nearEdge.x,nearEdge.y));
    vec2 distort=vec2(wave.x*.071,wave.y*.183)*(1.+.8*uWet);
    vec4 local=texture2D(uSeaFrame,screen+distort);
    float blend=border*local.a;
    sky=mix(sky,local.rgb*(.76+.28*uNight),blend);
    fresnel=mix(fresnel,clamp(fresnel+.32,.0,.79),blend*.91);
    sun*=1.-blend;
  }
  vec3 color=mix(deep,sky,fresnel);
  color+=uLight*(.38*broad+sun*4.2)*(1.-uWet)*(1.-.92*shadow);
  color=mix(color,uFog,haze(d));
` +
  finish;

// Hull wash stays with the ship. Foam is advected toward the stern, then
// opens into a pair of divergent waves and a narrow propeller race.
const wakeVertex =
  common +
  `
void main(){
  vec3 pos=position;
  vPoint=pos;
` +
  project +
  '}';
const wakeFragment =
  common +
  air +
  `
uniform float uBow;
void main(){
  float d=length(vEye);
  vec2 p=vPoint.xy;
  float x=uBow-p.x, y=abs(p.y), t=8.*uTime;
  float w=noise2(p*vec2(.36,.54)+vec2(t*.33,-t*.014));
  float s=noise2(p*.143+vec2(t*.12,0.));
  float hull=smoothstep(-1.,21.,x)*uBow*.17;
  float along=x-2.*uBow;
  float converge=hull*(1.-smoothstep(-4.,18.,along));
  float race=1.-smoothstep(2.,7.+max(0.,along)*.062,abs(y-converge));
  float edge=abs(y-x*.26-2.*s);
  float wave=1.-smoothstep(0.,2.+x*.043,edge);
  float foamy=race*(.38+.6*smoothstep(-10.,14.,along));
  float white=foamy+wave*(.35+w)+.16*(1.-smoothstep(0.,18.,edge));
  float shorten=(1.-smoothstep(50.,198.,along))*smoothstep(-2.,8.,x);
  float fade=1.-smoothstep(1830.,2700.,d);
  float power=clamp(white*shorten*(.65*w+.72*s),0.,.89)*fade;
  vec3 color=mix(shaded(vec3(.56,.74,.77),vec3(0.,1.,0.)),uFog,haze(d));
  gl_FragColor=vec4(color,power);
  #include <tonemapping_fragment>
  #include <colorspace_fragment>
}`;

export function archipelago(data, scene, base) {
  const texture = new T.DataTexture(data.data, data.width, data.height, T.RGFormat);
  texture.needsUpdate = true;
  texture.magFilter = texture.minFilter = T.LinearFilter;
  const uniforms = {};
  const set = (k, value) => (uniforms[k] = { value });
  set('uTide', texture);
  set('uFields', base.find((m) => m.name === 'Grass').map);
  set('uStones', base.find((m) => m.name === 'Ballast').map);
  set('uRoad', base.find((m) => m.name === 'Highway').map);
  set('uTracks', 0);
  const districts = new T.DataTexture(new Uint8Array(2048 * 512), 2048, 512, T.RedFormat);
  districts.magFilter = districts.minFilter = T.LinearFilter;
  set('uDistricts', districts);
  function develop(areas) {
    const data = districts.image.data;
    for (const area of areas)
      for (const [x, y, , kind] of area.lots) {
        const u = (x + 6144) / 8 - 0.5,
          v = (y + 2048) / 8 - 0.5;
        const radius = kind === 3 ? 9 : 5;
        for (let j = Math.floor(v - radius); j <= v + radius; j++)
          for (let i = Math.floor(u - radius); i <= u + radius; i++) {
            const d = Math.hypot((i - u) * (kind === 3 ? 0.77 : 1), j - v);
            const mask = 1 - T.MathUtils.smoothstep(d, kind === 3 ? 2 : 0.7, radius);
            const at = j * 2048 + i;
            data[at] = Math.max(data[at], Math.floor(255 * mask));
          }
      }
    districts.needsUpdate = true;
  }
  set('uSize', new T.Vector2(data.width, data.height));
  for (const key of ['uTime', 'uNight', 'uWet', 'uGold', 'uMist', 'uCentre', 'uAlong']) set(key, 0);
  const sun = new T.Vector3(),
    light = new T.Color(),
    fog = new T.Color();
  set('uSun', sun);
  set('uLight', light);
  set('uFog', fog);
  const group = new T.Group();
  const bed = new T.Group();
  group.add(bed);
  function plane(x, y, vertexShader, fragmentShader) {
    const material = new T.ShaderMaterial({ uniforms, vertexShader, fragmentShader });
    const surface = new T.Mesh(new T.PlaneGeometry(12160, 12736, x, y), material);
    surface.frustumCulled = false;
    bed.add(surface);
    return surface;
  }
  const reflection = mirror(scene, uniforms);
  plane(380, 398, landVertex, landFragment).layers.enable(reflected);
  plane(8, 8, waterVertex, waterFragment);
  function sync(d, run) {
    bed.position.x = 160 * Math.floor((d - 36000) / 160);
    uniforms.uCentre.value = bed.position.x;
    uniforms.uAlong.value = run.reverse ? -1 : 1;
    uniforms.uTracks.value = run.tracks === 2 ? 6 : 0;
  }
  function paint(run, time, source, haze) {
    uniforms.uTime.value = time;
    uniforms.uNight.value = +(run.sky === 2);
    uniforms.uGold.value = +(run.sky === 1);
    uniforms.uWet.value = +(run.sky === 3);
    uniforms.uMist.value = +(run.sky === 4);
    sun.subVectors(source.position, source.target.position).normalize();
    light.copy(source.color).multiplyScalar(source.intensity * 0.61);
    fog.copy(haze.color).multiplyScalar(run.sky === 2 ? 0.67 : run.sky === 4 ? 0.72 : 0.39);
  }
  function wake(bow) {
    const surface = new T.PlaneGeometry(344, 214).translate(-106, 0, 0.16);
    const material = new T.ShaderMaterial({
      uniforms: { ...uniforms, uBow: { value: bow } },
      vertexShader: wakeVertex,
      fragmentShader: wakeFragment,
      transparent: true,
      depthWrite: false,
    });
    const mesh = new T.Mesh(surface, material);
    mesh.renderOrder = 1;
    return mesh;
  }
  return { group, sync, light: paint, reflection, wake, develop };
}
