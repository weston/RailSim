import * as T from 'three';
import { Sculpt } from './sculpt.js';

// The front runs towards the visitor. The back of the tender points at
// the selected road. All distances below are in rail space, Z up.
export const bays = 20;
const step = Math.PI / bays;
const yaw = (n) => -(n + 0.5) * step;
const pit = 10.225;
const entry = 27.3;
const target = 31.72;
const PI = Math.PI;
const iris = 0x37534e,
  plate = 0x485258,
  rust = 0x694433,
  dark = 0x263039,
  bright = 0xb6bfbb,
  yellow = 0xffbb36;

function rails(s, a, b) {
  for (const y of [-0.75, 0.75]) {
    const width = b - a;
    const x = (a + b) / 2;
    s.box([x, y, -0.141], [width, 0.143, 0.018], rust);
    s.box([x, y, -0.083], [width, 0.034, 0.106], rust);
    s.box([x, y, -0.023], [width, 0.072, 0.046], plate);
    s.box([x, y, -0.003], [width, 0.056, 0.007], bright);
  }
}
function bridge() {
  const d = new Sculpt();
  d.loft(
    [
      [-1.826, 0, 0, 1.72, 1.72],
      [-0.49, 0, 0, 1.364, 1.364],
    ],
    32,
    plate,
  );
  for (const k of [-1, 1]) {
    // Riveted girders, running wheels, tie plates and walking boards.
    d.box([0, k * 0.75, -0.774], [20, 0.092, 1.152], iris);
    for (const z of [-0.284, -1.299]) d.box([0, k * 0.75, z], [20, 0.354, 0.082], 0x506863);
    for (let i = 0; i <= 22; i++) {
      const x = 0.894 * (i - 11);
      d.box([x, k * 0.801, -0.786], [0.049, 0.221, 1.01], plate);
      d.box([x, k * 0.911, -0.786], [0.112, 0.037, 1.01], iris);
      for (const z of [-0.39, -1.18]) d.box([x, k * 0.941, z], [0.054, 0.021, 0.054], bright);
      if (i < 22)
        d.box([x + 0.447, k * 0.796, -0.801], [1.256, 0.059, 0.088], iris, 0, i % 2 ? 0.857 : -0.857);
    }
    for (const j of [-1, 1]) {
      d.box([k * 9.068, j * 0.75, -1.417], [1.39, 0.66, 0.263], plate);
      d.box([k * 9.068, j * 0.75, -1.632], [1.02, 0.424, 0.388], dark, 0.156);
    }
    for (let i = 0; i < 12; i++) {
      const x = -9.452 + 1.715 * i;
      d.box([x, k * 1.966, 0.472], [0.053, 0.064, 1.164], yellow);
      d.box([x, k * 1.966, -0.058], [0.171, 0.095, 0.195], plate);
    }
    for (const z of [0.471, 1.039]) d.box([0, k * 1.966, z], [18.986, 0.044, 0.053], yellow, 0.016);
    d.box([0, k * 1.853, -0.164], [19.882, 0.393, 0.142], yellow);
    for (let i = 0; i < 4; i++)
      d.box([0, k * (1.021 + 0.238 * i), -0.11], [19.776, 0.226, 0.052], i % 2 ? 0x7e6d5a : 0x8a7760);
    for (let i = 0; i < 7; i++)
      d.box([0, k * 0.093 * (i + 0.5), -0.14], [19.926, 0.086, 0.051], i % 3 ? 0x64513f : 0x7a644c);
    for (let j = 0; j < 8; j++)
      d.box([k * 9.894, 0.462 * (j - 3.5), -0.178], [0.123, 0.444, 0.192], j % 2 ? yellow : dark);
  }
  for (let j = -17; j <= 17; j++)
    d.box([j * 0.565, 0, -0.231], [0.226, 3.954, 0.163], j % 2 ? 0x574332 : 0x4d3f37);
  rails(d, -10.154, 10.154);
  // A small, off-centre control hut with divided glazing.
  d.box([4.425, 2.39, -0.249], [2.056, 1.249, 0.217], iris);
  d.box([4.425, 2.44, 0.395], [1.804, 1.034, 1.074], 0x347465);
  for (const z of [0.038, 0.924, 2.027]) d.box([4.425, 2.44, z], [1.885, 1.088, 0.067], 0xe2ddcb);
  d.box([4.425, 2.44, 1.469], [1.714, 0.949, 1.061], 0x203339);
  for (const j of [-1, 1]) {
    for (let i = -1; i <= 1; i++)
      d.box([4.425 + i * 0.867, 2.44 + j * 0.488, 1.46], [0.055, 0.056, 1.109], iris);
    d.box([4.425 + j * 0.869, 2.437, 1.454], [0.056, 0.046, 1.063], 0xcdd9d4);
  }
  d.box([4.425, 2.44, 2.106], [2.012, 1.326, 0.132], 0x32685e, 0.043);
  d.shell([4.425, 2.44, 2.177], [0.106, 0.106, 0.176], 0xe88123, 0, 10);
  return d;
}

