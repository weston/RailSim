import * as T from 'three';

// Midground tree impostors. Their roots are sampled in the actual mesh
// triangles of the rolling hills. The near verge and orchard remain 3D.
const vertexShader = `
attribute vec3 centre;
attribute vec4 seed;
uniform float uTime;
varying vec2 vUV;
varying vec3 vTint;
varying vec3 vSeason;
varying float vDepth;
void main(){
  vec3 p=(modelMatrix*vec4(centre,1.)).xyz;
  vec2 dir=normalize(cameraPosition.xz-p.xz);
  vec3 right=vec3(dir.y,0.,-dir.x);
  float height=seed.x;
  float width=seed.y;
  float wind=sin(uTime*1.51+seed.w*10.)*.063*position.y*position.y;
  vec3 world=p+vec3(0.,(position.y-.115)*height,0.)+right*(position.x*width+wind);
  // Local plantings can use the same tree atlas and instanced draw for
  // blossom, maple and fruit. IDs 0..15 are the original summer trees.
  float season=floor(seed.z*.0625);
  float which=mod(floor(seed.z),16.);
  vSeason=season==1. ? mix(vec3(.78,.21,.28),vec3(1.,.62,.7),seed.w)
        : season==2. ? mix(vec3(.46,.016,.002),vec3(.98,.31,.016),seed.w)
        : season==3. ? mix(vec3(.1,.19,.003),vec3(.31,.39,.052),seed.w)
        : season==4. ? mix(vec3(.55,.25,.021),vec3(.97,.71,.091),seed.w)
        : vec3(0.);
  vUV=(vec2(mod(which,4.),floor(which*.25))+vec2(.005)+vec2(position.x+.5,1.-position.y)*.99)*.25;
  vTint=mix(vec3(.73,.86,.91),vec3(1.64,1.44,.85),seed.w)*(.59+.58*position.y);
  vec4 view=viewMatrix*vec4(world,1.);
  vDepth=length(view.xyz);
  gl_Position=projectionMatrix*view;
}
`;
const fragmentShader = `
uniform sampler2D uAtlas;
uniform vec3 uLight;
uniform vec3 uAir;
uniform float uLimit,uMist,uRime;
varying vec2 vUV;
varying vec3 vTint;
varying vec3 vSeason;
varying float vDepth;
void main(){
  vec4 texel=texture2D(uAtlas,vUV,-.64);
  float alpha=texel.a*(1.-smoothstep(uLimit-90.,uLimit,vDepth));
  if(alpha<.26)discard;
  vec3 colour=texel.rgb*vTint*uLight;
  float needles=smoothstep(.09,.28,texel.g+.17*texel.r);
  if(vSeason.r>0.){
    float leaf=smoothstep(.002,.035,texel.g-texel.b);
    vec3 tint=vSeason*(.29+2.03*texel.g+.37*needles);
    if(vSeason.b>.2)tint+=vec3(.26,.18,.24);
    colour=mix(colour,tint*uLight,leaf);
  }
  colour=mix(colour,vec3(.78,.86,.97)*uLight,needles*.83*uRime);
  float haze=mix(.015+.18*smoothstep(68.,690.,vDepth),smoothstep(8.,255.,vDepth),uMist);
  gl_FragColor=vec4(mix(colour,uAir,haze),smoothstep(.22,.49,alpha));
  #include <tonemapping_fragment>
  #include <colorspace_fragment>
}
`;
// Leave a glade for the old railway in Katsunuma and the shrine at
// Biwa. A tree can be rooted in the next cell, so test in rail metres
// before those cells are streamed. Use the nearest 8 m survey frame
// as the local tangent. The openings include room for the crowns.
const clearings = { ohikage: [50, 37], shirahige: [26, 36] };
function clearing(road, shift, id) {
  if (!shift.scenery) return;
  for (const { kind, at, side } of shift.scenery.sights) {
    const space = clearings[kind];
    if (!space) continue;
    const [length, depth] = space;
    const site = (shift.reverse ? shift.km * 1000 - at : at) - id * 160;
    if (site < -length || site > 160 + length) continue;
    const sample = Math.max(0, Math.min(20, Math.round(site / 8)));
    const i = 1 + 6 * sample;
    const nx = road[i + 3],
      ny = road[i + 4];
    const bank = shift.reverse ? -side : side;
    const pad = bank > 0 && shift.tracks === 2 ? 12 : 0;
    return (x, y) => {
      const dx = x - road[i],
        dy = y - road[i + 1];
      const along = dx * ny - dy * nx + sample * 8 - site;
      const across = bank * (dx * nx + dy * ny) - pad;
      return Math.abs(along) < length && across > 0 && across < depth;
    };
  }
}

