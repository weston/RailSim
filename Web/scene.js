import { streaming } from './stream.js';
import { file } from './files.js';
import * as T from 'three';
import { HDRLoader } from './vendor/HDRLoader.js';

// The simulation is right-handed with Z up. Rotate the entire railway once,
// keeping carriage transforms and interleaved vertex buffers in native space.
export async function createScene(canvas, core, catalog, progress) {
  const context = canvas.getContext('webgl2', {
    antialias: true,
    alpha: false,
    powerPreference: 'high-performance',
  });
  if (!context) throw Error('Enable WebGL 2 and hardware acceleration, then reload DreamRail.');
  const renderer = new T.WebGLRenderer({ canvas, context, antialias: true });
  renderer.toneMapping = T.ACESFilmicToneMapping;
  renderer.toneMappingExposure = 0.92;
  renderer.shadowMap.enabled = true;
  renderer.shadowMap.type = T.PCFShadowMap;
  const scene = new T.Scene(),
    root = new T.Group(),
    camera = new T.PerspectiveCamera(50, 1, 0.035, 1650);
  root.rotation.x = -Math.PI / 2;
  scene.add(root);
  scene.fog = new T.Fog(0xc8d7df, 80, 650);

  const sun = new T.DirectionalLight(0xffebcf, 2.45);
  sun.castShadow = true;
  Object.assign(sun.shadow.camera, { left: -45, right: 45, top: 45, bottom: -45, near: 3, far: 205 });
  sun.shadow.camera.updateProjectionMatrix();
  sun.shadow.mapSize.set(2048, 2048);
  sun.shadow.bias = -0.00014;
  sun.shadow.normalBias = 0.033;
  sun.shadow.radius = 1.3;
  scene.add(sun, sun.target, new T.HemisphereLight(0xe3efff, 0xd5bca3, 0.7));

  const loader = new T.TextureLoader(),
    pending = [];
  function texture(name, color = false) {
    let map;
    pending.push(
      new Promise((resolve, reject) => {
        map = loader.load(file('Art/' + name), resolve, undefined, () =>
          reject(Error('Missing texture ' + name)),
        );
      }),
    );
    map.wrapS = map.wrapT = T.RepeatWrapping;
    map.anisotropy = Math.min(8, renderer.capabilities.getMaxAnisotropy());
    map.flipY = false;
    if (color) map.colorSpace = T.SRGBColorSpace;
    return map;
  }
  function material(s) {
    const m = new T.MeshStandardMaterial({
      name: s.name,
      color: s.rgb,
      metalness: s.metal,
      roughness: s.rough,
      side: T.DoubleSide,
      emissive: s.rgb,
      emissiveIntensity: s.glow,
    });
    if (s.alpha < 1) {
      m.transparent = true;
      m.opacity = s.alpha;
      m.depthWrite = false;
      m.forceSinglePass = true;
    }
    if (s.map) {
      m.map = texture(s.map + '_diff_1k.jpg', true);
      m.normalMap = texture(s.map + '_nor_gl_1k.jpg');
      m.roughnessMap = texture(s.map + '_rough_1k.jpg');
      m.normalScale.y = -1;
    }
    if (s.name === 'Needles') {
      m.map = texture('fir_tree_01_twig_diff_1k.jpg', true);
      m.alphaMap = texture('fir_tree_01_twig_alpha_1k.jpg');
      m.alphaTest = 0.28;
    }
    if (['Aobane', 'Midori', 'Hinode'].includes(s.name)) {
      m.map = m.emissiveMap = texture(s.name + '.png', true);
      m.emissiveIntensity = 0.3;
    }
    return m;
  }

  progress('Lighting the valley');
  const sky = new HDRLoader().loadAsync(file('Art/sky.hdr'));
  const base = core.surfaces(0).map(material);
  const [environment] = await Promise.all([sky, ...pending]);
  environment.mapping = T.EquirectangularReflectionMapping;
  scene.environment = scene.background = environment;
  scene.environmentIntensity = 0.65;
  scene.backgroundIntensity = 0.8;

  function model(parts, materials = base) {
    const group = new T.Group();
    for (const part of parts) {
      const geometry = new T.BufferGeometry();
      const data = new T.InterleavedBuffer(part.vertices, 8);
      geometry.setAttribute('position', new T.InterleavedBufferAttribute(data, 3, 0));
      geometry.setAttribute('normal', new T.InterleavedBufferAttribute(data, 3, 3));
      geometry.setAttribute('uv', new T.InterleavedBufferAttribute(data, 2, 6));
      geometry.setIndex(new T.BufferAttribute(part.indices, 1));
      const mat = materials[part.id];
      const mesh = new T.Mesh(geometry, mat);
      mesh.castShadow = !mat.transparent && !['Grass', 'Slope', 'Rice', 'Shadow', 'Water'].includes(mat.name);
      mesh.receiveShadow = !mat.transparent;
      if (mat.transparent) mesh.renderOrder = 2;
      group.add(mesh);
    }
    return group;
  }

  const sections = [],
    districts = [0, 0],
    trains = [];
  let lines = 0;
  function section(kind, index, k, center, distance) {
    const group = model(core.world(kind, index, k));
    root.add(group);
    sections.push({ group, center, distance });
  }
  progress('Laying the Midori Line');
  section('station', 0, 0, -45, 715);
  for (let i = -1; i <= 8; ++i) {
    section('land', i, 0, i * 160 + 80, 760);
    if (i % 3 === 0) await new Promise(requestAnimationFrame);
  }

  const puff = document.createElement('canvas');
  puff.width = puff.height = 64;
  const brush = puff.getContext('2d');
  const fade = brush.createRadialGradient(32, 32, 0, 32, 32, 32);
  fade.addColorStop(0, '#ffffff');
  fade.addColorStop(1, '#ffffff00');
  brush.fillStyle = fade;
  brush.fillRect(0, 0, 64, 64);
  const vapor = new T.CanvasTexture(puff);

  function assemble(slot, spec) {
    const group = new T.Group(),
      nodes = [],
      glass = [],
      local = [];
    const materials = core.surfaces(slot).map((s, i) => {
      if (!['Paint', 'Ribbon', 'Body', 'Fabric'].includes(s.name)) return base[i];
      const mat = material(s);
      local.push(mat);
      return mat;
    });
    for (const car of core.assemble(slot)) {
      const body = model(car.body, materials);
      group.add(body);
      nodes.push(body);
      glass.push(body.children.filter((m) => m.material.transparent));
      for (const part of car.parts) {
        const piece = model(part, materials);
        body.add(piece);
        nodes.push(piece);
      }
    }
    for (const node of nodes) node.matrixAutoUpdate = false;
    const smoke = [];
    if (spec.steam) {
      for (let i = 0; i < 24; ++i) {
        const sprite = new T.Sprite(new T.SpriteMaterial({ map: vapor, depthWrite: false, color: 0xe5e3de }));
        sprite.renderOrder = 3;
        local.push(sprite.material);
        group.add(sprite);
        smoke.push(sprite);
      }
    }
    root.add(group);
    return {
      matches: (s) =>
        spec.series === s.series && spec.nose === s.nose && spec.paint === s.paint && spec.cars === s.cars,
      update(time, eye) {
        const frames = core.pose(slot);
        group.visible = national || Math.abs(frames[1] - 42 - eye) < 755;
        if (!group.visible) return;
        for (let i = 0; i < nodes.length; ++i) {
          nodes[i].matrix.fromArray(frames, 3 + 16 * i);
          nodes[i].matrixWorldNeedsUpdate = true;
        }
        glass.forEach((windows, i) => {
          for (const m of windows) m.visible = i !== frames[0];
        });
        smoke.forEach((sprite, i) => {
          const age = (time * 0.63 + i / smoke.length) % 1;
          sprite.position
            .set(-2.28 - age * (1 + Math.min(frames[2], 24)), Math.sin(i * 1.7) * age, 4.24 + age * 5.1)
            .applyMatrix4(nodes[0].matrix);
          sprite.scale.setScalar(0.77 + 3.7 * age);
          sprite.material.opacity = 0.42 * (1 - age);
        });
      },
      dispose() {
        root.remove(group);
        group.traverse((node) => {
          if (node.isMesh) node.geometry.dispose();
        });
        for (const mat of local) mat.dispose();
      },
    };
  }

  const travel = streaming(core, root, model, base, scene, sun);
  let national = false;
  let compact = matchMedia('(max-width: 720px), (pointer: coarse)').matches;
  try {
    const setting = localStorage.getItem('DreamRail.quality');
    if (setting === 'light' || setting === 'high') compact = setting === 'light';
  } catch {
    /* Storage is optional. */
  }
  renderer.shadowMap.enabled = !compact;
  function sync(s) {
    national = !!s.shift;
    travel.sync(s, compact);
    const specs = [s.prototype, ...s.trains.map((t) => t.design)];
    if (s.shift?.passing) specs.push(core.passing(...s.shift.passing));
    while (trains.length > specs.length) trains.pop().dispose();
    while (lines < s.slots) {
      for (let k = 0; k < catalog.sections; ++k) section('line', lines, k, 60 + 360 * k, 950);
      ++lines;
    }
    s.towns.forEach((town, i) => {
      while (districts[i] <= town.level) section('town', i, districts[i]++, i * catalog.distance, 750);
    });
    specs.forEach((spec, i) => {
      if (trains[i]?.matches(spec)) return;
      trains[i]?.dispose();
      trains[i] = assemble(i, spec);
    });
  }

  let elapsed = 0;
  function render(cam, dt, left, bottom, paused) {
    const [x, y, z, tx, ty, tz, fov] = cam;
    const width = canvas.clientWidth,
      height = canvas.clientHeight;
    const ratio = Math.min(devicePixelRatio, compact ? 1 : 1.6, Math.sqrt(3250000 / (width * height)));
    if (Math.floor(width * ratio) !== canvas.width || Math.floor(height * ratio) !== canvas.height) {
      renderer.setPixelRatio(ratio);
      renderer.setSize(width, height, false);
    }
    camera.position.set(x, z, -y);
    camera.lookAt(tx, tz, -ty);
    camera.aspect = width / height;
    const viewWidth = Math.max(width - left, 1),
      viewHeight = Math.max(height - bottom, 1);
    const aspect = Math.max(0.69, Math.min(viewWidth / viewHeight, 2.1));
    const halfHeight = (Math.tan((fov * Math.PI) / 360) / aspect) * (height / viewHeight);
    camera.fov = (360 * Math.atan(halfHeight)) / Math.PI;
    camera.updateProjectionMatrix();
    camera.projectionMatrix.elements[8] -= left / width;
    camera.projectionMatrix.elements[9] -= bottom / height;
    camera.projectionMatrixInverse.copy(camera.projectionMatrix).invert();

    // Keep the shadow volume near the viewer, including when driving the return cab.
    const distance = Math.hypot(x - tx, y - ty, z - tz);
    const ahead = distance < 3 ? 15 : 1;
    sun.target.position.set(x + (tx - x) * ahead, Math.max(2, tz), -y - (ty - y) * ahead);
    sun.position.set(59, 80, 35).add(sun.target.position);
    for (const s of sections) s.group.visible = !national && Math.abs(s.center - x) < s.distance;
    if (!paused) elapsed += dt;
    for (const train of trains) train.update(elapsed, x);
    travel.light(camera, elapsed);
    renderer.render(scene, camera);
  }

  return {
    sync,
    release: travel.clear,
    render,
    get compact() {
      return compact;
    },
    quality() {
      compact = !compact;
      try {
        localStorage.setItem('DreamRail.quality', compact ? 'light' : 'high');
      } catch {
        /* Session only. */
      }
      renderer.shadowMap.enabled = !compact;
      return compact;
    },
  };
}
