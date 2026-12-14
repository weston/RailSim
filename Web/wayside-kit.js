import { plotIndex } from './route-profile.js';
import * as T from 'three';
import {
  islandMesh,
  cropMesh,
  cargoMesh,
  vineMesh,
  bunchMesh,
  riceMesh,
  graniteMesh,
  balloonMesh,
  duneMesh,
} from './wayside-land.js';
import { vapour } from './wayside-mist.js';
import { craneWing } from './wayside-cranes.js';
import { inspectionCab } from './wayside-tsuruga.js';

// The route root uses metres, X along the railway, Y to the left and Z up.
// Road frames come from the same C++ spline that places wheels and sleepers.
// A lot has one rigid, upright frame, even on superelevated terrain.
const point = new T.Vector3(),
  forward = new T.Vector3(),
  left = new T.Vector3(),
  up = new T.Vector3();
const matrix = new T.Matrix4(),
  tint = new T.Color();
const tau = Math.PI * 2;
// A lamp uses the same shared geometry and draw as the rest of the lot.
// Levels 1–3 come on with the evening light. Level 4 is an active signal.
export const lit = (rgb, level = 2) => ({ rgb, level });
export function randomStream(seed) {
  let state = seed | 0;
  return () => ((state = (Math.imul(1664525, state) + 1013904223) | 0) >>> 0) / 4294967296;
}

class Lot {
  constructor(plot, x, y, z, angle) {
    this.plot = plot;
    this.x = x;
    this.y = y;
    this.z = z;
    this.c = Math.cos(angle);
    this.s = Math.sin(angle);
    this.angle = angle;
  }
  offset(x, y, z, angle = 0) {
    return new Lot(
      this.plot,
      this.x + x * this.c - y * this.s,
      this.y + x * this.s + y * this.c,
      this.z + z,
      this.angle + angle,
    );
  }
  // Each instance stores a matrix and a linear tint. No objects per post,
  // window or tree in the scene graph.
  solid(type, x, y, z, length, width, height, color) {
    const a = this.c,
      b = this.s;
    matrix.set(
      a * length,
      -b * width,
      0,
      this.x + x * a - y * b,
      b * length,
      a * width,
      0,
      this.y + x * b + y * a,
      0,
      0,
      height,
      this.z + z,
      0,
      0,
      0,
      1,
    );
    this.plot.put(type, color);
  }
  box(...args) {
    this.solid('box', ...args);
  }
  windows(...args) {
    this.solid('glazing', ...args);
  }
  // Alternate solid spandrels and glazing. A second window skin a few
  // centimetres off a continuous wall shimmers several hundred metres away.
  floors(width, depth, count, step, wall, glass, gap) {
    const half = gap / 2;
    this.box(0, 0, half / 2, width, depth, half, wall);
    for (let j = 0; j < count; j++) {
      this.windows(0, 0, (j + 0.5) * step, width, depth, step - gap, glass);
      const h = j + 1 === count ? half : gap;
      this.box(0, 0, (j + 1) * step - half + h / 2, width, depth, h, wall);
    }
  }
  oval(...args) {
    this.solid('oval', ...args);
  }
  drum(x, y, z, r, h, color) {
    this.solid('drum', x, y, z, r, r, h, color);
  }
  // Turn the shared vertical cylinder onto a wheel axle. The first two
  // basis vectors define the rim, the third spans the rail gauge.
  axle(x, y, z, radius, width, color) {
    const a = this.c,
      b = this.s;
    forward.set(a * radius, b * radius, 0);
    left.set(0, 0, radius);
    up.set(b * width, -a * width, 0);
    point.set(this.x + x * a - y * b, this.y + x * b + y * a, this.z + z);
    matrix.makeBasis(forward, left, up).setPosition(point);
    this.plot.put('drum', color);
  }
  // Connect points on distinct track frames so a span follows a curve
  // and its grade. The mesh is still a single instanced box.
  join(other, width, color, depth = width) {
    const dx = other.x - this.x,
      dy = other.y - this.y;
    this.beam(
      0,
      0,
      0,
      dx * this.c + dy * this.s,
      dy * this.c - dx * this.s,
      other.z - this.z,
      width,
      color,
      depth,
    );
  }
  beam(x, y, z, x2, y2, z2, width, color, depth = width) {
    const a = this.c,
      b = this.s,
      dx = x2 - x,
      dy = y2 - y,
      dz = z2 - z;
    forward.set(dx * a - dy * b, dx * b + dy * a, dz);
    left.set(-forward.y, forward.x, 0);
    if (left.lengthSq() < 0.0000001) left.set(-b, a, 0);
    up.crossVectors(forward, left).normalize().multiplyScalar(depth);
    left.normalize().multiplyScalar(width);
    point.set(this.x + x * a - y * b, this.y + x * b + y * a, this.z + z).addScaledVector(forward, 0.5);
    matrix.makeBasis(forward, left, up).setPosition(point);
    this.plot.put('box', color);
  }
  tree(x, y, z, h, species = 1, season = 0) {
    const { plots, growth, foliage } = this.plot;
    plots.push(this.x + x * this.c - y * this.s, this.y + x * this.s + y * this.c, this.z + z);
    growth.push(
      h,
      h * [0.44, 0.89, 1.18, 0.56][species],
      16 * season + 4 * species + Math.floor(4 * foliage()),
      foliage(),
    );
  }
}