function apron() {
  const c = new Sculpt();
  function circle(r, z, R, Z, tint, shading = 1) {
    const n = 192;
    c.grid(
      2,
      n,
      (i, j) => {
        const radius = i ? r : R;
        c.vertex(
          [radius * Math.cos((PI * j * 2) / n), radius * Math.sin((PI * j * 2) / n), i ? z : Z],
          tint,
          0,
          0,
          0,
          (j % 4 ? 0.989 : 0.947) * (i ? shading : 1),
        );
      },
      true,
    );
  }
  // A real gap below the bridge. The circular running rail supports the end wheels.
  circle(0.01, -1.961, pit, -1.961, 0x757b7d, 0.529);
  circle(pit, -1.949, pit, -0.163, 0x87908f, 0.297);
  circle(pit, -0.169, pit + 0.4, -0.169, 0xa7a191);
  circle(9.019, -1.827, 9.174, -1.827, bright);
  circle(9.019, -1.962, 9.019, -1.827, rust);
  circle(9.174, -1.827, 9.174, -1.963, plate);
  circle(pit + 0.4, -0.171, pit + 0.4, -0.275, 0x67635c);
  circle(pit + 0.4, -0.275, 42, -0.275, 0x95928b);
  circle(42, -0.275, 510, -0.275, 0x929896);
  circle(pit + 0.053, -0.164, pit + 0.125, -0.164, yellow);
  for (let j = 0; j < 72; j++) {
    const a = (j * 2 * PI) / 72;
    const at = (r, z) => [r * Math.cos(a), r * Math.sin(a), z];
    c.box(at(9.09, -1.91), [0.37, 0.37, 0.088], dark);
    if (j < 37) continue;
    if (j > 50 && j < 58) continue;
    c.loft(
      [
        [-0.194, ...at(10.52, 0).slice(0, 2), 0.046, 0.046],
        [0.89, ...at(10.52, 0).slice(0, 2), 0.046, 0.046],
      ],
      7,
      iris,
    );
  }
  for (const z of [0.494, 0.89])
    for (const end of [
      [37, 50],
      [58, 71],
    ]) {
      c.grid(2, end[1] - end[0] + 1, (i, j) => {
        const a = ((end[0] + j) * 2 * PI) / 72;
        c.vertex([10.52 * Math.cos(a), 10.52 * Math.sin(a), z + i * 0.066], yellow, 0);
      });
    }
  return c;
}

