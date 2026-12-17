import * as T from 'three';
import { passengers } from './travellers.js';

// Bake the car palette once per model. Headlights share the same instances.
function batch(parts, materials, night) {
  const pos = [],
    norm = [],
    color = [],
    lamp = [],
    index = [],
    distant = [];
  for (const part of parts) {
    const offset = pos.length / 3,
      mat = materials[part.id];
    const rgb =
      mat.name === 'Oak'
        ? [0.69, 0.376, 0.224]
        : mat.name === 'Body'
          ? [1, 1, 1]
          : mat.name === 'Glass'
            ? [0.029, 0.064, 0.087]
            : mat.color.toArray();
    for (let i = 0; i < part.vertices.length; i += 8) {
      const v = part.vertices;
      pos.push(v[i], v[i + 1], v[i + 2]);
      norm.push(v[i + 3], v[i + 4], v[i + 5]);
      color.push(...rgb);
      lamp.push(mat.name === 'Lamp' ? 1 : mat.name === 'Tail' ? -1 : 0);
    }
    // Keep the tyres, windows and lights. Skip the small metal fittings
    // in the distant batch. Both meshes share one set of vertices.
    const trim = mat.name === 'Alloy' || mat.name === 'Iron' || mat.name === 'Bright';
    for (const id of part.indices) {
      index.push(id + offset);
      if (!trim) distant.push(id + offset);
    }
  }
  const geometry = new T.BufferGeometry();
  for (const [k, v] of [
    ['position', pos],
    ['normal', norm],
    ['color', color],
  ])
    geometry.setAttribute(k, new T.Float32BufferAttribute(v, 3));
  geometry.setIndex(index);
  geometry.setAttribute('bulb', new T.Float32BufferAttribute(lamp, 1));
  const material = new T.MeshStandardMaterial({
    side: T.DoubleSide,
    vertexColors: true,
    roughness: 0.28,
    metalness: 0.43,
  });
  const mesh = new T.InstancedMesh(geometry, material, 96);
  material.onBeforeCompile = (shader) => {
    shader.uniforms.uNight = night;
    shader.vertexShader =
      'attribute float bulb; varying float vBulb;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvBulb=bulb;');
    shader.fragmentShader =
      'varying float vBulb;uniform float uNight;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `#include <color_fragment>
        if(vBulb>0.)totalEmissiveRadiance+=vec3(1.,.91,.74)*(.36+uNight*6.);
        if(vBulb<0.)totalEmissiveRadiance+=vec3(1.,.028,.013)*(.14+uNight*3.4);`,
      );
  };
  mesh.frustumCulled = false;
  mesh.receiveShadow = mesh.castShadow = true;
  mesh.count = 0;
  const outline = new T.BufferGeometry();
  for (const [name, attribute] of Object.entries(geometry.attributes)) outline.setAttribute(name, attribute);
  outline.setIndex(distant);
  const far = new T.InstancedMesh(outline, material, 96);
  far.frustumCulled = false;
  far.visible = false;
  far.count = 0;
  // Precompile the tinted batch even if the first street comes after a tunnel.
  mesh.setColorAt(0, swatch);
  far.setColorAt(0, swatch);
  return { near: mesh, far };
}
const palette = [0xfdfbf6, 0x9eb4c7, 0xefefef, 0x284761, 0xaf413e, 0xd2ccc5, 0x38404d];
const swatch = new T.Color();
const pose = new T.Object3D();

function contact(road, night) {
  const plane = new T.PlaneGeometry(road ? 17 : 1.04, road ? 4.2 : 0.72);
  plane.translate(road ? 4 : 0, 0, road ? 0.014 : 0.012);
  const material = new T.ShaderMaterial({
    uniforms: { uNight: night, uFade: { value: false } },
    transparent: true,
    depthWrite: false,
    vertexShader: `varying vec2 p;
      void main(){
        p=position.xy;
        gl_Position=projectionMatrix*modelViewMatrix*instanceMatrix*vec4(position,1.);
      }`,
    fragmentShader: `varying vec2 p;
      uniform float uNight;
      uniform bool uFade;
      void main(){
        ${
          road
            ? `
        vec2 under=abs(p)*vec2(.4,.88);
        float shade=1.-smoothstep(.54,1.05,max(under.x,under.y));
        float left=abs(p.y)-.59;
        float width=.245+max(0.,p.x)*.14;
        float beam=smoothstep(1.9,3.3,p.x)*(1.-smoothstep(2.8,12.,p.x))*exp(-left*left/(width*width));
        float rear=smoothstep(-4.4,-2.2,p.x)*(1.-smoothstep(-2.2,-1.,p.x))*exp(-left*left*8.);
        float halo=uNight*(.34*beam+.17*rear);
        vec3 bulb=mix(vec3(1.,.02,.01),vec3(.88,.74,.56),step(.01,p.x));
        gl_FragColor=vec4(mix(vec3(.003),bulb,step(.001,halo)),.64*shade+halo);
        if(uFade) gl_FragColor.a*=smoothstep(1./350.,1./165.,gl_FragCoord.w);
        `
            : `gl_FragColor=vec4(vec3(.008),.57*(1.-smoothstep(.16,.97,length(p*vec2(1.95,2.74)))));`
        }
        #include <colorspace_fragment>
      }`,
  });
  const mesh = new T.InstancedMesh(plane, material, 192);
  mesh.renderOrder = -1;
  mesh.frustumCulled = false;
  mesh.count = 0;
  return mesh;
}

export function streets(core, root, materials, faces) {
  const night = { value: 0 };
  const groups = [0, 1].map((n) => batch(core.world('car', n, 0), materials, night));
  const station = passengers(root, faces, true);
  const footprints = [contact(true, night), contact(false, night)];
  const batches = [...groups.flatMap(({ near, far }) => [near, far]), ...footprints];
  const direction = new T.Vector3();
  let viewer, origin, limit;
  root.add(...batches);
  function place(car, frames, x, dist, y, height, angle, size, tint, speed = 0) {
    const t = dist / 8,
      i = Math.min(19, Math.floor(t)),
      offset = 1 + i * 6;
    const value = (k) => frames[offset + k] + (frames[offset + k + 6] - frames[offset + k]) * (t - i);
    const a = value(3),
      b = value(4);
    pose.position.set(x + value(0) + y * a, value(1) + y * b, value(2) + height);
    // Match the depth used by the scene fog. Leave room behind the
    // camera for shadows and the reflections in a passing windscreen.
    const depth = car && viewer ? direction.dot(pose.position) - origin : 0;
    if (depth < -165 || depth > limit) return;
    const distant = car && viewer && pose.position.distanceToSquared(viewer) > 190 ** 2;
    const mesh = distant ? car.far : car?.near;
    if (mesh && mesh.count === mesh.instanceMatrix.count) return;
    const grade = height > 10 ? (frames[offset + 8] - frames[offset + 2]) / 8 : 0;
    pose.rotation.set(0, -grade * Math.cos(angle), Math.atan2(-a, b) + angle, 'ZYX');
    pose.scale.setScalar(size);
    pose.updateMatrix();
    if (mesh) {
      mesh.setMatrixAt(mesh.count, pose.matrix);
      mesh.setColorAt(mesh.count++, swatch.setHex(tint));
    } else if (!station.add(pose.matrix, tint, speed)) return;
    // The contact and headlight pool have faded by 350 m. Allow for
    // the full quad extending 12.5 m from the centre of the car.
    if (depth > 365) return;
    const shadow = footprints[mesh ? 0 : 1];
    if (shadow.count < shadow.instanceMatrix.count) shadow.setMatrixAt(shadow.count++, pose.matrix);
  }
  function draw(chunks, shift, index, time, compact, eye, gaze, flow, fog) {
    viewer = shift.scenery ? eye : null;
    direction.subVectors(gaze, eye).normalize();
    origin = direction.dot(eye);
    limit = fog + 4;
    footprints[0].material.uniforms.uFade.value = !!viewer;
    night.value = shift.sky === 2 ? 1 : shift.sky === 1 ? 0.31 : shift.sky === 3 ? 0.23 : 0;
    station.start(time, night.value, compact, eye, gaze);
    for (const mesh of batches) mesh.count = 0;
    for (const [id, chunk] of chunks) {
      if (shift.factory && id < 2) continue;
      const frames = chunk.userData.road;
      const x = chunk.position.x;
      if (shift.profile?.[id]?.[2] === 3) {
        // Left-hand traffic on the upper road. A slot stays tied to its
        // direction and lane across chunk boundaries and day/night changes.
        for (const dir of [-1, 1])
          for (let lane = 0; lane < 2; lane++) {
            const centre = shift.tracks === 2 ? 6 : 0;
            const y = centre + dir * (lane === 0 ? 8.27 : 3.87);
            const phase = dir * (time * (lane === 0 ? 19.1 : 24.2) + lane * 53 + 15);
            const gap = lane === 0 ? 76 : 95;
            for (let n = Math.ceil((id * 160 - phase) / gap); n * gap + phase < (id + 1) * 160; n++) {
              const seed = Math.imul(n + 4096 * dir + lane, 2654435769) >>> 0;
              if (seed % 7 === 0) continue;
              const s = n * gap + phase - id * 160;
              place(
                groups[+(seed % 4 === 1)],
                frames,
                x,
                s,
                y,
                11.643,
                dir > 0 ? 0 : Math.PI,
                0.98 + (seed % 19) * 0.006,
                palette[(seed >>> 11) % palette.length],
              );
            }
          }
        continue;
      }
      // A whole street used to disappear on a 160 m boundary. Follow
      // each car to the fog, using only the chunks actually on screen.
      const nearby = Math.abs(id - index) <= 2;
      if (frames[0] && (viewer ? chunk.visible : nearby))
        for (const side of [-1, 1])
          for (const dir of [-1, 1]) {
            const lane = side * (16.5 + (side === 1 && shift.tracks === 2 ? 12 : 0)) + dir * 2.12;
            // Index the moving lattice in absolute metres, so vehicles keep
            // their shape and colour when they cross a streaming boundary.
            const phase = dir * time * (10.8 + side * 1.25) + side * 12 + dir * 17;
            for (let n = Math.ceil((id * 160 - phase) / 51); n * 51 + phase < (id + 1) * 160; n++) {
              const seed = Math.abs(n * 7 + side * 13 + dir);
              const s = n * 51 + phase - id * 160;
              place(
                groups[+(seed % 3 === 0)],
                frames,
                x,
                s,
                lane,
                -0.82,
                dir > 0 ? 0 : Math.PI,
                1,
                palette[(seed + (n % 5) + 5) % palette.length],
              );
            }
          }
      if (!nearby) continue;
      const end = shift.km * 1000;
      if (Math.abs(id) > 1 && Math.abs(id - Math.floor(end / 160)) > 1) continue;
      const density = id < 2 ? shift.start : shift.end;
      const people = 6 + density * 3 + Math.min(14, Math.floor(shift.crowd / 40));
      const home = id < 2 ? 0 : end;
      for (let n = 0; n < people; n++) {
        const active = n % 4 === 1;
        const dir = n % 8 === 1 ? 1 : -1;
        const offset = active
          ? (n * 14.34 + 107 + ((time * dir * 1.14) % 107)) % 107
          : (n * 28.19 + shift.seed) % 79;
        const s = home - (active ? 2 : 17) - offset;
        if (Math.floor(s / 160) !== id) continue;
        if (!active && flow.walking.length && Math.abs(flow.door - s) < 14) continue;
        const key = Math.imul(shift.seed * 1169 + 31 + n, 2654435769) >>> 0;
        place(
          null,
          frames,
          x,
          s - id * 160,
          active ? 4.64 : 2.96 + (n % 3) * 0.47,
          1.286,
          active ? (dir > 0 ? 0 : Math.PI) : -1.5 + Math.sin(n * 23) * 0.85,
          0.943 + (key % 100) * 0.00119,
          key,
          active ? 0.9 : 0,
        );
      }
      for (const v of flow.walking) {
        if (Math.floor(v.x / 160) !== id) continue;
        const key = Math.imul(shift.seed * 2069 + v.n, 2654435769) >>> 0;
        place(null, frames, x, v.x - id * 160, v.y, 1.286, v.angle, 0.956 + (key % 100) * 0.00095, key, 1);
      }
    }
    station.finish();
    for (const { far } of groups) far.visible = far.count !== 0;
    for (const mesh of batches) {
      mesh.instanceMatrix.needsUpdate = true;
      if (mesh.instanceColor) mesh.instanceColor.needsUpdate = true;
    }
  }
  return {
    draw,
    clear() {
      station.clear();
      for (const mesh of batches) mesh.count = 0;
    },
  };
}
