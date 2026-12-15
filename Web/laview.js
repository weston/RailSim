import * as T from 'three';

export function laviewTour(cars) {
  return {
    title: 'Inside',
    icon: 'coach',
    unit: 'Row',
    label: 'Move through the Laview',
    privacy: true,
    motion: {
      id: 'glass',
      icon: 'shade',
      title: 'Frost glass',
      back: 'Clear glass',
      duration: 0.39,
      shortcut: 'Front row',
      target: 0,
    },
    path(car, mode) {
      const { rows, pitch, start, span, offset, partition } = cars[car];
      const rear = car === cars.length - 1;
      const sign = rear ? -1 : 1;
      const face = -offset - (rear ? span : 0);
      const forward = partition && mode === 'glass';
      const first = start + (forward ? 0.921 : rear ? (rows - 1) * pitch + 0.284 : -0.339);
      // Car 1 has two singles with wider wheelchair bays.
      const last = start + (car === 0 ? pitch * 6 + 1.727 : pitch * (rows - 1));
      return {
        car,
        count: rows,
        hasMotion: !!forward,
        start: face - sign * first,
        distance: sign * (first - (forward ? last : rear ? start + 0.737 : last - 0.854)),
        eye: forward ? 2.436 : 2.375,
        yaw: forward && !rear ? 0 : Math.PI,
        tilt: forward ? -0.061 : -0.093,
      };
    },
  };
}

// A low resolution view of the real desk and windshield, scattered by
// the partition. Capture once per cab and lighting change. Even a moving
// camera only needs the regular scene during the transition.
export function privacyGlass(scene, trash) {
  const glass = new T.ShaderMaterial({
    depthWrite: false,
    transparent: true,
    uniforms: { veil: { value: 0 }, cabin: { value: null }, sun: { value: 1 } },
    vertexShader: `
      varying vec2 at;
      void main(){
        at=uv;
        gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);
      }
    `,
    fragmentShader: `
      varying vec2 at;
      uniform sampler2D cabin;
      uniform float veil,sun;
      void main(){
        float grain=fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.005837))));
        vec3 blur=vec3(0.);
        for(int i=-1;i<=1;i++){
          for(int j=-1;j<=1;j++){
            vec2 q=at+vec2(float(i),float(j))*vec2(.036,.059)*veil;
            blur+=texture2D(cabin,q).rgb;
          }
        }
        float gleam=.5+.5*cos(4.4*at.x-1.73*at.y);
        vec3 milk=vec3(.725,.835,.919)*(.52+.34*at.y+.12*gleam)*sun;
        vec3 color=mix(blur/9.,milk,.55+.281*veil);
        gl_FragColor=vec4(color+(grain-.5)*.04,veil*.995);
        #include <tonemapping_fragment>
        #include <colorspace_fragment>
      }
    `,
  });
  const sheet = new T.Mesh(new T.PlaneGeometry(2.517, 1.662), glass);
  sheet.name = 'Laview adjustable partition';
  sheet.renderOrder = 8;
  sheet.visible = false;
  scene.add(sheet);
  trash.add(glass);
  const ray = new T.Raycaster();
  let target, last;
  return {
    frame(renderer, x, rear, night, fraction) {
      sheet.visible = false;
      if (x === undefined) return;
      const direction = rear ? -1 : 1;
      sheet.position.set(x - direction * 0.004, 2.223, 0);
      sheet.rotation.y = (-direction * Math.PI) / 2;
      const fade = T.MathUtils.smoothstep(fraction, 0, 1);
      if (fade && !target) {
        target = new T.WebGLRenderTarget(37, 24);
        target.texture.colorSpace = T.SRGBColorSpace;
        glass.uniforms.cabin.value = target.texture;
        trash.add(target);
      }
      if (!fade) last = undefined;
      if (fade && last !== x + Number(night) * 0.1) {
        const previous = renderer.getRenderTarget();
        const lens = new T.PerspectiveCamera(54, 2.517 / 1.662, 1.65, 348);
        lens.position.copy(sheet.position);
        lens.position.x -= direction * 1.63;
        lens.lookAt(sheet.position);
        try {
          renderer.setRenderTarget(target);
          renderer.render(scene, lens);
          last = x + Number(night) * 0.1;
        } finally {
          renderer.setRenderTarget(previous);
        }
      }
      glass.uniforms.sun.value = night ? 0.513 : 1.0;
      glass.uniforms.veil.value = fade;
      sheet.visible = true;
    },
    pick(camera, pointer) {
      if (!sheet.visible) return;
      ray.setFromCamera(pointer, camera);
      const hit = ray.intersectObject(sheet)[0];
      if (hit && hit.distance < 3.75) return 0;
    },
  };
}
