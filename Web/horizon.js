import * as T from 'three';
import { backdrop } from './backdrop.js';
import { daylight } from './underground.js';
import { file } from './files.js';
import { terrainGrid } from './terrain-grid.js';
import { cameraLocation, mercator, readHeights, readPeaks, restorePeaks, skyline } from './geography.js';
import { unpack } from './decode.js';

// Render the distant landscape behind the metre-scale railway, without
// sacrificing precision at the cab's 35 mm near plane. Draw outside in.
// Stretch the rings along the whole railway on short trips. The innermost
// row closes on a line below the tracks, even when flying over a bridge.
function rings(columns, rows) {
  const points = new Float32Array((columns + 1) * (rows + 1) * 3),
    indices = [];
  const step = Math.log(1 + 90000 / 1600) / rows;
  for (let j = 0; j <= rows; j++) {
    const distance = 1600 * Math.expm1(step * (rows - j));
    for (let i = 0; i <= columns; i++) {
      const n = j * (columns + 1) + i,
        angle = ((i % columns) * Math.PI * 2) / columns,
        along = Math.max(-1, Math.min(1, Math.cos(angle) * 1.5));
      points[n * 3] = distance * Math.cos(angle);
      points[n * 3 + 1] = distance * Math.sin(angle);
      points[n * 3 + 2] = along * (1.5 - 0.5 * along * along);
      if (j && i) {
        const before = n - columns - 1;
        indices.push(before - 1, before, n, n, before - 1, n - 1);
      }
    }
  }
  const mesh = new T.BufferGeometry();
  mesh.setAttribute('position', new T.BufferAttribute(points, 3));
  mesh.setIndex(indices);
  return mesh;
}

