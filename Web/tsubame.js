import * as T from 'three';

export const isSeatFinish = (name) => name.endsWith('Wood') || (name !== 'Fabric' && name.endsWith('Fabric'));

export function seatFinish(s) {
  const fabric = s.name.endsWith('Fabric');
  const m = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    roughness: s.rough,
    metalness: s.metal,
    side: T.DoubleSide,
  });
  m.customProgramCacheKey = () => (fabric ? 'kyushu-fabric' : 'kyushu-timber');
  m.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec3 vSeat;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvSeat=position;');
    const textile = `
      // Small stylised four-petal flowers on a staggered brocade repeat.
      // Fold the motif and the fine threads into the base tint in the distance.
      vec2 uv=vec2(vSeat.y,vSeat.z+vSeat.x*0.82)*26.;
      uv=mat2(.857,.515,-.515,.857)*uv;
      vec2 pixel=fwidth(uv);
      float sharp=1.-smoothstep(.17,.77,max(pixel.x,pixel.y));
      uv.x+=.5*floor(uv.y);
      vec2 d=fract(uv)-.5;
      vec2 cell=abs(d);
      float flower=length(vec2(min(cell.x,cell.y)*1.49,max(cell.x,cell.y)-.234));
      float petal=1.-smoothstep(.128,.208,flower);
      float spot=1.-smoothstep(.048,.101,length(d));
      float linen=sin(uv.x*97.)*sin(uv.y*120.)*(1.-smoothstep(.011,.066,pixel.x+pixel.y));
      float thread=.086+.078*(sin(uv.x*4.)*sin(uv.y*4.));
      float sprig=1.-smoothstep(.02,.094,abs(length(d-.5)-.47));
      vec3 yarn=vec3(.387,.263,.125);
      float figure=mix(.117,clamp(petal*(.164+thread)+spot*.342+.14*sprig,0.,.612),sharp);
      diffuseColor.rgb=mix(diffuseColor.rgb,yarn,figure)*(.92+.184*linen);
      diffuseColor.rgb*=.72+.28*smoothstep(-.122,.244,vSeat.z);
    `;
    const timber = `
      float seed=vSeat.z+vSeat.x*.27;
      float line=vSeat.y*282.+sin(7.*seed+vSeat.y*5.)*1.48+sin(vSeat.y*49.+seed*3.)*1.164;
      float fade=1.-smoothstep(.26,2.9,fwidth(line));
      float grain=.067*sin(line)+.035*sin(line*2.36+sin(2.3*seed));
      float patina=.80+.046*cos(6.8*seed+vSeat.y*8.);
      diffuseColor.rgb*=patina+fade*grain;
      if(vSeat.z<1.) diffuseColor.rgb*=.72+.28*smoothstep(-.05,.494,vSeat.z);
    `;
    shader.fragmentShader =
      'varying vec3 vSeat;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        '#include <color_fragment>\n' + (fabric ? textile : timber),
      );
  };
  return m;
}

// Matrices are local to the coach. Moving along a railway, even around
// bends, never requires uploading 392 separate seat poses every frame.
export function swivels(car, meshes) {
  const { seats, pivot, rows } = car;
  const count = seats.length / 4;
  const master = meshes[0];
  const pose = new T.Matrix4();
  const scale = car.deckRows && new T.Vector3(1, car.width, 1);
  const pairs = Array.from({ length: count }, (_, i) => {
    const x = seats[4 * i],
      y = seats[4 * i + 1],
      z = seats[4 * i + 2],
      // T1 starts with its short end saloons. The ten pairs on each
      // side of a deck are consecutive, with one lower pair omitted.
      row = car.deckRows ? Math.round((x + 10) / 0.97 + 4.5) : Math.floor(i / 4);
    // Cars 1 and 5 finish with individual window seats and clear aisle bays.
    const single = !car.deckRows && row === rows - 1 && count < 4 * rows;
    return { x, y, z, index: (row & 1) * 16, center: single ? y : Math.sign(y) * pivot };
  });
  return (frames) => {
    for (let i = 0; i < count; i++) {
      const { x, y, z, index, center } = pairs[i];
      const d = y - center;
      pose.fromArray(frames, index);
      // As the corner passes the wall, a short transverse slide
      // pulls the pair into the aisle. Return over the same pedestal.
      const slide = scale ? 0.098 * Math.sign(center) * Math.abs(frames[index + 1]) : 0;
      if (scale) pose.scale(scale);
      pose.setPosition(x + frames[index + 4] * d, center + frames[index + 5] * d - slide, z);
      master.setMatrixAt(i, pose);
    }
    master.instanceMatrix.needsUpdate = true;
    // Include the full turning radius without rescanning all the
    // geometry on intermediate frames.
    for (const group of meshes)
      if (!group.boundingSphere) {
        group.computeBoundingSphere();
        group.boundingSphere.radius += 1.22;
      }
  };
}
