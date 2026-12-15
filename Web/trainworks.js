import * as T from 'three';
import { factoryMaterials } from './shop-finish.js';
import { pieces, installation, welding, buildTime } from './works-motion.js';

function group(parent, x = 0, y = 0, z = 0) {
  const g = new T.Group();
  g.position.set(x, y, z);
  parent.add(g);
  return g;
}
function sparkShower(parent) {
  // Camera-facing ribbons with a hot core. Evaluate the ballistics at
  // both ends of the exposure to keep a stable trail at any frame rate.
  const rays = 156;
  const geo = new T.InstancedBufferGeometry();
  geo.setAttribute('position', new T.Float32BufferAttribute([-1, 0, 0, 1, 0, 0, 1, 1, 0, -1, 1, 0], 3));
  geo.setIndex([0, 1, 2, 0, 2, 3]);
  geo.setAttribute(
    'aSeed',
    new T.InstancedBufferAttribute(
      Float32Array.from({ length: rays }, (_, i) => i),
      1,
    ),
  );
  geo.instanceCount = rays;
  const uniforms = { uTime: { value: 0 }, uArc: { value: 0 } };
  const mat = new T.ShaderMaterial({
    uniforms,
    side: T.DoubleSide,
    forceSinglePass: true,
    transparent: true,
    depthWrite: false,
    blending: T.AdditiveBlending,
    toneMapped: false,
    vertexShader: `
      uniform float uTime;
      attribute float aSeed;
      varying vec3 vStreak;
      vec3 projectSpark(vec3 v,float a){
        return (modelViewMatrix*vec4(v*a-vec3(0.,0.,4.905*a*a),1.)).xyz;
      }
      void main(){
        float i=aSeed, t=uTime*1.729+i*.819+cos(i*.37);
        float cycle=floor(t),age=.577*fract(t);
        float power=1.17+.78*cos(i*6.14+cycle);
        vec3 v=vec3(power*2.81*sin(i*9.15+cycle),-power*(1.23+sin(i*3.91+cycle*.13)),
            -.19+2.53*cos(1.6*i-1.32*cycle));
        vec3 end=projectSpark(v,age);
        vec3 start=projectSpark(v,max(0.,age-.029));
        vec2 tangent=end.xy-start.xy;
        vec2 perp=normalize(vec2(-tangent.y,tangent.x)+vec2(.00001));
        vec3 p=mix(start,end,position.y);
        p.xy+=perp*position.x*(.0034+.005*position.y)*clamp(-p.z*.27,.36,1.75);
        vStreak=vec3(position.xy,clamp(1.2-age*1.63,0.,1.));
        gl_Position=projectionMatrix*vec4(p,1.);
      }
    `,
    fragmentShader: `
      varying vec3 vStreak;
      uniform float uArc;
      void main(){
        float intensity=pow(1.-abs(vStreak.x),2.)*vStreak.z*(.25+.75*vStreak.y);
        vec3 color=mix(vec3(1.,.21,.012),vec3(1.,.89,.39),vStreak.y*vStreak.z);
        gl_FragColor=vec4(color*1.88,intensity*uArc);
      }
    `,
  });
  const mesh = new T.Mesh(geo, mat);
  mesh.frustumCulled = false;
  mesh.renderOrder = 3;
  const blank = document.createElement('canvas');
  blank.width = blank.height = 128;
  const pen = blank.getContext('2d');
  const gradient = pen.createRadialGradient(64, 64, 0, 64, 64, 64);
  for (const [r, c] of [
    [0, '#ffffff'],
    [0.11, '#f7fcff'],
    [0.23, '#7ed9ffbf'],
    [0.52, '#489aff42'],
    [1, '#2f85ff00'],
  ])
    gradient.addColorStop(r, c);
  pen.fillStyle = gradient;
  pen.fillRect(0, 0, 128, 128);
  const glow = new T.Sprite(
    new T.SpriteMaterial({
      map: new T.CanvasTexture(blank),
      depthWrite: false,
      toneMapped: false,
      blending: T.AdditiveBlending,
    }),
  );
  glow.renderOrder = 4;
  const fire = group(parent);
  fire.add(mesh, glow);
  return function burn(position, t, arc) {
    fire.visible = arc > 0;
    if (!fire.visible) return;
    fire.position.copy(position);
    uniforms.uArc.value = arc;
    uniforms.uTime.value = t;
    glow.scale.setScalar(0.55 + arc * 1.12);
  };
}

