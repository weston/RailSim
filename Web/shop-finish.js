import * as T from 'three';
const mirrorLayer = 3;
const grit = `
varying vec3 vShop;
float fleck(vec2 p){
  vec3 n=fract(p.xyx*vec3(.1031,.1030,.0973));
  n+=dot(n,n.zxy+33.33);
  return fract((n.x+n.y)*n.z);
}
float grain(vec2 p){
  vec2 v=floor(p),f=fract(p);
  f=f*f*(3.-2.*f);
  return mix(mix(fleck(v),fleck(v+vec2(1.,0.)),f.x),mix(fleck(v+vec2(0.,1.)),fleck(v+1.),f.x),f.y);
}
`;
const factorySurface = {
  Resin: `
    vec2 slab=vShop.xy;
    float scuff=grain(slab*vec2(1.7,62.));
    float patina=grain(slab*vec2(.27,.53));
    vec2 cut=abs(fract(slab/vec2(5.,3.)+.5)-.5);
    float joint=1.-smoothstep(.001,.006,min(cut.x,cut.y));
    vec3 surface=texture2D(map,slab*.211).rgb;
    float abrasion=smoothstep(.47,.78,patina*.53+scuff*.37+surface.r*.34);
    float guide=1.-smoothstep(.015,.135,abs(abs(vShop.y)-2.8));
    float ao=smoothstep(.65,2.7,abs(vShop.y));
    vec3 enamel=vec3(.043,.145,.105)*(.83+.18*scuff);
    diffuseColor.rgb=mix(enamel,.68*surface,.09+abrasion*.47+guide*.15);
    diffuseColor.rgb*=mix(.27,1.,ao)*(.89+.26*patina)*(1.-.47*joint);
    if(vShop.z>.84)diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.196,.219,.189),.46);
  `,
  Cladding: `
    vec2 p=vec2(vShop.x+vShop.y,vShop.z-vShop.y*.022);
    float rib=sin(p.x*38.);
    float streak=grain(p*vec2(16.3,.255));
    float seam=smoothstep(.931,.991,cos(1.65*p.x));
    float weather=grain(p*vec2(.233,.074));
    diffuseColor.rgb*=(.83+.13*rib+.13*streak-.29*seam)*(.64+.45*weather);
    diffuseColor.rgb*=.72+.28*smoothstep(.0,5.,vShop.z);
  `,
  PlantGlass: `
    vec2 p=vShop.xz;
    float tint=fleck(floor(p/vec2(1.5,1.35)));
    float window=grain(p*.73);
    float occlusion=smoothstep(4.72,9.55,vShop.z);
    float gain=(.44+.64*occlusion)*(.53+.75*tint+.25*window);
    diffuseColor.rgb*=gain;
    totalEmissiveRadiance*=gain*vec3(.82,.92,1.1);
  `,
  WebSteel: `
    float patina=grain((vShop.xy+vShop.z)*vec2(.73,.92));
    float shade=grain(vShop.xz*vec2(5.73,2.));
    diffuseColor.rgb*=.62+.43*patina+.21*shade;
  `,
  Crane: `
    float chip=grain((vShop.xy+vShop.z)*21.);
    float paint=grain((vShop.xz+vShop.y)*2.4);
    diffuseColor.rgb=mix(diffuseColor.rgb*(.94+paint*.13),vec3(.211,.143,.062),smoothstep(.72,.84,.43*chip+.57*paint));
  `,
};
const resinSurface = `
  if(uReflective>.5&&vShop.z<.0){
    vec3 floorPoint=vec3(vShop.x,-.04,-vShop.y);
    vec4 projected=uFloorMatrix*vec4(floorPoint,1.);
    vec2 coord=projected.xy/projected.w*.5+.5;
    vec2 distort=(texture2D(map,vShop.xy*.31).rg-.34)*vec2(.011,.025);
    vec2 margin=min(coord,1.-coord);
    float edge=smoothstep(.0,.075,min(margin.x,margin.y))*step(.001,projected.w);
    float gloss=.17+.43*pow(1.-abs(dot(normalize(vViewPosition),normal)),3.);
    vec3 reflection=texture2D(uFloorFrame,coord+distort,.95).rgb;
    outgoingLight=mix(outgoingLight,reflection,edge*gloss*(.89-.54*abrasion));
  }
`;

