// Fields are measured along the loaded railway, in metres. Store both ends
// of an opening per chunk so sunlight can reach the exit while the train is
// still inside. The same function drives local material shading and sound.
const span = 160;
export const tunnel = (profile, i) => profile?.[i]?.[2] === 2;
const fade = (d) => {
  const f = Math.max(0, Math.min(1, d / 18));
  return f * f * (3 - 2 * f);
};
export function darkness(profile, distance) {
  const index = Math.floor(distance / span),
    local = distance - index * span;
  if (!tunnel(profile, index)) return 0;
  return Math.min(
    tunnel(profile, index - 1) ? 1 : fade(local),
    tunnel(profile, index + 1) ? 1 : fade(span - local),
  );
}
// Even a distant opening can be visible down a straight bore. Close the
// view gradually with distance from the nearest mouth, in either direction.
export function daylight(profile, distance) {
  const i = Math.floor(distance / span);
  if (!tunnel(profile, i)) return 1;
  let back = distance - i * span,
    ahead = span - back;
  for (let j = i - 1; back < 640 && tunnel(profile, j); j--) back += span;
  for (let j = i + 1; ahead < 640 && tunnel(profile, j); j++) ahead += span;
  const f = Math.min(1, Math.max(0, (Math.min(back, ahead) - 320) / 320));
  return 1 - f * f * (3 - 2 * f);
}
export function bands(profile, index, out) {
  for (let i = 0; i < out.length / 2; i++) {
    const j = index + i - 7,
      hole = tunnel(profile, j);
    out[i * 2] = hole ? (tunnel(profile, j - 1) ? -2400 : (i - 7) * span) : 2400;
    out[i * 2 + 1] = hole ? (tunnel(profile, j + 1) ? 2400 : (i - 6) * span) : -2400;
  }
  return out;
}
const vertex = `
uniform vec2 uHoles[15];
uniform vec4 uRailBase;
uniform vec3 uForward;
varying vec4 vBore;
void railPosition(vec3 p){
  vec3 delta=p-uRailBase.xyz;
  float along=dot(delta,uForward)+uRailBase.w;
  int band=int(clamp(floor(along/160.)+7.,0.,14.));
  vec2 edges=uHoles[band];
  float depth=min(along-edges.x,edges.y-along);
  float enclosed=smoothstep(0.,18.,depth);
  vBore=vec4(along,delta.y-dot(delta,uForward)*uForward.y,
         dot(delta.xz,vec2(uForward.z,-uForward.x)),enclosed);
}
`;
const day = `
    if(vBore.w>.0001){
      float headway=vBore.x-1.52;
      float x=(fract(headway*.0625+.5)-.5)*16.;
      float y=min(abs(vBore.z-uMiddle),uMiddle+6.);
      float z=vBore.y-3.47;
      float radius=5.61+uMiddle-y;
      float d=radius*radius+z*z+x*x;
      vec3 spill=mix(vec3(1.,.675,.415),vec3(.62,.81,1.),.75+.22*sin(floor(headway/16.+.5)*1.87));
      float light=(1.6/(1.+d*.43)+.035/(1.+d*.009));
      vec3 indirect=diffuseColor.rgb*(spill*light+vec3(.009,.013,.018));
      vec3 direct=(outgoingLight-totalEmissiveRadiance)*vec3(.073,.091,.12);
      // Retain surface contrast inside the headlight cone. Keep actual
      // emitters and specular lamp streaks outside this compression.
      float peak=max(0.,max(max(direct.x,direct.y),direct.z));
      direct/=1.+2.62*peak;
      outgoingLight=mix(outgoingLight,max(vec3(0.),direct)+indirect+totalEmissiveRadiance,vBore.w);
    }
`;
const fog = `
#ifdef USE_FOG
    if(vBore.w>.0){
      float fade=1.-exp(-max(0.,vFogDepth-36.)*.008);
      gl_FragColor.rgb=mix(gl_FragColor.rgb,vec3(.052,.081,.10),vBore.w*fade);
    }
#endif
`;
// Intersect the reflection ray with both lamp rails in a local tangent
// frame. The six-face environmental probe alone trails a 300 km/h train.
const highlight = `
   if(vBore.w>.0001){
     vec3 ray=inverseTransformDirection(reflect(-normalize(vViewPosition),normal),viewMatrix);
     float side=dot(ray.xz,vec2(uForward.z,-uForward.x));
     float along=dot(ray,uForward);
     float offset=(uMiddle-vBore.z)*sign(side)+uMiddle+5.61;
     float range=offset/max(.02,abs(side));
     float y=vBore.y-3.48+(ray.y-uForward.y*along)*range;
     float x=(fract((vBore.x-1.52+along*range)*.0625+.5)-.5)*16.;
     float blur=.013+range*(.011+.53*roughnessFactor*roughnessFactor);
     float d=max(0.,abs(x)-1.2);
     float shape=(max(0.,abs(y)-.105)+d*.47)/blur;
     float light=1./(1.+shape*shape*2.);
     float edge=1.-max(0.,dot(normalize(vViewPosition),normal));
     float shine=(.126+.78*edge*edge)*vBore.w*light*(1.-smoothstep(18.,54.,range));
     outgoingLight+=vec3(.7,.88,.97)*shine/(.17+blur);
   }
`;
export function underground() {
  const uniforms = {
    uHoles: { value: new Float32Array(30) },
    uRailBase: { value: new Float32Array(4) },
    uForward: { value: new Float32Array(3) },
    uMiddle: { value: 0 },
  };
  let region, source;
  const affected = new Set([
    'Lining',
    'Headwall',
    'Concrete',
    'Ballast',
    'Asphalt',
    'Iron',
    'Tyre',
    'Seal',
    'Roadbed',
    'Sleeper',
    'RailCrown',
    'RailWeb',
    'Zinc',
    'Alloy',
    'Bright',
    'Paint',
    'Ribbon',
    'Body',
    'Glass',
    'Porcelain',
    'Indigo',
    'Oxide',
    'Lamp',
    'StripLamp',
  ]);
  function apply(m) {
    if (!affected.has(m.name) || !m.isMeshStandardMaterial) return;
    const previous = m.onBeforeCompile,
      key = m.customProgramCacheKey();
    const inside = ['Paint', 'Ribbon', 'Body', 'Glass'].includes(m.name);
    m.customProgramCacheKey = () => key + '/bore/' + (inside ? 'train' : 'track');
    m.onBeforeCompile = function (shader, renderer) {
      previous.call(this, shader, renderer);
      Object.assign(shader.uniforms, uniforms);
      shader.vertexShader =
        vertex +
        shader.vertexShader.replace(
          '#include <project_vertex>',
          `
         #include <project_vertex>
         vec4 boreP=vec4(transformed,1.);
         #ifdef USE_INSTANCING
         boreP=instanceMatrix*boreP;
         #endif
         railPosition((modelMatrix*boreP).xyz);
      `,
        );
      shader.fragmentShader =
        '#define RAIL_BORE\nuniform float uMiddle; uniform vec3 uForward; varying vec4 vBore;\n' +
        shader.fragmentShader
          .replace(
            '#include <opaque_fragment>',
            day + (inside ? highlight : '') + '\n#include <opaque_fragment>',
          )
          .replace('#include <fog_fragment>', '#include <fog_fragment>\n' + fog);
    };
  }
  function update(s, p) {
    const index = Math.floor(s.position / span);
    if (source !== s.shift || index !== region || region === undefined) {
      source = s.shift;
      region = index;
      bands(source?.profile, index, uniforms.uHoles.value);
      uniforms.uMiddle.value = source?.tracks > 1 ? 6 : 0;
    }
    if (!source) return;
    uniforms.uRailBase.value.set([p[15], p[17], -p[16], s.position - region * span]);
    uniforms.uForward.value.set([p[3], p[5], -p[4]]);
  }
  return { apply, update };
}
