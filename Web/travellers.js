import * as T from 'three';
import { Sculpt } from './sculpt.js';

// Close characters use MakeHuman geometry. Distant figures use simple sections.
// All coordinates below are relative to a seat cushion. Walking adds pelvis
// height at the end so standing and seated faces share the same rig.
const dress = 0xfdfdfc,
  trouser = 0x303441,
  shoe = 0x181c23,
  linen = 0xe9e4da;
function portrait(m, style, head, skin) {
  const bob = style === 1;
  const hair = [0x211d1b, 0x342622, 0x514b46, 0x131617][style];
  const detail = 8;
  if (head) {
    head(m);
    return;
  }
  // Distant figures have a shared collar seam.
  m.loft(
    [
      [0.544, -0.026, 0, 0.064, 0.053, 0.52],
      [0.592, -0.018, 0, 0.055, 0.052, 0.69],
      [0.638, -0.012, 0, 0.051, 0.05, 0.79],
      [0.696, 0.006, 0, 0.046, 0.047, 0.86],
    ],
    8,
    skin,
    3,
  );
  m.loft(
    [
      [0.638, 0.06, 0, 0.019, 0.023, 0.69],
      [0.653, 0.044, 0, 0.049, 0.047, 0.87],
      [0.681, 0.022, 0, 0.072, 0.065, 0.85],
      [0.711, 0.01, 0, 0.086, 0.072, 0.95],
      [0.743, 0.005, 0, 0.09, 0.075, 1.03],
      [0.76, 0.002, 0, 0.089, 0.076, 0.83],
      [0.779, 0.003, 0, 0.094, 0.076, 0.91],
      [0.816, 0, 0, 0.087, 0.075, 0.95],
      [0.846, -0.004, 0, 0.073, 0.066, 0.83],
      [0.869, -0.009, 0, 0.039, 0.033, 0.79],
    ],
    detail,
    skin,
    2,
    (p, c, s, i) => {
      if (c > 0.4 && i >= 2 && i <= 6) p[0] += 0.01 * s * s;
    },
  );
  // A variable hairline drops all the way down behind the ears.
  m.loft(
    [
      [bob ? 0.548 : 0.688, -0.038, 0, 0.048, bob ? 0.083 : 0.058, 0.57],
      [0.716, -0.026, 0, 0.08, 0.081, 0.82],
      [0.775, -0.017, 0, 0.095, 0.087, 0.92],
      [0.829, -0.011, 0, 0.104, 0.087, 1.22],
      [0.861, -0.004, 0, 0.087, 0.074, 1.14],
      [0.884, -0.007, 0, 0.054, 0.047, 1.29],
      [0.892, -0.013, 0.002, 0.001, 0.001, 1.38],
    ],
    detail,
    hair,
    2,
    (p, c, s, i) => {
      const fringe = 0.5 + 0.5 * c;
      if (i < 3) p[2] += (0.14 + (bob ? 0.14 : 0)) * Math.pow(fringe, 2.38) * (1 - i * 0.39);
      if (i >= 2 && i <= 4) {
        p[0] += (bob ? 0.019 : 0.01) * c;
        p[2] += 0.022 * s * fringe * (style === 2 ? -1 : 1);
      }
      if (i === 0 && c > 0) p[0] -= 0.021 * c;
    },
  );
}

