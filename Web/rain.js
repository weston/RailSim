import * as T from 'three';
import { raining } from './weather.js';

// One set of indices for the entire sweep, with absolute target positions
// generated directly on the C++ windshield loft. Only two poses contribute
// to a frame, including on devices using light graphics.
export function installWiper(body, { wiper: poses, sweep, width }, materials) {
  const blades = poses[0].map((part, i) => {
    const g = new T.BufferGeometry();
    for (const [name, offset] of [
      ['position', 0],
      ['normal', 3],
    ]) {
      const attr = poses.map((parts) => {
        const data = parts[i].vertices;
        const out = new Float32Array((data.length / 8) * 3);
        for (let j = offset, k = 0; j < data.length; j += 8) {
          out[k++] = data[j];
          out[k++] = data[j + 1];
          out[k++] = data[j + 2];
        }
        return new T.BufferAttribute(out, 3);
      });
      g.setAttribute(name, attr[0]);
      g.morphAttributes[name] = attr;
    }
    g.setIndex(new T.BufferAttribute(part.indices, 1));
    const mesh = new T.Mesh(g, materials[part.id]);
    mesh.scale.y = width;
    body.add(mesh);
    return mesh;
  });
  function move(position) {
    const x = (position + 1) * 0.5 * (poses.length - 1);
    const left = Math.min(poses.length - 2, Math.floor(x));
    for (const blade of blades) {
      const w = blade.morphTargetInfluences;
      w.fill(0);
      w[left] = 1 - (x - left);
      w[left + 1] = x - left;
    }
  }
  return { move, ...sweep };
}

const vertexShader = `
  varying vec3 vPane;
  varying vec3 vAxis;
  void main(){
    vPane=position;
    vAxis=normal;
    gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);
  }
`;
const fragmentShader = `
  varying vec3 vPane;
  varying vec3 vAxis;
  uniform sampler2D uOutside;
  uniform float uCopy,uClock,uSweep,uSpeed,uWiper,uNight,uOffset,uTip,uRake;
  uniform vec4 uPath;
  uniform vec2 uResolution;
  float hash(vec2 p){
    vec3 p3=fract(vec3(p.xyx)*vec3(.1031,.1324,.0872));
    p3+=dot(p3,p3.yzx+33.33);
    return fract((p3.x+p3.y)*p3.z);
  }
  // Each pane uses metre coordinates. A bead accelerates down the glass
  // between rest periods, leaving a narrow wet runnel.
  vec3 drops(vec2 p,float seed,float movement){
    vec2 cell=floor(p);
    float key=hash(cell+seed);
    vec2 d=fract(p)-.5;
    float phase=fract(key*55.+uClock*(.24+.14*key));
    float down=smoothstep(.3,.89,phase);
    d.x-=.61*(key-.5)+.07*movement*sin(4.*d.y+32.*key);
    d.y+=(down-.5)*.59*movement;
    float size=.07+.052*hash(cell*2.191+seed);
    vec2 ellipse=d/vec2(size,size*(1.14+movement*.17));
    float dist2=dot(ellipse,ellipse);
    float visible=smoothstep(.16,.26,key)*(1.-smoothstep(.88,1.,phase))*smoothstep(.0,.14,phase);
    float bead=(1.-smoothstep(.6,1.03,dist2))*visible;
    float trail=.24*visible*movement*down*(1.-smoothstep(.01,.026,abs(d.x)))*smoothstep(.01,.075,d.y)*(1.-smoothstep(.08,.47,d.y));
    return vec3(ellipse*bead,bead+trail);
  }
  void main(){
    bool side=abs(vAxis.y)>.84||abs(vPane.y)>1.34;
    vec2 p=side?vPane.xz:vec2(vPane.y,vPane.z-.21*vPane.x);
    float air=min(uSpeed*.0042,1.);
    vec2 wind=side?vec2(air*uClock*1.84,0.):vec2(.0,-air*uClock*.13);
    vec3 a=drops(p*vec2(20.,8.1)+wind,12.,1.);
    vec3 b=drops(p*vec2(64.,43.)+wind*.24,24.,0.);
    vec3 c=drops(p*vec2(36.,21.)+wind*.64,7.,.3);
    vec3 result=a+b*.55+c*.64;
    if(!side && uWiper>.0){
      float t=uTip>0.?vPane.z:-vPane.x/uWiper;
      float k=smoothstep(uPath.x,uPath.y,t);
      float y=vPane.y/(uPath.z*mix(.858,1.146,k));
      float proj=mix(y,(.51-abs(y))/.434,uPath.w);
      if(uTip>0.){
        float slope=(clamp((t-uPath.x)/(uPath.y-uPath.x),0.,1.)-.5)*uTip;
        proj=mix(vPane.y,uOffset-abs(vPane.y),uPath.w)/(uPath.z+slope);
      }
      float extent=1.-smoothstep(.91,1.06,abs(proj));
      float sweep=smoothstep(uPath.x-.011,uPath.x+.009,t)*(1.-smoothstep(uPath.y-.022,uPath.y+.006,t))*extent;
      if(uRake>0.){
        // The two hinged arms on the 0 and 200 Series trace fans. Undo
        // the V of the two front panes before measuring the blade angle.
        float rise=(t-abs(vPane.y)*uRake-uPath.x)/(uPath.y-uPath.x);
        vec2 delta=vec2((abs(vPane.y)-uOffset)/uPath.z,rise);
        float radius=length(delta);
        proj=-atan(delta.x,max(.0001,delta.y))/1.415;
        sweep=smoothstep(.083,.16,radius)*(1.-smoothstep(.96,1.04,radius))*
               (1.-smoothstep(.96,1.05,abs(proj)));
      }
      float stop=acos(clamp(-proj,-1.,1.))/6.283185;
      float since=min(fract(uSweep-stop),fract(uSweep+stop));
      float fresh=mix(.035,.56,smoothstep(.04,.85,since));
      result*=mix(1.,fresh,sweep);
    }
    if(result.z<.018)discard;
    float shine=smoothstep(.07,.74,-result.y+result.x*.37);
    vec3 light=mix(vec3(.017,.092,.16),vec3(.914,.963,1.),shine);
    if(uCopy>.5){
      vec2 q=clamp((gl_FragCoord.xy+result.xy*8.)/uResolution,vec2(.001),vec2(.999));
      vec3 bg=texture2D(uOutside,q).rgb;
      light=mix(bg,light,.19+shine*.43);
    }
    gl_FragColor=vec4(light,min(.88,result.z*.72)*mix(1.,.68,uNight));
  }
`;

