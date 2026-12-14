import * as T from 'three';
import { tunnel } from './underground.js';

// Isolate the connected run of tunnel on either side of the train.
// A second entrance across a valley belongs to the open landscape.
// Ranges are measured from the train, like the backdrop's distance fade.
function through(profile, index, sign, stop) {
  let last = tunnel(profile, index) ? index : index + sign;
  if (!tunnel(profile, last)) return;
  while (last !== stop && tunnel(profile, last + sign)) last += sign;
  return last;
}

function edgeDistance(index, position, sign) {
  return sign > 0 ? (index + 1) * 160 - position : position - index * 160;
}

const strength = (metres) => 1 - T.MathUtils.smoothstep(metres, 24, 160);

export function coveredRange(out, shift, position) {
  out.set(0, 0, 0, 0);
  if (!shift?.scenery) return;
  const index = Math.floor(position / 160);
  const { profile } = shift;
  const inside = tunnel(profile, index);
  for (let sign = -1; sign <= 1; sign += 2) {
    const end = through(profile, index, sign, index + 6 * sign);
    if (end === undefined) continue;
    const i = sign > 0 ? 0 : 2;
    out.setComponent(i, edgeDistance(end, position, sign));
    out.setComponent(i + 1, inside ? 1 : strength(edgeDistance(index, position, sign)));
  }
}

// On a long, nearly straight descent the player can see past the last
// resident piece of tunnel. Continue the lining's dark haze across the
// opening. It thins as the real exit comes within a few hundred metres.
// Share a single arch between both directions and every short journey.
export function boreHaze(root) {
  // Same spring and vault as Tunnels.cpp. The face normal points along
  // +X and is turned towards the inside of the bore. From outside the
  // exit the haze is back-facing and cannot cover the approach.
  const points = [0, -1, -1.2, 0, 1, -1.2],
    indices = [];
  for (let j = 0; j <= 28; j++) {
    const a = (Math.PI * j) / 28;
    points.push(0, Math.cos(a), 2.92 + 6.05 * Math.sin(a));
    indices.push(0, j + 1, j + 2);
  }
  const arch = new T.BufferGeometry();
  arch.setAttribute('position', new T.Float32BufferAttribute(points, 3));
  arch.setIndex(indices);
  function layer() {
    const mesh = new T.Mesh(
      arch,
      new T.MeshBasicMaterial({
        color: 0x0d151a,
        fog: false,
        toneMapped: false,
        transparent: true,
        depthWrite: false,
      }),
    );
    mesh.visible = false;
    root.add(mesh);
    return mesh;
  }
  const ahead = layer(),
    behind = layer();
  const fade = T.MathUtils.smoothstep;
  function update(mesh, sign, chunks, shift, position, index, window) {
    mesh.visible = false;
    if (!shift?.scenery) return;
    const { profile, tracks } = shift;
    const stop = index + sign * window;
    // Only the occupied cell and its next neighbour can be within
    // the approach fade. Two bores separated by one cell never swap
    // their haze while either is visible.
    const last = through(profile, index, sign, stop);
    if (last === undefined) return;
    const distance = tunnel(profile, index) ? 0 : edgeDistance(index, position, sign);
    const depth = edgeDistance(last, position, sign) - distance;
    if (depth < 240) return;
    // Stay inside the last concrete ring, before the slotted canopy.
    const road = chunks.get(last).userData.road;
    const i = 1 + 6 * (sign > 0 ? 17 : 3),
      centre = tracks === 2 ? 6 : 0;
    mesh.position.set(
      (last - index) * 160 + road[i] + centre * road[i + 3],
      road[i + 1] + centre * road[i + 4],
      road[i + 2],
    );
    mesh.rotation.z = Math.atan2(-road[i + 3], road[i + 4]) + (sign > 0 ? Math.PI : 0);
    mesh.scale.y = tracks === 2 ? 11.93 : 5.94;
    mesh.material.opacity = fade(depth, 240, 464) * strength(distance);
    mesh.visible = true;
  }
  return (chunks, shift, position, index, window) => {
    update(ahead, 1, chunks, shift, position, index, window);
    update(behind, -1, chunks, shift, position, index, window);
  };
}
