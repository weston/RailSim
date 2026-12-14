import * as T from 'three';
import { islands } from './shores.js';
import { woodland } from './woodland.js';
import { reflected } from './reflect.js';

// Reuse all four meshes, even across distant islands. The renderer only
// submits patches in sight of the train, then frustum culls their contents.
export function fishingPorts(core, model, shore, canopy, floor) {
  const woods = woodland(canopy);
  const types = [0, 1, 2, 3].map((kind) => model(core.world('harbour', kind, 0)));
  const matrix = new T.Matrix4();
  const neighbourhoods = islands(floor);
  shore.develop(neighbourhoods);
  const sections = neighbourhoods.map(({ x0, positions, values, lots }) => {
    const block = new T.Group();
    const forest = positions.length ? woods.scatter(block, positions, values) : null;
    for (let i = 0; i < types.length; i++) {
      const area = lots.filter((v) => v[3] === i);
      if (!area.length) continue;
      for (const piece of types[i].children) {
        const mesh = new T.InstancedMesh(piece.geometry, piece.material, area.length);
        area.forEach(([x, y, z, , angle], k) =>
          mesh.setMatrixAt(k, matrix.makeRotationZ(angle).setPosition(x, y, z)),
        );
        mesh.layers.enable(reflected);
        block.add(mesh);
      }
    }
    shore.group.add(block);
    return { centre: x0 + 320, block, forest };
  });
  return {
    sync(x, compact) {
      for (const { centre, block, forest } of sections) {
        const d = Math.abs(x - centre);
        block.visible = d < (compact ? 2110 : 2770);
        if (forest) forest.visible = d < (compact ? 1220 : 1860);
      }
    },
    light(run, time, compact) {
      woods.light(run, time, compact, compact ? 882 : 1520);
    },
  };
}