function workcell(hall, object, i) {
  const cell = group(hall);
  let width = 1.65;
  const clamps = [0.39, 0.8].map((p) => {
    const x = group(cell);
    const bridge = object('Bridge', x);
    const jaws = [-1, 1].map((side) => {
      const clamp = object('Cradle', x),
        fork = object('Fork', x);
      fork.rotation.z = clamp.rotation.z = side < 0 ? Math.PI : 0;
      const ropes = object('Ropes', x);
      return { clamp, ropes, fork, side };
    });
    const extension = object('Ropes', x);
    extension.rotation.y = Math.PI / 2;
    return { p, x, bridge, jaws, extension };
  });
  const pad = group(cell, 0, -5.31, -0.002);
  object('Pedestal', pad);
  const swivel = group(pad, 0, 0, 0.99);
  object('Turret', swivel);
  const a = group(swivel, 0, 0, 0.65);
  object('Boom', a);
  const b = group(a, 2.51);
  object('Forearm', b);
  const c = group(b, 2.23);
  object('Welder', c);
  const tip = group(c, 0.9);
  const burn = sparkShower(hall);
  const point = new T.Vector3();
  return {
    point,
    place(front, coach) {
      cell.visible = !!coach;
      if (!coach) {
        burn(point, 0, 0);
        return;
      }
      const { length } = coach;
      width = 1.65 * coach.width;
      cell.position.x = front;
      pad.position.x = -0.685 * length;
      for (const { x, p } of clamps) x.position.x = -length * p;
    },
    step(t, frame) {
      if (!cell.visible) return;
      const { release, raise, lift, arc } = frame;
      for (const { x, bridge, jaws, extension } of clamps) {
        const h = lift + raise * 2.74;
        // The yoke opens laterally before the hook travels upward.
        for (const { clamp, ropes, side, fork } of jaws) {
          clamp.position.set(0, side * release * 1.38, h);
          fork.position.set(0, side * release * 1.38, h + raise * 2.58);
          ropes.position.set(0, side * (2.21 + release * 1.38), h + 6.91);
          ropes.scale.z = 10.16 - (h + 6.91);
        }
        extension.rotation.set(-Math.PI / 2, 0, 0);
        extension.position.set(0, -release * 1.38, h + 6.64);
        extension.scale.z = Math.max(0.001, 2.76 * release);
        bridge.position.z = 0;
      }
      const angles = welding(t, 0.019 * i, width);
      swivel.rotation.z = angles.theta;
      a.rotation.y = -angles.base;
      b.rotation.y = -angles.elbow;
      c.rotation.y = -angles.wrist;
      tip.getWorldPosition(point);
      hall.worldToLocal(point);
      burn(point, t, arc);
    },
  };
}