const common = `
#ifdef HORIZON_PASS
  #include <tonemapping_pars_fragment>
#endif
uniform sampler2D uSky;
uniform vec3 uSun;
uniform vec3 uLight;
uniform vec3 uHaze;
uniform vec3 uZenith;
uniform vec3 uFog;
uniform float uNight,uRain,uMist,uCloud,uGold,uClock,uWinter;
float hash(vec2 v){
  vec3 p=fract(v.xyx*vec3(.1031,.1231,.0973));
  p+=dot(p,p.yzx+33.33);return fract((p.x+p.y)*p.z);
}
float fb(vec2 v){
  vec2 a=floor(v),b=fract(v);b=b*b*(3.-2.*b);
  return mix(mix(hash(a),hash(a+vec2(1,0)),b.x),mix(hash(a+vec2(0,1)),hash(a+1.),b.x),b.y);
}
float phase(float mu){
  return (.012+.66*uGold)*(pow(max(mu,0.),12.)*.55+pow(max(mu,0.),90.));
}
vec3 air(vec3 direction){
  float f=1.-exp(-max(0.,direction.y)*5.7);
  return mix(uHaze,uZenith,f)+phase(dot(direction,uSun))*uLight;
}
// Mesh fog is applied after tone mapping. A matching horizon band keeps
// fully obscured buildings from leaving silhouettes in the storm sky.
vec4 atmosphere(vec3 rgb,vec3 ray){
  // The distant pass is an 8-bit display image. Reflection cameras still
  // need scene-linear light and the main camera uses the usual ACES curve.
  #ifdef HORIZON_PASS
    rgb=sRGBTransferOETF(vec4(ACESFilmicToneMapping(rgb),1.)).rgb;
    vec3 fog=sRGBTransferOETF(vec4(uFog,1.)).rgb;
  #else
    #ifdef TONE_MAPPING
      rgb=toneMapping(rgb);
    #endif
    rgb=linearToOutputTexel(vec4(rgb,1.)).rgb;
    vec3 fog=linearToOutputTexel(vec4(uFog,1.)).rgb;
  #endif
  float layer=smoothstep(.31,.6,max(uMist,uRain))*(1.-smoothstep(.29,.56,abs(ray.y)));
  return vec4(mix(rgb,fog,layer),1.);
}
`;
const skyVertex = `
varying vec3 vDirection;
void main(){
  vDirection=position;
  vec4 clip=projectionMatrix*vec4(mat3(viewMatrix)*position,1.);
  gl_Position=clip.xyww;
}
`;
const skyFragment =
  common +
  `
varying vec3 vDirection;
void main(){
  vec3 ray=normalize(vDirection);
  float angle=dot(ray,uSun);
  vec3 color=air(ray);
  if(ray.y>0.){
    vec3 sampleRay=normalize(vec3(ray.x,ray.y+.02,ray.z));
    vec2 uv=vec2(atan(sampleRay.z,sampleRay.x)*.15915494+.5+uClock*.00045,
                 asin(clamp(sampleRay.y,-1.,1.))*.31830989+.5);
    vec3 hdr=texture2D(uSky,uv).rgb;
    float cloudLight=dot(hdr,vec3(.23,.62,.15));
    float cover=smoothstep(.1,.45,cloudLight);
    vec3 clouds=mix(hdr*vec3(1.02,1.,.99),vec3(cloudLight)*vec3(.78,.89,1.01),.85*uRain);
    clouds=mix(clouds,vec3(.24,.27,.33)*(.46+cloudLight),uRain*.54);
    clouds*=mix(vec3(.98,1.02,1.06),vec3(1.28,.68,.36),uGold);
    clouds*=mix(1.,.016,uNight);
    float cloudMask=clamp((.08+.74*cover)*uCloud,0.,1.)*smoothstep(0.,.11,ray.y);
    color=mix(color,clouds,cloudMask);
    float visible=(1.-uMist)*(1.-uRain*.92)*(1.-uNight);
    color+=visible*uLight*(.12*pow(max(0.,angle),96.)+.3*pow(max(0.,angle),640.)+
      18.*smoothstep(.999961,.999982,angle))*(1.-.67*cover);
    if(uNight>.85){
      vec2 sky=ray.xz/(ray.y+.85)*762.;
      float stars=step(.997,hash(floor(sky)))*max(0.,1.-length(fract(sky)-.5)*3.);
      color+=vec3(.093,.106,.14)*stars*smoothstep(.08,.46,ray.y);
      float moonDot=dot(ray,normalize(vec3(.37,.28,-.78)));
      color+=vec3(.54,.71,.89)*(.17*pow(max(0.,moonDot),139.)+.95*smoothstep(.99996,.999985,moonDot));
    }
  }else {
    color=mix(color,uZenith*.38,smoothstep(0.,.55,-ray.y));
  }
  gl_FragColor=atmosphere(color,ray);
}
`;

const ridgeVertex = `
uniform sampler2D uLand,uSummit;
uniform vec2 uRotation;
uniform vec3 uCentre,uDetail;
uniform vec2 uDetailSize,uUnits;
uniform vec3 uTrain;
uniform float uBase;
uniform vec3 uSpan;
varying vec3 vPoint,vNormalGeo,vGeo;
float terrain(vec2 back){
  vec2 p=uCentre.xy+back*uCentre.z;
  float h=max(0.,texture2D(uLand,p/2048.).r*3060.-12.);
  vec2 nearPixel=uDetail.xy+back*uDetail.z;
  vec2 border=min(nearPixel,uDetailSize-nearPixel);
  float fade=min(border.x,border.y);
  if(fade>0.){
    vec2 v=texture2D(uSummit,nearPixel/uDetailSize).rg;
    h=mix(h,dot(v,uUnits),smoothstep(0.,48.,fade));
  }
  return h;
}
void main(){
  vec2 forward=uRotation;
  vec2 right=vec2(forward.y,-forward.x);
  vec2 xy=position.xy;
  float radius=length(xy);
  if(uSpan.x>0.){
    // The local rail axes are fixed in the geographic survey. Keep the
    // clearance, height samples and normals fixed in this same frame.
    vec2 rail=xy+vec2(position.z*uSpan.x,0.);
    xy=forward*rail.x+right*rail.y;
    radius=length(max(abs(rail)-uSpan.xy,0.));
  }
  vec2 map=vec2(xy.x,-xy.y);
  float h=terrain(map);
  float nstep=70.+min(radius*.004,100.);
  float east=terrain(map+vec2(nstep,0.))-terrain(map-vec2(nstep,0.));
  float south=terrain(map+vec2(0.,nstep))-terrain(map-vec2(0.,nstep));
  vec2 slope=vec2(east,-south)*(-.5/nstep);
  vNormalGeo=vec3(dot(forward,slope),1.,dot(right,slope));
  float base=mix(uBase,h,smoothstep(280.,2100.,radius));
  float drop=radius*radius/12742000.;
  float height=base-uBase-drop;
  height=mix(uSpan.z-36.,height,smoothstep(145.,650.,radius));
  vPoint=vec3(dot(forward,xy),height,dot(right,xy))+(uTrain-cameraPosition);
  vGeo=vec3(map*uCentre.z+uCentre.xy,h);
  vec4 clip=projectionMatrix*vec4(mat3(viewMatrix)*vPoint,1.);
  gl_Position=clip.xyww;
}
`;

