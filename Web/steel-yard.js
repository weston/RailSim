import * as T from 'three';
import { stationNames } from './wayfinding.js';
import { gantry } from './gantry.js';

// Contact shadows at fixed footings, pools of work light beneath the crane,
// and light reflected by the wet apron as billets slide along the rollers.
function apron(base, process) {
  const m = base.clone();
  m.customProgramCacheKey = () => base.customProgramCacheKey() + '/mill';
  m.onBeforeCompile = (shader, renderer) => {
    base.onBeforeCompile(shader, renderer);
    shader.uniforms.uMill = process.slabs;
    shader.uniforms.uFurnaces = process.furnaces;
    const decl = 'varying vec3 vMill;\n';
    shader.vertexShader =
      decl +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvMill=position;');
    shader.fragmentShader =
      decl +
      'uniform vec4 uMill; uniform float uFurnaces;\n' +
      shader.fragmentShader.replace(
        '#include <opaque_fragment>',
        `
      vec2 pos=vMill.xy;
      float x=abs(fract(pos.x/12.+.5)-.5)*12.;
      float y=abs(abs(pos.y+46.)-9.);
      float d2=x*x+y*y;
      float falloff=1.-smoothstep(48.,51.,abs(pos.x));
      float ambient=.67/(1.+d2*.42)*falloff;
      float spill=(.072+uNight*.46)*falloff;
      float south=smoothstep(51.,60.,-pos.y);
      float strip=max(.0,min(abs(abs(pos.x)-17.5),abs(abs(pos.x)-3.5))-2.24);
      if(uMill.w==0.&&pos.x<0.)strip=10.;
      float stain=earthNoise(pos*.45);
      float mask=smoothstep(42.,46.,-pos.y)*(1.-smoothstep(70.,74.,-pos.y));
      float rollers=mask/(1.+strip*strip*.62);
      vec2 joint=abs(fract(pos/6.+.5)-.5)*6.;
      float saw=(1.-smoothstep(.002,.041,min(joint.x,joint.y)))*(1.-smoothstep(.02,.33,fwidth(pos.x)));
      float shade=max(.12,1.-ambient-.58*south-.724*rollers)*(.73+.38*stain)*(1.-.54*saw);
      float light=0.;
      for(int f=0;f<2;f++){
        float dx=pos.x-uMill[2*f];
        float dy=max(0.,abs(pos.y-uMill[2*f+1])-4.);
        if(float(f)<uFurnaces)light+=1./(1.+.088*dx*dx+.11*dy*dy);
      }
      outgoingLight*=shade;
      outgoingLight+=spill*vec3(.81,.87,1.)/(1.+d2*.068);
      outgoingLight+=vec3(1.,.22,.015)*step(.5,uFurnaces)*(light*.437+south*.055);
      #include <opaque_fragment>
    `,
      );
  };
  return m;
}

function lettering(name) {
  const canvas = document.createElement('canvas');
  canvas.width = 1024;
  canvas.height = 216;
  const ctx = canvas.getContext('2d');
  ctx.fillStyle = '#e6e5d8';
  ctx.fillRect(0, 0, 1024, 216);
  ctx.fillStyle = '#283945';
  ctx.fillRect(5, 5, 1014, 206);
  ctx.fillStyle = '#f0e4d3';
  ctx.textAlign = 'center';
  ctx.font = 'bold 99px system-ui,sans-serif';
  ctx.fillText((stationNames[name] || name) + ' 製鋼所', 512, 114, 969);
  ctx.font = 'bold 46px system-ui,sans-serif';
  ctx.fillStyle = '#fdaa52';
  ctx.fillText(name.toUpperCase() + '   STEEL   WORKS', 512, 184, 936);
  const texture = new T.CanvasTexture(canvas);
  texture.flipY = false;
  texture.colorSpace = T.SRGBColorSpace;
  texture.anisotropy = 4;
  return texture;
}

function vapour() {
  const ctx = document.createElement('canvas').getContext('2d');
  ctx.canvas.width = ctx.canvas.height = 128;
  let seed = 131;
  const unit = () => ((seed = Math.imul(1664525, seed) + 1013904223) >>> 0) / 4294967296;
  for (let i = 0; i < 107; i++) {
    const a = unit() * Math.PI * 2,
      d = unit() * 41,
      x = 64 + Math.cos(a) * d,
      y = 64 + Math.sin(a) * d;
    const gradient = ctx.createRadialGradient(x, y, 0, x, y, 13 + unit() * 16);
    gradient.addColorStop(0, 'rgba(255,255,255,.19)');
    gradient.addColorStop(1, 'rgba(255,255,255,0)');
    ctx.fillStyle = gradient;
    ctx.fillRect(0, 0, 128, 128);
  }
  return new T.CanvasTexture(ctx.canvas);
}

