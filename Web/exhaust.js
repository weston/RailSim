import * as T from 'three';

// Generate a periodic source of turbulence once. Every steam engine samples
// the same tile at different scales, positions and rotations as the gas cools.
let grain;
function field() {
  if (grain) return grain;
  const side = 128;
  const noise = new Uint8Array(side * side * 4);
  let seed = 1166;
  for (let i = 0; i < noise.length; i++) {
    seed = (Math.imul(1664525, seed) + 1013904223) | 0;
    noise[i] = seed >>> 24;
  }
  grain = new T.DataTexture(noise, side, side, T.RGBAFormat);
  grain.wrapS = grain.wrapT = T.RepeatWrapping;
  grain.magFilter = T.LinearFilter;
  grain.minFilter = T.LinearMipMapLinearFilter;
  grain.generateMipmaps = true;
  grain.needsUpdate = true;
  return grain;
}

const vertexShader = `
  attribute vec3 release;
  uniform float clock,phase,velocity,winter,turn;
  uniform vec3 illumination;
  varying vec2 face,spin;
  varying vec3 scattered;
  varying float density,age,drain;
  void main(){
    vec2 corner=position.xy;
    face=corner;
    float seed=release.z;
    drain=abs(release.y);
    float speed=abs(velocity);
    float load=smoothstep(.1,6.7,speed);
    float blow=mix(1.78,3.65,load);
    float t=fract(release.x+clock*mix(.289,1.29,drain));
    float life=t*(.29+.71*t);
    age=life;
    float seconds=life*mix(3.46,.775,drain);
    float tau=6.2831853;
    // The two double-acting cylinders produce four beats for each
    // revolution. Project back to the crank angle at time of release.
    float beat=tau*(phase-seconds*speed*turn);
    float pulse=pow(.5+.5*cos(beat),3.);
    float rhythm=mix(.45,pulse,load);
    float surge=sin(seed*51.7+seconds*.91);
    float churn=cos(seed*11.95+seconds*.734);
    float yaw=seed*6.283+(seed-.5)*seconds*1.8;
    spin=mat2(cos(yaw),-sin(yaw),sin(yaw),cos(yaw))*corner+vec2(seed*256.+seconds*.31,seed*421.+seconds*.74);
    // Accelerate through the nozzle before the slipstream bends the jet.
    float slip=seconds-.102*(1.-exp(-seconds/.102));
    float trail=velocity*slip+seconds*.92;
    float swell=1.-exp(-1.3*seconds);
    float loft=.65*seconds+blow*swell+seconds*.63*surge;
    vec3 start=vec3(-2.28,0.,4.235);
    float eddy=surge*.32+churn*.46+sin(seconds*3.16+clock*.96)*.36;
    vec3 p=start+vec3(-trail+seconds*.31*churn,seconds*(.81+eddy),loft+.14*rhythm*swell);
    float span=(.258+.52*swell+.98*seconds)*(1.+.29*rhythm+.19*surge);
    float weight=(.22+.53*load+.13*rhythm)*(.58+.38*winter);
    float soot=(.057+.31*(1.-load)+.066*surge+.041*rhythm);
    float vapour=smoothstep(.0,1.6,seconds);
    vec3 coal=mix(vec3(.68,.74,.86)*max(.052,soot),vec3(.21,.225,.253),vapour*.41);
    float cloud=smoothstep(.49,.96,churn*.54+.47)*(.91+.09*winter);
    vec3 pigment=mix(coal,vec3(.61,.75,.92),cloud*(.21+.16*vapour));
    if(drain>.5){
      float blast=pow(.5+.5*cos(beat*.5+release.y*1.571),2.);
      float jet=(1.-exp(-seconds*10.5))*(.37+.28*blast);
      p=vec3(-1.64-trail+surge*life*.21,release.y*(1.338+jet+life*.31*surge),
             .23+life*(.46+.29*churn)+jet*.22);
      span=(.107+life*.98+.15*jet)*(1.+.29*surge);
      pigment=vec3(1.06,1.16,1.38);
      weight=(.22+.38*blast)*(.43+.57*winter)*(.49+.46*load);
    }
    vec4 view=modelViewMatrix*vec4(p,1.);
    float clip=smoothstep(.46,2.33,-view.z-span*.67);
    // Steam condenses and disperses toward the tail. Avoid obscuring
    // the camera when it passes through a cloud in free flight.
    density=weight*clip*(1.-smoothstep(.35,1.,life))*mix(1.,.71,drain);
    scattered=pigment*illumination;
    view.xy+=corner*span;
    gl_Position=projectionMatrix*view;
  }
`;
const fragmentShader = `
  uniform sampler2D source;
  varying vec2 face,spin;
  varying vec3 scattered;
  varying float density,age,drain;
  vec4 turbulence(vec2 x){return texture2D(source,x/128.);}
  void main(){
    if(density<.002)discard;
    vec2 u=spin*(2.8+age*2.6);
    vec4 d=turbulence(u);
    vec4 small=turbulence(u*2.03+vec2(d.xy)*1.41);
    vec2 convection=(d.xy-.5)*.37+(small.xy-.5)*.22;
    vec2 rim=face+convection;
    float r=dot(rim,rim);
    if(r>.972)discard;
    vec4 whorl=turbulence((u+convection)*4.345);
    vec4 filaments=turbulence((u+convection)*9.43);
    vec4 wisps=turbulence((u+convection)*24.37);
    vec4 detail=d*.337+small*.276+whorl*.192+filaments*.119+wisps*.076;
    float clouds=1.-r+1.43*(detail.w-.5);
    float mass=smoothstep(.11,.91,clouds);
    float light=.73+.5*face.y+.47*(detail.y-.5)+.34*(1.-mass);
    float trans=density*mass*(.52+.87*detail.x)*(1.-smoothstep(.61,.96,r));
    float fade=1.-smoothstep(.61,.993,max(abs(face.x),abs(face.y)));
    vec3 color=scattered*(light+.199+drain*.22);
    gl_FragColor=vec4(color,trans*fade);
    #include <tonemapping_fragment>
    #include <colorspace_fragment>
  }
`;

