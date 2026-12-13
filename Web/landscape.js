// All positions use metres. Reintroduce the rail chunk origin only for
// low-frequency variation so the high-frequency UVs stay precise on long runs.
const noise = `
float fieldHash(vec2 p){
  vec3 p3=fract(vec3(p.xyx)*vec3(.1231,.1337,.1099));
  p3+=dot(p3,p3.yzx+19.17);
  return fract((p3.x+p3.y)*p3.z);
}
float earthNoise(vec2 p){
  vec2 i=floor(p),f=fract(p);
  f=f*f*(3.-2.*f);
  return mix(mix(fieldHash(i),fieldHash(i+vec2(1,0)),f.x),
    mix(fieldHash(i+vec2(0,1)),fieldHash(i+1.),f.x),f.y);
}
`;
const surfaces = {
  Grass: `
    vec2 p=vTerrain.xz;
    float bank=earthNoise(p*.24);
    float turf=earthNoise(p*.048);
    vec2 wind=vec2(.19,.32)*bank;
    vec3 a=texture2D(map,p*.422+wind).rgb;
    vec3 b=texture2D(map,mat2(.085,.163,-.163,.085)*p+vec2(.9,.1)).rgb;
    vec3 hatch=mix(a,b,.7*bank+.17);
    diffuseColor.rgb=hatch*mix(vec3(.27,.44,.18),vec3(.88,1.05,.49),turf)*
      (.79+.52*bank);
  `,
  Cedar: `
    vec2 p=vTerrain.xz+vTerrain.y*vec2(.24,.52);
    float fold=earthNoise(p*.017);
    float shrub=earthNoise(p*.107);
    float detail=earthNoise(p*.56);
    vec3 albedo=mix(vec3(.034,.069,.042),vec3(.154,.228,.079),fold*.6+shrub*.4);
    diffuseColor.rgb=albedo*(.39+.61*detail+.37*shrub);
  `,
  Slope: `
    vec2 p=vTerrain.xz+vTerrain.y*vec2(.21,.25);
    float fold=earthNoise(p*.015);
    float shrub=earthNoise(p*.165);
    float detail=earthNoise(p*.786);
    diffuseColor.rgb=mix(vec3(.05,.106,.109),vec3(.19,.249,.105),fold)*(.57+.28*detail+.42*shrub);
  `,
  Rice: `
    float harvest=earthNoise(vTerrain.xz*.041);
    float blades=earthNoise(vTerrain.xz*2.17);
    diffuseColor.rgb=mix(vec3(.113,.23,.041),vec3(.48,.47,.111),harvest)*(.65+.45*blades);
  `,
  LeafTip: `
    diffuseColor.rgb*=.66+earthNoise(vTerrain.xz*.37)*.63;
  `,
  Ballast: `
    vec2 p=vTerrain.xz;
    float wear=earthNoise(p*.22);
    diffuseColor.rgb*=mix(vec3(.84,.816,.78),vec3(.48,.41,.355),wear);
  `,
  Water: `
    float disturbance=earthNoise(vTerrain.xz*.71+vec2(-.072,.045)*uGameTime);
    diffuseColor.rgb=mix(vec3(.021,.10,.105),vec3(.083,.19,.212),disturbance);
  `,
};
const wet = `
  vec2 p=vTerrain.xz;
  float pool=smoothstep(.43,.71,earthNoise(p*.46)+.13*earthNoise(p*1.73));
  float water=uWetness*pool;
  roughnessFactor=mix(roughnessFactor,.082,water);
  diffuseColor.rgb*=1.-uWetness*(.24+.28*pool);
`;
const waterNormal = `
  vec2 waterCoord=vTerrain.xz;
  vec2 wave=vec2(sin(10.7*waterCoord.x+1.75*uGameTime),sin(9.6*waterCoord.y-.98*uGameTime));
  wave+=.8*vec2(sin(dot(waterCoord,vec2(21.,14.))+.94*uGameTime),cos(dot(waterCoord,vec2(27.,16.))-2.4*uGameTime));
  normal=normalize(normal+mat3(viewMatrix)*vec3(.019*wave.x,0.,.023*wave.y));
`;
export function landscape() {
  const uOrigin = { value: 0 },
    uGameTime = { value: 0 },
    uWetness = { value: 0 };
  const apply = (m) => {
    const name = m.name;
    const plant = ['Crown', 'Needles', 'Meadow'].includes(name);
    const damp = ['Paving', 'Concrete', 'Tile', 'Slate', 'Ballast', 'Tactile'].includes(name);
    if (!surfaces[name] && !damp && !plant) return;
    if (name === 'Water') {
      m.roughness = 0.11;
      m.metalness = 0.29;
      m.envMapIntensity = 1.35;
    }
    if (plant) {
      m.alphaToCoverage = true;
      m.alphaTest = 0.33;
    }
    m.customProgramCacheKey = () => 'landscape/' + name;
    m.onBeforeCompile = (shader) => {
      Object.assign(shader.uniforms, { uOrigin, uGameTime, uWetness });
      const common = 'uniform float uOrigin, uGameTime, uWetness; varying vec3 vTerrain;\n';
      shader.vertexShader =
        common +
        shader.vertexShader.replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        vTerrain=(modelMatrix*vec4(transformed,1.)).xyz;
        vTerrain.x+=uOrigin;
        ${
          plant
            ? `
          float gust=sin(vTerrain.x*.35+vTerrain.z*.27+uGameTime)+.49*cos(3.19*uGameTime+vTerrain.z);
          transformed.y+=gust*${name === 'Meadow' ? '.026' : '.044'}*clamp(1.-uv.y,0.,1.);
        `
            : ''
        }`,
        );
      const inject = plant
        ? `
        float tone=earthNoise(vTerrain.xz*.22);
        float growth=earthNoise(vTerrain.xz*.045);
        diffuseColor.rgb*=mix(vec3(.64,.78,.62),vec3(1.54,1.27,.83),tone)*(.61+.65*growth);
      `
        : surfaces[name] || '';
      shader.fragmentShader =
        common +
        noise +
        shader.fragmentShader
          .replace(
            '#include <map_fragment>',
            (name === 'Grass' ? '' : '#include <map_fragment>') + '\n{' + inject + '}\n',
          )
          .replace(
            '#include <roughnessmap_fragment>',
            '#include <roughnessmap_fragment>\n' + (damp ? '{' + wet + '}' : ''),
          )
          .replace(
            '#include <normal_fragment_maps>',
            '#include <normal_fragment_maps>\n' + (name === 'Water' ? waterNormal : ''),
          );
    };
  };
  return {
    apply,
    update(s, time) {
      uOrigin.value = s.shift ? Math.floor(s.position / 160) * 160 : 0;
      uGameTime.value = time;
      uWetness.value = s.shift?.sky === 3 ? 1 : 0;
    },
  };
}