// Inset the tracks up to the doors. Beyond the doors the building
// widens to follow the fan. Paint and markings share one bay geometry.
function stall() {
  const s = new Sculpt(),
    plaster = 0xded7ca,
    trim = 0x909393,
    lamp = 0xffdc95;
  rails(s, pit + 0.015, 46);
  for (let j = 0; j < 63; j++) {
    const x = 10.932 + j * 0.556;
    s.box([x, 0, -0.202], [0.24, Math.min(2.37, 0.15 * x), 0.105], j % 2 ? 0x726456 : 0x65584c);
    if (j < 29) for (const k of [-1, 1]) s.box([x, k * 0.741, -0.143], [0.169, 0.248, 0.024], plate);
  }
  const width = 2 * entry * Math.tan(step * 0.5),
    half = width * 0.5;
  for (const k of [-1, 1]) {
    s.box([22.41, k * 1.343, -0.267], [9.9, 0.113, 0.014], 0xead498);
    s.box([32.2, k * 1.782, -0.109], [9.942, 0.641, 0.268], 0x827968);
  }
  s.box([entry, half, 3.188], [0.746, 0.463, 6.761], plaster);
  s.box([entry, half, 0.621], [0.902, 0.526, 1.69], plate);
  s.box([entry, half, 1.48], [0.923, 0.566, 0.142], plaster);
  s.box([entry, half, 5.16], [1.071, 0.604, 0.306], trim);
  for (let j = 0; j < 7; j++)
    s.box([entry - 0.471, half, 0.093 + 0.188 * j], [0.06, 0.459, 0.132], j % 2 ? yellow : dark);
  // Cut the roof in a radial wedge. Show the steel purlins between the
  // window lights and a smoke vent on the ridge.
  const edge = (r) => r * Math.tan(step * 0.5);
  function shell(r, z, R, Z, tint) {
    s.grid(2, 2, (i, j) => {
      const x = i ? r : R;
      s.vertex([x, (j ? 1 : -1) * edge(x), i ? z : Z], tint, 0, 0, 0, i ? 1 : 0.71);
    });
  }
  shell(26.65, 6.576, 35, 8.16, 0x4f5c63);
  shell(35, 8.16, 47.3, 6.644, 0x3d4a52);
  shell(47.2, -0.21, 47.2, 6.65, 0x46423b);
  for (const side of [-1, 1]) {
    s.grid(2, 2, (i, j) => {
      const x = j ? 47 : entry;
      s.vertex([x, side * edge(x), i ? 6.41 : -0.265], 0x535d61, 0);
    });
    s.box([entry + 0.331, side * 1.85, 2.628], [0.587, 0.139, 5.33], iris);
  }
  for (const z of [5.257, 6.254, 6.494]) s.box([26.882, 0, z], [0.742, width, 0.183], plaster);
  s.box([27.12, 0, 5.724], [0.145, width, 0.965], 0x546e75);
  for (let k = -4; k <= 4; k++) s.box([26.984, k * 0.445, 5.738], [0.072, 0.064, 0.902], trim);
  s.box([26.968, 0, 5.726], [0.084, width, 0.052], plaster);
  s.box([27.115, 0, 4.95], [0.433, width, 0.387], trim);
  s.box([26.75, 0, 4.953], [0.349, width, 0.138], plaster);
  for (const k of [-1, 0, 1]) {
    s.box([30.89, k * 1.234, 7.389], [8.534, 0.055, 0.072], 0x34454b, 0, -0.188);
    s.box([41.08, k * 1.234, 7.453], [12.24, 0.055, 0.063], 0x333e41, 0, 0.123);
  }
  s.box([35.411, 0, 8.207], [2.485, 4.249, 0.219], dark);
  s.box([35.411, 0, 8.47], [1.949, 3.981, 0.513], 0x667579);
  s.box([35.411, 0, 8.797], [2.329, 4.283, 0.209], 0x293c46);
  for (let i = 0; i < 4; i++) {
    s.box([30.38 + i * 4.32, 0, 5.728], [0.169, 4.494, 0.126], plate);
    s.box([30.38 + i * 4.32, 0, 5.465], [1.827, 0.181, 0.066], lamp);
    s.box([46.92, 1.6 * (i - 1.5), 3.38], [0.152, 1.441, 2.744], 0x718588);
  }
  // Tool racks recessed behind the posts, outside the loading gauge.
  for (const k of [-1, 1]) {
    for (const x of [29.182, 34.876, 40.57]) {
      const y = k * (edge(x) - 0.323);
      s.box([x, y, 1.12], [2.284, 0.514, 2.237], iris);
      for (let j = 0; j < 4; j++)
        s.box([x + k * (j - 1.5) * 0.522, y - 0.263 * k, 1.12], [0.455, 0.049, 2.056], 0x77928b);
      s.box([x, y, 2.28], [2.354, 0.71, 0.097], trim);
    }
  }
  s.box([26.207, 0, 5.742], [0.161, 1.947, 1.953], iris, 0.08);
  return s;
}

