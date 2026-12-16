import * as T from 'three';
import { neighborhood, stride } from './neighborhood.js';

// Original tenant signage, kept sharp in the handheld view. No external
// font, imagery or network connection is needed after installation.
const shops = [
  ['中央堂 書店', 'CHUODO BOOKS', '#e6dfcd', '#253843'],
  ['北野珈琲店', 'KITANO COFFEE', '#342720', '#f5ddaa'],
  ['やまなみ薬局', 'YAMANAMI PHARMACY', '#faf8ee', '#19735e'],
  ['街の食堂', 'MACHI KITCHEN', '#9a3028', '#fffbdc'],
  ['旅館 はるか', 'HARUKA INN', '#243344', '#efe3c7'],
  ['青葉 三丁目', 'AOBA MARKET', '#166b54', '#f0f4e1'],
  ['鉄道ホテル', 'RAILWAY HOTEL', '#162452', '#eeece8'],
  ['桜屋', 'SAKURAYA', '#faf0de', '#b44e58'],
  ['寿し みなと', 'MINATO SUSHI', '#2b4961', '#e4eae1'],
  ['そば処　やなぎ', 'YANAGI', '#494436', '#f3d9b6'],
  ['ひかり電器', 'HIKARI ELECTRIC', '#e2f4f4', '#264ea5'],
  ['東都オフィス', 'TOTO OFFICE', '#f8f7e8', '#28324a'],
  ['駅前さくら銀行', 'SAKURA BANK', '#9d3142', '#fcf9f3'],
  ['山と海 旅行社', 'YAMA TRAVEL', '#275367', '#f2f3e5'],
  ['和菓子　杉本', 'SUGIMOTO  ·  1932', '#f2eee2', '#565144'],
  ['星見テラス', 'HOSHIMI TERRACE', '#312e32', '#fff4df'],
];
function signs() {
  const canvas = document.createElement('canvas');
  canvas.width = canvas.height = 1024;
  const ctx = canvas.getContext('2d');
  ctx.textAlign = 'center';
  shops.forEach(([name, sub, bg, fg], i) => {
    const x = (i % 2) * 512,
      y = (i >> 1) * 128;
    ctx.fillStyle = bg;
    ctx.fillRect(x, y, 512, 128);
    ctx.fillStyle = fg;
    ctx.fillRect(x + 14, y + 12, 4, 104);
    ctx.fillRect(x + 494, y + 12, 4, 104);
    ctx.font = '700 60px "Hiragino Kaku Gothic ProN","Yu Gothic","Noto Sans CJK JP",sans-serif';
    ctx.fillText(name, x + 256, y + 75, 443);
    ctx.font = '600 23px Arial, sans-serif';
    ctx.fillText(sub.split('').join(' '), x + 256, y + 106, 450);
  });
  const texture = new T.CanvasTexture(canvas);
  texture.colorSpace = T.SRGBColorSpace;
  texture.flipY = false;
  texture.anisotropy = 4;
  return texture;
}

const inputs = `
varying vec2 vBays;
varying vec3 vLot;
`;

// Station glass shares the parallax interiors, weather and lights of
// the surrounding city. Fit complete bays to the four vertical faces
// of an instanced box, in its own local frame, even on the way back.
const windows = `
#include <begin_vertex>
#ifdef USE_INSTANCING
  bool endWall=abs(normal.x)>.5;
  float lengthOfWall=endWall?length(instanceMatrix[1].xyz):length(instanceMatrix[0].xyz);
  vec2 across=vec2(endWall?position.y:position.x,position.z)+.5;
  vec2 size=vec2(lengthOfWall,length(instanceMatrix[2].xyz));
  vBays=across*max(floor(size/vec2(2.28,lot.y)+.5),1.);
  vLot=vec3(lot.x*(1.-abs(normal.z)),fract(instanceMatrix[3].z*.391),1.);
#else
  vLot=lot; vBays=uv;
#endif
`;

const functions = `
uniform sampler2D uShops;
uniform float uAfterHours;
uniform float uStreetWet;
uniform float uRoofSnow;
float streetNoise(vec2 p){
  vec3 z=fract(p.xyx*vec3(.2031,.0973,.1094));
  z+=dot(z,z.yzx+31.32);
  return fract((z.x+z.y)*z.z);
}
float insetStrip(vec2 at, vec2 pad, vec2 footprint){
  vec2 edge=abs(fract(at)-.5);
  vec2 f=clamp((.5-pad-edge)/footprint+.5,0.,1.);
  return f.x*f.y;
}
`;