export function exhaust(body, radius, sun, local) {
  const geometry = new T.InstancedBufferGeometry();
  geometry.setAttribute(
    'position',
    new T.Float32BufferAttribute([-1, -1, 0, 1, -1, 0, 1, 1, 0, -1, 1, 0], 3),
  );
  geometry.setIndex([0, 1, 2, 0, 2, 3]);
  const jets = [];
  for (const side of [0, -1, 1]) {
    const n = side ? 24 : 88;
    for (let i = 0; i < n; i++) jets.push(1 - i / n, side, ((i + 1) * 0.618033989 + 0.3 * side) % 1);
  }
  geometry.instanceCount = jets.length / 3;
  geometry.setAttribute('release', new T.InstancedBufferAttribute(new Float32Array(jets), 3));
  const turn = 2 / (Math.PI * radius);
  const uniforms = {
    source: { value: field() },
    clock: { value: 0 },
    phase: { value: 0 },
    velocity: { value: 0 },
    turn: { value: turn },
    illumination: { value: new T.Color() },
    winter: { value: 0 },
  };
  const material = new T.ShaderMaterial({
    name: 'Steam exhaust',
    vertexShader,
    fragmentShader,
    uniforms,
    depthWrite: false,
    transparent: true,
  });
  const plume = new T.Mesh(geometry, material);
  plume.frustumCulled = false;
  plume.renderOrder = 3;
  body.add(plume);
  local.push(material);
  return (elapsed, frames, shift) => {
    plume.visible = !shift?.filming;
    uniforms.clock.value = elapsed % 1000;
    uniforms.phase.value = (frames[1] * turn) % 1;
    uniforms.velocity.value = frames[2];
    uniforms.winter.value = shift?.wetland ? 1 : 0;
    uniforms.illumination.value
      .copy(sun.color)
      .multiplyScalar(0.39 * sun.intensity)
      .addScalar(shift?.sky === 2 ? 0.077 : 0.41);
  };
}