export function rainGlass(renderer) {
  const uniforms = {
    uOutside: { value: null },
    uCopy: { value: 0 },
    uClock: { value: 0 },
    uSpeed: { value: 0 },
    uWiper: { value: 0 },
    uPath: { value: new T.Vector4() },
    uOffset: { value: 0 },
    uTip: { value: 0 },
    uRake: { value: 0 },
    uSweep: { value: 0 },
    uNight: { value: 0 },
    uResolution: { value: new T.Vector2() },
  };
  const inside = new T.ShaderMaterial({
    name: 'Raindrops',
    uniforms,
    vertexShader,
    fragmentShader,
    side: T.DoubleSide,
    transparent: true,
    forceSinglePass: true,
    toneMapped: false,
    depthWrite: false,
  });
  let drops = false,
    phase = 0,
    sweep = -1,
    needsCapture = false,
    buffer;
  inside.onBeforeRender = () => {
    if (!needsCapture) return;
    needsCapture = false;
    const size = renderer.getDrawingBufferSize(uniforms.uResolution.value);
    if (!buffer || buffer.image.width !== size.x || buffer.image.height !== size.y) {
      buffer?.dispose();
      buffer = new T.FramebufferTexture(size.x, size.y);
      // Our WebGL context has alpha:false. Its default framebuffer can
      // only copy RGB channels directly into a compatible color attachment.
      buffer.format = T.RGBFormat;
      buffer.internalFormat = 'RGB8';
      buffer.minFilter = buffer.magFilter = T.LinearFilter;
    }
    renderer.copyFramebufferToTexture(buffer);
    uniforms.uOutside.value = buffer;
  };
  return {
    begin(s, elapsed, dt, compact) {
      const tunnel = s.shift?.profile[Math.floor(s.position / 160)]?.[2] === 2;
      drops = raining(s.shift) && !tunnel;
      phase = drops ? (phase + dt * (0.41 + 0.00066 * s.speed)) % 1 : 0;
      sweep = -Math.cos(phase * Math.PI * 2);
      needsCapture = drops && !compact;
      uniforms.uClock.value = elapsed;
      uniforms.uCopy.value = needsCapture ? 1 : 0;
      uniforms.uSpeed.value = s.speed;
      uniforms.uNight.value = s.shift?.sky === 2 ? 1 : 0;
    },
    windows(car, interior, wiper, length) {
      wiper?.move(sweep);
      if (interior >= 0) {
        // Reverse the cleared arc with the 700 family's right-parked blade.
        uniforms.uSweep.value = phase + (wiper?.parkRight ? 0.5 : 0);
        uniforms.uWiper.value = interior === 0 && wiper ? length : 0;
        uniforms.uOffset.value = wiper?.offset || 0;
        uniforms.uTip.value = wiper?.upright ? wiper.tip : 0;
        uniforms.uRake.value = wiper?.rake || 0;
        if (wiper) uniforms.uPath.value.set(wiper.bottom, wiper.top, wiper.reach, Number(wiper.pair));
      }
      car.forEach((panes, i) => {
        for (const { mesh, exterior } of panes) {
          mesh.visible = i !== interior || drops;
          mesh.material = i === interior ? inside : exterior;
        }
      });
    },
  };
}
