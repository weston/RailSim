// A cab can face any direction. Check the entire sphere swept by the
// corners of its near plane against the actual train meshes, including
// the desk and the fittings above and behind the driver.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';

async function inspect(train) {
  const T = await import('three');
  const { frameView } = await import('./scene.js');
  const { core, scene, release } = window.benchmark;
  const renderer = window.benchmarkRenderer;
  const render = renderer.render;
  await window.loadRide({ id: 1, reverse: false, progress: 0.03, sky: 2, train, full: false });
  core.command('view', 1);
  const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
  const state = core.status();
  state.shift = window.benchmark.run;
  scene.sync(state);
  let nearest = 1,
    reach = 0;
  renderer.render = function (stage, eye) {
    // Let Three finish drawing the cab and its reflection passes before
    // the next ticket can dispose the newly compiled train materials.
    render.call(this, stage, eye);
    if (this.getRenderTarget()) return;
    const probe = eye.clone();
    const point = new T.Vector3();
    for (const screen of [
      [390, 844, 0, 0],
      [844, 390, 0, 85],
      [1024, 768, 0, 110],
      [2560, 1440, 0, 0],
      [3440, 1440, 268, 114],
    ]) {
      frameView(probe, state, camera[6], ...screen);
      if (probe.near <= 0.035) throw Error('No cab depth precision gain on ' + screen);
      for (const x of [-1, 1])
        for (const y of [-1, 1]) {
          point.set(x, y, -1).applyMatrix4(probe.projectionMatrixInverse);
          reach = Math.max(reach, point.length());
        }
    }
    stage.updateMatrixWorld(true);
    const bounds = new T.Box3(),
      matrix = new T.Matrix4(),
      triangle = new T.Triangle();
    stage.traverseVisible((mesh) => {
      if (!mesh.isMesh || mesh.material?.visible === false) return;
      const geometry = mesh.geometry;
      if (!geometry.boundingBox) geometry.computeBoundingBox();
      const index = geometry.index,
        count = index?.count ?? geometry.attributes.position.count;
      const test = (world) => {
        if (bounds.copy(geometry.boundingBox).applyMatrix4(world).distanceToPoint(eye.position) > nearest)
          return;
        const vertex = (i, p) => mesh.getVertexPosition(index ? index.getX(i) : i, p).applyMatrix4(world);
        for (let i = 0; i < count; i += 3) {
          vertex(i, triangle.a);
          vertex(i + 1, triangle.b);
          vertex(i + 2, triangle.c);
          if (triangle.getArea() === 0) continue; // Collapsed triangles never rasterise.
          triangle.closestPointToPoint(eye.position, point);
          nearest = Math.min(nearest, point.distanceTo(eye.position));
        }
      };
      if (!mesh.isInstancedMesh) return test(mesh.matrixWorld);
      for (let i = 0; i < mesh.count; i++) {
        mesh.getMatrixAt(i, matrix);
        test(matrix.premultiply(mesh.matrixWorld));
      }
    });
  };
  try {
    scene.render(camera, 0, 0, 0, true);
    return { nearest, reach };
  } finally {
    renderer.render = render;
    release();
  }
}

await withGame(async (page, check, browser) => {
  const trains = await page.evaluate(() => window.benchmark.core.catalogue().models.map((m) => m.code));
  const results = [];
  for (const train of trains) {
    const { nearest, reach } = await page.evaluate(inspect, train);
    check();
    const details = JSON.stringify({ train, nearest, reach });
    assert.ok(nearest < 1 && reach > 0.1, 'No cab ' + details);
    assert.ok(reach + 0.01 < nearest, 'Cab clipping ' + details);
    results.push({ train, nearest, reach });
  }
  results.sort((a, b) => a.nearest - b.nearest);
  console.log(browser.device, trains.length, 'cabs clear. Closest fitting', results[0]);
}, true);
