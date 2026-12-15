import * as T from 'three';

// W9 Green Car and Y1 reserved seats. Each table has two hinges. Everything stays in
// the local frame of its own chair, including the cup inset on the far leaf.
// Only build the mechanism after the player first opens a table.
export function armrestTables(cars, coaches, kamome = false) {
  let sets;
  const leaf = 0.233;
  const pose = new T.Matrix4();
  const ease = (u, start, end) => T.MathUtils.smoothstep(u, start, end);
  function build() {
    const outline = new T.Shape();
    const x = 0.139,
      y = leaf / 2 - 0.003,
      r = 0.012;
    outline.moveTo(-x + r, -y);
    outline.lineTo(x - r, -y);
    outline.quadraticCurveTo(x, -y, x, -y + r);
    outline.lineTo(x, y - r);
    outline.quadraticCurveTo(x, y, x - r, y);
    outline.lineTo(-x + r, y);
    outline.quadraticCurveTo(-x, y, -x, y - r);
    outline.lineTo(-x, -y + r);
    outline.quadraticCurveTo(-x, -y, -x + r, -y);
    const board = new T.ExtrudeGeometry(outline, {
      depth: 0.009,
      bevelEnabled: true,
      bevelSize: 0.002,
      bevelThickness: 0.003,
      bevelSegments: 2,
      curveSegments: 3,
    });
    board.translate(0, 0, -0.0045);
    const ivory = new T.MeshStandardMaterial({
      name: 'Folding table',
      color: kamome ? 0xe4b879 : 0xe8dcc3,
      roughness: 0.51,
    });
    const edge = new T.MeshStandardMaterial({
      name: 'Table hardware',
      color: 0x8d867b,
      roughness: 0.33,
      metalness: 0.6,
    });
    const ring = new T.TorusGeometry(0.037, 0.0021, 5, 26);
    const shaft = new T.CylinderGeometry(0.007, 0.007, 0.214, 8);
    shaft.rotateZ(Math.PI / 2);
    const slides = new T.BoxGeometry(0.044, 0.018, 0.162);
    const tables = [];
    for (const [index, car] of cars.entries()) {
      if (kamome ? index >= 3 : car.style !== 3) continue;
      const count = car.seats.length / 4;
      function instances(shape, finish, n) {
        const m = new T.InstancedMesh(shape, finish, n);
        m.receiveShadow = true;
        m.instanceMatrix.setUsage(T.DynamicDrawUsage);
        // A conservative fixed bound covers both stops and every angle
        // in between, without recomputing a sphere for each leaf per frame.
        m.boundingSphere = new T.Sphere(new T.Vector3(-car.span / 2, 0, 2), car.span / 2 + 1);
        coaches[index].body.add(m);
        return m;
      }
      tables.push({
        car,
        count,
        leaves: instances(board, ivory, 2 * count),
        hinges: instances(shaft, edge, count),
        rings: instances(ring, edge, count),
        lifts: instances(slides, edge, count),
      });
    }
    return tables;
  }
  return (u) => {
    if (!sets && u === 0) return;
    sets ??= build();
    const lift = ease(u, 0, 0.29);
    const reach = ease(u, 0.07, 0.41);
    const angle = (Math.PI / 2) * (1 - ease(u, 0.29, 0.65));
    const fold = Math.PI * (1 - ease(u, 0.61, 1));
    const far = angle + fold;
    const delta = leaf * Math.cos(angle),
      rise = leaf * Math.sin(angle);
    const dy = (leaf * Math.cos(far)) / 2,
      dz = (leaf * Math.sin(far)) / 2;
    for (const { car, count, leaves, hinges, rings, lifts } of sets) {
      if (u > 0)
        for (let i = 0; i < count; i++) {
          // The two adjoining seats open away from their shared armrest.
          // The last two rows of Y1 car 3 have only their window seat.
          const d = kamome
            ? (Math.abs(car.seats[4 * i + 1]) > 0.9 ? -1 : 1) * -Math.sign(car.seats[4 * i + 1])
            : i % 2
              ? 1
              : -1;
          const x = car.seats[4 * i] + 0.083 + 0.214 * reach;
          const y = car.seats[4 * i + 1] - d * (kamome ? 0.284 : 0.268) * car.width;
          const z = car.seats[4 * i + 2] - 0.043 + lift * 0.305;
          pose.makeRotationX(d * angle).setPosition(x, y + (d * delta) / 2, z + rise / 2);
          leaves.setMatrixAt(2 * i, pose);
          const seamZ = z + rise;
          const seamY = y + d * delta;
          const gap = 0.009 * (1 - Math.cos(fold));
          pose
            .makeRotationX(d * far)
            .setPosition(x, seamY + d * (dy - gap * Math.sin(angle)), seamZ + dz + gap * Math.cos(angle));
          leaves.setMatrixAt(2 * i + 1, pose);
          pose.elements[12] += 0.068;
          pose.elements[13] -= d * 0.008 * Math.sin(far);
          pose.elements[14] += 0.008 * Math.cos(far);
          rings.setMatrixAt(i, pose);
          pose.identity().setPosition(x, seamY, seamZ);
          hinges.setMatrixAt(i, pose);
          pose.setPosition(x - 0.116, y, z - 0.08);
          lifts.setMatrixAt(i, pose);
        }
      for (const mesh of [leaves, hinges, rings, lifts]) {
        mesh.visible = u > 0;
        if (u > 0) mesh.instanceMatrix.needsUpdate = true;
      }
    }
  };
}
