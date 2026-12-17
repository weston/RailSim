import { stationSign, fixtures, portalSign } from './wayfinding.js';
import * as T from 'three';
import { districts } from './metropolis.js';
import { streets } from './life.js';
import { woodland } from './woodland.js';
import { darkness } from './underground.js';
import { steelYard } from './steel-yard.js';
import { wetlands } from './marsh.js';
import { reflected } from './reflect.js';
import { flurries } from './flurries.js';
import { wayside } from './wayside.js';
import { sleepers } from './route-sleepers.js';
import { boreHaze } from './route-bore.js';
import { raining, snowing } from './weather.js';

function signage(base, canvas) {
  const mat = base.clone();
  mat.map = mat.emissiveMap = new T.CanvasTexture(canvas);
  mat.map.flipY = false;
  mat.map.colorSpace = T.SRGBColorSpace;
  mat.emissiveIntensity = 0.53;
  return mat;
}

// A mesh with an instance matrix or per-instance colour uses a different
// program from a single mesh in the same paint. Compile using one plane.
// These examples never enter the world or upload any instance buffers.
function samples() {
  const group = new T.Group();
  const plane = new T.PlaneGeometry();
  return {
    group,
    surface(material) {
      const mesh = new T.Mesh(plane, material);
      mesh.receiveShadow = true;
      group.add(mesh);
    },
    batch(material, tint = false) {
      const row = new T.InstancedMesh(plane, material, 1);
      if (tint) row.setColorAt(0, new T.Color());
      row.receiveShadow = true;
      group.add(row);
    },
    dispose() {
      for (const row of group.children) if (row.isInstancedMesh) row.dispose();
      plane.dispose();
    },
  };
}

const riverPaint = new Set(['Girder', 'Iron', 'Snow', 'Concrete', 'Rime', 'Ice']);

