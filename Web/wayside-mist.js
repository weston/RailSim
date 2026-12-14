import * as T from 'three';

// Stationary emitters for hot springs, industrial steam and snow-clearance
// sprays. A single draw per occupied cell, with no per-puff CPU updates.
export function vapour() {
  const material = new T.ShaderMaterial({
    name: 'Wayside vapour',
    transparent: true,
    depthWrite: false,
    fog: true,
    uniforms: {
      ...T.UniformsUtils.clone(T.UniformsLib.fog),
      seconds: { value: 0 },
      light: { value: 1 },
    },
    vertexShader: `
      attribute vec4 vent, plume;
      uniform float seconds, fogFar;
      varying vec2 local;
      varying float shade, density;
      void main() {
        float jet = step(plume.z,0.);
        float seed = plume.w;
        float age = fract(seed + seconds * mix(.145,.68,jet));
        float az = 227.3*seed + age*3.;
        vec2 drift = vec2(cos(az),sin(az))*(.047+.21*age);
        vec3 center = vent.xyz;
        center.xy += plume.xy*age + drift*age*abs(plume.z);
        center.z += mix(plume.z*age,-plume.z*4.*age*(1.-age),jet);
        float radius = vent.w*(.16+age*.84)*(.84+.18*sin(az));
        vec4 eye = modelViewMatrix*vec4(center,1.);
        shade = .9+.1*sin(az*3.);
        density = smoothstep(0.,.1,age)*(1.-smoothstep(.34,1.,age))
          * (1.-smoothstep(fogFar*.47,fogFar*.92,-eye.z))*mix(.41,.68,jet);
        local = position.xy;
        eye.xy += local*radius;
        gl_Position=projectionMatrix*eye;
      }`,
    fragmentShader: `
      varying vec2 local;
      varying float shade, density;
      uniform float light;
      void main() {
        float r = dot(local,local);
        float alpha = density*(1.-smoothstep(.015,1.,r));
        if(alpha<.005) discard;
        gl_FragColor=vec4(vec3(.89,.95,1.05)*shade*light,alpha);
        #include <tonemapping_fragment>
        #include <colorspace_fragment>
      }`,
  });
  function add(group, vents, plumes) {
    if (!vents.length) return;
    const geo = new T.InstancedBufferGeometry();
    geo.setIndex([0, 1, 2, 0, 2, 3]);
    geo.setAttribute('position', new T.Float32BufferAttribute([-1, -1, 0, 1, -1, 0, 1, 1, 0, -1, 1, 0], 3));
    geo.setAttribute('vent', new T.InstancedBufferAttribute(new Float32Array(vents), 4));
    geo.setAttribute('plume', new T.InstancedBufferAttribute(new Float32Array(plumes), 4));
    geo.instanceCount = vents.length / 4;
    const mesh = new T.Mesh(geo, material);
    // The shader moves corners in view space, so include the whole plume.
    const bounds = new T.Box3(),
      point = new T.Vector3();
    for (let i = 0; i < vents.length; i += 4) {
      point.fromArray(vents, i);
      bounds.expandByPoint(point);
      point.x += plumes[i];
      point.y += plumes[i + 1];
      point.z += Math.abs(plumes[i + 2]);
      bounds.expandByPoint(point);
    }
    geo.boundingSphere = bounds.expandByScalar(26).getBoundingSphere(new T.Sphere());
    group.add(mesh);
    (group.userData.motion ??= []).push((time) => (material.uniforms.seconds.value = time));
  }
  return {
    material,
    add,
    light(sky) {
      material.uniforms.light.value = sky === 2 ? 0.09 : sky === 1 ? 0.62 : 1.21;
    },
  };
}
