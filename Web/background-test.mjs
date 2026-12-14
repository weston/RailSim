import assert from 'node:assert/strict';

// Exercise the real WebGL passes. A coordinate unit test cannot see terrain
// resampled under a stationary camera or a fog-coloured silhouette popping.
export async function backgroundChecks(page, engine) {
  const rows = await page.evaluate(async () => {
    const T = await import('three'),
      { horizon, highlands } = await import('./horizon.js'),
      { routes } = await import('./routes.js');
    const w = 416,
      h = 160;
    const scene = new T.Scene(),
      renderer = new T.WebGLRenderer();
    renderer.setSize(w, h);
    renderer.toneMapping = T.ACESFilmicToneMapping;
    renderer.toneMappingExposure = 0.92;
    const camera = new T.PerspectiveCamera(24, w / h, 0.035, 1650);
    const gl = renderer.getContext();
    // A panorama with distinguishable clouds. A solid texture would hide
    // stretching at the longitude seam when the Outside camera faces back.
    const strip = new Uint8Array(64 * 4);
    for (let i = 0; i < 64; i++) {
      const shade = 125 + Math.round(112 * Math.sin((i * Math.PI) / 32));
      strip.set([shade, shade, shade, 255], i * 4);
    }
    const sky = new T.DataTexture(strip, 64, 1);
    sky.minFilter = sky.magFilter = T.LinearFilter;
    sky.needsUpdate = true;
    scene.fog = new T.Fog(0xd1e3f2, 90, 705);
    const light = new T.DirectionalLight(0xffedcf, 2.54);
    light.position.set(59, 80, 35);
    const ranges = horizon(scene, sky, await highlands());
    const block = new T.Mesh(
      new T.PlaneGeometry(2200, 1400),
      new T.MeshStandardMaterial({ emissive: 0xb43212 }),
    );
    ranges.fade(block.material);
    scene.add(block);
    const pose = new Float32Array(19);
    const rows = [];
    // A sloping bend, then a return journey in light graphics.
    for (const compact of [false, true]) {
      const shift = {
        ...routes[4],
        km: 7.68,
        short: true,
        reverse: compact,
        profile: Array(49).fill([0, 0, 0]),
        sky: 0,
      };
      scene.fog.far = compact ? 560 : 705;
      const axis = new T.Vector3(Math.cos(-1.2), 0.06, -Math.sin(-1.2))
        .normalize()
        .multiplyScalar(compact ? -1 : 1);
      const metre = 2240;
      const road = (i) => [0, 0, Math.sin(0.15 * i) * 22, -0.4 * i];
      function draw(position, eye = metre, wall = 0, elapsed = 5) {
        const origin = Math.floor(position / 160) * 160;
        pose[1] = position;
        pose[15] = position - origin;
        pose[16] = (position - metre) * 0.14;
        pose[17] = (position - metre) * 0.01;
        camera.position.set(eye - origin, 14, 0);
        camera.lookAt(camera.position.clone().add(axis));
        block.visible = wall > 0;
        block.position.copy(camera.position).addScaledVector(axis, wall);
        block.quaternion.copy(camera.quaternion);
        const state = { shift, position };
        ranges.sync(state, compact, road);
        ranges.update(state, pose, light, elapsed);
        ranges.render(renderer, camera, pose, compact);
        const pixels = new Uint8Array(w * h * 4);
        gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
        return pixels;
      }
      function diff(a, b) {
        let count = 0;
        for (let i = 0; i < a.length; i += 4) {
          if (
            Math.max(Math.abs(a[i] - b[i]), Math.abs(a[i + 1] - b[i + 1]), Math.abs(a[i + 2] - b[i + 2])) > 8
          )
            count++;
        }
        return count;
      }
      const still = draw(metre),
        before = draw(metre - 0.01),
        after = draw(metre + 160),
        moving = draw(metre + 20, metre + 20),
        near = draw(metre, metre, 220),
        far = draw(metre, metre, scene.fog.far + 65);
      axis.set(-1, 0.65, 0).normalize();
      const period = 1 / 0.00045;
      const cloud = (turns) => draw(metre, metre, 0, (turns + 0.08) * period);
      const opening = cloud(0);
      rows.push({
        compact,
        skyMotion: diff(opening, cloud(0.5)),
        skyReturn: diff(opening, cloud(1)),
        rebase: diff(still, before),
        drift: diff(still, after),
        motion: diff(still, moving),
        local: diff(still, near),
        unload: diff(still, far),
      });
    }
    renderer.dispose();
    return rows;
  });
  for (const row of rows) {
    const info = JSON.stringify(row);
    assert.ok(row.rebase < 4 && row.drift < 4, info);
    assert.ok(row.motion > 200 && row.local > 45000, info);
    assert.ok(row.unload < 4, info);
    assert.ok(row.skyMotion > 32000 && row.skyReturn < 4, info);
  }
  console.log(engine, 'stationary hills, camera parallax and scenery removal passed', JSON.stringify(rows));
}
