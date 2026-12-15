import * as T from 'three';
import { readHeights } from './geography.js';
import { file } from './files.js';
import { archipelago } from './inlet.js';
import { reflected } from './reflect.js';
import { shipping } from './shipping.js';
import { heights } from './shores.js';
import { fishingPorts } from './fishing-ports.js';

// The railway around the active train streams at 160 m intervals. The
// expressway, towers and suspension cables need a longer sight line.
export function strait(core, root, model, base, scene, sun, canopy, renderer, cameraView) {
  const spans = new Map();
  let run,
    shore,
    origin,
    vessels,
    floor,
    coast,
    active = false,
    lightMode = false;
  const prepare = async () => {
    if (shore) return;
    const response = await fetch(file('Art/Seto.bin'));
    if (!response.ok) throw Error('Could not load the Seto survey. Reload to try again.');
    const data = readHeights(await response.arrayBuffer(), 12);
    shore = archipelago(data, scene, base);
    vessels = shipping(core, model, shore);
    floor = heights(data);
    coast = fishingPorts(core, model, shore, canopy, floor);
    shore.group.visible = false;
    root.add(shore.group);
    // Compile instanced facades and water before a moving service enters
    // the first channel, even on trains starting all the way in Okayama.
    await renderer.compileAsync(shore.group, cameraView, scene);
  };
  const beacon = base.find((m) => m.name === 'Beacon');
  const lamp = base.find((m) => m.name === 'DeckLamp');
  function remove(key, span) {
    root.remove(span);
    span.traverse((n) => n.geometry?.dispose());
    spans.delete(key);
  }
  function clear() {
    active = false;
    if (shore) shore.group.visible = false;
    shore?.reflection.reset();
    for (const [key, span] of spans) remove(key, span);
    run = origin = null;
  }
  function sync(s, compact) {
    if (s.shift?.edge !== 41 || s.shift.short || !shore) {
      if (run) clear();
      return;
    }
    if (s.shift !== run) {
      clear();
      run = s.shift;
      origin = core.seaOrigin();
      if (!origin) throw Error('The Seto survey does not match this journey.');
    }
    lightMode = compact;
    const reverse = run.reverse,
      metres = s.position;
    const d = reverse ? 72000 - metres : metres;
    active = d > 27680 && d < 47360;
    shore.group.visible = active;
    const index = Math.floor(metres / 160) * 160;
    const sector = Math.floor(d / 640),
      reach = compact ? 4 : 5;
    for (const [key, node] of spans) {
      if (!active || Math.abs(key - sector) > reach + 1) remove(key, node);
      else node.visible = false;
    }
    if (!active) return;
    for (let k = Math.max(47, sector - reach); k <= Math.min(69, sector + reach); k++) {
      if (!spans.has(k)) {
        const piece = model(core.world('span', k, 0));
        for (const mesh of piece.children) mesh.layers.enable(reflected);
        spans.set(k, piece);
        root.add(piece);
      }
      const node = spans.get(k);
      node.position.x = (reverse ? 72000 - 640 * k : 640 * k) - index;
      node.visible = true;
    }
    const group = shore.group;
    group.position.set(origin[0] - index, origin[1], origin[2]);
    group.rotation.z = reverse ? Math.PI : 0;
    shore.sync(d, run, compact);
    coast.sync(d - 36000, compact);
  }
  function camera(cam, s) {
    const wide = active ? Math.abs(cam.position.z + origin[1]) : 0;
    cam.far = active ? 6150 : 1650;
    // The Outside view looks back from 22–25 m. Give the depth buffer
    // more precision for thin window frames and distant bridge stays.
    // frameView fits the short-ride cab after it knows the screen insets.
    cam.near = s.shift?.scenery && s.view === 3 ? 0.35 : 0.035;
    if (active && s.view === 6) cam.near = T.MathUtils.clamp(wide * 0.0025, 0.07, 1.53);
    if (!active) return 0;
    const x = run.reverse ? 72000 - s.position : s.position;
    const open = T.MathUtils.smoothstep(Math.min(x - 30240, 44800 - x), 0, 920);
    const far = run.sky === 4 ? 296 : run.sky === 3 ? 1530 : lightMode ? 2110 : 2830;
    scene.fog.far = T.MathUtils.lerp(
      run.sky === 4 ? 215 : run.sky === 3 ? 398 : lightMode ? 560 : 705,
      far,
      open,
    );
    scene.fog.near = run.sky === 4 ? 5 : 90 + 127 * open;
    if (s.view !== 6 || !open) return 0;
    const sign = run.reverse ? -1 : 1;
    const land = floor(
      sign * (cam.position.x - shore.group.position.x),
      sign * (-cam.position.z - origin[1]),
    );
    return Math.max(0, origin[2] + land + 16 - cam.position.y) * T.MathUtils.smoothstep(wide, 29, 68);
  }
  function light(s, time) {
    if (!active) return;
    beacon.emissiveIntensity = Math.cos(time * 3.32) > 0.5 ? 6 : 0.13;
    lamp.emissiveIntensity = run.sky === 2 ? 5.8 : run.sky === 1 ? 2.73 : 0.51;
    shore.light(run, time, sun, scene.fog);
    vessels(time, run.sky === 3);
    coast.light(run, time, lightMode);
  }
  function reflect(renderer, view, state, time) {
    if (active) shore.reflection.capture(renderer, view, origin[2], lightMode, state, time);
  }
  return { prepare, sync, light, camera, clear, reflect };
}
