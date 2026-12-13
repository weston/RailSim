import * as T from 'three';

// Paint sees the local platform, canopy, buildings and tree line. Update one
// small face at a time and never include the train that owns the probe. The
// sky HDR continues to supply diffuse lighting and rough reflections.
export function rollingStock(renderer, scene) {
  const probe = new T.WebGLCubeRenderTarget(192, { generateMipmaps: false });
  const cube = new T.CubeCamera(0.5, 185, probe);
  cube.coordinateSystem = renderer.coordinateSystem;
  cube.updateCoordinateSystem();
  const cabin = { value: probe.texture },
    weight = { value: 0 },
    wet = { value: 0 };
  let face = 0,
    ready = false,
    last = -Infinity,
    weather = '',
    active;
  const location = new T.Vector3();
  function capture(compact, t, train, s) {
    wet.value = s.shift?.sky === 3 ? 1 : 0;
    const near = s.office || s.editing || s.view === 3 || s.view === 4 || s.view === 6 || (s.view === 0 && !s.onboard);
    if (!train || !near || compact) {
      weight.value = 0;
      return;
    }
    const key = (s.shift?.sky ?? 0) + '/' + (s.shift?.profile[Math.floor(s.position / 160)]?.[2] ?? 0);
    if (active !== train || weather !== key) {
      weather = key;
      face = 0;
      active = train;
      ready = false;
    }
    const focus = train.focus();
    if (!face) {
      if (ready && location.distanceTo(focus) < 9 && t - last < 1) {
        weight.value = 1;
        return;
      }
      location.copy(focus);
    }
    // The floating rail origin can change partway through six faces.
    cube.position.copy(focus);
    cube.updateMatrixWorld();
    const shadows = renderer.shadowMap.autoUpdate;
    const target = renderer.getRenderTarget();
    try {
      renderer.shadowMap.autoUpdate = false;
      renderer.setRenderTarget(probe, face);
      renderer.render(scene, cube.children[face]);
    } finally {
      renderer.setRenderTarget(target);
      renderer.shadowMap.autoUpdate = shadows;
    }
    if (++face === 6) {
      last = t;
      ready = true;
      face = 0;
    }
    weight.value = ready ? 1 : 0;
  }

  function finish(s) {
    const window = s.name === 'Glass',
      cloth = s.name === 'Fabric';
    const coating = window ? 0.91 : cloth ? 0 : s.name === 'Zinc' ? 0.13 : 0.64;
    const m = new T.MeshPhysicalMaterial({
      name: s.name,
      color: window ? 0x195363 : s.rgb,
      side: T.DoubleSide,
      roughness: window ? 0.097 : s.rough,
      metalness: window ? 0.32 : s.metal,
      clearcoat: coating,
      clearcoatRoughness: window ? 0.062 : 0.128,
      transparent: window,
      opacity: window ? 0.71 : 1,
      depthWrite: !window,
      sheen: cloth ? 0.56 : 0,
      sheenColor: cloth ? 0xb3bed1 : 0x000000,
      sheenRoughness: 0.83,
    });
    if (window) m.forceSinglePass = true;
    m.customProgramCacheKey = () => 'car/' + s.name;
    m.onBeforeCompile = (shader) => {
      Object.assign(shader.uniforms, { uLocal: cabin, uReflection: weight, uRaining: wet });
      shader.vertexShader =
        'varying vec3 vRail;\n' +
        shader.vertexShader.replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        vRail=position;
      `,
        );
      const paint = `
        vec3 reflected=inverseTransformDirection(reflect(-normalize(vViewPosition),normal),viewMatrix);
        float edge=pow(1.-max(0.,dot(normalize(vViewPosition),normal)),3.);
        vec3 reflection=textureCube(uLocal,reflected).rgb;
        float occlusion=1.-smoothstep(.15,1.17,vRail.z);
        float film=(1.+.34*uRaining)*uReflection;
        ${
          window
            ? `
          outgoingLight=mix(outgoingLight*.63,reflection*vec3(.69,.93,.98),(.42+.41*edge)*film);
          diffuseColor.a=clamp(.675+edge*.275,.68,.98);
        `
            : `
          float lines=.54+.39*sin(vRail.x*.92)+.067*sin(vRail.x*31.14);
          outgoingLight=mix(outgoingLight,reflection,(.062+.174*edge)*film);
          outgoingLight*=1.-occlusion*(.68+.087*lines);
          outgoingLight*=1.-.13*(1.-smoothstep(.13,1.36,vRail.z))*lines*vec3(.29,.48,.67);
        `
        }
      `;
      shader.fragmentShader =
        'varying vec3 vRail;\nuniform samplerCube uLocal;\nuniform float uReflection,uRaining;\n' +
        shader.fragmentShader.replace(
          '#include <opaque_fragment>',
          (cloth
            ? `
          vec2 section=(vRail.xz+vec2(vRail.y*.31,vRail.y))*885.;
          float mask=1.-smoothstep(.5,2.4,max(fwidth(section.x),fwidth(section.y)));
          outgoingLight*=.978+.096*sin(section.x)*cos(section.y)*mask;
        `
            : paint) + '\n#include <opaque_fragment>',
        );
    };
    return m;
  }

  // A low, feathered contact layer is present even when the device has
  // disabled shadow maps. Keep the shadow on the ballast during articulated turns.
  const data = new Uint8Array(512 * 96 * 4);
  for (let y = 0; y < 96; y++)
    for (let x = 0; x < 512; x++) {
      const a = (x + 0.5) / 256 - 1,
        b = (y + 0.5) / 48 - 1;
      const e = Math.max(0, 1 - Math.pow(a, 12) - b * b);
      const inner = Math.max(0, 1 - Math.pow(a, 32) - Math.pow(b * 1.48, 4));
      data.set([4, 7, 12, Math.floor(126 * Math.sqrt(e) + 76 * inner)], 4 * (x + 512 * y));
    }
  const texture = new T.DataTexture(data, 512, 96);
  texture.minFilter = texture.magFilter = T.LinearFilter;
  texture.needsUpdate = true;
  const shadow = new T.MeshBasicMaterial({
    map: texture,
    transparent: true,
    depthWrite: false,
    toneMapped: false,
  });
  function contact(body, length) {
    const foot = new T.Mesh(new T.PlaneGeometry(length + 2.9, 5.26), shadow);
    foot.position.set(-length * 0.5, 0, 0.022);
    foot.renderOrder = 1;
    body.add(foot);
  }
  return { capture, finish, contact };
}
