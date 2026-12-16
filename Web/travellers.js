import * as T from 'three';
import { Sculpt } from './sculpt.js';

// Poses are expressed in metres from the seat cushion. Both levels of detail
// share the fitted vertices, material layers and skinning attributes.
export function traveller(standing, style, head, outfit) {
  const m = new Sculpt();
  const skin = [0xd3a17f, 0xe5b596, 0xca9777, 0xc89575][style];
  head(m);
  if (standing) for (let i = 2; i < m.point.length; i += 3) m.point[i] += 0.824;
  outfit(m, standing, skin);
  return m.finish();
}

export function distantTraveller(near, detail) {
  if (near.attributes.position.count !== detail.count) throw Error('Mismatched passenger assets.');
  const g = new T.BufferGeometry();
  for (const key of ['position', 'normal', 'uv', 'color', 'region'])
    g.setAttribute(key, near.attributes[key]);
  g.setIndex(new T.BufferAttribute(detail.indices, 1));
  g.boundingSphere = near.boundingSphere;
  return g;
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
        if(region>17.5 && region<23.5) vColor.rgb*=.32+sqrt(instanceColor)*2.2;
        else if(region>25.5) vColor.rgb*=vec3(.73,.645,.57)*(.84+motion.z*.25);
        else vColor.rgb*=.84+motion.z*.25;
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
          if((region>19.5 && region<21.5)||(region>23.5&&region<25.5)){
            float side=position.y<0.?1.:-1.;
            float swing=side*stride*pace*.36;
            vec2 v=position.xz-vec2(.0,.87);
            transformed.xz=mat2(cos(swing),sin(swing),-sin(swing),cos(swing))*v+vec2(.0,.87);
            transformed.z+=max(0.,side*cos(motion.x+uPeopleTime*6.28))*.08*pace*(1.-smoothstep(0.,.66,position.z));
          }
          if((region>21.5 && region<23.5)||region>25.5){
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
  // Seated travellers share four InstancedMesh buffers across the
  // entire fleet. Their bounds cannot tell whether any one ticket
  // is in shot. Test the posed rider before writing an instance.
  const lens = new T.Frustum(),
    clip = new T.Matrix4(),
    rider = new T.Sphere();
  let framed = false;
  let high = false;
  for (let i = 0; i < 8; i++) {
    const close = i < 4;
    const count = close ? 52 : 240;
    const geo = close
      ? traveller(standing, i, faces.heads[i], faces.outfits[i])
      : distantTraveller(groups[i - 4].geometry, faces.distant[i - 4]);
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
  function start(dt, dark, compact, eye, target, camera) {
    time.value = dt;
    night.value = dark;
    high = !compact;
    origin.copy(eye);
    ahead.subVectors(target, eye).normalize();
    framed = !!camera && !standing;
    if (framed) {
      // Use the shifted projection after the dock and safe area have
      // been applied. The camera lives outside the rotated rail group.
      camera.updateMatrixWorld();
      root.updateWorldMatrix(true, false);
      clip.multiplyMatrices(camera.projectionMatrix, camera.matrixWorldInverse).multiply(root.matrixWorld);
      lens.setFromProjectionMatrix(clip);
    }
    for (const group of groups) group.count = 0;
  }
  function add(transform, key, speed = 0) {
    at.setFromMatrixPosition(transform);
    delta.subVectors(at, origin);
    const dist = delta.lengthSq();
    if (dist > (standing ? 18000 : 9700) || delta.dot(ahead) < -2) return;
    if (dist < 3.05 && Math.hypot(delta.x, delta.y) < (standing ? 0.615 : 0.422)) return false;
    const detail = dist < (high ? 34 : 14);
    const variant = (detail ? 0 : 4) + (key % 4);
    const group = groups[variant];
    if (framed) {
      rider.copy(group.geometry.boundingSphere).applyMatrix4(transform);
      // Cover the full range of head turns, lean and breathing in the
      // shader. A head crossing the edge must stay visible throughout.
      rider.radius += 0.241;
      if (!lens.intersectsSphere(rider)) return;
    }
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
