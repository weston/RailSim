import * as T from 'three';

// Keep sleeper geometry and the water itself out of this pass. The lower
// river bridge is close enough to show a reflection of the rolling stock.
export const reflected = 2;
export function mirror(scene, uniforms, train = false) {
  const camera = new T.PerspectiveCamera();
  camera.layers.set(reflected);
  if (train) camera.layers.enable(1);
  camera.up.set(0, -1, 0);
  scene.traverse((n) => {
    if (n.isLight) n.layers.enable(reflected);
  });
  const target = new T.WebGLRenderTarget(1, 1, { depthBuffer: true });
  const eye = new T.Vector3(),
    color = new T.Color(),
    matrix = new T.Matrix4();
  const position = new T.Vector3(),
    rotation = new T.Quaternion();
  uniforms.uSeaFrame = { value: target.texture };
  uniforms.uReflect = { value: matrix };
  uniforms.uMirror = { value: 0 };
  let next = 0,
    lastSky = -1,
    lastChunk = 0;
  function capture(renderer, source, water, light, s, time) {
    const compact = light;
    const view = s.view;
    const visible = view === 6 || view === 3 || view === 4 || view === 2;
    if (!visible || s.shift.sky === 4 || (compact && view !== 6)) {
      uniforms.uMirror.value = 0;
      return;
    }
    const sector = Math.floor(s.position / 160);
    // The photo clock can be stopped while the photographer is moving.
    if (
      time < next &&
      s.shift.sky === lastSky &&
      sector === lastChunk &&
      uniforms.uMirror.value &&
      source.position.distanceToSquared(position) < 1.8 &&
      Math.abs(source.quaternion.dot(rotation)) > 0.999998 &&
      source.projectionMatrix.elements[0] === camera.projectionMatrix.elements[0] &&
      source.projectionMatrix.elements[9] === camera.projectionMatrix.elements[9]
    )
      return;
    position.copy(source.position);
    rotation.copy(source.quaternion);
    next = time + (compact ? 0.081 : 0.033);
    lastSky = s.shift.sky;
    lastChunk = sector;
    source.getWorldDirection(eye);
    camera.position.copy(source.position);
    camera.position.y = 2 * water - source.position.y;
    eye.y *= -1;
    camera.lookAt(eye.add(camera.position));
    camera.projectionMatrix.copy(source.projectionMatrix);
    // Mirroring flips the camera's horizontal basis. Preserve any off-axis
    // frame shift used to leave room for the driver's instruments.
    camera.projectionMatrix.elements[8] *= -1;
    camera.projectionMatrixInverse.copy(camera.projectionMatrix).invert();
    camera.updateMatrixWorld();
    matrix.multiplyMatrices(camera.projectionMatrix, camera.matrixWorldInverse);
    const size = compact ? 368 : 728,
      aspect = source.aspect;
    target.setSize(Math.round(Math.min(size, aspect * size)), Math.round(Math.min(size, size / aspect)));
    const old = renderer.getRenderTarget();
    const alpha = renderer.getClearAlpha(),
      shadows = renderer.shadowMap.autoUpdate;
    renderer.getClearColor(color);
    uniforms.uMirror.value = 0;
    try {
      renderer.setRenderTarget(target);
      renderer.setClearColor(0x000000, 0);
      renderer.shadowMap.autoUpdate = false;
      renderer.render(scene, camera);
      uniforms.uMirror.value = 1;
    } finally {
      renderer.setRenderTarget(old);
      renderer.setClearColor(color, alpha);
      renderer.shadowMap.autoUpdate = shadows;
    }
  }
  return {
    capture,
    // Ask for the programs with the mirror's lights and output colour
    // space. The train and its contents already have the camera layers
    // we need. Leave them attached to the railway throughout.
    prime(renderer, root, objects) {
      const old = renderer.getRenderTarget();
      try {
        renderer.setRenderTarget(target);
        renderer.compile(objects, camera, scene);
        for (const group of root.children)
          if (group.layers.test(camera.layers)) renderer.compile(group, camera, scene);
      } finally {
        renderer.setRenderTarget(old);
      }
    },
    reset() {
      next = 0;
      uniforms.uMirror.value = 0;
    },
  };
}
