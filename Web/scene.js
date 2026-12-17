import { isMizuFabric } from './mizukaze-fabric.js';
import { landscape } from './landscape.js';
import { darkness, underground } from './underground.js';
import { trackwork } from './trackwork.js';
import { highlands, horizon } from './horizon.js';
import { rollingStock } from './finish.js';
import { arrivalLights } from './hinotori.js';
import { isSeatFinish, seatFinish } from './tsubame.js';
import { weave, chairRows, hokkaidoCarpet } from './mini-cars.js';
import { followCurve } from './body-tilt.js';
import { rainGlass, installWiper } from './rain.js';
import { commuterSigns } from './commuter.js';
import { carriageSigns } from './side-boards.js';
import { instrumentPanel } from './panel.js';
import { exhaust } from './exhaust.js';
import { streaming } from './stream.js';
import { passingPosition, passingRate } from './route-profile.js';
import { strait } from './strait.js';
import { trainworks } from './trainworks.js';
import { seating } from './seating.js';
import { chairs, coachBatches, fittingBatches, recliners, slidingDoors } from './coach.js';
import { railGeometry } from './sculpt.js';
import { passengers } from './travellers.js';
import { loadFaces } from './portraits.js';
import { interchange } from './platform.js';
import { file } from './files.js';
import * as T from 'three';
import { skyPixels, unpack } from './packed.js';

async function daylight() {
  const { data, width, height } = skyPixels(await unpack('Daylight.bin'));
  const map = new T.DataTexture(data, width, height, T.RGBAFormat, T.HalfFloatType);
  map.colorSpace = T.LinearSRGBColorSpace;
  map.minFilter = map.magFilter = T.LinearFilter;
  map.flipY = map.needsUpdate = true;
  return map;
}

// This transform is fixed to the viewport and the selected cab. It must
// not change as speed, wheel pose or the driver's gaze change.
export function frameView(camera, latest, fov, width, height, left, bottom) {
  camera.aspect = width / height;
  const viewWidth = Math.max(width - left, 1),
    viewHeight = Math.max(height - bottom, 1);
  const aspect = Math.max(0.69, Math.min(viewWidth / viewHeight, 2.1));
  let halfHeight = (Math.tan((fov * Math.PI) / 360) / aspect) * (height / viewHeight);
  if (latest.shift?.trip && latest.view === 1) {
    // A low speedometer needs space over the dock in landscape. On a
    // narrow phone, keep the monitor or both ends of the scale in shot.
    const code = latest.shift.code;
    let min = bottom ? 0.51 : 0;
    let max = 0.52;
    if (latest.design.steam) {
      min = bottom ? 0.55 : 0.48;
      max = Math.max(max, min);
    } else if (
      code === '103' ||
      code === '201' ||
      code === '205' ||
      code === 'G1000' ||
      code === 'G1140' ||
      code === 'OM400'
    ) {
      // The motor controller and clock sit under a deep metal hood.
      min = bottom ? 0.607 : 0.519;
      max = T.MathUtils.clamp((0.277 * height) / width, 0.617, 0.673);
    } else if (code === 'E233' || code === 'Chuo' || code === 'E235' || code === '323') {
      max = T.MathUtils.clamp((0.189 * height) / width, 0.423, 0.51);
    } else if (code === '0' || code === '100' || code === '200') {
      max = T.MathUtils.clamp((0.255 * height) / width, 0.52, 0.65);
    }
    halfHeight = Math.min(max, Math.max(min, halfHeight));
    if (latest.shift.scenery) {
      // Give distant station signs, glass and roof edges more depth precision.
      // Keep even the far corner of the near plane inside the cab's 15 cm
      // clear radius, including an off-centre view above the controls.
      const x = (halfHeight * (width + left)) / height,
        y = (halfHeight * (height + bottom)) / height;
      camera.near = Math.max(0.035, 0.15 / Math.hypot(x, y, 1));
    }
  }
  camera.fov = (360 * Math.atan(halfHeight)) / Math.PI;
  camera.updateProjectionMatrix();
  camera.projectionMatrix.elements[8] -= left / width;
  camera.projectionMatrix.elements[9] -= bottom / height;
  camera.projectionMatrixInverse.copy(camera.projectionMatrix).invert();
}