const ridgeFragment =
  common +
  `
uniform vec2 uApex;
varying vec3 vPoint,vNormalGeo,vGeo;
void main(){
  vec3 ray=normalize(vPoint);
  vec3 normal=normalize(vNormalGeo);
  float height=vGeo.z;
  float light=max(dot(normal,uSun),0.);
  vec2 uv=vGeo.xy*900.;
  vec2 gullies=uv*.0026+height*.002;
  float broad=fb(gullies);
  float ridge=fb(gullies*3.8+vec2(.98,.23));
  float forest=fb(uv*.063);
  float trees=fb(uv*.29);
  float forestTone=broad*.39+ridge*.31+forest*.20+trees*.10;
  vec3 green=mix(vec3(.016,.036,.031),vec3(.087,.149,.047),smoothstep(.2,.81,forestTone));
  float alpine=smoothstep(1630.,2470.,height+400.*(forestTone-.48));
  float steep=1.-normal.y;
  float rock=smoothstep(.035,.40,steep+.07*ridge);
  float channels=fb(uv*.012+vec2(height*.003,-height*.002));
  vec3 granite=vec3(.135,.111,.111)*(.36+1.18*channels+.13*forest);
  // Wind and meltwater carve radial, tapering snow runs on the cone.
  vec2 cone=(vGeo.xy-uApex)*900.;
  float d=length(cone);
  vec2 downhill=cone/max(d,1.);
  float mask=1.-smoothstep(5200.,8400.,d);
  float run=fb(downhill*27.+broad*.58)*.39+fb(downhill*72.+ridge*.59)*.37+
    fb(downhill*150.+broad*1.9+channels*.53)*.24;
  float runnels=(run-.52)*mask;
  float ice=smoothstep(2060.,2510.,height+520.*(forestTone-.47)+410.*(channels-.53)-steep*1490.+runnels*2640.);
  vec3 slope=mix(green,granite,max(alpine,rock));
  vec3 snow=mix(vec3(.45,.57,.77),vec3(.96,1.,1.04),.33+.67*channels);
  float rime=ice*(.57+.43*smoothstep(.06,.5,channels+.16*trees-.91*steep));
  slope=mix(slope,mix(vec3(.014,.057,.116),vec3(.059,.108,.165),forestTone),mask*.54);
  slope=mix(slope,snow,rime);
  if(uWinter>.01){
    float grove=smoothstep(.24,.68,forestTone+.16*rock);
    vec3 frost=mix(vec3(.12,.11,.1),vec3(.32,.29,.26),ridge);
    slope=mix(slope,mix(snow,frost,grove*.96),uWinter);
  }
  float shadow=.46+.53*smoothstep(.28,.6,fb(uv*.00038+uClock*.001));
  vec3 direct=uLight*light*shadow*(1.-.78*uRain);
  vec3 indirect=mix(vec3(.34,.43,.55),vec3(.38,.27,.25),uGold);
  indirect*=1.-.94*uNight;
  vec3 color=slope*(direct*1.62+indirect)*(.62+.38*normal.y);
  if(height<1.){
    vec3 sea=mix(vec3(.018,.088,.147),uHaze,.08+.3*fb(uv*.00054));
    color=mix(sea*(.53+direct*.44)*(1.-.91*uNight),color,smoothstep(0.,1.,height));
  }
  float hazeLength=mix(mix(33400.,10100.,uRain),1200.,uMist);
  float vDepth=length(vPoint.xz);
  float extinction=(vDepth+1200.)/hazeLength;
  extinction*=1.-.54*smoothstep(340.,3000.,height);
  float aerial=1.-exp(-extinction);
  float haze=smoothstep(53000.,88000.,vDepth);
  vec3 farAir=mix(air(ray),uZenith*vec3(.65,1.04,1.10),.66*(1.-uGold)*(1.-uMist));
  color=mix(color,farAir,max(aerial,haze));
  gl_FragColor=atmosphere(color,ray);
}
`;

