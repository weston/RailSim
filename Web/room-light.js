import * as T from 'three';

// Contact shadows for the close-up inspection camera. Use the depth of
// the actual upholstery, timber and hardware. The ride has its own renderer.
// One half-resolution estimate, then filter on depth to avoid a halo on
// the bright scenery outside a window.
const vertexShader = `
  varying vec2 texcoord;
  void main(){
    texcoord=uv;
    gl_Position=vec4(position.xy,0.,1.);
  }
`;
const geometry = `
  varying vec2 texcoord;
  uniform sampler2D depths;
  uniform vec2 texel;
  uniform vec2 slope;
  uniform vec2 shift;
  uniform vec2 clipPair;
  float distanceToCamera(vec2 uv){
    return clipPair.x/(1.0-texture2D(depths,uv).r*clipPair.y);
  }
  vec3 pointAt(vec2 uv){
    // The depth texture uses nearest filtering. Reconstruct at that
    // pixel's centre, even on the half-size grid or in a resized window.
    uv=(floor(uv/texel)+.5)*texel;
    return vec3((uv*2.-1.+shift)*slope,-1.)*distanceToCamera(uv);
  }
`;
const sampleOcclusion =
  geometry +
  `
  vec3 tangentAt(vec3 texpoint,vec2 texcoord,vec2 delta){
    vec3 a=pointAt(texcoord+delta)-texpoint;
    vec3 b=texpoint-pointAt(texcoord-delta);
    return abs(a.z)<abs(b.z)?a:b;
  }
  void main(){
    vec2 center=(2.*gl_FragCoord.xy-.5)*texel;
    vec3 p=pointAt(center);
    if(p.z < -14.){gl_FragColor=vec4(0.);return;}
    vec3 u=tangentAt(p,center,vec2(texel.x*2.,0.));
    vec3 v=tangentAt(p,center,vec2(0.,texel.y*2.));
    vec3 n=normalize(cross(u,v));
    float phase=fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711056,.00583715))))*6.283;
    vec2 ray=vec2(cos(phase),sin(phase));
    vec2 span=min(.194/max(.001,-p.z),.341)/slope;
    float ao=0.;
    for(int i=0;i<16;i++){
      float t=(float(i)+1.)*.0625;
      ray=mat2(-.737369,.67549,-.67549,-.737369)*ray;
      vec2 uv=center+ray*max(span*t*t,texel*2.31);
      vec3 delta=pointAt(uv)-p;
      float d2=dot(delta,delta)+.000001;
      float angle=dot(n,delta)*inversesqrt(d2);
      float fade=1.-smoothstep(.003,.24,d2);
      ao+=max(angle-.064,0.)*fade;
    }
    gl_FragColor=vec4(min(ao*.216,1.),0.,0.,1.);
  }
`;
const combine =
  geometry +
  `
  uniform sampler2D image;
  uniform sampler2D contact;
  uniform float strength;
  // Follow the local edge tangent to resolve high-contrast trim without
  // blurring the millwork or the weave between edges.
  float roomBrightness(vec3 c){
    vec3 l=c/(c+1.);
    return dot(l,vec3(.299,.587,.114));
  }
  vec3 antialias(vec2 uv){
    vec3 centre=texture2D(image,uv).rgb;
    vec2 d=texel*.61;
    float nw=roomBrightness(texture2D(image,uv+d*vec2(-1.,1.)).rgb);
    float ne=roomBrightness(texture2D(image,uv+d).rgb);
    float sw=roomBrightness(texture2D(image,uv-d).rgb);
    float se=roomBrightness(texture2D(image,uv+d*vec2(1.,-1.)).rgb);
    float lo=min(min(sw,se),min(nw,ne)),hi=max(max(sw,se),max(nw,ne));
    if(hi-lo<.043)return centre;
    vec2 direction=vec2(sw+se-nw-ne,nw+sw-ne-se);
    float divisor=min(abs(direction.x),abs(direction.y))+.061;
    vec2 edge=texel*clamp(direction/divisor,vec2(-3.82),vec2(3.82));
    vec3 pair=.5*(texture2D(image,uv-edge*.208).rgb+texture2D(image,uv+edge*.208).rgb);
    vec3 span=.5*pair+.25*(texture2D(image,uv-edge*.548).rgb+texture2D(image,uv+edge*.548).rgb);
    float l=roomBrightness(span);
    return mix(centre,l<lo || l>hi?pair:span,.87);
  }
  void main(){
    float depth=distanceToCamera(texcoord);
    float occlusion=0.;
    if(depth<14.){
      float total=.02;
      for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
        vec2 coord=texcoord+vec2(float(i),float(j))*texel*2.413;
        float falloff=abs(distanceToCamera(coord)-depth)/(.029+.024*depth);
        float weight=1./(1.+falloff*falloff);
        occlusion+=texture2D(contact,coord).r*weight;
        total+=weight;
      }
      occlusion/=total;
    }
    vec3 rgb=antialias(texcoord);
    rgb*=mix(vec3(1.),vec3(.114,.068,.047),occlusion*strength);
    gl_FragColor=vec4(rgb,1.);
    #include <tonemapping_fragment>
    #include <colorspace_fragment>
  }
`;

export function roomLight(renderer, trash) {
  if (
    !renderer.extensions.has('EXT_color_buffer_float') &&
    !renderer.extensions.has('EXT_color_buffer_half_float')
  )
    return;
  const depths = new T.DepthTexture(1, 1);
  const target = new T.WebGLRenderTarget(1, 1, { type: T.HalfFloatType, depthTexture: depths });
  const contact = new T.WebGLRenderTarget(1, 1, { depthBuffer: false, format: T.RedFormat });
  const uniforms = {
    strength: { value: 1 },
    depths: { value: depths },
    image: { value: target.texture },
    contact: { value: contact.texture },
    texel: { value: new T.Vector2() },
    slope: { value: new T.Vector2() },
    shift: { value: new T.Vector2() },
    clipPair: { value: new T.Vector2() },
  };
  const camera = new T.OrthographicCamera(-1, 1, 1, -1, 0, 1);
  const plane = new T.PlaneGeometry(2, 2);
  for (const item of [target, contact, plane]) trash.add(item);
  function screen(fragmentShader) {
    const material = new T.ShaderMaterial({
      uniforms,
      vertexShader,
      fragmentShader,
      depthWrite: false,
      depthTest: false,
    });
    trash.add(material);
    const mesh = new T.Mesh(plane, material);
    mesh.frustumCulled = false;
    return mesh;
  }
  const sample = screen(sampleOcclusion),
    finish = screen(combine);
  return (scene, lens, strength = 1) => {
    uniforms.strength.value = strength;
    const { width, height } = renderer.domElement;
    const matrix = lens.projectionMatrix.elements;
    target.setSize(width, height);
    contact.setSize(Math.ceil(width / 2), Math.ceil(height / 2));
    uniforms.texel.value.set(1 / width, 1 / height);
    uniforms.slope.value.set(1 / matrix[0], 1 / matrix[5]);
    uniforms.shift.value.set(matrix[8], matrix[9]);
    uniforms.clipPair.value.set(lens.near, 1 - lens.near / lens.far);
    try {
      renderer.setRenderTarget(target);
      renderer.render(scene, lens);
      renderer.setRenderTarget(contact);
      renderer.render(sample, camera);
    } finally {
      renderer.setRenderTarget(null);
    }
    renderer.render(finish, camera);
  };
}