// The simulation is right-handed with Z up. Rotate the entire railway once,
// keeping carriage transforms and interleaved vertex buffers in native space.
export async function createScene(canvas, core, catalog, progress, initial) {
  const context = canvas.getContext('webgl2', {
    antialias: true,
    alpha: false,
    powerPreference: 'high-performance',
  });
  if (!context) throw Error('Enable WebGL 2 and hardware acceleration, then reload kaitrain2.');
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
  const stock = rollingStock(renderer, scene);
  let plant;
  const rain = rainGlass(renderer);
  camera.layers.enable(1);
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

  const loader = new T.ImageLoader(),
    textures = new Map();
  function texture(name, group, color = false) {
    const key = name + '/' + color;
    if (textures.has(key)) return textures.get(key).map;
    const map = new T.Texture();
    map.wrapS = map.wrapT = T.RepeatWrapping;
    map.anisotropy = Math.min(8, renderer.capabilities.getMaxAnisotropy());
    map.flipY = false;
    if (color) map.colorSpace = T.SRGBColorSpace;
    textures.set(key, { name, group, map });
    return map;
  }
  let watch = initial?.watch;
  const jobs = (promises) => (watch ? promises.map(watch) : promises);
  // Give materials stable texture objects. Populate each image once,
  // before its first journey, even after a change of route or mode.
  function prepare(run) {
    const required = run ? core.routeTextures() : null;
    const pending = [];
    for (const { name, group, map } of textures.values()) {
      if (map.image || required?.[group] === false || (run && group === 'signs')) continue;
      pending.push(
        loader.loadAsync(file('Art/' + name)).then(
          (image) => {
            map.image = image;
            map.needsUpdate = true;
          },
          () => {
            throw Error('Missing texture ' + name);
          },
        ),
      );
    }
    return pending.length ? Promise.all(jobs(pending)) : null;
  }
  const panel = instrumentPanel(renderer);
  let lastPanel = -Infinity;
  function updatePanel(s) {
    const now = performance.now();
    if (s.view !== 1 || s.office || s.editing) return;
    if (
      now - lastPanel < 125 &&
      s.shift === latest?.shift &&
      latest?.view === 1 &&
      s.design.series === latest.design.series
    )
      return;
    lastPanel = now;
    const m = catalog.models[s.design.series],
      service = s.trains[s.active];
    const reverse = service?.destination === 0;
    const km = s.shift?.km ?? catalog.distance / 1000;
    const readings = {
      from: s.shift?.origin ?? s.towns[reverse ? 1 : 0].name,
      to: s.shift?.destination ?? s.towns[reverse ? 0 : 1].name,
      km,
      position: reverse ? km - s.position / 1000 : s.position / 1000,
      code: m.code,
      limit: s.design.speed,
      freight: s.design.freight,
      cars: s.design.cars,
      speed: s.speed,
      stop: s.stop,
      arrived: s.shift?.done,
      auto: s.auto,
      open: s.openDoor,
      acceleration: s.acceleration,
      manifest: s.shift?.manifest ?? (service ? service.load + (m.freight ? ' t' : ' riders') : 'TEST'),
    };
    panel.update(readings, m.family === 1);
  }
  function material(s) {
    if (s.name === 'GroveShade')
      return new T.ShaderMaterial({
        name: s.name,
        side: T.DoubleSide,
        transparent: true,
        forceSinglePass: true,
        depthWrite: false,
        vertexShader: `varying vec2 local; void main(){
        local=uv*2.-1.;
        vec4 p=vec4(position,1.);
        #ifdef USE_INSTANCING
          p=instanceMatrix*p;
        #endif
        gl_Position=projectionMatrix*modelViewMatrix*p;
      }`,
        fragmentShader: `varying vec2 local;void main(){
        float r=dot(local,local);
        float fade=max(0.,1.-r);
        gl_FragColor=vec4(.017,.029,.036,.5*fade*fade+.2*exp(-r*31.));
      }`,
      });
    if (s.name === 'Panel') return panel.material;
    if (s.name === 'Hearth' || s.name === 'FireDoor') return stock.hearth(s);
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
      m.map = texture(s.map + '_diff_1k.jpg', s.map, true);
      m.normalMap = texture(s.map + '_nor_gl_1k.jpg', s.map);
      m.roughnessMap = texture(s.map + '_rough_1k.jpg', s.map);
      m.normalScale.y = -1;
    }
    if (s.name === 'Tea') m.map = texture('Tea.webp', s.name, true);
    const plants = { Needles: 'fir_tree_01_twig', Crown: 'leaves', Meadow: 'grass_medium_01' };
    if (plants[s.name]) {
      m.map = texture(plants[s.name] + '_diff_1k.jpg', s.name, true);
      m.alphaMap = texture(plants[s.name] + '_alpha_1k.jpg', s.name);
      m.alphaTest = 0.28;
    }
    if (['Aobane', 'Midori', 'Hinode', 'Fixtures'].includes(s.name)) {
      m.map = m.emissiveMap = texture(s.name + '.png', 'signs', true);
      m.emissiveIntensity = 0.3;
    }
    return m;
  }

  progress('Loading the scenery');
  const sky = daylight();
  const sceneryPalette = initial?.palette ?? core.surfaces(0);
  const base = sceneryPalette.map(material);
  const outdoors = landscape(scene);
  base.forEach(outdoors.apply);
  const tunnelLight = underground();
  base.forEach(tunnelLight.apply);
  const canopy = texture('Canopy.webp', 'Canopy', true);
  const [environment, faces, terrain] = await Promise.all([
    ...jobs([sky, loadFaces(), highlands()]),
    prepare(initial?.run),
  ]).catch((error) => {
    // The next attempt uses this same canvas. Release the failed renderer
    // and its context listeners before the player can retry.
    panel.dispose();
    renderer.dispose();
    throw error;
  });
  watch = undefined;
  for (const map of [faces.atlas, faces.cloth]) renderer.initTexture(map);
  const riders = passengers(root, faces);
  environment.mapping = T.EquirectangularReflectionMapping;
  scene.environment = scene.background = environment;
  scene.environmentIntensity = 0.65;
  scene.backgroundIntensity = 0.8;
  const ranges = horizon(scene, environment, terrain);
  base.forEach(ranges.fade);
  const crossing = strait(core, root, model, base, scene, sun, canopy, renderer, camera);

  function model(parts, materials = base) {
    const group = new T.Group();
    for (const part of parts) {
      const geometry = railGeometry(part);
      const mat = materials[part.id];
      const mesh = new T.Mesh(geometry, mat);
      mesh.castShadow =
        !mat.transparent && !['Grass', 'Slope', 'Rice', 'Shadow', 'Water', 'River', 'Ice'].includes(mat.name);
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
  function midori(s) {
    if (s.slots < lines || s.towns.some((town, i) => town.level + 1 < districts[i])) {
      for (const part of sections.splice(0)) {
        root.remove(part.group);
        part.group.traverse((n) => n.geometry?.dispose());
      }
      lines = 0;
      districts.fill(0);
    }
    if (!sections.length) {
      section('station', 0, 0, -45, 715);
      for (let i = -1; i <= 8; ++i) section('land', i, 0, i * 160 + 80, 760);
    }
    while (lines < s.slots) {
      for (let k = 0; k < catalog.sections; ++k) section('line', lines, k, 60 + 360 * k, 950);
      ++lines;
    }
    s.towns.forEach((town, i) => {
      while (districts[i] <= town.level) section('town', i, districts[i]++, i * catalog.distance, 750);
    });
  }

  // Only fixed liveries from the route definitions use these palettes.
  // Keep the compiled paint, including the instanced variant, across
  // rides. The passing train and all its buffers still leave at release.
  const servicePaint = new Map(),
    serviceBatches = { liveries: new Map(), copies: new Map() };
  // Keep the program references for one draw when changing trains. A
  // matching finish on the next train can take its own reference before
  // three.js deletes the linked program. Geometry and maps leave at once.
  const retiring = [];
  function retire(resource) {
    if (resource.isMaterial && retiring.length < 128) retiring.push(resource);
    else resource.dispose();
  }
  function assemble(slot, spec) {
    const entry = catalog.models[spec.series];
    const length = (entry.length - 0.55 * (entry.cars - 1)) / entry.cars;
    const manufacturing = !!latest.shift?.factory;
    // On the Japan network a hauled set can end in a non-driving wagon.
    // Its pose stream has no dial node. Rebuild on a move to/from Midori.
    const oneWay = !!latest.shift;
    const scenicService = slot === 1 && !!latest.shift?.scenery?.meet;
    const waiting = scenicService && latest.shift.scenery.meet.waiting;
    // A full passing set (including the Sunrise) can be longer than
    // its workshop version. Keep the last coach until it clears view.
    const fullSet = waiting || (scenicService && spec.cars !== entry.cars);
    const serviceLength = fullSet ? entry.rideLength : entry.length;
    const e233 = entry.code === 'E233' || entry.code === 'Chuo';
    let wiper, sign;
    const steam = [];
    const group = new T.Group(),
      nodes = [],
      bogies = [],
      coaches = [],
      glass = [],
      lamps = [],
      local = [];
    const palette = core.surfaces(slot);
    const arrival = entry.code === 'K80000' && spec.cars === 8 ? arrivalLights() : null;
    const materials = palette.map((s, i) => {
      if (arrival && s.name === 'CabMist') {
        tunnelLight.apply(arrival.material);
        local.push(arrival.material);
        return arrival.material;
      }
      const woven =
        s.name.endsWith('Weave') ||
        (entry.code === 'C11' && s.name === 'MossFabric') ||
        (entry.code === '87' && isMizuFabric(s.name));
      if (entry.code === 'H5' && s.name !== 'Carpet' && s.name.endsWith('Carpet')) {
        const mat = hokkaidoCarpet(s);
        tunnelLight.apply(mat);
        local.push(mat);
        return mat;
      }
      if (woven || (['800', '285'].includes(entry.code) && isSeatFinish(s.name))) {
        const mat = woven ? weave(s, entry.code) : seatFinish(s);
        tunnelLight.apply(mat);
        local.push(mat);
        return mat;
      }
      if (['Linen', 'Carpet'].includes(s.name)) {
        const mat = stock.saloon(base[i], entry.code, length);
        if (
          [
            'E5',
            'H5',
            'N700S',
            '200',
            '300',
            '700',
            'RailStar',
            'Chuo',
            '323',
            '285',
            'LSE',
            'VSE',
            'GSE',
            'K50000',
            'K80000',
            'E259',
            'E353',
            '885',
            'AE',
            '001',
            'N100',
            'E261',
            'E001',
            '87',
            'Stars',
            'G1000',
            'G1140',
            'Paleo',
            '9600',
            'D51',
          ].includes(entry.code)
        )
          mat.color.setHex(s.rgb);
        if (['Chuo', '323'].includes(entry.code) && s.name === 'Carpet') mat.roughness = s.rough;
        local.push(mat);
        return mat;
      }
      if (
        !(entry.code === 'Ginga' && ['Indigo', 'CabBlue'].includes(s.name)) &&
        !(e233 && s.name === 'Carmine') &&
        !['Paint', 'Ribbon', 'Body', 'Fabric', 'Glass', 'Zinc', 'Safflower'].includes(s.name)
      ) {
        // The scene can outlive the selected train. Only share a finish
        // with buildings and passing stock if the actual recipe matches.
        // A common name alone turns maroon freight boxes orange, for example.
        const common = sceneryPalette[i];
        if (
          s.rgb === common.rgb &&
          s.glow === common.glow &&
          s.rough === common.rough &&
          s.metal === common.metal &&
          s.alpha === common.alpha &&
          s.map === common.map
        )
          return base[i];
        const mat = material(s);
        tunnelLight.apply(mat);
        local.push(mat);
        return mat;
      }
      const key = scenicService && [s.name, s.rgb, s.rough, s.metal, spec.steam].join('/');
      if (key && servicePaint.has(key)) return servicePaint.get(key);
      const mat = stock.finish(s, spec.steam, entry.code);
      tunnelLight.apply(mat);
      if (scenicService) {
        ranges.fade(mat);
        servicePaint.set(key, mat);
        serviceBatches.copies.set(mat, null);
      } else local.push(mat);
      return mat;
    });
    const merge = fittingBatches(materials, (m) => local.push(m), scenicService ? serviceBatches : null);
    const batches = coachBatches(
      group,
      (parts) => model(merge(parts), materials),
      manufacturing,
      scenicService ? serviceBatches.copies : null,
    );
    const assembly = core.assemble(slot);
    const { cars, update: updateDoors } = manufacturing
      ? { cars: assembly }
      : slidingDoors(assembly, materials);
    const detail = chairRows(
      entry.code,
      palette,
      (parts) => model(merge(parts), materials),
      (mesh) => local.push(mesh),
      tunnelLight.apply,
    );
    for (const [carIndex, car] of cars.entries()) {
      const body = batches.piece(car.body, carIndex);
      if (car.cargo) batches.cargo(car, carIndex, body);
      group.add(body);
      coaches.push({
        body,
        anchors: car.seats,
        chairs: car.chairs,
        width: car.width,
        offset: car.offset,
        length: car.span ?? length,
        wheels: car.wheels,
        entries: car.entries,
        singleDoors: car.singleDoors,
        folding: car.folding,
        aftOnly: car.aftOnly,
        upperWindows: car.upperWindows,
        rows: car.rows,
        pitch: car.pitch,
        start: car.start,
        style: car.style,
      });
      nodes.push(body);
      const windows = car.windows ? batches.piece(car.windows, carIndex, body) : null;
      if (car.insignia) body.add(batches.piece(car.insignia, carIndex, body));
      glass.push(
        (windows ? body.children.concat(windows.children) : body.children)
          .filter((m) => m.material?.name === 'Glass')
          .map((mesh) => ({ mesh, exterior: mesh.material })),
      );
      if (windows) body.add(windows);
      if (car.recliner) recliners(batches, car, carIndex, body, core)(0);
      detail.fit(car, body, carIndex)?.(core.turnSeats(0));
      if (car.driverRadius) steam.push(exhaust(body, car.driverRadius, sun, local));
      if (car.sign) sign = car.sign;
      if (car.wiper) wiper = installWiper(body, car, materials);
      stock.contact(body, car.span ?? length);
      if (car.lamps && !manufacturing) {
        const lights = stock.headlamps(body, car.lamps, carIndex > 0);
        // The centre of each cluster may be many metres behind its
        // coupler. Long trains cross the same portal at different times.
        const offset = lights.geometry.boundingSphere.center.x - (car.offset ?? carIndex * (length + 0.55));
        lamps.push({ lights, offset });
      }
      const trucks = car.bogies
        ? new T.Group()
        : car.trucks
          ? batches.piece(car.trucks, carIndex, body)
          : null;
      if (trucks) {
        coaches.at(-1).trucks = trucks;
        body.add(trucks);
        // The wheels and bogies are siblings. Their matrices both
        // include the track tangent and share the roll compensation.
        if (car.bogies)
          for (const template of car.bogies) {
            const pivot = batches.piece(template, carIndex, trucks);
            trucks.add(pivot);
            bogies.push(pivot);
          }
      }
      if (car.pantograph) {
        const mount = entry.code === '885' && trucks && !manufacturing ? trucks : body;
        mount.add(batches.piece(car.pantograph, carIndex, mount));
      }
      let index = 0;
      for (const piece of batches.parts(car, carIndex, body)) {
        (trucks && index++ < car.axles ? trucks : body).add(piece);
        nodes.push(piece);
      }
    }
    nodes.push(...bogies);
    const currentStop = () =>
      (coaches[0]?.entries || coaches[0]?.singleDoors || coaches[0]?.folding) && latest.shift?.trip
        ? scenicService && !(waiting && latest.shift.reverse)
          ? latest.shift.origin
          : latest.shift.destination
        : null;
    const destination = currentStop();
    if (destination && sign) commuterSigns(coaches, entry.code, destination, local, sign);
    const signs =
      destination &&
      carriageSigns(
        group,
        coaches,
        entry.code,
        destination,
        local,
        scenicService ? latest.shift.destination : latest.shift.origin,
      );
    for (const node of nodes) node.matrixAutoUpdate = false;
    batches.finish();
    const focus = new T.Vector3();
    const seats = seating(
      coaches.map((v) => v.anchors),
      spec.capacity,
      123 + spec.series * 51 + slot,
    );
    const chairsLOD = chairs(
      renderer,
      catalog.models[spec.series].code,
      materials.find((m) => m.name === 'Fabric').color.getHex(),
      coaches,
      seats.cars,
    );
    group.traverse((n) => n.layers.set(1));
    root.add(group);
    // On later tickets the initial preload has already run. A passing
    // train can be outside the fog for several cells, so compile its paint
    // now and let the usual opening frames prepare the uniform locations.
    let linking;
    if (scenicService) {
      const first = renderer.info.programs.length;
      linking = renderer.compileAsync(group, camera, scene).then(() => {
        linking = null;
      });
      warming.push(...renderer.info.programs.slice(first));
    }
    return {
      seats,
      coaches,
      scenicService,
      focus: () =>
        focus
          .set(-6.7, 0, 2.28)
          .applyMatrix4(nodes[0].matrix)
          .applyAxisAngle(new T.Vector3(1, 0, 0), -Math.PI / 2),
      matches: (s) =>
        oneWay === !!latest.shift &&
        scenicService === (slot === 1 && !!latest.shift?.scenery?.meet) &&
        destination === currentStop() &&
        manufacturing === !!latest.shift?.factory &&
        spec.series === s.series &&
        spec.nose === s.nose &&
        spec.paint === s.paint &&
        spec.cars === s.cars,
      update(time, eye) {
        const frames = core.pose(slot);
        group.visible = national || Math.abs(frames[1] - 42 - eye.x) < 755;
        if (scenicService) {
          // The leading cab moves towards lower chainage. Keep the last
          // coach until it too has disappeared into the distant landscape.
          const rearFirst = waiting && latest.shift.reverse;
          const ahead = frames[1] - latest.position - (rearFirst ? serviceLength : 0);
          group.visible = ahead < 980 && ahead + serviceLength > -980;
        }
        if (!group.visible) return;
        if (arrival && !slot && latest.shift && !manufacturing) {
          const metres = latest.shift.km * 1000 - latest.position;
          arrival.update(1 - T.MathUtils.smoothstep(metres, 92, 425));
        }
        for (let i = 0; i < nodes.length; ++i) {
          nodes[i].matrix.fromArray(frames, 3 + 16 * i);
          nodes[i].matrixWorldNeedsUpdate = true;
        }
        if ((entry.code === 'E353' || entry.code === '885') && !manufacturing) {
          // The driver's horizon is level. Keep the desk and interior in
          // that same frame, including after switching from Outside.
          const speed = frames[0] < 0 ? frames[2] : 0;
          followCurve(coaches, speed, entry.code === '885');
        }
        if (manufacturing) {
          const h = latest.shift.install.lift;
          for (const { body, trucks } of coaches) {
            body.matrix.elements[14] += h;
            trucks.position.z = -h;
          }
        }
        rain.windows(glass, frames[0], wiper, spec.nose / 100);
        const sky = latest.shift?.sky;
        const ambient = sky === 2 ? 1 : sky === 1 ? 0.21 : 0;
        // Passing services can travel toward the start of the route.
        // Read the service direction independently of the track's bends.
        const returning = slot > 0 && (scenicService || latest.shift?.passing?.[slot - 1]?.[2]);
        for (const { lights, offset } of lamps) {
          lights.visible = false;
          if (frames[0] >= 0 || !stock.facesViewer(lights, eye)) continue;
          const cover =
            latest.shift?.profile && ambient < 1
              ? darkness(latest.shift.profile, frames[1] + (returning ? -offset : offset))
              : 0;
          const strength = Math.max(ambient, 0.83 * cover);
          lights.visible = strength > 0.001;
          lights.userData.strength = strength;
        }
        updateDoors?.(nodes);
        batches.update();
        signs?.();
        detail.update(eye, compact, frames[0]);
        chairsLOD?.update(eye, frames[0], compact, latest);
        const { shift, trains, active, seatCar, seatIndex } = latest;
        const count = shift ? (slot === 0 ? flow.onboard : shift.loads?.[slot - 1]) : trains[slot - 1]?.load;
        const aboard = active === slot - 1 && latest.onboard;
        seats.fill(count ?? 0, aboard ? seatCar : -1, aboard ? seatIndex : -1);
        // A sleeping berth is a valid ticket, but the seated pose would
        // put people's legs through mattresses and through the low deck.
        if (
          count &&
          !(entry.code === '285' && coaches.length === 7) &&
          !(entry.code === 'Stars' && coaches.length === 8) &&
          !(['E001', '87'].includes(entry.code) && coaches.length === 10)
        )
          riders.load(coaches, seats.cars);
        for (const stack of steam) stack(time, frames, shift);
      },
      dispose() {
        // A replacement player train can reuse warm programs on the next
        // draw. Passing trains already share their fixed finishes. Keep
        // only their local materials alive until asynchronous linking ends.
        const finish = scenicService ? (resource) => resource.dispose() : retire;
        const pending = linking ? (material) => local.push(material) : undefined;
        chairsLOD?.dispose(pending);
        batches.dispose(pending ?? finish);
        root.remove(group);
        const buffers = new Set();
        group.traverse((node) => {
          if (node.isMesh) buffers.add(node.geometry);
        });
        for (const buffer of buffers) buffer.dispose();
        if (linking) linking.then(() => local.forEach(finish));
        else local.forEach(finish);
      },
    };
  }

  const travel = streaming(core, root, model, base, scene, sun, faces, canopy, catalog.models);
  travel.shaded.forEach(ranges.fade);
  const clamps = trackwork(core, root, model, tunnelLight);
  const exchange = interchange();
  let flow;
  let national = false;
  let compact = matchMedia('(max-width: 720px), (pointer: coarse)').matches;
  try {
    const setting = localStorage.getItem('kaitrain2.quality');
    if (setting === 'light' || setting === 'high') compact = setting === 'light';
  } catch {
    /* Storage is optional. */
  }
  renderer.shadowMap.enabled = !compact;
  let surfaces,
    warming = [];
  async function preload() {
    const samples = travel.preview(compact);
    if (canopy.image) renderer.initTexture(canopy);
    const seen = new Set([canopy]);
    for (const m of [...travel.scenery, ...(surfaces ?? base)]) {
      if (!m.onBeforeCompile || (m.map && !m.map.image)) continue;
      for (const texture of [m.map, m.normalMap, m.roughnessMap, m.alphaMap]) {
        if (texture && !seen.has(texture)) {
          renderer.initTexture(texture);
          seen.add(texture);
        }
      }
      samples.surface(m);
    }
    // Compile grass, water, rice and concrete even when a trip starts
    // in a dense city. Share the lighting and fog of the actual scene.
    try {
      await renderer.compileAsync(samples.group, camera, scene);
      if (!compact) await stock.prime(samples.group);
      await renderer.compileAsync(scene, camera);
      // WebKit can spend several milliseconds discovering the uniform
      // locations of each linked program on its first visible frame. Spread
      // this over the opening frames, starting with scenery left out of
      // the opening view on a mid-route resume.
      warming = renderer.info.programs.slice().reverse();
    } finally {
      samples.dispose();
    }
  }
  // On a short Senmo ticket the whole initial view can still be in
  // Kushiro. Prepare the wetland only on this line. The river sees the
  // train under a different set of lights from the main camera.
  function primeMarsh() {
    const { atlas, plants, bridge } = travel.winter(compact);
    const first = renderer.info.programs.length;
    try {
      renderer.initTexture(atlas);
      renderer.compile(plants.group, camera, scene);
      if (bridge) {
        stock.prime(plants.group, false);
        outdoors.prime(renderer, root, bridge.group);
      }
      warming.push(...renderer.info.programs.slice(first));
    } finally {
      plants.dispose();
      bridge?.dispose();
    }
  }
  let latest;
  function sync(s) {
    const departure = s.shift && s.shift !== latest?.shift;
    updatePanel(s);
    latest = s;
    national = !!s.shift;
    outdoors.update(s, elapsed);
    surfaces = travel.sync(s, compact);
    // Repainted signs include the far station. Upload them before leaving
    // so the next approach never has to upload the full fixture atlas.
    if (departure)
      for (const m of surfaces) if (m.map?.isCanvasTexture && m.name !== 'Panel') renderer.initTexture(m.map);
    ranges.sync(s, compact, core.roadside);
    crossing.sync(s, compact);
    const specs = [s.prototype, ...s.trains.map((t) => t.design)];
    // A decorative local service crosses the opposite track at the
    // same landmark on either ticket. Use the existing articulated model
    // and wheel transforms, without registering it in the timetable.
    const meet = s.shift?.scenery?.meet;
    if (meet) {
      const model = catalog.models.findIndex((m) => m.code === meet.code);
      // The train at Shidonai waits between the switches. Its cab
      // faces Morioka even when the player boards at the other end.
      const back = !meet.waiting || !s.shift.reverse;
      const at = meet.waiting
        ? meet.at + (back ? -0.5 : 0.5) * catalog.models[model].rideLength
        : passingPosition(meet, s.position);
      specs.push(core.passing(1, model, at, back, meet.waiting ? 0 : (s.speed / 3.6) * passingRate, true));
    }
    if (s.shift?.passing) s.shift.passing.forEach((train, i) => specs.push(core.passing(i + 1, ...train)));
    while (trains.length > specs.length) trains.pop().dispose();
    if (!national) midori(s);
    specs.forEach((spec, i) => {
      if (trains[i]?.matches(spec)) return;
      trains[i]?.dispose();
      trains[i] = assemble(i, spec);
    });
    if (departure && s.shift.scenery) {
      // The storefronts use a separate shader uniform, outside the usual map list.
      renderer.initTexture(travel.shopAtlas);
      if (s.shift.wetland) primeMarsh();
    }
    if (s.shift?.factory) {
      plant ??= trainworks(core, root, model, base, scene, sun);
      plant.start(s.shift, trains[0]);
    }
  }

  let elapsed = 0;
  const eye = new T.Vector3();
  const gaze = new T.Vector3();
  const aim = new T.Raycaster(),
    point = new T.Vector3(),
    touch = new T.Vector2(),
    localRay = new T.Ray(),
    inverse = new T.Matrix4();
  function pick(clientX, clientY) {
    if (latest?.view !== 0 || latest.office || latest.editing) return;
    const car = latest.onboard ? latest.walkCar : 0;
    const train = trains[latest.active + 1],
      coach = train?.coaches[car];
    if (!coach) return;
    const bounds = canvas.getBoundingClientRect();
    touch.set(
      (2 * (clientX - bounds.left)) / bounds.width - 1,
      1 - (2 * (clientY - bounds.top)) / bounds.height,
    );
    aim.setFromCamera(touch, camera);
    localRay.copy(aim.ray).applyMatrix4(inverse.copy(coach.body.matrixWorld).invert());
    if (!latest.onboard && latest.position < 0.3) {
      const hit = localRay.intersectBox(
        new T.Box3(
          new T.Vector3(-latest.design.nose / 100 - 2.36, 1.04, 1.23),
          new T.Vector3(-latest.design.nose / 100 - 0.82, 1.88, 3.43),
        ),
        point,
      );
      if (hit) return 'board';
      return;
    }
    if (!latest.onboard || latest.design.freight) return;
    let best = 4.5,
      choice;
    for (const p of train.seats.cars[car]) {
      if (p.level) continue;
      const box = new T.Box3(
        new T.Vector3(p.x - 0.275, p.y - 0.224, p.z - 0.117),
        new T.Vector3(p.x + 0.217, p.y + 0.224, p.z + 0.764),
      );
      if (!localRay.intersectBox(box, point)) continue;
      const d = point.distanceTo(localRay.origin);
      if (d < best) {
        best = d;
        choice = p;
      }
    }
    return choice;
  }
  function render(cam, dt, left, bottom, paused) {
    const [x, y, z, tx, ty, tz, fov, ux = 0, uy = 0, uz = 1] = cam;
    const width = canvas.clientWidth,
      height = canvas.clientHeight;
    const ratio = Math.min(devicePixelRatio, compact ? 1 : 1.6, Math.sqrt(3840000 / (width * height)));
    if (Math.floor(width * ratio) !== canvas.width || Math.floor(height * ratio) !== canvas.height) {
      renderer.setPixelRatio(ratio);
      renderer.setSize(width, height, false);
    }
    camera.position.set(x, z, -y);
    camera.up.set(ux, uz, -uy);
    const lift = crossing.camera(camera, latest);
    camera.position.y += lift;
    camera.lookAt(tx, tz + lift, -ty);
    frameView(camera, latest, fov, width, height, left, bottom);

    // Keep the shadow volume near the viewer, including when driving the return cab.
    const distance = Math.hypot(x - tx, y - ty, z - tz);
    const ahead = distance < 3 ? 15 : 1;
    sun.target.position.set(x + (tx - x) * ahead, Math.max(2, tz), -y - (ty - y) * ahead);
    sun.position.set(59, 80, 35).add(sun.target.position);
    for (const s of sections) s.group.visible = !national && Math.abs(s.center - x) < s.distance;
    if (!paused) elapsed += dt;
    rain.begin(latest, elapsed, paused ? 0 : dt, compact);
    eye.set(x, y, z);
    flow = exchange(latest, paused ? 0 : dt);
    riders.start(elapsed, latest.shift?.sky === 2 ? 1 : 0, compact, eye, gaze.set(tx, ty, tz), camera);
    for (const train of trains) train.update(elapsed, eye);
    riders.finish();
    travel.light(trains[0]?.coaches, elapsed, compact, eye, gaze, flow);
    const anchor = national ? core.pose(0) : null;
    clamps(latest, eye, anchor, compact);
    tunnelLight.update(latest, anchor);
    if (national) ranges.update(latest, anchor, sun, elapsed);
    crossing.light(latest, elapsed);
    if (latest.shift?.factory) plant.animate(latest, elapsed);
    crossing.reflect(renderer, camera, latest, elapsed);
    outdoors.reflect(renderer, camera, compact, latest, elapsed);
    if (latest.shift?.factory) plant.mirror(renderer, camera, compact, latest, elapsed);
    stock.capture(compact, elapsed, trains[latest.active + 1] ?? trains[0], latest);
    ranges.render(renderer, camera, anchor, compact);
    while (retiring.length) retiring.pop().dispose();
    if (warming.length) {
      const start = performance.now();
      do {
        const program = warming.pop();
        if (program.usedTimes > 0) program.getUniforms?.();
      } while (warming.length && performance.now() - start < 1);
    }
    // Return the same borrowed pose to the listener before the next Wasm call.
    return anchor ?? (latest.office || latest.editing ? null : core.pose(latest.active + 1));
  }

  return {
    sync,
    pick,
    seats: () => trains[latest.active + 1]?.seats.cars ?? [],
    preload,
    prepare,
    inlet: crossing.prepare,
    release: () => {
      if (trains.at(-1)?.scenicService) trains.pop().dispose();
      plant?.stop();
      crossing.clear();
      travel.clear();
    },
    render,
    get compact() {
      return compact;
    },
    quality() {
      compact = !compact;
      try {
        localStorage.setItem('kaitrain2.quality', compact ? 'light' : 'high');
      } catch {
        /* Session only. */
      }
      renderer.shadowMap.enabled = !compact;
      return compact;
    },
  };
}