// World reflections, window reveals, parallax interiors and blinds.
// The room hash is constant in building coordinates across every rebase.
const surface = `
float use=floor(vLot.x+.5);
vec2 footprint=max(fwidth(vBays),.001);
float detail=1.-smoothstep(.15,.85,max(footprint.x,footprint.y));
float lotRoughness=.78;
float lotMetal=.035;
diffuseColor.rgb*=vLot.z;
float ambient=streetNoise(floor(vBays*48.));
diffuseColor.rgb*=1.+.025*(ambient-.5);
if(use>.5 && use<4.5){
  bool curtain=use<1.5;
  bool residential=use>2.5&&use<3.5;
  bool ground=use>3.5;
  vec2 cell=floor(vBays);
  vec2 uv=fract(vBays);
  vec2 key=cell+vLot.y*vec2(27.44,6.31);
  float occupants=streetNoise(vec2(floor(key.x*.49),key.y));
  float variation=streetNoise(key+29.);
  float row=streetNoise(vec2(cell.y,vLot.y));
  float seed=streetNoise(key);
  float glaze=curtain?.05:residential?.12:ground?.046:.092;
  float frameY=curtain?.058:residential?.18:ground?.09:.145;
  vec2 edge=vec2(glaze,frameY);
  float opening=insetStrip(vBays,edge-vec2(.035,.024),footprint);
  float glass=insetStrip(vBays,edge,footprint);
  float trim=opening-glass;
  // Subpixel mullions average into the facade at long distance.
  glass=mix((1.-2.*glaze)*(1.-2.*frameY),glass,detail);
  vec3 shell=diffuseColor.rgb;
  vec3 tint=curtain?shell:vec3(.13,.21,.26)*(.76+variation*.36);
  vec3 up=mat3(viewMatrix)*vec3(0.,1.,0.);
  vec3 face=normalize(vNormal);
  vec3 gaze=normalize(vViewPosition);
  vec3 horizontal=cross(face,up);
  vec2 slide=vec2(dot(horizontal,gaze),dot(up,gaze))/max(.32,abs(dot(face,gaze)));
  vec2 room=uv-slide*vec2(.39,.26);
  float back=insetStrip(room,vec2(.022,.04),footprint);
  float curtainHeight=seed>.86?.94:variation*.42;
  float blind=smoothstep(.94-curtainHeight,.963-curtainHeight,uv.y);
  float cloth=(.68+.23*variation)*blind;
  vec3 panel=tint*(.33+.14*row+variation*.35);
  panel+=vec3(.133,.124,.105)*cloth*detail;
  float divider=1.-insetStrip(vBays*vec2(2.,1.),vec2(.015,.0),footprint*vec2(2.,1.));
  float shape=curtain?0.:divider*detail;
  vec3 sky=inverseTransformDirection(reflect(-gaze,face),viewMatrix);
  float cut=.13+streetNoise(vec2(floor((sky.x+sky.z)*32.),vLot.y))*.22;
  float skyline=smoothstep(cut-.05,cut+.03,sky.y);
  panel+=skyline*vec3(.047,.077,.104);
  panel*=1.-.58*shape;
  // Slab edge and projected shade in each window reveal.
  float shadow=smoothstep(.04,.37,1.-uv.y);
  panel*=mix(.84,.57+.43*shadow,detail);
  vec3 walls=mix(shell,shell*.3,trim*detail);
  if(curtain)walls*=.5+row*.23;
  if(!curtain){
    vec2 tileUV=vBays*vec2(4.,3.);
    float seam=insetStrip(tileUV,vec2(.015),footprint*vec2(4.,3.));
    walls*=1.-detail*(.14*(1.-seam)+.3*smoothstep(.89,.98,uv.y));
  }
  diffuseColor.rgb=mix(walls,panel,glass);
  float occupied=smoothstep(ground?.03:residential?.57:.47,ground?.12:residential?.72:.65,occupants*.6+row*.25+variation*.15);
  vec3 warmth=mix(vec3(1.,.42,.14),vec3(.57,.76,1.),ground?seed*.5:residential?seed*.36:.14+.84*row);
  float ceiling=1.-smoothstep(.02,.08,abs(fract(room.y)-.84));
  float fluorescent=(.18+1.94*ceiling+.35*back+.21*seed)*(1.-shape*.93)*(.2+.8*uv.y);
  totalEmissiveRadiance+=glass*warmth*
    ((.026+uAfterHours*.85+uStreetWet*.084)*occupied*mix(.59,fluorescent,detail)+.006);
  lotMetal=mix(.18,.46,glass);
  lotRoughness=mix(.56,.134+.095*variation+.35*cloth,glass);
}else if(use==5.){
  float rail=1.-smoothstep(.2,.4,fract(vBays.y*22.));
  diffuseColor.rgb*=mix(.61,.33+.66*rail,detail);
  lotMetal=.5;
  lotRoughness=.44;
}else if(use==6.){
  totalEmissiveRadiance+=diffuseColor.rgb*(.28+uAfterHours*3.5);
}else if(use==7.){
  vec2 signUV=(vec2(mod(vLot.y,2.),floor(vLot.y*.5))+vec2(.009,.027)+vec2(.982,.946)*vec2(vBays.x,1.-vBays.y))/vec2(2.,8.);
  diffuseColor.rgb=texture2D(uShops,signUV).rgb;
  totalEmissiveRadiance+=diffuseColor.rgb*(.18+uAfterHours*1.27);
  lotRoughness=.32;
}
if(uRoofSnow>.0){
  vec3 up=mat3(viewMatrix)*vec3(0.,1.,0.);
  float cover=smoothstep(.46,.84,dot(up,normalize(vNormal)))*uRoofSnow;
  diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.74,.83,.925)*(.86+.09*ambient),.94*cover);
  lotRoughness=mix(lotRoughness,.81,cover);
}
`;

