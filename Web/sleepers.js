import * as T from 'three';
import { file } from './files.js';

// The full panorama stays in world space when you turn your head.
// Preview the pass while walking around a train with an observation end.
const views = {
  pagoda: ['pagoda', 'pagoda-moon', 'pagoda-rain'],
  biwa: ['biwa', 'biwa-moon'],
  kuma: ['kuma', 'kuma-moon'],
  kitakami: ['kitakami', 'kitakami-moon'],
  kushiro: ['kushiro', 'kushiro-moon'],
  harbor: ['harbor', 'harbor-moon'],
  beppu: ['beppu', 'beppu-moon'],
  sengan: ['sengan', 'sengan-moon'],
  miyajima: ['miyajima', 'miyajima-moon'],
  sagami: ['sagami', 'sagami-moon'],
  suwa: ['suwa', 'suwa-moon'],
  hills: ['torii', 'moonrise'],
  islands: ['minoura', 'coaster'],
  sunrise: ['dawn', 'twilight'],
};
export function cabinWindows(scene, floor, trash, invalidate, { forward, islands, ocean, pass }) {
  const loader = new T.TextureLoader();
  const maps = new Map();
  // Cylindrical equal-area projection, paired with window-captures.mjs.
  // Share the same sphere across every room. The horizon gets the most
  // detail and the rear windows see the other side of the railway.
  const radius = 26;
  const geometry = new T.SphereGeometry(radius, 96, 56);
  const { position, uv } = geometry.attributes;
  for (let i = 0; i < uv.count; i++) uv.setY(i, 0.5 + (0.5 * position.getY(i)) / radius);
  const sphere = new T.Mesh(
    geometry,
    new T.MeshBasicMaterial({ side: T.BackSide, toneMapped: false, fog: false }),
  );
  let disposed = false;
  sphere.name = 'Window view';
  sphere.visible = false;
  if (ocean) sphere.rotation.y = -0.657;
  scene.add(sphere);
  trash.add(sphere.material);
  trash.add({
    dispose: () => {
      disposed = true;
    },
  });
  return (room, night, eye, rain = false) => {
    const along = forward || (islands && (room?.car == null || room.car === 0 || room.car === 5));
    const location = pass || (ocean ? 'sagami' : along ? 'hills' : islands ? 'islands' : 'sunrise');
    const name = views[location][night ? 1 : rain ? 2 : 0];
    if ((room || pass) && !maps.has(name)) {
      const map = loader.load(file('Art/Spots/' + name + '.webp'), () => {
        if (!disposed) invalidate();
      });
      map.colorSpace = T.SRGBColorSpace;
      map.wrapS = T.RepeatWrapping;
      // Frame the rear lounges on Beppu and Miyajima. On the Sunrise
      // the upstairs berth faces back toward Yokohama's Ferris wheel.
      map.offset.x = ['beppu', 'miyajima'].includes(location) || name === 'twilight' ? 0.5 : 1;
      map.repeat.x = -1;
      maps.set(name, map);
      trash.add(map);
    }
    const map = maps.get(name);
    // Avoid flashing the workshop floor when switching day and night.
    if (room && map?.image) {
      sphere.material.map = map;
      sphere.userData.location = location;
      sphere.material.color.setScalar(night ? 1.24 : 0.96);
    }
    sphere.visible = !!room && sphere.userData.location === location;
    floor.visible = !sphere.visible;
    if (!sphere.visible) return;
    sphere.position.copy(eye);
    // Keep the river and opposite tracks anchored as the viewer moves
    // up and down between two rows of windows in a Max car.
    if (room?.level != null && pass === 'kitakami') sphere.position.y = 2.59;
    if (!along) sphere.position.y -= ocean ? 1.331 : islands ? 1.173 : night ? 3.49 : 1.528;
  };
}

// Mattress coordinates survive the rotated beds in the Twin. The
// other linens carry the occlusion of each individual rolled edge.
// Do not apply the shared ceiling-light strip to the linen sheets.
export function bedLinen(s) {
  const shirt = s.name === 'IvoryWeave';
  const m = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    roughness: 0.886,
    metalness: 0,
    side: T.DoubleSide,
  });
  m.customProgramCacheKey = () => (shirt ? 'night-clothes' : 'cotton');
  m.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec3 vThread; varying vec2 vBed;\n' +
      shader.vertexShader.replace(
        '#include <begin_vertex>',
        '#include <begin_vertex>\nvBed=uv; vThread=position;',
      );
    shader.fragmentShader =
      'varying vec3 vThread; varying vec2 vBed;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      vec2 st=vec2(vThread.x+.817*vThread.z,vThread.y+.421*vThread.z);
      vec2 fibre=st*1303.;
      float width=max(fwidth(st.x),fwidth(st.y));
      float crisp=1.-smoothstep(.0007,.003,width);
      float thread=sin(fibre.x)*sin(fibre.y);
      float weave=.98+.057*thread*crisp;
      float shade=1.;
      if(vBed.x<-4.5){
        shade=clamp(vBed.x+6.,.31,1.04);
        weave*=.94+.054*sin(st.y*91.+st.x*74.)+.029*cos(57.*st.y-81.*st.x);
        ${
          shirt
            ? `
          float stripe=.5+.5*sin((st.y+st.x*.084)*619.);
          diffuseColor.rgb=mix(vec3(.302,.402,.492),vec3(.886,.858,.818),
            .5+(smoothstep(.27,.711,stripe)-.5)*(1.-smoothstep(.003,.01,width)));
        `
            : ''
        }
      } else if(vBed.x< -1.5){
        vec2 p=vBed+vec2(3.,0.);
        vec2 edge=abs(p);
        shade=.71+.29*(1.-smoothstep(.73,1.,max(edge.x,edge.y)));
        // Contact shadow under the stack of folded blankets.
        vec2 box=abs(p-vec2(.574,.011))-vec2(.343,.689);
        float spread=length(max(box,0.));
        shade*=.37+.63*smoothstep(.0,.188,spread);
        float tuck=smoothstep(.42,1.,edge.y);
        weave*=.972+tuck*(.062*cos(81.*p.x+12.*edge.y)+.047*sin(43.*p.x-15.*edge.y));
      }
      diffuseColor.rgb*=weave*shade;
      `,
      );
  };
  return m;
}
