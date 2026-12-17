import * as T from 'three';
import { tunnel } from './underground.js';

// Look for the nearest mouth in the direction of travel or behind us.
// At more than three open cells the portal has already faded into the
// landscape. Never follow a second tunnel across an open valley.
function entrance(profile, index, sign) {
  for (let i = 0; i <= 3; i++) {
    const cell = index + i * sign;
    if (tunnel(profile, cell)) return cell;
  }
}

function through(profile, first, sign, stop) {
  let last = first;
  while (last !== stop && tunnel(profile, last + sign)) last += sign;
  return last;
}

function edgeDistance(index, position, sign) {
  return sign > 0 ? (index + 1) * 160 - position : position - index * 160;
}

// A long straight cutting reveals the dark lining well before the cab
// reaches the last open cell. When emerging from a different tunnel,
// let the new entrance come into view smoothly across the gap.
function strength(profile, index, position, sign, first) {
  if (first === index) return 1;
  const distance = edgeDistance(first - sign, position, sign);
  const approach = 1 - T.MathUtils.smoothstep(distance, 300, 472);
  return tunnel(profile, index - sign)
    ? approach * T.MathUtils.smoothstep(edgeDistance(index, position, -sign), 0, 144)
    : approach;
}

export function coveredRange(out, shift, position) {
  out.set(0, 0, 0, 0);
  if (!shift?.scenery) return;
  const index = Math.floor(position / 160);
  const { profile } = shift;
  for (let sign = -1; sign <= 1; sign += 2) {
    const first = entrance(profile, index, sign);
    if (first === undefined) continue;
    const end = through(profile, first, sign, index + 6 * sign);
    const i = sign > 0 ? 0 : 2;
    out.setComponent(i, edgeDistance(end, position, sign));
    out.setComponent(i + 1, strength(profile, index, position, sign, first));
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
    const first = entrance(profile, index, sign);
    if (first === undefined) return;
    const amount = strength(profile, index, position, sign, first);
    if (!amount) return;
    const end = through(profile, first, sign, index + 6 * sign);
    // Measure to the real exit, even with just the first rings loaded.
    // Keep the haze inside the last resident lining, before its canopy.
    const distance = first === index ? 0 : edgeDistance(first - sign, position, sign);
    const depth = edgeDistance(end, position, sign) - distance;
    if (depth < 240) return;
    const last = index + sign * Math.min(window, Math.abs(end - index));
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
    mesh.material.opacity = fade(depth, 240, 464) * amount;
    mesh.visible = true;
  }
  return (chunks, shift, position, index, window) => {
    update(ahead, 1, chunks, shift, position, index, window);
    update(behind, -1, chunks, shift, position, index, window);
  };
}