// A narrow ridge joins both gable ends below the roofing sheets.
// Use one prism for a whole attic, including the closed end walls.
function attic() {
  const geo = new T.BoxGeometry();
  const positions = geo.attributes.position;
  for (let i = 0; i < positions.count; i++) {
    if (positions.getZ(i) > 0) positions.setY(i, positions.getY(i) * 0.018);
  }
  geo.computeVertexNormals();
  return geo;
}

// One shared set of primitives and materials for the entire line. The
// existing stream disposer owns the per-cell instance and foliage buffers.
export function waysideKit(woods, glazing) {
  const mist = vapour();
  const shapes = {
    box: new T.BoxGeometry(),
    office: new T.BoxGeometry(),
    home: new T.BoxGeometry(),
    bay: new T.PlaneGeometry().rotateX(Math.PI / 2),
    attic: attic(),
    oval: new T.IcosahedronGeometry(1, 1),
    drum: new T.CylinderGeometry(1, 1, 1, 14).rotateX(Math.PI / 2),
    arch: new T.CylinderGeometry(1, 1, 1, 24, 1, false, -Math.PI / 2, Math.PI),
    rocky: islandMesh(),
    crop: cropMesh(),
    cargo: cargoMesh(),
    vine: vineMesh(),
    bunch: bunchMesh(),
    rice: riceMesh(),
    granite: graniteMesh(),
    balloon: balloonMesh(),
    dune: duneMesh(),
    wing: craneWing(),
    nose: inspectionCab(),
  };
  for (const geo of Object.values(shapes))
    if (!geo.attributes.color)
      geo.setAttribute(
        'color',
        new T.BufferAttribute(new Float32Array(geo.attributes.position.count * 3).fill(1), 3),
      );
  shapes.glazing = shapes.box;
  // The district shader already shades office and curtain-wall bays.
  // Give the shared boxes a fixed use and storey height. A whole
  // tower now needs just one instance with no overlapping window skin.
  const glazed = new Set();
  for (const [name, use, step] of [
    ['glazing', 1, 3.84],
    ['office', 2, 3.34],
    ['home', 3, 2.94],
    ['bay', 3, 2.91],
  ]) {
    const geometry = shapes[name];
    glazed.add(name);
    const lot = new T.Float32BufferAttribute(new Float32Array(geometry.attributes.position.count * 3), 3);
    for (let i = 0; i < lot.count; i++) lot.setXYZ(i, use, step, 1);
    geometry.setAttribute('lot', lot);
  }
  const material = new T.MeshStandardMaterial({
    name: 'Wayside',
    vertexColors: true,
    roughness: 0.76,
    metalness: 0.042,
    envMapIntensity: 0.86,
  });
  const afterDark = { value: 0 },
    frost = { value: 0 };
  material.onBeforeCompile = (shader) => {
    shader.uniforms.uLate = afterDark;
    shader.uniforms.uLotSnow = frost;
    shader.vertexShader =
      'varying vec3 vLotPoint; varying float vLotGlow; uniform float uLate;\n' +
      shader.vertexShader.replace(
        '#include <begin_vertex>',
        `
        #include <begin_vertex>
        vLotGlow=0.;
        #ifdef USE_INSTANCING_COLOR
          float mode=floor(.5*instanceColor.r);
          vColor.r-=2.*mode*color.r;
          vLotGlow=mode>3.5 ? 2.7 : uLate*mode*(.19+.14*mode);
        #endif
        #ifdef USE_INSTANCING
          vLotPoint=(instanceMatrix*vec4(position,1.)).xyz;
        #else
          vLotPoint=position;
        #endif
      `,
      );
    shader.fragmentShader =
      `
      varying vec3 vLotPoint;
      varying float vLotGlow;
      uniform float uLate,uLotSnow;
      float grain(vec2 p) {
        vec3 a=fract(p.xyx*vec3(.1031,.1099,.1057));
        a+=dot(a,a.yzx+31.32);
        return fract((a.x+a.y)*a.z);
      }
      float fleck(vec2 p) {
        vec2 i=floor(p), f=fract(p);
        f=f*f*(3.-2.*f);
        return mix(mix(grain(i),grain(i+vec2(1,0)),f.x),mix(grain(i+vec2(0,1)),grain(i+1.),f.x),f.y);
      }
    ` +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      totalEmissiveRadiance+=vLotGlow*diffuseColor.rgb;
      vec2 proj=vLotPoint.xy+vLotPoint.z*vec2(.35,.81);
      float leafy=step(max(diffuseColor.r*1.14,diffuseColor.b*1.17),diffuseColor.g);
      float mottle=fleck(proj*.46)*.46+fleck(proj*1.49)*.35+fleck(proj*6.37)*.19;
      diffuseColor.rgb*=1.+(mottle-.48)*(.25+leafy*1.17);
      if (uLotSnow>0.) {
        float settle=smoothstep(.24,.86,(inverseTransformDirection(vNormal,viewMatrix)).y);
        diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.72,.815,.938),settle*(.5+.47*mottle));
      }
      float blue=step(diffuseColor.r*1.27,diffuseColor.b)*step(diffuseColor.b,.18);
      float lamp=step(.49,grain(floor(vLotPoint.xy*.35)+floor(vLotPoint.z*.31)));
      totalEmissiveRadiance+=uLate*vec3(.44,.25,.108)*lamp*blue;
    `,
      );
  };
  return {
    material,
    light(sky) {
      mist.light(sky);
      afterDark.value = sky === 2 ? 1 : sky === 1 ? 0.36 : 0;
      frost.value = sky === 5 ? 1 : 0;
    },
    plot(group, id, shift, compact) {
      const road = group.userData.road;
      const reverse = shift.reverse,
        spacing = shift.tracks === 2 ? 12 : 0;
      const length = shift.km * 1000;
      const block = plotIndex(shift, id);
      const crossing = shift.scenery?.crossing;
      const gate = crossing && Math.floor(crossing.at / 160) === block ? crossing.at - block * 160 : null;
      const seed = Math.imul(block + 11, 147001) ^ Math.imul(shift.seed, 4541);
      const batches = [];
      const vents = [],
        plumes = [];
      let bins;
      function batch(parent) {
        bins = {
          box: [],
          glazing: [],
          office: [],
          home: [],
          bay: [],
          attic: [],
          oval: [],
          drum: [],
          arch: [],
          rocky: [],
          crop: [],
          cargo: [],
          vine: [],
          bunch: [],
          rice: [],
          granite: [],
          balloon: [],
          dune: [],
          wing: [],
          nose: [],
        };
        batches.push([parent, bins]);
      }
      batch(group);
      const plot = {
        compact,
        spacing,
        length,
        block,
        start: block * 160,
        gate,
        // Leave a road through the field, including a little extra for
        // the sweep of distant crops planted at right angles to a curve.
        byRoad(s, radius) {
          return gate !== null && Math.abs(s - gate) < radius + 5.4;
        },
        travel(s) {
          return reverse ? length - block * 160 - s : block * 160 + s;
        },
        random: randomStream(seed),
        foliage: randomStream(seed ^ 0x5f3749db),
        // Optional detail has a private sequence. Omitting a row of
        // containers, a house or a fruit must not move the next landmark.
        fork() {
          return randomStream(Math.imul(plot.random() * 4294967296, 0x9e3779b1) ^ 0x41ec56ad);
        },
        plots: [],
        growth: [],
        put(type, color) {
          const list = bins[type];
          matrix.toArray(list, list.length);
          if (typeof color === 'number') tint.setHex(color);
          else {
            // RGB uses [0,1] per channel. Store an integer in the unused
            // range of red and unpack it before lighting in the vertex
            // shader. No fourth float or draw call for unlit buildings.
            tint.setHex(color.rgb);
            tint.r += 2 * color.level;
          }
          tint.toArray(list, list.length);
        },
        near(kind, s, radius) {
          return shift.scenery.sights.some(
            (site) => site.kind === kind && Math.abs(site.at - plot.start - s) < radius,
          );
        },
        sight(kind) {
          return shift.scenery.sights.find((s) => s.kind === kind).at;
        },
        // Always face B, even when travelling to A. Interpolate at the
        // corresponding point of the reversed C++ road. The near and far
        // tracks exchange roles under the 180-degree change of frame.
        at(s, y = 0, z = 0, angle = 0) {
          if (reverse) s = 160 - s;
          const j = Math.max(0, Math.min(19, Math.floor(s / 8)));
          const t = s / 8 - j,
            i = 1 + 6 * j;
          const v = (k) => road[i + k] * (1 - t) + road[i + k + 6] * t;
          const a = Math.atan2(-v(3), v(4));
          const fromTrack = y + (y > 0 ? spacing : 0);
          const lateral = reverse ? spacing - fromTrack : fromTrack;
          return new Lot(
            plot,
            v(0) - Math.sin(a) * lateral,
            v(1) + Math.cos(a) * lateral,
            v(2) + z,
            a + angle + (reverse ? Math.PI : 0),
          );
        },
        // Frame 21 ends at index 126. The native survey appends the
        // waterline only on a lake, canal or crossing. A floating prop
        // shares the rail bearing but is independent of track height.
        water(s, y, angle = 0, lift = 0) {
          const f = plot.at(s, y, 0, angle);
          f.z = (road[1 + 21 * 6] ?? f.z - 8) + lift;
          return f;
        },
        // Most props use an offset from either outside track. A crossing
        // needs the centre of the entire pair instead.
        centre(s) {
          const origin = plot.at(s);
          return shift.tracks === 2 ? origin.offset(0, 6, 0) : origin;
        },
        // Negative height gives a ballistic arc. Aim in the frame's
        // local X direction so the jets follow the track through bends.
        plume(f, height, radius, reach = 0) {
          const count = compact ? 14 : 22;
          const offset = plot.random();
          for (let i = 0; i < count; i++) {
            vents.push(f.x, f.y, f.z, radius);
            plumes.push(f.c * reach, f.s * reach, height, (i + offset) / count);
          }
        },
        moving(anchor, build, update) {
          const parent = bins;
          const node = new T.Group();
          node.position.set(anchor.x, anchor.y, anchor.z);
          node.rotation.z = anchor.angle;
          group.add(node);
          (group.userData.motion ??= []).push((time, position) => update(node, time, anchor, position));
          batch(node);
          build(new Lot(plot, 0, 0, 0, 0));
          bins = parent;
        },
        finish() {
          mist.add(group, vents, plumes);
          for (const [parent, collection] of batches)
            for (const [name, data] of Object.entries(collection)) {
              if (!data.length) continue;
              const count = data.length / 19;
              const skin = glazed.has(name) && glazing ? glazing : material;
              const mesh = new T.InstancedMesh(shapes[name], skin, count);
              mesh.name = name;
              mesh.userData.shared = true;
              mesh.castShadow = mesh.receiveShadow = true;
              mesh.instanceColor = new T.InstancedBufferAttribute(new Float32Array(count * 3), 3);
              for (let i = 0; i < count; i++) {
                mesh.setMatrixAt(i, matrix.fromArray(data, i * 19));
                mesh.setColorAt(i, tint.fromArray(data, i * 19 + 16));
              }
              parent.add(mesh);
            }
          if (plot.plots.length) woods.scatter(group, plot.plots, plot.growth);
        },
      };
      return plot;
    },
  };
}
export const circle = tau;
