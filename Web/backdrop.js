import * as T from 'three';
import { coveredRange } from './route-bore.js';

// The local railway ends a few hundred metres from the train. Fade its
// last rows into the *same pixels* that will be visible once they unload.
// Fog alone leaves a solid, pale silhouette against hills or clouds.
const fade = `
#ifdef USE_FOG
  if(uHorizon.w>0.){
    float d=distance(vViewPosition,uHorizon.xyz);
    float mixSky=smoothstep(uHorizon.w*.58,uHorizon.w,d);
    // A covered curve can fill the entire sight line. Preserve its
    // tunnel fog, even while the sky outside the portal is visible.
    #ifdef RAIL_BORE
      // Keep the next, disconnected tube in the same haze as its hill.
      // vBore.x is relative to the current 160-metre section.
      if(mixSky>0. && vBore.w>0.){
        vec2 bore=vBore.x>80.?uCovered.xy:uCovered.zw;
        mixSky*=1.-vBore.w*bore.y*(1.-smoothstep(bore.x+8.,bore.x+96.,d));
      }
    #endif
    if(mixSky>0.){
      vec3 distant=texture2D(uScenery,gl_FragCoord.xy*uPixel).rgb;
      gl_FragColor.rgb=mix(gl_FragColor.rgb,distant,mixSky*uDaylight);
    }
  }
#endif
`;
const lowHaze = `
#ifdef USE_FOG
  float density=uHorizon.w>0. ? mix(1.,.34,smoothstep(400.,550.,fogFar)*uDaylight) : 1.;
  gl_FragColor.rgb=mix(gl_FragColor.rgb,fogColor,density*smoothstep(fogNear,fogFar,vFogDepth));
#endif
`;

export function backdrop(scene, layers) {
  const target = new T.WebGLRenderTarget(1, 1, { depthBuffer: false });
  const size = new T.Vector2(),
    origin = new T.Vector3();
  const uniforms = {
    uScenery: { value: target.texture },
    uDaylight: { value: 0 },
    uCovered: { value: new T.Vector4() },
    uPixel: { value: new T.Vector2() },
    uHorizon: { value: new T.Vector4(0, 0, 0, 0) },
  };
  const sky = new T.Scene();
  for (const layer of layers) {
    const material = new T.ShaderMaterial({
      defines: { HORIZON_PASS: 1 },
      uniforms: layer.material.uniforms,
      vertexShader: layer.material.vertexShader,
      fragmentShader: layer.material.fragmentShader,
      depthTest: false,
      depthWrite: false,
      toneMapped: false,
      side: T.DoubleSide,
    });
    const image = new T.Mesh(layer.geometry, material);
    image.frustumCulled = false;
    image.renderOrder = layer.renderOrder;
    sky.add(image);
  }
  const screen = new T.Mesh(
    new T.PlaneGeometry(2, 2),
    new T.ShaderMaterial({
      uniforms,
      depthWrite: false,
      toneMapped: false,
      vertexShader: `void main(){gl_Position=vec4(position.xy,1.,1.);}`,
      fragmentShader: `
      uniform sampler2D uScenery;
      uniform float uDaylight;
      uniform vec2 uPixel;
      void main(){
        vec3 sky=texture2D(uScenery,gl_FragCoord.xy*uPixel).rgb;
        gl_FragColor=vec4(mix(vec3(16.,23.,34.)/255.,sky,uDaylight),1.);
      }
    `,
    }),
  );
  screen.visible = false;
  screen.frustumCulled = false;
  screen.renderOrder = 9002;
  scene.add(screen);

  function apply(m) {
    if (!m.isMeshStandardMaterial || m.transparent) return;
    const previous = m.onBeforeCompile,
      key = m.customProgramCacheKey();
    m.customProgramCacheKey = () => key + '/distance';
    m.onBeforeCompile = function (shader, renderer) {
      previous.call(this, shader, renderer);
      Object.assign(shader.uniforms, uniforms);
      shader.fragmentShader =
        `uniform vec4 uHorizon;
      uniform float uDaylight;
      uniform vec4 uCovered;
      uniform vec2 uPixel;
      uniform sampler2D uScenery;
      ` +
        shader.fragmentShader
          .replace('#include <fog_fragment>', lowHaze)
          .replace('#include <dithering_fragment>', fade + '\n#include <dithering_fragment>');
    };
  }

  function render(renderer, camera, pose, compact) {
    if (!pose || !layers[0].visible) return renderer.render(scene, camera);
    // Render one display image for both uncovered sky and distance haze.
    // Keep the original sky meshes for cube reflections in scene-linear light.
    renderer.getDrawingBufferSize(size);
    uniforms.uPixel.value.set(1 / size.x, 1 / size.y);
    // Limit the distant pass alone. The train, nearby scenery and glass
    // are still drawn directly to the native, multisampled framebuffer.
    const scale = Math.min(1, Math.sqrt((compact ? 576000 : 1152000) / (size.x * size.y)));
    target.setSize(Math.round(size.x * scale), Math.round(size.y * scale));
    for (const [i, layer] of layers.entries()) sky.children[i].geometry = layer.geometry;
    const before = renderer.getRenderTarget();
    try {
      renderer.setRenderTarget(target);
      renderer.render(sky, camera);
    } finally {
      renderer.setRenderTarget(before);
    }
    // Match vViewPosition, including when the fly camera is behind the train.
    const reach = Math.max(compact ? 540 : 690, scene.fog.far);
    origin.set(pose[15], pose[17], -pose[16]).applyMatrix4(camera.matrixWorldInverse).negate();
    uniforms.uHorizon.value.set(origin.x, origin.y, origin.z, reach);
    screen.visible = true;
    for (const layer of layers) layer.visible = false;
    try {
      renderer.render(scene, camera);
    } finally {
      for (const layer of layers) layer.visible = true;
      screen.visible = false;
      uniforms.uHorizon.value.w = 0;
    }
  }
  function light(openness, shift, position) {
    uniforms.uDaylight.value = openness;
    coveredRange(uniforms.uCovered.value, shift, position);
    return openness > 0;
  }
  return { fade: apply, light, render };
}