// The works occupy a reserved block 80 m beyond the platform at either end.
// All meshes use the local rail frame. The same plant, level and stock are
// visible when approaching the station in a different service.
export function steelYard(core, model, materials, group, run, id, compact) {
  const end = run.km * 1000;
  const index = id === 0 ? 0 : id === Math.floor((end - 80) / 160) ? 1 : -1;
  const w = run.mills?.[index];
  if (!w) return;
  const name = index ? run.destination : run.origin;
  const plant = new T.Group();
  const x = index ? end - id * 160 - 80 : 80;
  const f = x / 8,
    i = Math.floor(f),
    at = 1 + 6 * i;
  const road = group.userData.road;
  const v = (k) => T.MathUtils.lerp(road[at + k], road[at + 6 + k], f - i);
  plant.position.set(v(0), v(1), v(2) - 0.782);
  plant.rotation.z = Math.atan2(-v(3), v(4));
  group.add(plant);
  const local = [];
  function own(m) {
    local.push(m);
    return m;
  }
  const nameplate = lettering(name);
  const process = { slabs: { value: new T.Vector4() }, furnaces: { value: 0 } };
  let burner;
  const palette = materials.map((m) => {
    if (m.name === 'Concrete') return own(apron(m, process));
    if (m.name === 'MillSign') {
      const sign = own(m.clone());
      sign.map = sign.emissiveMap = nameplate;
      sign.emissiveIntensity = 0.34;
      return sign;
    }
    if (m.name === 'HotSteel') {
      burner = own(m.clone());
      burner.onBeforeCompile = m.onBeforeCompile;
      burner.customProgramCacheKey = m.customProgramCacheKey;
      return burner;
    }
    return m;
  });
  const part = (i) => model(core.world('works', w.level, i), palette);
  const hall = part(0),
    bridge = part(1),
    trolley = part(2),
    magnet = part(3);
  bridge.position.set(0, -46, 11.27);
  trolley.position.z = 1.94;
  bridge.add(trolley);
  trolley.add(magnet);
  plant.add(hall, bridge);
  const wires = new T.Group();
  trolley.add(wires);
  const cable = new T.BoxGeometry(0.05, 0.05, 1);
  for (const side of [-1, 1])
    for (const y of [-0.43, 0.43]) {
      const line = new T.Mesh(
        cable,
        palette.find((m) => m.name === 'Iron'),
      );
      line.position.set(side * 0.71, y, -0.5);
      wires.add(line);
    }
  const steel = Array.from({ length: w.level }, (_, i) => {
    const billet = part(6);
    plant.add(billet);
    billet.position.set(i ? -17.5 : 17.5, -64, 2.8);
    return billet;
  });
  const goods = [];
  for (const [component, units] of [
    [4, 12 * w.level],
    [5, 6 * w.level],
  ]) {
    const first = part(component);
    for (let j = 0; j < units; j++) {
      const item = j === 0 ? first : first.clone();
      if (component === 4)
        item.position.set(
          -42 + (j % 3) * 6.7,
          -40.6 - Math.floor((j % 6) / 3) * 3.07,
          0.05 + Math.floor(j / 6) * 2.54,
        );
      else item.position.set(28 + (j % 2) * 12.29, -40.9 - Math.floor(j / 2) * 2.41, 0.1);
      plant.add(item);
      goods.push({ item, component, j });
    }
  }
  const vapors = [],
    haze = vapour();
  for (let i = 0; i < w.level; i++)
    for (let j = 0; j < (compact ? 9 : 16); j++) {
      const material = own(new T.SpriteMaterial({ map: haze, depthWrite: false }));
      const plume = new T.Sprite(material);
      plant.add(plume);
      vapors.push({ plume, x: i ? -61.87 : 61.87, t: j / (compact ? 9 : 16) });
    }
  let previous,
    age = 2.05;
  return {
    dispose() {
      haze.dispose();
      nameplate.dispose();
      for (const m of local) m.dispose();
    },
    update(time) {
      const hot = run.millLit?.[index];
      for (const { item, component, j } of goods)
        item.visible = (component === 4 ? w.stock / 24 : w.raw / 120) > j;
      if (hot && previous !== undefined) age += time - previous;
      previous = time;
      const rig = gantry(age, w.level);
      bridge.position.x = rig.x;
      trolley.position.y = rig.y - bridge.position.y;
      magnet.position.z = rig.z - bridge.position.z - trolley.position.z;
      wires.scale.z = -magnet.position.z - 0.56;
      for (let i = 0; i < steel.length; i++) {
        steel[i].visible = !!hot;
        steel[i].position.set(...rig.slabs[i]);
      }
      burner.emissiveIntensity = hot ? 3.64 + 0.39 * Math.sin(time * 16.7) : 0.11;
      process.slabs.value.set(
        rig.slabs[0][0],
        rig.slabs[0][1],
        rig.slabs[1]?.[0] ?? 0,
        rig.slabs[1]?.[1] ?? 0,
      );
      process.furnaces.value = hot ? w.level : 0;
      for (const { plume, x, t } of vapors) {
        const u = (t + time * 0.102) % 1;
        const radius = 6.3 + 21 * u;
        plume.position.set(
          x + u * u * 35,
          -91 + Math.sin(u * 5.2) * 2,
          48.3 + 24 * u + Math.sin(u * 12.1) * 0.68,
        );
        plume.scale.set(radius, radius * 1.26, 1);
        plume.material.color.setHex(run.sky === 2 ? 0x5d6974 : 0xc2c5c5);
        plume.material.opacity = (hot ? 0.318 : 0.037) * Math.pow(1 - u, 1.64);
      }
    },
  };
}
