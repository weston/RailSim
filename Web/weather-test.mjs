import assert from 'node:assert/strict';

// Render only precipitation against black. Compare individual pixels across
// a floating-origin shift, a moving camera, a tunnel and a coach on a bend.
export async function weatherChecks(page, engine) {
  const tests = await page.evaluate(async () => {
    const T = await import('three'),
      { flurries } = await import('./flurries.js');
    const scene = new T.Scene(),
      fall = flurries(scene),
      renderer = new T.WebGLRenderer();
    const n = 192;
    renderer.setSize(n, n);
    const gl = renderer.getContext();
    const camera = new T.PerspectiveCamera(68, 1, 0.01, 30);
    const pose = new Float32Array(19);
    pose[3] = 1;
    const open = [
        [0, 0, 0],
        [0, 0, 0],
      ],
      bore = [
        [0, 0, 2],
        [0, 0, 2],
      ];
    function draw(sky, at, eye, { heading = 0, profile = open, coaches = [], time = 3 } = {}) {
      pose[1] = at;
      pose[15] = at % 160;
      camera.position.set(eye.x, eye.z, -eye.y);
      camera.lookAt(eye.x + Math.cos(heading), eye.z, -eye.y - Math.sin(heading));
      fall({ sky, trip: {}, profile }, time, false, pose, coaches, eye);
      renderer.render(scene, camera);
      const rgba = new Uint8Array(n * n * 4);
      gl.readPixels(0, 0, n, n, gl.RGBA, gl.UNSIGNED_BYTE, rgba);
      return rgba.filter((_, i) => i % 4 === 0);
    }
    const lit = (pixels) => pixels.filter((x) => x > 1).length;
    const difference = (a, b) => a.filter((v, i) => Math.abs(v - b[i]) > 2).length;
    const checks = [];
    for (const sky of [3, 5]) {
      camera.fov = 68;
      camera.far = 30;
      camera.updateProjectionMatrix();
      const eye = new T.Vector3(158, 0, 2);
      const a = draw(sky, 159.99, eye);
      // The train crossed the section boundary. Keep the camera and time fixed.
      eye.x -= 160;
      const b = draw(sky, 160.01, eye),
        c = draw(sky, 160.01, eye.clone().add(new T.Vector3(1, 0, 0)));
      const covered = draw(sky, 62, new T.Vector3(62, 0, 2), { profile: bore });
      // Keep the frustum wholly within the second car for the interior check.
      camera.fov = 16;
      camera.far = 9.4;
      camera.updateProjectionMatrix();
      const heading = 0.41;
      const body = { matrix: new T.Matrix4().makeRotationZ(heading).setPosition(59, 2, 0) };
      const coaches = [
        { width: 1, length: 20, body: { matrix: new T.Matrix4().makeTranslation(80, 2, 0) } },
        { width: 1, length: 20, body },
      ];
      const carEye = new T.Vector3(-14, 0, 2).applyMatrix4(body.matrix);
      let exposed = 0,
        inside = 0;
      for (let time = 0; time < 5; time++) {
        exposed += lit(draw(sky, 80, carEye, { heading, time }));
        inside += lit(draw(sky, 80, carEye, { heading, time, coaches }));
      }
      checks.push({
        sky,
        lit: lit(a),
        rebase: difference(a, b),
        moved: difference(b, c),
        tunnel: lit(covered),
        exposed,
        inside,
      });
    }
    fall(null, 0, false, null);
    if (scene.children.some((obj) => obj.visible)) throw Error('Weather remained active after leaving');
    for (const obj of scene.children) {
      obj.geometry.dispose();
      obj.material.dispose();
    }
    renderer.dispose();
    return checks;
  });
  for (const t of tests) {
    const info = JSON.stringify(t);
    assert.ok(t.lit > 100 && t.exposed > 0, info);
    assert.ok(t.rebase < t.lit * 0.03 && t.moved > t.lit * 0.5, info);
    assert.equal(t.tunnel, 0, info);
    assert.equal(t.inside, 0, info);
  }
  console.log(
    engine,
    'rain and snow rendering, world continuity and dry interiors passed',
    JSON.stringify(tests),
  );
}