export async function highlands() {
  async function highlandMap() {
    const response = await fetch(file('Art/Highlands.bin'));
    if (!response.ok) throw Error('Could not load the mountain survey. Reload to try again.');
    return readHeights(await response.arrayBuffer());
  }
  const [map, slopes] = await Promise.all([highlandMap(), unpack('Peaks.bin')]);
  const peaks = readPeaks(restorePeaks(slopes).buffer);
  function grid(bytes, w, h, format) {
    const m = new T.DataTexture(bytes, w, h, format);
    m.minFilter = m.magFilter = T.LinearFilter;
    m.needsUpdate = true;
    return m;
  }
  const shortHeights = skyline(terrainGrid());
  const japan = grid(shortHeights, 2048, 2048, T.RedFormat);
  const fuji = grid(map.data, map.width, map.height, T.RGFormat);
  for (const peak of peaks.values()) peak.grid = grid(peak.data, peak.width, peak.height, T.RedFormat);
  return { map, japan, fuji, peaks, shortHeights };
}

export function horizon(scene, sky, { map, japan, fuji, peaks, shortHeights }) {
  const uniforms = {};
  const bind = (name, value) => (uniforms[name] = { value });
  // The equirectangular sky drifts through the longitude seam. Allow
  // linear filtering across it, even when looking back after a long run.
  sky.wrapS = T.RepeatWrapping;
  bind('uSky', sky);
  bind('uLand', japan);
  const summit = bind('uSummit', fuji);
  const units = bind('uUnits', new T.Vector2(65280, 255));
  const size = bind('uDetailSize', new T.Vector2(map.width, map.height));
  bind('uApex', new T.Vector2(...map.apex));
  bind('uFog', scene.fog.color);
  const centre = bind('uCentre', new T.Vector3()),
    detail = bind('uDetail', new T.Vector3()),
    anchor = bind('uTrain', new T.Vector3()),
    span = bind('uSpan', new T.Vector3()),
    rotation = bind('uRotation', new T.Vector2()),
    base = bind('uBase', 0),
    sun = bind('uSun', new T.Vector3()),
    light = bind('uLight', new T.Color()),
    haze = bind('uHaze', new T.Color()),
    zenith = bind('uZenith', new T.Color()),
    night = bind('uNight', 0),
    winter = bind('uWinter', 0),
    rain = bind('uRain', 0),
    mist = bind('uMist', 0),
    amber = bind('uGold', 0),
    cloud = bind('uCloud', 0),
    clock = bind('uClock', 0);
  const mesh = (geometry, vertexShader, fragmentShader, renderOrder) => {
    const material = new T.ShaderMaterial({
      uniforms,
      vertexShader,
      fragmentShader,
      side: T.DoubleSide,
      depthWrite: false,
    });
    const object = new T.Mesh(geometry, material);
    object.renderOrder = renderOrder;
    object.frustumCulled = false;
    scene.add(object);
    return object;
  };
  const skyDome = mesh(new T.SphereGeometry(1, 32, 16), skyVertex, skyFragment, 9000);
  const high = rings(912, 164),
    low = rings(432, 96);
  const mountains = mesh(high, ridgeVertex, ridgeFragment, 9001);
  const distance = backdrop(scene, [skyDome, mountains]);
  const underground = new T.Color(0x101722);
  let shift,
    locate,
    area = map;
  const altitudes = (uv) => {
    const [x, y] = uv;
    if (x < 1 || x >= 2047 || y < 1 || y >= 2047) return 0;
    const i = Math.floor(x - 0.5),
      j = Math.floor(y - 0.5),
      fx = x - 0.5 - i,
      fy = y - 0.5 - j;
    const h = (a, b) => Math.max(0, japan.image.data[(j + b) * 2048 + i + a] * 12 - 12);
    return (1 - fy) * ((1 - fx) * h(0, 0) + fx * h(1, 0)) + fy * ((1 - fx) * h(0, 1) + fx * h(1, 1));
  };
  function sync(s, compact, roadside) {
    if (s.shift !== shift) {
      shift = s.shift;
      span.value.set(0, 0, 0);
      if (shift?.short) {
        // Enclose bends and grades as well as the leading and trailing
        // cameras. Read the fixed corridor only once, outside the frame loop.
        span.value.x = shift.km * 500 + 240;
        for (let i = 0; i < shift.profile.length; i++) {
          const p = roadside(i);
          span.value.y = Math.max(span.value.y, Math.abs(p[2]));
          span.value.z = Math.min(span.value.z, p[3]);
        }
      }
      // Reuse the same GPU texture. Only switch the backing array at
      // boarding when a trip switches between the short and full survey.
      if (shift?.path) {
        const heights = shift.scenery ? shortHeights : terrainGrid();
        if (japan.image.data !== heights) {
          japan.image.data = heights;
          japan.needsUpdate = true;
        }
      }
      locate = shift?.path ? cameraLocation(shift) : null;
      area = peaks.get(shift?.scenery?.peak) ?? map;
      summit.value = area.grid ?? fuji;
      if (area === map) units.value.set(65280, 255);
      else units.value.set(3060, 0);
      size.value.set(area.width, area.height);
    }
    mountains.geometry = compact ? low : high;
    const visible = distance.light(locate ? daylight(shift.profile, s.position) : 0, shift, s.position);
    skyDome.visible = mountains.visible = visible;
    // Switching from the procedural sky to an equirectangular background
    // forces a cube conversion and new shaders on the first tunnel frame.
    scene.background = visible ? null : locate ? underground : sky;
  }
  function update(s, pose, source, time) {
    if (!skyDome.visible) return;
    // Only rebase the fixed midpoint with the railway. Sampling the DEM
    // beneath the moving engine made even stationary viewpoints drift.
    const middle = shift.km * 500;
    const { point, heading } = locate(shift.short ? middle : pose[1]);
    const co = mercator(point),
      near = mercator(point, 11, area.x, area.y);
    centre.value.fromArray(co);
    detail.value.fromArray(near);
    if (shift.short) anchor.value.set(middle - Math.floor(s.position / 160) * 160, 0, 0);
    else anchor.value.set(pose[15], pose[17], -pose[16]);
    rotation.value.set(Math.cos(heading), Math.sin(heading));
    base.value = altitudes(co);
    clock.value = time;
    const key = shift.sky;
    winter.value = shift.wetland || key === 5 ? 1 : 0;
    night.value = +(key === 2);
    rain.value = key === 5 ? 0.81 : +(key === 3);
    amber.value = +(key === 1);
    mist.value = key === 5 ? 0.62 : +(key === 4);
    cloud.value = [0.58, 0.91, 0.41, 1.24, 0.05, 0.63][key];
    haze.value.setHex([0x77b1e3, 0xf1b28b, 0x172842, 0x8e9fab, 0xd7dee1, 0xd1e3f2][key]);
    zenith.value.setHex([0x1255ae, 0x534262, 0x071324, 0x3b4c5f, 0xa2aeae, 0x849eba][key]);
    light.value.copy(source.color).multiplyScalar(source.intensity * 0.44);
    sun.value.subVectors(source.position, source.target.position).normalize();
  }
  return { sync, update, fade: distance.fade, render: distance.render };
}
