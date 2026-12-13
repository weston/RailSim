import * as T from 'three';

// Bake the palette into each mesh so the entire traffic stream and both
// platforms use four draw calls regardless of the number of instances.
function batch(parts, materials, people, night) {
  const pos = [],
    norm = [],
    color = [],
    lamp = [],
    index = [];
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
    for (const id of part.indices) index.push(id + offset);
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
    roughness: people ? 0.84 : 0.28,
    metalness: people ? 0.01 : 0.43,
  });
  const mesh = new T.InstancedMesh(geometry, material, 96);
  if (!people) {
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
  }
  mesh.frustumCulled = false;
  mesh.receiveShadow = mesh.castShadow = true;
  mesh.count = 0;
  return mesh;
}
const palette = [0xfdfbf6, 0x9eb4c7, 0xefefef, 0x284761, 0xaf413e, 0xd2ccc5, 0x38404d];
const swatch = new T.Color();
const pose = new T.Object3D();

function contact(road, night) {
  const plane = new T.PlaneGeometry(road ? 17 : 1.04, road ? 4.2 : 0.72);
  plane.translate(road ? 4 : 0, 0, road ? 0.014 : 0.012);
  const material = new T.ShaderMaterial({
    uniforms: { uNight: night },
    transparent: true,
    depthWrite: false,
    vertexShader: `varying vec2 p;
      void main(){
        p=position.xy;
        gl_Position=projectionMatrix*modelViewMatrix*instanceMatrix*vec4(position,1.);
      }`,
    fragmentShader: `varying vec2 p;
      uniform float uNight;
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

export function streets(core, root, materials) {
  const night = { value: 0 };
  const groups = ['car', 'traveller'].flatMap((kind) =>
    [0, 1].map((n) => batch(core.world(kind, n, 0), materials, kind === 'traveller', night)),
  );
  const footprints = [contact(true, night), contact(false, night)];
  const batches = [...groups, ...footprints];
  root.add(...batches);
  function place(mesh, frames, x, dist, y, height, angle, size, tint) {
    if (mesh.count === mesh.instanceMatrix.count) return;
    const t = dist / 8,
      i = Math.min(19, Math.floor(t)),
      offset = 1 + i * 6;
    const value = (k) => frames[offset + k] + (frames[offset + k + 6] - frames[offset + k]) * (t - i);
    const a = value(3),
      b = value(4);
    pose.position.set(x + value(0) + y * a, value(1) + y * b, value(2) + height);
    pose.rotation.z = Math.atan2(-a, b) + angle;
    pose.scale.setScalar(size);
    pose.updateMatrix();
    mesh.setMatrixAt(mesh.count, pose.matrix);
    mesh.setColorAt(mesh.count++, swatch.setHex(tint));
    const shadow = footprints[height < 0 ? 0 : 1];
    if (shadow.count < shadow.instanceMatrix.count) shadow.setMatrixAt(shadow.count++, pose.matrix);
  }
  function draw(chunks, shift, index, time) {
    night.value = shift.sky === 2 ? 1 : shift.sky === 1 ? 0.31 : shift.sky === 3 ? 0.23 : 0;
    for (const mesh of batches) mesh.count = 0;
    for (const [id, chunk] of chunks) {
      if (Math.abs(id - index) > 2) continue;
      const frames = chunk.userData.road;
      const x = chunk.position.x;
      if (frames[0])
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
      const end = shift.km * 1000;
      if (Math.abs(id) > 1 && Math.abs(id - Math.floor(end / 160)) > 1) continue;
      const density = id < 2 ? shift.start : shift.end;
      const people = 6 + density * 3 + Math.min(14, Math.floor(shift.crowd / 40));
      for (let n = 0; n < people; n++) {
        const s = (id < 2 ? 0 : end) - 15 - ((n * 29.21 + shift.seed) % 83);
        if (Math.floor(s / 160) !== id) continue;
        place(
          groups[2 + (n % 2)],
          frames,
          x,
          s - id * 160,
          3.52 + (n % 3) * 0.59,
          1.29,
          -1.5 + Math.sin(n * 23) * 0.85 + 0.035 * Math.sin(time * 1.6 + n),
          0.94 + (n % 5) * 0.027,
          [0xfffffa, 0xb8b9bf, 0xc1b1b1, 0xfdf1df][n % 4],
        );
      }
    }
    for (const mesh of batches) {
      mesh.instanceMatrix.needsUpdate = true;
      if (mesh.instanceColor) mesh.instanceColor.needsUpdate = true;
    }
  }
  return {
    draw,
    clear() {
      for (const mesh of batches) mesh.count = 0;
    },
  };
}
