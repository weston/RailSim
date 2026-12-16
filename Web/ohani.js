import * as T from 'three';
import { Sculpt } from './sculpt.js';

const ease = (n) => n * n * (3 - 2 * n);
const count = 3;

export function porter() {
  // Reversing a partly lifted bag retraces its arc. Leave the doors
  // open until even the last handle is clear of the sliding leaves.
  const lift = Array(count).fill(0);
  const inside = Array(count).fill(0);
  let door = 0;
  let selection = 0;
  const busy = () => lift.some((x, i) => x !== inside[i]);
  const packed = () => lift.every((x) => x === 1);
  const opening = () => Number(!packed() || busy());
  return {
    lift,
    get gap() {
      return ease(door);
    },
    get selected() {
      return selection;
    },
    get unload() {
      return !!inside[selection];
    },
    get aboard() {
      return lift.filter((x) => x === 1).length;
    },
    get busy() {
      return busy() || door !== opening();
    },
    choose(index) {
      if (Number.isInteger(index) && index >= 0 && index < count) selection = index;
    },
    transfer(index = selection) {
      this.choose(index);
      inside[selection] = 1 - inside[selection];
    },
    step(dt, reduced) {
      const approach = (a, b, v) => a + T.MathUtils.clamp(b - a, -v, v);
      const before = door;
      door = reduced ? 1 : approach(door, opening(), dt * 1.51);
      if (door === 1) {
        for (const [i, dest] of inside.entries()) {
          if (dest === lift[i]) continue;
          lift[i] = reduced ? dest : approach(lift[i], dest, dt * 0.814);
          if (lift[i] === dest && i === selection) {
            const next = inside.indexOf(1 - dest);
            if (next !== -1) selection = next;
          }
        }
      }
      if (reduced) door = opening();
      return !this.busy && before > 0 && door === 0;
    },
  };
}

function trolley() {
  const frame = new Sculpt(),
    wood = 0x99522f,
    steel = 0x354049,
    cream = 0xf4d798;
  // A low baggage cart and the edge of the loading platform.
  frame.box([0, -4.946, 0.381], [30, 6.382, 0.937], 0x7f8784);
  for (let i = -12; i <= 12; i++) {
    frame.box([i * 1.08, -2.145, 0.87], [1.074, 0.755, 0.063], 0xd4c6b0);
    frame.box([i * 1.08, -1.842, 0.906], [1.074, 0.072, 0.015], 0xe3aa43);
    frame.box([i * 1.08, -3.109, 0.864], [1.072, 1.168, 0.074], 0xa4a7a4);
  }
  for (let i = -4; i <= 4; i++)
    frame.box([0, -2.346 + 0.076 * i, 1.275], [1.948, 0.071, 0.043], i % 2 ? wood : 0xbb793f, 0.004);
  for (let k of [-1, 1]) {
    frame.box([0, -2.346 + 0.328 * k, 1.231], [2.019, 0.058, 0.126], steel, 0.009);
    frame.box([k * 0.931, -2.346, 1.211], [0.062, 0.712, 0.146], steel, 0.012);
    frame.box([k * 0.96, -2.346, 1.682], [0.053, 0.741, 0.057], cream, 0.019);
    for (let j of [-1, 1]) {
      const x = 0.788 * k,
        y = -2.346 + j * 0.229;
      frame.box([0.96 * k, y + 0.081 * j, 1.444], [0.044, 0.043, 0.523], steel, 0.011);
      frame.box([x, y, 1.148], [0.126, 0.087, 0.131], steel);
      for (const [r, th, color] of [
        [0.134, 0.063, 0x202324],
        [0.087, 0.076, 0x65837d],
        [0.041, 0.098, steel],
      ]) {
        frame.grid(
          2,
          22,
          (row, i) => {
            const a = (2 * Math.PI * i) / 22;
            frame.vertex([x + Math.sin(a) * r, y + (row - 0.5) * th, 1.036 + Math.cos(a) * r], color, 0);
          },
          true,
        );
        for (const side of [-1, 1])
          frame.grid(
            2,
            22,
            (row, i) => {
              const a = (2 * Math.PI * i) / 22;
              const rr = row ? r : 0.001;
              frame.vertex([x + Math.sin(a) * rr, y + side * th * 0.5, 1.036 + Math.cos(a) * rr], color, 0);
            },
            true,
            side === 1,
          );
      }
    }
  }
  frame.box([0, -2.706, 1.213], [0.658, 0.033, 0.17], 0x346058, 0.018);
  for (const i of [-1, 1]) frame.box([i * 0.277, -2.727, 1.213], [0.029, 0.021, 0.094], cream);
  return frame.finish();
}

export function parcels(car, body, parts, trash) {
  const { hatch, width, left, right, cases } = car.parcels;
  const leaves = [parts(left), parts(right)];
  body.add(...leaves);
  const luggage = cases.map(parts);
  const gear = new T.Group();
  body.add(gear);
  gear.position.x = -hatch;
  const carriage = new T.MeshStandardMaterial({
    vertexColors: true,
    side: T.DoubleSide,
    roughness: 0.476,
    metalness: 0.238,
  });
  const cart = new T.Mesh(trolley(), carriage);
  cart.receiveShadow = cart.castShadow = true;
  gear.add(...luggage, cart);
  const pointer = new T.MeshBasicMaterial({ color: 0xffbb33, toneMapped: false });
  const mark = new T.Mesh(new T.BoxGeometry(0.373, 0.045, 0.066), pointer);
  gear.add(mark);
  // Place the window light inside the wagon, where it cannot affect
  // the wheels on other trains or the standard exterior inspection.
  const work = new T.PointLight(0xffe5bd, 0, 3.187, 1.666);
  gear.add(work);
  work.position.set(0, -0.669, 2.985);
  trash.add(pointer);
  trash.add(carriage);
  const ray = new T.Raycaster();
  let last = null;
  for (const [i, bag] of luggage.entries()) bag.name = 'Parcel ' + (i + 1);
  leaves[0].name = 'Baggage door';
  return {
    pose(porter, dark) {
      const changed = porter !== last;
      last = porter;
      if (!porter && !changed) return false;
      const gap = porter?.gap ?? 0;
      leaves[0].position.x = -width * gap;
      leaves[1].position.x = width * gap;
      cart.visible = mark.visible = !!porter;
      work.intensity = porter ? (dark ? 2.283 : 1.841) : 0;
      if (porter) mark.position.set(0.568 * (porter.selected - 1), -2.754, 1.211);
      for (const [i, bag] of luggage.entries()) {
        const t = porter?.lift[i] ?? 1,
          progress = ease(t);
        // No lateral drift at the jambs. Lift to clear the lip before
        // traversing the doorway, then come to rest on the rack.
        const arc = Math.sin(t * Math.PI) ** 2;
        bag.position.set(0.568 * (i - 1), -2.346 + 2.557 * progress, 1.297 + 0.019 * progress + arc * 0.76);
        bag.rotation.x = 0.092 * arc * Math.cos(Math.PI * t);
      }
      return changed || !!porter;
    },
    pick(camera, ndc) {
      ray.setFromCamera(ndc, camera);
      let hit = ray.intersectObjects([...leaves, ...luggage], true)[0]?.object;
      while (hit && hit !== body) {
        if (leaves.includes(hit)) return 'door';
        const index = luggage.indexOf(hit);
        if (index !== -1) return index;
        hit = hit.parent;
      }
    },
  };
}