function signs(root, trash) {
  const face = document.createElement('canvas');
  face.width = 1024;
  face.height = 512;
  const ink = face.getContext('2d');
  const mesh = new T.BufferGeometry();
  const coords = [],
    uv = [],
    ids = [];
  for (let i = 0; i < bays; i++) {
    const x = (i % 8) * 128,
      y = Math.floor(i / 8) * 128;
    ink.fillStyle = '#fff1d2';
    ink.fillRect(x, y, 128, 128);
    ink.fillStyle = '#164d4d';
    ink.fillRect(x + 4, y + 4, 120, 120);
    ink.fillStyle = '#fffaef';
    ink.textAlign = 'center';
    ink.font = 'bold 90px sans-serif';
    ink.fillText(i + 1, x + 64, y + 97);
    const a = yaw(i),
      c = Math.cos(a),
      s = Math.sin(a);
    for (const k of [-1, 1])
      for (const j of [-1, 1]) {
        coords.push(-26.11 * c - 0.908 * j * s, -26.11 * s + 0.908 * j * c, 5.76 + k * 0.898);
        uv.push((x + 64 + 62 * j) / 1024, 1 - (y + 64 - 62 * k) / 512);
      }
    const t = 4 * i;
    ids.push(t, t + 1, t + 2, t + 2, t + 1, t + 3);
  }
  mesh.setAttribute('position', new T.Float32BufferAttribute(coords, 3));
  mesh.setAttribute('uv', new T.Float32BufferAttribute(uv, 2));
  mesh.setIndex(ids);
  const map = new T.CanvasTexture(face);
  map.colorSpace = T.SRGBColorSpace;
  const mat = new T.MeshBasicMaterial({ map, toneMapped: false });
  trash.add(mat);
  trash.add(map);
  const boards = new T.Mesh(mesh, mat);
  boards.name = 'Roundhouse bay numbers';
  root.add(boards);
  return boards;
}