export function traveller(standing = false, style = 0, head, outfit) {
  const m = new Sculpt();
  const skin = [0xd3a17f, 0xe5b596, 0xca9777, 0xc89575][style];
  if (outfit) {
    portrait(m, style, head, skin);
    if (standing) for (let i = 2; i < m.point.length; i += 3) m.point[i] += 0.824;
    outfit(m, standing, skin);
    if (!standing && (style === 0 || style === 3)) {
      m.box([0.303, 0, 0.336], [0.009, 0.079, 0.142], 0x232426, 0.003, 0.43, 5);
      m.box([0.298, 0, 0.337], [0.002, 0.07, 0.124], 0x496278, 0, 0.43, 5);
    }
    return m.finish();
  }
  const n = 7;
  const slim = style % 2;
  const width = slim ? 0.163 : 0.187;
  // Coat hem, belt, waist, shoulder seam, collar.
  m.loft(
    [
      [-0.007, -0.022, 0, 0.081, 0.15, 0.53],
      [0.108, -0.025, 0, 0.13, 0.169, 0.61],
      [0.203, -0.012, 0, 0.133, 0.161, 0.71],
      [0.242, -0.013, 0, 0.122, 0.151, 0.79],
      [0.31, -0.019, 0, 0.112, slim ? 0.126 : 0.143, 0.74],
      [0.435, -0.014, 0, 0.121, width - 0.014, 0.98],
      [0.531, -0.008, 0, 0.111, width, 0.92],
      [0.578, -0.008, 0, 0.096, width - 0.018, 1.12],
      [0.604, -0.009, 0, 0.073, 0.092, 0.96],
      [0.613, -0.002, 0, 0.05, 0.046, 0.68],
    ],
    n,
    dress,
    1,
  );
  m.loft(
    [
      [0.526, 0, 0, 0.098, 0.093],
      [0.593, 0.003, 0, 0.079, 0.074],
      [0.63, 0.008, 0, 0.058, 0.062],
    ],
    n,
    linen,
    5,
  );
  portrait(m, style, head, skin);

  for (const s of [-1, 1]) {
    const y = s * (width - 0.003);
    const region = standing ? (s < 0 ? 9 : 10) : 1;
    const x = standing ? -0.047 : 0.037;
    m.loft(
      [
        [0.207, x, y, 0.043, 0.041, 0.77],
        [0.244, x, y, 0.055, 0.053, 0.78],
        [0.292, x * 0.77, y, 0.052, 0.053, 0.72],
        [0.35, x * 0.46, y, 0.06, 0.059, 0.86],
        [0.472, -0.012, y * 0.966, 0.068, 0.062, 0.83],
        [0.526, -0.004, y * 0.955, 0.066, 0.063],
        [0.56, 0, y * 0.9, 0.052, 0.047],
        [0.578, 0, y * 0.872, 0.022, 0.021],
      ],
      n,
      dress,
      region,
    );
    const phone = (style === 0 || style === 3) && !standing;
    if (standing) {
      m.loft(
        [
          [-0.021, 0.026, y * 1.15, 0.039, 0.035, 0.71],
          [0.021, 0.019, y * 1.14, 0.045, 0.041],
          [0.139, -0.015, y * 1.09, 0.052, 0.049, 0.83],
          [0.245, x, y, 0.054, 0.05],
        ],
        n,
        dress,
        region,
      );
      m.shell([0.033, y * 1.16, -0.092], [0.039, 0.026, 0.082], skin, s < 0 ? 11 : 12, n);
    } else {
      // Elbow to cuff, resting on the lap or reading a phone.
      const h = phone ? 0.318 : 0.204;
      m.loft(
        [
          [0.206, 0.03, y, 0.039, 0.043, 0.68],
          [0.229, 0.057, y, 0.057, 0.051, 0.76],
          [0.241 + (h - 0.2) * 0.43, 0.134, y * 0.82, 0.057, 0.048],
          [0.251 + (h - 0.2) * 0.72, 0.188, y * 0.67, 0.043, 0.043],
          [0.267 + (h - 0.2) * 0.74, 0.216, y * 0.52, 0.037, 0.037],
        ],
        n,
        dress,
        1,
        (p, c, si, i) => {
          p[2] -= c * 0.031;
          if (!phone) p[2] -= i * 0.016;
        },
      );
      m.shell([0.241, y * 0.323, h], [0.055, 0.045, 0.023], skin, 5, n);
    }
  }
  if (!standing && (style === 0 || style === 3)) {
    m.box([0.278, 0, 0.362], [0.008, 0.078, 0.137], 0x212737, 0.003, 0.45, 5);
    m.box([0.273, 0, 0.365], [0.003, 0.069, 0.12], 0x668692, 0, 0.45, 5);
  }

  if (standing) for (let i = 2; i < m.point.length; i += 3) m.point[i] += 0.825;
  for (const s of [-1, 1]) {
    const k = s * (slim ? 0.078 : 0.091);
    const side = s === -1 ? 6 : 7;
    const x = standing ? 0.02 : 0.351 + s * 0.012;
    const base = standing ? 0 : -0.528;
    if (!standing) {
      m.box([0.13, k, 0.07], [0.491, 0.162, 0.157], trouser, 0, -0.02);
      m.shell([0.329, k, 0.061], [0.105, 0.077, 0.086], trouser, 0, n);
    }
    m.loft(
      [
        [base + 0.054, x - 0.025, k, 0.045, 0.044, 0.65],
        [base + 0.112, x - 0.02, k, 0.057, 0.055, 0.74],
        [base + 0.16, x - 0.028, k, 0.053, 0.055, 0.71],
        [base + 0.301, x - 0.031, k, 0.067, 0.066, 0.89],
        [base + 0.443, x - 0.013, k, 0.06, 0.061],
        [base + 0.549, x, k, 0.072, 0.069, 0.89],
        ...(standing
          ? [
              [0.635, 0.01, k, 0.087, 0.076],
              [0.799, -0.022, k, 0.098, 0.087, 0.66],
              [0.941, -0.02, k, 0.091, 0.082, 0.55],
            ]
          : []),
      ],
      n,
      trouser,
      standing ? side : 0,
    );
    const ankle = x - 0.017;
    m.box([ankle + 0.047, k, base + 0.022], [0.249, 0.11, 0.043], shoe, 0, 0, standing ? side : 0);
    m.loft(
      [
        [base + 0.035, ankle + 0.052, k, 0.126, 0.055, 0.76],
        [base + 0.061, ankle + 0.052, k, 0.123, 0.055],
        [base + 0.079, ankle + 0.03, k, 0.096, 0.052],
        [base + 0.121, ankle, k, 0.062, 0.052],
      ],
      n,
      style === 2 ? 0x543627 : shoe,
      standing ? side : 0,
    );
  }
  return m.finish();
}

