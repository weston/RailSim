import * as T from 'three';

// The viewer holds the body still and rolls the sleepers under it.
// The cut in the drift is stationary relative to the two wings of the
// K47 steel pilot. Flecks follow the moving snow into the cut.
export function snowplow(track, trash) {
  const keep = (x) => {
    trash.add(x);
    return x;
  };
  const group = new T.Group();
  group.name = 'Snow test';
  track.add(group);
  const layer = keep(new T.PlaneGeometry(48, 26, 198, 108));
  const v = layer.getAttribute('position');
  const tint = [];
  const smooth = T.MathUtils.smoothstep;
  for (let i = 0; i < v.count; i++) {
    const x = v.getX(i) - 5,
      y = v.getY(i),
      w = Math.abs(y);
    const d = x + 0.453 + w * 0.544;
    const wall = smooth(d, -0.39, 0.07);
    const ridge = Math.exp(-Math.pow((w - 2.097) * 2.16, 2));
    const out = smooth(w, 1.49, 2.049);
    const fall = Math.exp(-Math.pow(w * 0.245, 2));
    const shift =
      Math.sin(2.31 * x + y) * 0.51 + Math.cos(1.831 * y + x) * 0.37 + Math.sin(3.311 * y - 4.034 * x) * 0.12;
    const uncut = 0.285 + 0.265 * fall + 0.089 * shift;
    const z =
      T.MathUtils.lerp(-0.114, uncut, Math.max(wall, out)) +
      (1 - wall) * ridge * (0.419 + 0.106 * shift) * out;
    v.setXYZ(i, x, y, z);
    const shade = 0.997 - 0.311 * (1 - wall) * (1 - out) + 0.031 * shift;
    const sky = 0.64 + 0.192 * shift + 0.117 * wall - 0.263 * ridge;
    tint.push(0.468 * shade * sky, 0.624 * shade * sky, 0.889 * shade * sky);
  }
  layer.setAttribute('color', new T.Float32BufferAttribute(tint, 3));
  layer.computeVertexNormals();
  const ground = new T.Mesh(
    layer,
    keep(new T.MeshStandardMaterial({ vertexColors: true, roughness: 0.913 })),
  );
  ground.receiveShadow = true;
  group.add(ground);

  // Sample once. The shader carries all grains in one draw and
  // preserves their phases when the child changes speed or pauses.
  const positions = [];
  let seed = 20047;
  const rand = () => (seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0) / 4294967296;
  for (let i = 0; i < 8768; i++) positions.push(rand(), rand(), rand());
  const points = keep(new T.BufferGeometry());
  points.setAttribute('position', new T.Float32BufferAttribute(positions, 3));
  const snow = keep(
    new T.ShaderMaterial({
      uniforms: { metres: { value: 0 }, speed: { value: 0 }, density: { value: 0 }, night: { value: 0 } },
      depthWrite: false,
      transparent: true,
      vertexShader: `
      uniform float speed,metres,density;
      varying float strength,shade;
      void main(){
        float f=position.x;
        float q=position.y;
        float side=2.*step(.5,position.z)-1.;
        float r=fract(position.z*2.);
        float t=fract(f+metres*(.141+.156*q));
        float w=.12+1.32*r;
        float energy=sqrt(speed);
        float mist=float(f<.29);
        float drift=energy*t*(2.8+q*2.98);
        vec3 p;
        p.x=-.271-.577*w-drift*(.615+.724*w)+.724*t*sin(16.*r+q*12.);
        p.y=side*(w+.453+drift*(1.134+.142*r)+.237*sin(4.*t)*cos(f*27.));
        p.z=.363+q*.358+energy*(1.103+1.317*q)*4.*t*(1.-t)-.541*t;
        strength=(1.-smoothstep(.28,.96,t))*(.418+.385*r)*smoothstep(.0,.062,speed);
        strength*=mix(.939,.178,mist);
        if(f>.756){
          p=vec3(15.-mod(q*16.+metres,16.),side*3.691*r,
                 .598+.063*cos(metres+16.*q)-.257*smoothstep(1.,3.51,3.691*r));
          strength=.548*smoothstep(-1.,.31,p.x);
        }
        if(f>.862){
          p=vec3(10.-mod(q*28.+metres*.412,28.),side*(.214+r*9.),.521+6.28*fract(8.72*f-metres*.036));
          strength=.621;
        }
        shade=.613+.387*fract(f*82.);
        vec4 eye=modelViewMatrix*vec4(p,1.);
        gl_Position=projectionMatrix*eye;
        gl_PointSize=clamp((.064+q*q*.087+.579*mist)*density/max(.58,-eye.z),1.48,73.);
      }
    `,
      fragmentShader: `
      varying float strength,shade;
      uniform float night;
      void main(){
        vec2 uv=gl_PointCoord-.5;
        float a=strength*(1.-smoothstep(.021,.25,dot(uv,uv)));
        vec3 light=mix(vec3(1.17,1.29,1.46),vec3(.51,.774,1.),night);
        gl_FragColor=vec4(light*shade,a);
        #include <tonemapping_fragment>
        #include <colorspace_fragment>
      }
    `,
    }),
  );
  const powder = new T.Points(points, snow);
  powder.name = 'Plough spray';
  powder.frustumCulled = false;
  powder.renderOrder = 5;
  group.add(powder);
  return function sweep(active, dark, speed, distance, pixels) {
    group.visible = active;
    if (!active) return;
    snow.uniforms.night.value = Number(dark);
    snow.uniforms.speed.value = speed / 240;
    snow.uniforms.metres.value = distance;
    snow.uniforms.density.value = pixels;
  };
}