// Shift, turn, then shift again. A new destination can interrupt either
// move. Never turn a vehicle with a wheelset still on the approach.
export function shunter() {
  let road = 4,
    angle = 4,
    parked = false,
    slide = 0;
  const ease = (value) => value * value * (3 - 2 * value);
  return {
    get active() {
      return angle !== road || slide !== Number(parked);
    },
    get road() {
      return road;
    },
    get parked() {
      return parked;
    },
    get distance() {
      return target * ease(slide);
    },
    get follow() {
      return ease(slide);
    },
    get angle() {
      return yaw(angle);
    },
    select(index) {
      if (!Number.isInteger(index) || index < 0 || index >= bays) return;
      road = index;
      parked = false;
    },
    park() {
      parked = !parked;
    },
    step(dt, reduced) {
      if (reduced) {
        angle = road;
        slide = Number(parked);
      } else if (angle !== road && slide === 0) {
        const diff = road - angle;
        const travel = dt * Math.min(5.7, 1.144 + 3.5 * Math.sqrt(Math.abs(diff)));
        angle += T.MathUtils.clamp(diff, -travel, travel);
      } else slide = T.MathUtils.clamp(slide + (angle === road && parked ? 1 : -1) * dt * 0.242, 0, 1);
      return !this.active;
    },
  };
}
export function roundhouse(track, trash, train, coaches, batches) {
  const root = new T.Group();
  const deck = new T.Group();
  deck.name = 'Turntable bridge';
  root.add(deck);
  track.add(root);
  root.visible = false;
  const paint = new T.MeshStandardMaterial({
    vertexColors: true,
    side: T.DoubleSide,
    metalness: 0.384,
    roughness: 0.526,
  });
  const yard = new T.MeshStandardMaterial({
    vertexColors: true,
    side: T.DoubleSide,
    metalness: 0.121,
    roughness: 0.769,
  });
  // Keep the concrete mottling fixed in local space. Fade incoming
  // light with depth below the shed roof.
  yard.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec3 vYard;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvYard=position;');
    shader.fragmentShader =
      'varying vec3 vYard;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      float d=length(vYard.xy);
      float under=1.-smoothstep(5.9,6.7,vYard.z);
      float shade=1.-.832*smoothstep(26.3,31.8,d)*under;
      vec2 p=vYard.xy*vec2(6.,9.);
      float mark=sin(p.x*.4+sin(.745*p.y))*sin(p.y+p.x*.613);
      float chalk=sin(1.39*p.x+.247*p.y)*cos(.982*p.x-1.39*p.y);
      float grit=sin(p.x*2.7+mark*1.35)*cos(p.y*2.6+chalk);
      float stone=.744+.069*mark+.051*chalk+.07*grit*(1.-smoothstep(.162,.771,length(fwidth(p))));
      float oil=1.-.572*exp(-1.91*abs(d-9.06));
      diffuseColor.rgb*=shade*mix(stone*oil,1.,smoothstep(-.26,-.14,vYard.z));
    `,
      );
  };
  trash.add(paint);
  trash.add(yard);
  function add(node, parent = root) {
    node.castShadow = node.receiveShadow = true;
    parent.add(node);
    return node;
  }
  add(new T.Mesh(bridge().finish(), paint), deck);
  add(new T.Mesh(apron().finish(), yard)).castShadow = false;
  const sheds = add(new T.InstancedMesh(stall().finish(), yard, bays));
  const matrix = new T.Matrix4();
  for (let j = 0; j < bays; j++) sheds.setMatrixAt(j, matrix.makeRotationZ(yaw(j) + PI));
  const boards = signs(root, trash);
  const branch = new Sculpt();
  rails(branch, pit + 0.02, 54);
  for (let i = 0; i < 65; i++) branch.box([11 + 0.654 * i, 0, -0.209], [0.24, 2.5, 0.118], 0x736251);
  add(new T.Mesh(branch.finish(), yard)).rotation.z = -PI / 2;
  // A low amber line follows the selected road past the toes of the pit.
  const marks = new Sculpt();
  for (let j = 0; j < 13; j++)
    for (const k of [-1, 1]) marks.box([-(11 + j * 1.15), k * 0.444, -0.136], [0.784, 0.098, 0.02], 0xffca47);
  marks.box([-26.001, 0, 4.633], [0.088, 1.872, 0.109], 0xffc13d);
  const glow = new T.MeshBasicMaterial({ vertexColors: true, toneMapped: false });
  trash.add(glow);
  const line = add(new T.Mesh(marks.finish(), glow));
  line.castShadow = false;
  const ray = new T.Raycaster();
  const lead = coaches[0].length * 0.5;
  let previous = 0;
  return {
    pick(camera, ndc) {
      ray.setFromCamera(ndc, camera);
      const sign = ray.intersectObject(boards)[0];
      if (sign) return Math.floor(sign.faceIndex / 2);
      const hit = ray.intersectObject(sheds)[0];
      if (hit) return hit.instanceId;
      const point = new T.Vector3();
      if (!ray.ray.intersectPlane(new T.Plane(new T.Vector3(0, 1, 0), 0), point)) return;
      if (point.z < 0 && Math.hypot(point.x, point.z) > pit) {
        return T.MathUtils.clamp(Math.floor(Math.atan2(-point.z, -point.x) / step), 0, bays - 1);
      }
    },
    move(table) {
      const show = !!table,
        changed = root.visible !== show;
      if (changed) {
        root.visible = show;
        for (const c of coaches.slice(1)) c.body.visible = !show;
        batches.engineOnly(show);
      }
      if (!show && !changed) return false;
      const a = table?.angle ?? 0;
      const distance = table?.distance ?? 0;
      const x = show ? lead - distance : 0;
      const dirty = changed || deck.rotation.z !== a || previous !== x;
      previous = x;
      train.rotation.z = deck.rotation.z = a;
      train.position.set(x * Math.cos(a), x * Math.sin(a), 0);
      if (show) line.rotation.z = yaw(table.road);
      return dirty;
    },
  };
}
