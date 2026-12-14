import * as T from 'three';
import { tunnel } from './underground.js';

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
    const edge = sign > 0 ? 0 : 160;
    const stop = index + sign * window;
    // Only the occupied cell and its next neighbour can be within
    // the approach fade. Two bores separated by one cell never swap
    // their haze while either is visible.
    const first = tunnel(profile, index) ? index : index + sign;
    if (!tunnel(profile, first)) return;
    const approach = Math.max(0, sign * (first * 160 + edge - position));
    let last = first;
    while (last !== stop && tunnel(profile, last + sign)) last += sign;
    const depth = sign * ((last + 1) * 160 - edge - position) - approach;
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
    mesh.material.opacity = fade(depth, 240, 464) * (1 - fade(approach, 24, 160));
    mesh.visible = true;
  }
  return (chunks, shift, position, index, window) => {
    update(ahead, 1, chunks, shift, position, index, window);
    update(behind, -1, chunks, shift, position, index, window);
  };
}