export function districts() {
  const uniforms = {
    uShops: { value: signs() },
    uAfterHours: { value: 0 },
    uStreetWet: { value: 0 },
    uRoofSnow: { value: 0 },
  };
  const halos = new T.ShaderMaterial({
    name: 'Distant lamps',
    uniforms,
    transparent: true,
    blending: T.AdditiveBlending,
    depthWrite: false,
    vertexShader: `
      attribute vec3 radiance;
      attribute float diameter;
      varying vec3 lightColor;
      void main(){
        vec4 mv=modelViewMatrix*vec4(position,1.);
        gl_Position=projectionMatrix*mv;
        float depth=max(1.,-mv.z);
        gl_PointSize=clamp(1.8+diameter*339./depth,2.,84.);
        lightColor=radiance*(1.-smoothstep(220.,490.,depth));
      }`,
    fragmentShader: `
      uniform float uAfterHours;
      uniform float uStreetWet;
      varying vec3 lightColor;
      void main(){
        vec2 uv=gl_PointCoord*2.-1.;
        float r2=dot(uv,uv);
        float halo=exp(-r2*7.)*.24+exp(-r2*94.)*.8;
        float energy=uAfterHours+uStreetWet*.29;
        gl_FragColor=vec4(lightColor,halo*energy);
        #include <colorspace_fragment>
      }`,
  });
  const mat = new T.MeshStandardMaterial({ name: 'Station district', vertexColors: true });
  mat.onBeforeCompile = (shader) => {
    Object.assign(shader.uniforms, uniforms);
    shader.vertexShader =
      inputs +
      'attribute vec3 lot;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', windows);
    shader.fragmentShader =
      inputs +
      functions +
      shader.fragmentShader
        .replace('#include <color_fragment>', '#include <color_fragment>\n' + surface)
        .replace('#include <roughnessmap_fragment>', 'float roughnessFactor=lotRoughness;')
        .replace('#include <metalnessmap_fragment>', 'float metalnessFactor=lotMetal;');
  };
  return {
    materials: [mat, halos],
    glazing: mat,
    shopAtlas: uniforms.uShops.value,
    add(group, run, id, light) {
      const data = neighborhood(group.userData.road, run, id, light);
      if (!data) return;
      const geo = new T.BufferGeometry();
      const interleaved = new T.InterleavedBuffer(data.vertices, stride);
      for (const [name, size, offset] of [
        ['position', 3, 0],
        ['normal', 3, 3],
        ['color', 3, 6],
        ['uv', 2, 9],
        ['lot', 3, 11],
      ])
        geo.setAttribute(name, new T.InterleavedBufferAttribute(interleaved, size, offset));
      geo.setIndex(new T.BufferAttribute(data.indices, 1));
      const mesh = new T.Mesh(geo, mat);
      mesh.castShadow = true;
      mesh.receiveShadow = true;
      group.add(mesh);
      if (data.lights.length) {
        const points = new T.BufferGeometry();
        const lights = new T.InterleavedBuffer(data.lights, 7);
        points.setAttribute('position', new T.InterleavedBufferAttribute(lights, 3, 0));
        points.setAttribute('radiance', new T.InterleavedBufferAttribute(lights, 3, 3));
        points.setAttribute('diameter', new T.InterleavedBufferAttribute(lights, 1, 6));
        const glow = new T.Points(points, halos);
        glow.renderOrder = 1;
        group.add(glow);
      }
    },
    light(twilight, wet, snow = 0) {
      uniforms.uAfterHours.value = twilight;
      uniforms.uStreetWet.value = wet;
      uniforms.uRoofSnow.value = snow;
    },
  };
}
