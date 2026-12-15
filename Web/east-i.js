import * as T from 'three';

// The guest desk in S51 car 3 faces a wide monitor. All three pictures
// come from the visible formation on this very stand. The second pass
// runs only on a camera/light change, never while panning around the desk.
export function inspectionDesk(cars) {
  const end = -cars[2].offset;
  const desk = end - 4.35;
  const eye = 2.541;
  const x = desk - 1.578;
  const cameras = [
    ['Wheels', [end - 1.217, 0.353, 3.122], [end - 2.829, 0.404, 1.145], 45],
    ['Roof', [-cars[3].offset - 4.397, 5.632, 2.619], [-cars[3].offset - 8.62, 4.457, 0], 35],
    ['Rails', [end - 0.411, 0.168, 0.217], [end + 2.437, 0.074, 0.009], 78],
  ];
  const rooms = cameras.map(([title, from, to, field], channel) => ({
    title,
    channel,
    car: 2,
    side: 0,
    eye,
    x,
    yaw: 0,
    tilt: -0.076,
    lamp: { x: desk - 0.783, side: -0.393, eye: 3.16 },
    across: { x: desk - 1.099, eye: 2.642, side: 0 },
    from,
    to,
    field,
  }));
  return {
    title: 'Inspect',
    icon: 'focus',
    label: 'Switch inspection cameras',
    next: 'Next camera',
    desk,
    rooms,
    count: rooms.length,
    path() {
      return { ...rooms[0], start: x, initial: 0 };
    },
  };
}

export function surveyCamera(scene, trash, desk) {
  const screen = new T.WebGLRenderTarget(896, 480, { depthBuffer: true });
  screen.texture.colorSpace = T.SRGBColorSpace;
  const lens = new T.PerspectiveCamera(45, 896 / 480, 0.028, 280);
  const display = new T.Mesh(
    new T.PlaneGeometry(1.862, 1.051),
    new T.MeshBasicMaterial({ map: screen.texture, fog: false, toneMapped: false }),
  );
  display.name = 'Survey screen';
  display.rotation.y = -Math.PI / 2;
  display.position.set(desk - 0.097, 2.636, 0);
  const bulb = new T.PointLight(0xc7ebff, 0, 6, 2);
  scene.add(display, bulb);
  trash.add(screen);
  trash.add(display.material);
  // The rose, yellow and blue channel keys share the points printed
  // on the console top. Keep the hit area a little bigger than the cap.
  const keys = [0xe32340, 0xffba2e, 0x03b998].map((tone, i) => {
    const panel = document.createElement('canvas');
    panel.width = panel.height = 128;
    const c = panel.getContext('2d');
    c.fillStyle = '#' + tone.toString(16).padStart(6, '0');
    c.fillRect(0, 0, 128, 128);
    c.fillStyle = '#ffffff';
    c.textAlign = 'center';
    c.textBaseline = 'middle';
    c.font = '900 108px sans-serif';
    c.fillText(String(i + 1), 64, 68);
    const map = new T.CanvasTexture(panel);
    map.colorSpace = T.SRGBColorSpace;
    map.anisotropy = 4;
    const cap = new T.Mesh(
      new T.PlaneGeometry(0.17, 0.157),
      new T.MeshBasicMaterial({ map, toneMapped: false }),
    );
    cap.name = 'Camera key ' + (i + 1);
    cap.rotation.order = 'YXZ';
    cap.rotation.y = -Math.PI / 2;
    cap.rotation.x = -Math.PI / 2;
    cap.position.set(desk - 0.369, 2.157, ((i - 1) * 0.311 * 1.4725) / 1.65);
    const led = new T.Mesh(
      new T.BoxGeometry(0.108, 0.021, 0.026),
      new T.MeshBasicMaterial({ color: tone, toneMapped: false }),
    );
    led.position.copy(cap.position);
    led.position.y = 2.14;
    led.position.x = desk - 0.548;
    scene.add(cap, led);
    trash.add(cap.material);
    trash.add(led.material);
    trash.add(map);
    return { cap, led };
  });
  const ray = new T.Raycaster();
  let last;
  return {
    frame(renderer, stop, night) {
      display.visible = false;
      for (const [i, { cap, led }] of keys.entries()) {
        cap.visible = !!stop;
        led.visible = stop?.channel === i;
        cap.material.color.setScalar(led.visible ? 1.38 : 0.521);
      }
      if (!stop) return;
      const key = stop.channel * 2 + Number(night);
      if (last !== key) {
        const current = renderer.getRenderTarget();
        lens.fov = stop.field;
        lens.position.set(...stop.from);
        lens.lookAt(...stop.to);
        lens.updateProjectionMatrix();
        bulb.position.copy(lens.position);
        bulb.intensity = stop.channel === 2 ? 0.237 : stop.channel === 0 ? 5.4 : 0.76;
        try {
          renderer.setRenderTarget(screen);
          renderer.render(scene, lens);
          last = key;
        } finally {
          renderer.setRenderTarget(current);
          bulb.intensity = 0;
        }
      }
      display.visible = true;
    },
    pick(camera, point) {
      if (!display.visible) return;
      ray.setFromCamera(point, camera);
      if (ray.intersectObject(display, false).length) return -1;
      const p = ray.ray.intersectPlane(new T.Plane(new T.Vector3(0, 1, 0), -2.154), new T.Vector3());
      if (p && Math.abs(p.x - desk + 0.361) < 0.236 && Math.abs(p.z) < 0.416)
        return Math.round(p.z / 0.278) + 1;
    },
  };
}