const wardrobe = [
  0x243344, 0x3a4351, 0xaca28e, 0x655e59, 0x274466, 0x794446, 0x354f49, 0x564853, 0x293647, 0xafaeb1,
  0x454351, 0xb09071, 0x23232d, 0x52413a,
];
function crowdMaterial(standing, clock, night, atlas, cloth) {
  const mat = new T.MeshStandardMaterial({ roughness: 0.83, vertexColors: true, side: T.DoubleSide });
  mat.customProgramCacheKey = () => (standing ? 'platform' : 'ticket');
  mat.onBeforeCompile = (shader) => {
    Object.assign(shader.uniforms, {
      uPeopleTime: clock,
      uDusk: night,
      uStyle: { value: atlas },
      uCloth: { value: cloth },
    });
    const props = 'varying vec4 vPortrait;\n';
    shader.vertexShader =
      props +
      'attribute float region;attribute vec4 motion;uniform float uPeopleTime;\n' +
      shader.vertexShader
        .replace(
          '#include <color_vertex>',
          `
        vColor=color;
        vPortrait=vec4(uv,region,motion.z);
        if(abs(region-1.)<.1 || abs(region-9.5)<.6) vColor.rgb*=instanceColor;
        else if(region>17.5 && region<23.5) vColor.rgb*=.32+sqrt(instanceColor)*2.2;
        else if(abs(region-2.)<.1 || abs(region-3.)<.1 || region>10.5) vColor.rgb*=.84+motion.z*.25;
      `,
        )
        .replace(
          '#include <beginnormal_vertex>',
          `
        #include <beginnormal_vertex>
        float beat=motion.x+uPeopleTime;
        float pelvis=${standing ? '.825' : '0.'};
        vec3 turn=vec3(0.);
        if((region>1.9 && region<2.1) || (region>12.5 && region<16.)){
          // Move the jaw with the skull. Only the base of the neck flexes.
          float neck=smoothstep(pelvis+.587,pelvis+.623,position.z);
          float yaw=motion.w+.11*sin(beat*.63)+.047*sin(beat*1.07);
          float nod=.025+.024*sin(beat*.994)+${standing ? '0.' : '.108*motion.z'};
          vec3 d=position-vec3(.006,0.,pelvis+.679);
          mat2 pitch=mat2(cos(nod),-sin(nod),sin(nod),cos(nod));
          mat2 swivel=mat2(cos(yaw),sin(yaw),-sin(yaw),cos(yaw));
          vec3 next=d;
          next.xz=pitch*d.xz;
          next.xy=swivel*next.xy;
          turn=neck*(next-d);
          vec3 n=objectNormal;
          n.xz=pitch*n.xz;
          n.xy=swivel*n.xy;
          objectNormal=mix(objectNormal,n,neck);
        }
      `,
        )
        .replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        float breath=sin(beat*1.71)*.005;
        float high=smoothstep(.06,.52,position.z-pelvis);
        transformed+=turn;
        transformed.z+=breath*high;
        transformed.x+=high*(motion.y-.36)*${standing ? '.018' : '.092'};
        ${
          standing
            ? `
          float pace=motion.y;
          float stride=sin(motion.x+uPeopleTime*6.28);
          float bounce=pace*(.017-.017*abs(stride));
          if((region>5.5 && region<7.5)||(region>19.5 && region<21.5)||(region>23.5&&region<25.5)){
            float side=position.y<0.?1.:-1.;
            float swing=side*stride*pace*.36;
            vec2 v=position.xz-vec2(.0,.87);
            transformed.xz=mat2(cos(swing),sin(swing),-sin(swing),cos(swing))*v+vec2(.0,.87);
            transformed.z+=max(0.,side*cos(motion.x+uPeopleTime*6.28))*.08*pace*(1.-smoothstep(0.,.66,position.z));
          }
          if((region>8.5 && region<12.5)||(region>21.5 && region<23.5)||region>25.5){
            float side=position.y<0.?1.:-1.;
            transformed.x-=side*stride*pace*.18*(1.-smoothstep(.62,1.39,position.z));
          }
          transformed.z+=bounce;
        `
            : ''
        }
      `,
        );
    shader.fragmentShader =
      props +
      'uniform float uDusk;uniform sampler2D uStyle,uCloth;\n' +
      shader.fragmentShader
        .replace(
          '#include <color_fragment>',
          `#include <color_fragment>
        float layer=vPortrait.z;
        if(layer>17.5){
          if(layer<23.5)diffuseColor.rgb*=texture2D(uCloth,vPortrait.xy).rgb;
        }else if(layer>12.5){
          vec4 detail=texture2D(uStyle,vPortrait.xy);
          if(detail.a<.30)discard;
          diffuseColor.rgb*=detail.rgb;
          if(layer>14.5)diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.028,.017,.012),.39+.45*vPortrait.w);
          else if(layer>13.5)diffuseColor.rgb+=vec3(.056,.030,.019);
        }else if(abs(layer-2.)<.1){
          diffuseColor.rgb*=vec3(1.,.84,.71);
        }`,
        )
        .replace(
          '#include <opaque_fragment>',
          `
      outgoingLight=outgoingLight*.82+diffuseColor.rgb*vec3(1.,.885,.806)*(${standing ? '.056+uDusk*.39' : '.158+uDusk*.28'});
      if(abs(vPortrait.z-13.)<.1){
        vec3 reflected=reflect(-normalize(vViewPosition),normal);
        float glint=max(dot(reflected,normalize(vec3(-.37,.38,1.))),0.);
        outgoingLight+=.47*pow(glint,96.)*vec3(1.,.98,.94);
      }
      #include <opaque_fragment>
    `,
        );
  };
  return mat;
}

export function passengers(root, faces, standing = false) {
  const time = { value: 0 },
    night = { value: 0 };
  const mat = crowdMaterial(standing, time, night, faces.atlas, faces.cloth);
  const origin = new T.Vector3(),
    ahead = new T.Vector3(),
    at = new T.Vector3(),
    delta = new T.Vector3();
  const pose = new T.Object3D(),
    color = new T.Color();
  const groups = [];
  let high = false;
  for (let i = 0; i < 6; i++) {
    const close = i < 4;
    const count = close ? 52 : 240;
    const geo = traveller(standing, i % 4, close ? faces.heads[i] : null, close ? faces.outfits[i] : null);
    geo.setAttribute('motion', new T.InstancedBufferAttribute(new Float32Array(4 * count), 4));
    const batch = new T.InstancedMesh(geo, mat, count);
    batch.setColorAt(0, color);
    batch.frustumCulled = false;
    batch.receiveShadow = true;
    if (!standing) batch.layers.set(1);
    batch.count = 0;
    groups.push(batch);
    root.add(batch);
  }
  function start(dt, dark, compact, eye, target) {
    time.value = dt;
    night.value = dark;
    high = !compact;
    origin.copy(eye);
    ahead.subVectors(target, eye).normalize();
    for (const group of groups) group.count = 0;
  }
  function add(transform, key, speed = 0) {
    at.setFromMatrixPosition(transform);
    delta.subVectors(at, origin);
    const dist = delta.lengthSq();
    if (dist > (standing ? 18000 : 9700) || delta.dot(ahead) < -2) return;
    if (dist < 3.05 && Math.hypot(delta.x, delta.y) < (standing ? 0.615 : 0.422)) return false;
    const detail = dist < (high ? 34 : 14);
    const variant = detail ? key % 4 : 4 + (key % 2);
    const group = groups[variant];
    const i = group.count;
    if (i === group.instanceMatrix.count) return;
    group.count++;
    group.setMatrixAt(i, transform);
    group.setColorAt(i, color.setHex(wardrobe[(key >>> 5) % wardrobe.length]));
    const rest = standing ? speed : ((key >>> 15) % 40) / 40;
    const yaw = standing
      ? speed
        ? 0.01
        : -0.21 + (key % 40) * 0.01
      : key % 4 === 0
        ? 0
        : (((key >>> 9) % 100) - 50) * 0.013;
    group.geometry.attributes.motion.setXYZW(i, (key % 1471) / 51, rest, (key % 53) / 53, yaw);
    return true;
  }
  function load(coaches, cars) {
    for (let i = 0; i < coaches.length; i++) {
      const matrix = coaches[i].body.matrix;
      const p = matrix.elements;
      if (Math.abs(p[12] - origin.x) > 137) continue;
      for (const place of cars[i]) {
        if (!place.occupied) continue;
        const { x, y, z, yaw, key, level } = place;
        const slim = key % 2;
        pose.position.set(x, y, z);
        const size = 0.94 + ((key >>> 2) % 37) * 0.003;
        pose.rotation.z = yaw;
        pose.scale.set(
          1,
          Math.min(1, coaches[i].width + 0.025),
          level ? size * 0.908 : size - (slim ? 0.03 : 0),
        );
        pose.updateMatrix();
        pose.matrix.premultiply(matrix);
        add(pose.matrix, key);
      }
    }
  }
  function finish() {
    for (const m of groups) {
      m.visible = m.count > 0;
      if (!m.visible) continue;
      for (const buffer of [m.instanceColor, m.instanceMatrix, m.geometry.attributes.motion]) {
        buffer.clearUpdateRanges();
        buffer.addUpdateRange(0, m.count * buffer.itemSize);
        buffer.needsUpdate = true;
      }
    }
  }
  return {
    start,
    load,
    add,
    finish,
    clear() {
      for (const g of groups) g.visible = false;
    },
  };
}