export function woodland(atlas) {
  const uniforms = {
    uAtlas: { value: atlas },
    uLight: { value: new T.Color() },
    uAir: { value: new T.Color() },
    uLimit: { value: 670 },
    uMist: { value: 0 },
    uRime: { value: 0 },
    uTime: { value: 0 },
  };
  const mat = new T.ShaderMaterial({
    name: 'Plantations',
    vertexShader,
    fragmentShader,
    uniforms,
    alphaToCoverage: true,
    side: T.DoubleSide,
  });
  const scale = [0.438, 0.95, 1.246, 0.515];
  function add(group, shift, id, compact) {
    const slopes = group.children.filter((n) => n.material.name === 'Cedar' || n.material.name === 'Slope');
    if (!slopes.length) return;
    let a = Math.imul(id + 837, 31337) ^ Math.imul(shift.seed, 87811);
    const random = () => ((a = (Math.imul(a, 1664525) + 1013904223) | 0) >>> 0) / 4294967296;
    const positions = [],
      values = [];
    const reserved = clearing(group.userData.road, shift, id);
    function plant(x, y, z, species, height) {
      // Consume the same draws even when a planting is skipped.
      const width = scale[species] * height * (0.86 + 0.3 * random());
      const tile = species * 4 + Math.floor(random() * 4);
      const phase = random();
      if (reserved?.(x, y)) return;
      positions.push(x, y, z);
      values.push(height, width, tile, phase);
    }
    for (const terrain of slopes) {
      const p = terrain.geometry.attributes.position;
      const near = terrain.material.name === 'Cedar';
      const count = near ? (compact ? 6 : 10) : compact ? 5 : 7;
      for (let patch = 0; patch < p.count; patch += 4) {
        const d = patch + 3;
        const x0 = p.getX(patch),
          y0 = p.getY(patch),
          z0 = p.getZ(patch);
        const dx = p.getX(patch + 1) - x0,
          dy = p.getY(patch + 1) - y0,
          dz = p.getZ(patch + 1) - z0;
        const mix = 0.49 + 0.31 * Math.sin((x0 + id * 160) * 0.034 + y0 * 0.021) + 0.15 * Math.cos(y0 * 0.15);
        const size = shift.profile[id]?.[2] === 2 && near ? 0.79 : near ? 1 : 1.21;
        for (let k = 0; k < count; k++) {
          const t = random(),
            s = random();
          const x = x0 + dx * t + (p.getX(d) - x0) * s;
          const y = y0 + dy * t + (p.getY(d) - y0) * s;
          const z = z0 + dz * t + (p.getZ(d) - z0 + (p.getZ(d - 1) - p.getZ(d) - dz) * t) * s;
          const species = random() < 0.34 * mix ? 0 : random() > mix ? 1 : 2;
          const height = (species === 0 ? 13 : 8) + random() * 9;
          plant(x, y, z - 0.72, species, height * size);
          if (near && k < 4 && !compact) {
            for (let q = 0; q < 3; q++)
              plant(x + random() * 3, y + random() * 2, z - 0.27, 3, 1.3 + random() * 2);
          }
        }
      }
    }
    scatter(group, positions, values);
  }
  function scatter(group, positions, values) {
    const geometry = new T.InstancedBufferGeometry();
    geometry.setAttribute(
      'position',
      new T.Float32BufferAttribute([-0.5, 0, 0, 0.5, 0, 0, 0.5, 1, 0, -0.5, 1, 0], 3),
    );
    geometry.setIndex([0, 1, 2, 0, 2, 3]);
    geometry.setAttribute('centre', new T.InstancedBufferAttribute(new Float32Array(positions), 3));
    geometry.setAttribute('seed', new T.InstancedBufferAttribute(new Float32Array(values), 4));
    geometry.instanceCount = positions.length / 3;
    const forest = new T.Mesh(geometry, mat);
    forest.frustumCulled = false;
    // Render after rooflines and the train have already filled depth.
    forest.renderOrder = 5;
    group.add(forest);
    return forest;
  }
  function light(shift, time, compact, limit) {
    const key = shift.sky;
    uniforms.uTime.value = time;
    uniforms.uLight.value.setHex([0xe4edd0, 0xf5bc7c, 0x344050, 0xb1c1ce, 0xd5d9df, 0xc9ddf2][key]);
    uniforms.uAir.value.setHex([0x9abacf, 0xc88056, 0x19283d, 0x8a99ab, 0xcfd9de, 0xb8cde3][key]);
    uniforms.uLimit.value = limit ?? (compact ? 538 : 710);
    uniforms.uMist.value = key === 4 ? 1 : key === 3 ? 0.45 : key === 5 ? 0.74 : 0;
    uniforms.uRime.value = key === 5 ? 1 : 0;
  }
  return { add, scatter, light, material: mat };
}