// Only keep the small neighbourhood around the train resident. Chunk vertices
// are local to their own rail origin. Slide that origin as the camera moves.
export function streaming(core, root, model, base, scene, sun, faces, canopy, fleet) {
  const chunks = new Map();
  const woods = woodland(canopy);
  const marsh = wetlands();
  const falling = flurries(scene);
  const life = streets(core, root, base, faces);
  const city = districts();
  const enamel = base.find((m) => m.name === 'Porcelain');
  const local = wayside(woods, city.glazing, fleet, enamel);
  const lay = sleepers(core, model);
  const haze = boreHaze(root);
  const aspects = [0x43ffbd, 0xffc83e, 0xff3620].map(
    (color) => new T.MeshBasicMaterial({ color, side: T.DoubleSide, toneMapped: false }),
  );
  let shift,
    materials,
    position = 0,
    weather,
    night;
  const beam = new T.SpotLight(0xffebbd, 0, 160, 0.48, 0.65, 1.6);
  scene.add(beam, beam.target);
  const ambient = scene.children.find((v) => v.isHemisphereLight);
  // Keep a warm material and recycle nameplates across successive portals.
  // Only the canvas changes. Discarding the last copy of a material would
  // let the renderer release its shader during a long stretch in the open.
  const board = base.find((m) => m.name === 'PortalName');
  const blank = () =>
    signage(board, Object.assign(document.createElement('canvas'), { width: 768, height: 166 }));
  const signs = [blank()];
  const boards = [];
  function plate(id) {
    const material = signs.pop() ?? blank();
    portalSign(material.map.image, shift, id);
    material.map.anisotropy = 4;
    material.map.needsUpdate = true;
    return material;
  }
  function discard(id, group) {
    root.remove(group);
    group.userData.mill?.dispose();
    const sign = group.userData.plate;
    if (sign) signs.push(sign);
    group.traverse((n) => {
      if (!n.userData.shared) n.geometry?.dispose();
      if (n.isInstancedMesh) n.dispose();
    });
    chunks.delete(id);
  }
  function reset(next) {
    chunks.forEach((group, id) => discard(id, group));
    life.clear();
    shift = next;
    weather = null;
    falling(null);
    beam.intensity = 0;
    scene.backgroundIntensity = 0.8;
    scene.environmentIntensity = 0.65;
    scene.fog.color.setHex(0xc8d7df);
    scene.fog.near = 80;
    scene.fog.far = 650;
    sun.color.setHex(0xffebcf);
    sun.intensity = 2.45;
    ambient.intensity = 0.7;
    // Keep the compiled station materials across journeys. Release the large
    // canvases and GPU textures on the map, and repaint both ends on departure.
    if (!shift) {
      for (const { map } of boards) {
        map.dispose();
        map.image.width = map.image.height = 1;
      }
      return;
    }
    materials ??= base.map((m) => {
      if (['Fixtures', 'Midori', 'Hinode'].includes(m.name)) {
        const board = signage(m, document.createElement('canvas'));
        boards.push(board);
        return board;
      }
      if (
        ['Concrete', 'Paving', 'Tile', 'Water', 'Slate', 'Asphalt', 'Glass', 'Lamp', 'Linen'].includes(m.name)
      ) {
        const copy = m.clone();
        copy.onBeforeCompile = m.onBeforeCompile;
        copy.customProgramCacheKey = m.customProgramCacheKey;
        return copy;
      }
      return m;
    });
    const { origin, destination, service, code } = shift;
    for (const { name, map } of boards) {
      if (name === 'Fixtures') fixtures(map.image, origin, destination, service, code);
      else if (name === 'Midori') stationSign(map.image, origin, destination);
      else stationSign(map.image, destination, origin);
      map.needsUpdate = true;
    }
  }
  // First build the Wasm geometry. Store even a partially prepared group
  // in the normal map so a cancelled ride or seek disposes it immediately.
  function rails(id) {
    const group = model(core.world('route', id, shift.scenery ? 1 : 0), materials);
    const entrance = group.children.find((n) => n.material.name === 'PortalName');
    if (entrance) entrance.material = group.userData.plate = plate(id);
    group.userData.road = core.vergeFrames(id);
    if (shift.scenery) {
      const profile = shift.profile;
      lay(group, id, profile[Math.max(0, Math.min(id, profile.length - 1))][9]);
    }
    group.visible = false;
    chunks.set(id, group);
    root.add(group);
    return group;
  }
  function populate(group, id, compact) {
    if (!shift.factory || id >= 2) city.add(group, shift, id, compact);
    woods.add(group, shift, id, compact);
    if (shift.wetland) {
      const halt = shift.marshHalt;
      const station = shift.reverse && halt ? shift.km * 1000 - halt : halt;
      marsh.add(group, id, compact, shift.short, station);
      for (const mesh of group.children) if (riverPaint.has(mesh.material?.name)) mesh.layers.enable(reflected);
    }
    group.userData.lamps = group.children.filter((n) => n.material.name === 'Display');
    group.userData.mill = steelYard(core, model, materials, group, shift, id, compact);
    local.add(group, shift, id, compact);
    group.userData.ready = true;
  }
  function sync(s, compact) {
    const previous = s.shift === shift ? position : s.position;
    if (s.shift !== shift) reset(s.shift);
    if (!shift) return haze(chunks, null);
    position = s.position;
    const index = Math.floor(position / 160);
    const window = compact ? 4 : 5;
    const offset = position - index * 160;
    // On short rides, spend the existing spare cell on the next stretch
    // once the train has moved clear of the last one. Separate the work
    // from the upload at the next boundary and from the previous disposal.
    const moving = shift.scenery && position > previous && previous >= index * 160;
    chunks.forEach((group, id) => {
      if (Math.abs(id - index) > window + 1 || (moving && offset >= 24 && id < index - window))
        discard(id, group);
    });
    if (moving && offset >= 52 && index + 1 < shift.scenery.sections.length) {
      const next = index + window + 1;
      const group = chunks.get(next);
      if (!group) rails(next);
      else if (!group.userData.ready && offset >= 94) populate(group, next, compact);
    }
    for (let id = index - window; id <= index + window; id++) {
      // Initial loads, resumes and large steps can bypass either stage.
      const part = chunks.get(id) ?? rails(id);
      if (!part.userData.ready) populate(part, id, compact);
      part.position.x = (id - index) * 160;
      const clear = (shift.clearTo ?? Infinity) - (id * 160 + 27);
      const aspect = clear < 960 ? 2 : clear < Math.max(1920, shift.limit ** 2 / 20) ? 1 : 0;
      for (const lamp of part.userData.lamps) {
        lamp.material = aspects[aspect];
        lamp.position.z = -0.414 * aspect;
      }
    }
    chunks.forEach((group, id) => {
      group.visible = Math.abs(id - index) <= window;
    });
    haze(chunks, shift, position, index, window);
    const covered = darkness(shift.profile, position);
    const key = shift.sky + '/' + compact;
    if (key !== weather) {
      weather = key;
      const dark = shift.sky === 2,
        sunset = shift.sky === 1,
        wet = raining(shift),
        frost = snowing(shift),
        mist = shift.sky === 4;
      night = dark;
      local.light(shift.sky);
      city.light(dark ? 1 : sunset ? 0.35 : 0, wet ? 1 : 0, frost ? 1 : 0);
      sun.intensity = dark ? 0.13 : wet ? 0.65 : sunset ? 1.84 : frost ? 1.08 : mist ? 0.74 : 2.54;
      sun.color.setHex(sunset ? 0xffa259 : dark ? 0x8dbeff : wet || frost || mist ? 0xc9defc : 0xffedcf);
      ambient.intensity = night ? 0.23 : sunset ? 0.54 : 0.75;
      scene.environmentIntensity = night ? 0.19 : wet ? 0.51 : 0.73;
      scene.backgroundIntensity = dark ? 0.039 : sunset ? 0.4 : wet ? 0.29 : 0.86;
      scene.fog.color.setHex(
        dark ? 0x152538 : sunset ? 0xe1ad87 : wet ? 0x8ea0b1 : mist ? 0xd3dce0 : 0xd1e3f2,
      );
      scene.fog.near = mist ? 5 : frost ? 36 : 90;
      scene.fog.far = mist ? 215 : wet ? 398 : frost ? 362 : compact ? 560 : 705;
      if (shift.wetland && !shift.sky) {
        sun.color.setHex(0xffe1bf);
        sun.intensity = 2.72;
        scene.fog.color.setHex(0xbccddd);
      }
      materials.forEach((m, i) => {
        if (base[i] === m) return;
        if (['Concrete', 'Paving', 'Tile', 'Slate'].includes(m.name))
          m.roughness = wet ? 0.24 : base[i].roughness;
        if (m.name === 'Linen') m.emissiveIntensity = dark ? 0.57 : 0;
        if (m.name === 'Lamp') m.emissiveIntensity = night ? 4 : 2.5;
      });
    }
    beam.angle = 0.48 - 0.105 * covered;
    beam.intensity = (night ? 2350 : 0) * (1 - covered) + covered * 14600;
    return materials;
  }
  function light(coaches, elapsed, compact, eye, gaze, flow) {
    if (!shift) return;
    for (const group of chunks.values()) {
      group.userData.ties?.(eye, compact);
      group.userData.mill?.update(elapsed);
      group.userData.motion?.forEach(move => move(elapsed, position));
    }
    life.draw(chunks, shift, Math.floor(position / 160), elapsed, compact, eye, gaze, flow, scene.fog.far);
    woods.light(shift, elapsed, compact);
    const pose = core.pose(0);
    falling(shift, elapsed, compact, pose, coaches, eye);
    const p = new T.Vector3(pose[15], pose[17] + 2, -pose[16]);
    beam.position.copy(p);
    beam.target.position.set(p.x + 62 * pose[3], p.y - 3 + 62 * pose[5], p.z - 62 * pose[4]);
    if (shift.sky === 1) sun.position.set(93, 23, -39).add(sun.target.position);
    if (shift.wetland) {
      if (!shift.sky) sun.position.set(35, 46, -93).add(sun.target.position);
      marsh.light(shift, elapsed, shift.sky, scene, sun, chunks, Math.floor(position / 160));
    }
  }
  function preview(compact) {
    const set = samples();
    // The first houses may be beyond the far portal on a mid-trip resume.
    for (const paint of [city.glazing, local.material, enamel]) set.batch(paint, true);
    for (const paint of base)
      if (['Sleeper', 'Timber', 'Iron'].includes(paint.name) && (!paint.map || paint.map.image))
        set.batch(paint);
    // The glass reflects the road traffic, station and rail fastenings.
    // Include the permanent trackside batches in the cube pass as well.
    if (!compact)
      for (const part of root.children)
        if (part.isInstancedMesh && part.layers.isEnabled(0)) set.batch(part.material, !!part.instanceColor);
    return set;
  }
  function winter(compact) {
    const { atlas, bark, willows, shade } = marsh.prepare();
    const plants = samples();
    plants.surface(willows);
    plants.surface(shade);
    plants.batch(bark);
    if (compact) return { atlas, plants };
    const bridge = samples();
    for (const m of materials) {
      if (riverPaint.has(m.name)) bridge.surface(m);
      if (m.name === 'Iron') bridge.batch(m);
    }
    return { atlas, plants, bridge };
  }
  return {
    sync,
    light,
    preview,
    winter,
    shopAtlas: city.shopAtlas,
    shaded: [city.glazing, local.material, signs[0]],
    // All signal colours use the same shader. Compile it even when the
    // first visible stretch ends before the nearest signal.
    scenery: [...city.materials, woods.material, local.steam, signs[0], aspects[0]],
    clear: () => reset(null),
  };
}