const departments = [
  ['試験線 出口', 'OUTBOUND', '#12384e'],
  ['最終検査', 'INSPECTION', '#12384e'],
  ['車体塗装', 'PAINT SHOP', '#135860'],
  ['艤装工場', 'FINAL ASSEMBLY', '#18443f'],
  ['配線作業', 'ELECTRICAL', '#18443f'],
  ['台車組立', 'BOGIES', '#7c432a'],
  ['車輪圧入', 'WHEELSETS', '#7c432a'],
];
function sign(bays) {
  const canvas = document.createElement('canvas');
  canvas.width = 1024;
  const h = bays ? 158 : 192;
  canvas.height = bays ? h * 14 : h;
  const ctx = canvas.getContext('2d');
  for (let i = 0; i < (bays ? 14 : 1); i++) {
    const [text, sub, color] = bays
      ? departments[i % 7]
      : ['試 験 線   01', 'PROVING GROUND    |    18 km', '#133449'];
    ctx.fillStyle = color;
    ctx.fillRect(0, 0, 1024, h);
    ctx.fillStyle = '#facd52';
    ctx.fillRect(0, 0, bays ? 198 : 22, h);
    ctx.textAlign = 'center';
    if (bays) {
      ctx.fillStyle = '#142a33';
      ctx.font = '800 106px system-ui,sans-serif';
      ctx.fillText(String(i + 1).padStart(2, '0'), 99, 116);
    }
    const x = bays ? 611 : 520;
    ctx.fillStyle = '#fffde9';
    ctx.font = 'bold ' + Math.round(h * 0.46) + 'px "Hiragino Sans", system-ui, sans-serif';
    ctx.fillText(text, x, h * 0.55, 804);
    ctx.font = '600 ' + Math.round(h * 0.204) + 'px system-ui,sans-serif';
    ctx.fillText(sub, x, h * 0.874, 801);
    ctx.translate(0, h);
  }
  const map = new T.CanvasTexture(canvas);
  map.flipY = false;
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  return map;
}

export function factoryMaterials(base, scene) {
  const target = new T.WebGLRenderTarget(1, 1, {
    depthBuffer: true,
    generateMipmaps: true,
    minFilter: T.LinearMipmapLinearFilter,
  });
  const matrix = new T.Matrix4();
  const uniforms = {
    uFloorMatrix: { value: matrix },
    uFloorFrame: { value: target.texture },
    uReflective: { value: 0 },
  };
  const materials = base.map((mat) => {
    if (mat.name === 'ShopSign' || mat.name === 'BayMark') {
      const local = mat.clone();
      local.map = local.emissiveMap = sign(mat.name === 'BayMark');
      return local;
    }
    const fragment = factorySurface[mat.name];
    if (!fragment) return mat;
    const m = mat.clone();
    const floor = m.name === 'Resin';
    m.customProgramCacheKey = () => 'plant/' + m.name;
    m.onBeforeCompile = (shader) => {
      shader.vertexShader =
        'varying vec3 vShop;\n' +
        shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvShop=position;');
      shader.fragmentShader =
        grit +
        shader.fragmentShader.replace('#include <color_fragment>', '#include <color_fragment>\n' + fragment);
      if (!floor) return;
      Object.assign(shader.uniforms, uniforms);
      shader.fragmentShader =
        'uniform sampler2D uFloorFrame;uniform mat4 uFloorMatrix;uniform float uReflective;\n' +
        shader.fragmentShader.replace(
          '#include <opaque_fragment>',
          resinSurface + '\n#include <opaque_fragment>',
        );
    };
    return m;
  });
  const camera = new T.PerspectiveCamera(),
    look = new T.Vector3();
  camera.layers.set(mirrorLayer);
  camera.up.set(0, -1, 0);
  scene.traverse((n) => {
    if (n.isLight) n.layers.enable(mirrorLayer);
  });
  let last = -1;
  function coat(n) {
    if (!n.isMesh) return;
    if (n.material.name !== 'Resin') n.layers.enable(mirrorLayer);
    if (['Skylight', 'PlantLight', 'PlantGlass'].includes(n.material.name)) n.castShadow = false;
  }
  function reflect(renderer, source, compact, s, time) {
    if (
      s.position > 37 ||
      (!s.shift.filming && s.view !== 0 && s.view !== 3 && s.view !== 6) ||
      source.position.y < 0
    ) {
      last = -1;
      uniforms.uReflective.value = 0;
      return;
    }
    if (time - last < (compact ? 0.064 : 0.027) && time > last) return;
    last = time;
    source.getWorldDirection(look);
    camera.position.copy(source.position);
    camera.position.y = -0.08 - source.position.y;
    look.y *= -1;
    camera.lookAt(look.add(camera.position));
    camera.projectionMatrix.copy(source.projectionMatrix);
    camera.projectionMatrix.elements[8] *= -1;
    camera.projectionMatrixInverse.copy(camera.projectionMatrix).invert();
    camera.updateMatrixWorld();
    matrix.multiplyMatrices(camera.projectionMatrix, camera.matrixWorldInverse);
    const size = compact ? 488 : 1008;
    target.setSize(
      Math.round(Math.min(size, size * source.aspect)),
      Math.round(Math.min(size, size / source.aspect)),
    );
    const old = renderer.getRenderTarget(),
      shadows = renderer.shadowMap.autoUpdate;
    uniforms.uReflective.value = 0;
    try {
      renderer.setRenderTarget(target);
      renderer.shadowMap.autoUpdate = false;
      renderer.render(scene, camera);
      uniforms.uReflective.value = 1;
    } finally {
      renderer.shadowMap.autoUpdate = shadows;
      renderer.setRenderTarget(old);
    }
  }
  return { materials, reflect, coat };
}