function underframeShadow(depot, base) {
  // One soft shadow per axle plus the deeper contact at each tyre.
  // Keep these on the ground as the coach descends onto its running gear.
  const shadow = new T.InstancedMesh(
    new T.PlaneGeometry(),
    base.find((m) => m.name === 'GroveShade'),
    96,
  );
  shadow.renderOrder = 1;
  shadow.frustumCulled = false;
  depot.add(shadow);
  const transform = new T.Matrix4();
  function place(coaches, machines) {
    let index = 0;
    const add = (x, y, w, d) =>
      shadow.setMatrixAt(index++, transform.makeScale(w, d, 1).setPosition(x, y, -0.022));
    // Use the same survey for the lifting jigs and shadow footprints.
    // An end car can be more than two metres longer than its trailers.
    let front = 0;
    for (const [i, machine] of machines.entries()) {
      const car = coaches[i];
      if (car?.offset != null) front = -car.offset;
      machine.place(front, car);
      if (!car) continue;
      const { length, wheels } = car;
      add(front - length * 0.5, 0, length * 1.41, 4.37);
      for (const axle of wheels) {
        add(front + axle, 0, 3.87, 4.17);
        for (const sign of [-1, 1]) add(front + axle, 0.729 * sign, 2.47, 1.68);
      }
      front -= length + 0.55;
    }
    shadow.count = index;
    shadow.instanceMatrix.needsUpdate = true;
  }
  return { place, shadow };
}
export function trainworks(core, root, model, base, scene, sun) {
  const finish = factoryMaterials(base, scene);
  const depot = new T.Group();
  const contact = underframeShadow(depot, base);
  const arcLight = new T.PointLight(0xa6deff, 0, 13, 1.69);
  const lit = new T.PointLight(0xffeedc, 0, 26, 1.4);
  const prototypes = new Map();
  function object(name, parent = depot) {
    if (!prototypes.has(name)) {
      const template = model(core.world('fixture', pieces.indexOf(name), 0), finish.materials);
      template.traverse(finish.coat);
      prototypes.set(name, template);
    }
    const instance = prototypes.get(name).clone();
    parent.add(instance);
    return instance;
  }
  object('Factory');
  const doors = [-1, 1].map((side) => {
    const mesh = object('Gate');
    mesh.rotation.z = side > 0 ? 0 : Math.PI;
    mesh.position.x = 37.96;
    return { mesh, side };
  });
  for (const x of [-119, 24]) {
    object('Bridge').position.x = x;
  }
  for (const x of [-95, -58, -19, 16]) {
    object('Cart').position.set(x, -6.13, 0);
  }
  const machines = [0, 1, 2, 3].map((i) => workcell(depot, object, i));
  const hemisphere = scene.children.find((o) => o.isHemisphereLight);
  let run = null;
  const material = finish.materials.find((m) => m.name === 'Beacon');
  const linear = (v) => Math.max(0, Math.min(1, v));
  function start(shift, train) {
    if (run === shift) return;
    run = shift;
    depot.add(arcLight, lit);
    depot.traverse((n) => {
      if (n.isLight) n.layers.enable(3);
    });
    root.add(depot);
    contact.place(train.coaches, machines);
    for (const coach of train.coaches) coach.body.traverse((n) => n.layers.enable(3));
    lit.position.set(-1.5, 3.26, 7.34);
  }
  function stop() {
    root.remove(depot);
    run = null;
    material.emissiveIntensity = 3.8;
  }
  function animate(s, time) {
    const d = s.position;
    const active = d < 880;
    depot.visible = active;
    if (!active) return;
    depot.position.x = -Math.floor(d / 160) * 160;
    contact.shadow.position.x = d;
    contact.shadow.visible = d < 38;
    const t = run.filming ? run.seconds : buildTime;
    const frame = run.install;
    for (const { mesh, side } of doors) mesh.position.y = side * frame.gate * 3.25;
    for (const machine of machines) machine.step(t, frame);
    material.emissiveIntensity = frame.gate < 1 && Math.cos(t * 8.38) > 0.13 ? 8 : 0.35;
    arcLight.position.copy(machines[0].point);
    arcLight.position.y -= 0.34;
    arcLight.intensity = frame.arc * 41;
    lit.intensity = 64;
    const weight = linear((d - 30) / 15);
    // Diffuse workshop lighting gives way to the full sun after the exit.
    if (run.sky === 0 && d < 160) {
      hemisphere.intensity = 0.95 - 0.25 * weight;
      scene.environmentIntensity = 0.49 + 0.24 * weight;
      sun.intensity = 3.91 - 1.37 * weight;
    }
  }
  function mirror(renderer, camera, compact, s, time) {
    if (run) finish.reflect(renderer, camera, compact, s, time);
  }
  return { start, stop, animate, mirror };
}
