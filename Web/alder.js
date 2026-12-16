import * as T from 'three';

// Tapered, forked trees for the foreground. Geometry stays in railway
// coordinates until the whole chunk is transformed to the display frame.
function skeleton(random, pale) {
  const positions = [],
    colors = [],
    normals = [],
    indices = [];
  function limb(a, b, r, t) {
    const axis = b.clone().sub(a).normalize();
    const u = new T.Vector3(0, 1, 0).cross(axis).normalize();
    const v = axis.clone().cross(u);
    const n = r > 0.009 ? 7 : r > 0.005 ? 5 : 3;
    const base = positions.length / 3;
    const ash = (0.64 + 0.72 * random()) * (pale && r > 0.0045 ? 2.6 : 1);
    const bark = new T.Color(0.081 * ash, 0.065 * ash, 0.057 * ash);
    for (let i = 0; i < n; i++) {
      const angle = (2 * Math.PI * i) / n;
      const radial = u.clone().multiplyScalar(Math.cos(angle)).addScaledVector(v, Math.sin(angle));
      const snow = Math.min(1, Math.max(0, (radial.z - 0.27) * 1.84)) * (0.49 + 0.51 * random());
      const shade = bark.clone().lerp(new T.Color(0.713, 0.794, 0.862), snow);
      const p = a.clone().addScaledVector(radial, r);
      const q = b.clone().addScaledVector(radial, t);
      positions.push(p.x, p.y, p.z, q.x, q.y, q.z);
      for (let k = 0; k < 2; k++) {
        normals.push(radial.x, radial.y, radial.z);
        colors.push(shade.r, shade.g, shade.b);
      }
      const j = base + i * 2,
        k = base + ((i + 1) % n) * 2;
      indices.push(j, k, k + 1, j, k + 1, j + 1);
    }
  }
  const twig = (p, yaw, tilt, l, r, depth) => {
    const direction = new T.Vector3(
      Math.cos(yaw) * Math.sin(tilt),
      Math.sin(yaw) * Math.sin(tilt),
      Math.cos(tilt),
    );
    const end = p.clone().addScaledVector(direction, l);
    const thickness = depth ? r * 0.752 : 0.0002;
    limb(p, end, r, thickness);
    if (!depth) return;
    const angle = 0.88 * tilt + 0.72 * (random() - 0.5);
    twig(end, yaw + (random() - 0.5) * 1.08, angle, l * (0.61 + 0.28 * random()), thickness, depth - 1);
    const side = random() < 0.5 ? 1 : -1;
    const fork = () => {
      const base = p.clone().lerp(end, 0.49 + 0.41 * random());
      twig(
        base,
        yaw + side * (0.81 + random() * 1.56),
        tilt * 0.75 + 0.13 + 0.61 * random(),
        l * (0.48 + 0.4 * random()),
        r * 0.54,
        depth - 1,
      );
    };
    fork();
    if (depth <= 2 && random() < 0.45) fork();
  };
  const lower = new T.Vector3(0, 0, -0.06),
    trunk = new T.Vector3(0.019, 0.021, 0.213);
  limb(lower, trunk, 0.027, 0.017);
  let last = trunk;
  for (let i = 0; i < 6; i++) {
    const angle = i * 2.399 + 0.37 * random();
    const end = last.clone().add(new T.Vector3((random() - 0.5) * 0.057, (random() - 0.5) * 0.043, 0.091));
    limb(last, end, 0.017 - i * 0.0017, 0.015 - i * 0.0017);
    twig(last, angle, 0.46 + 0.69 * random(), 0.18 - 0.011 * i, 0.01 - i * 0.00069, 4);
    last = end;
  }
  twig(last, random() * 6, 0.25, 0.093, 0.006, 4);
  const geom = new T.BufferGeometry();
  geom.setAttribute('position', new T.Float32BufferAttribute(positions, 3));
  geom.setAttribute('normal', new T.Float32BufferAttribute(normals, 3));
  geom.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  geom.setIndex(indices);
  geom.computeBoundingSphere();
  return geom;
}
export function alders(random) {
  const forms = [skeleton(random, true), skeleton(random, false), skeleton(random, false)];
  const bark = new T.MeshStandardMaterial({ name: 'Alder', vertexColors: true, roughness: 0.873 });
  const dummy = new T.Object3D();
  function add(group, trees) {
    for (const [i, list] of trees.entries()) {
      if (!list.length) continue;
      const mesh = new T.InstancedMesh(forms[i], bark, list.length / 5);
      mesh.userData.shared = true;
      mesh.castShadow = mesh.receiveShadow = true;
      for (let n = 0; n < list.length; n += 5) {
        const h = list[n + 3],
          a = list[n + 4];
        dummy.position.fromArray(list, n);
        dummy.rotation.set(0.13 * Math.cos(a), 0.16 * Math.sin(a), a);
        dummy.scale.set(0.81 * h, h * 0.98, h);
        dummy.updateMatrix();
        mesh.setMatrixAt(n / 5, dummy.matrix);
      }
      mesh.computeBoundingSphere();
      group.add(mesh);
    }
  }
  return { add, bark };
}
