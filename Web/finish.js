import * as T from 'three';
import { raining } from './weather.js';

// Cabinet veneers run along the car, with a vertical cut on the end
// walls. Sample in vehicle coordinates so the grain stays on the panels
// if a seat turns or the camera moves. Filter the fine pores at distance.
export function veneer(s) {
  const wood = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    roughness: s.rough,
    metalness: s.metal,
    side: T.DoubleSide,
  });
  wood.customProgramCacheKey = () => 'veneer';
  wood.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec3 vBoard;\n' +
      shader.vertexShader.replace(
        '#include <begin_vertex>',
        `
      #include <begin_vertex>
      vec3 axis=abs(normal);
      vec2 sheet=axis.z>.69?position.xy:axis.y>.69?position.xz:position.zy;
      vBoard=vec3(sheet,position.z);
    `,
      );
    shader.fragmentShader =
      'varying vec3 vBoard;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      {
        float u=vBoard.x,v=vBoard.y;
        float board=floor(v*4.37);
        float slope=v+.0036*sin(8.*u+board*1.073+2.37*v)+.0018*sin(4.37*u-23.*v);
        float ripple=138.*slope+3.95*cos(16.*slope+2.*u)+.39*cos(97.*slope-8.1*u);
        float curl=.061*cos(ripple)+.043*sin(2.071*ripple)+.046*cos(2.38*ripple);
        float pores=.052*sin(8.*ripple+4.*u+1.7*sin(1.317*ripple))+.061*cos(12.1*ripple+7.*u);
        float grain=.036*sin(73.953*board)+curl*(1.-smoothstep(.518,3.5,fwidth(ripple)))
          +pores*(1.-smoothstep(.049,.376,fwidth(ripple)));
        float foot=.717+.283*smoothstep(1.139,2.187,vBoard.z);
        diffuseColor.rgb*=foot*(.961+grain);
      }
    `,
      );
  };
  return wood;
}

// A single mast can occupy just one column in the small reflection
// and fill a whole section of the glass. Four bilinear samples half a
// texel to either side of the ray share that edge. The offsets work on
// every face without selecting an axis or rendering the scene again.
const glassReflection = `
  uniform float uFootprint;
  vec3 landscapeReflection(vec3 ray) {
    if(uFootprint==0. || uReflection==0.) return textureCube(uLocal,ray).rgb;
    vec3 m=abs(ray);
    float r=uFootprint*max(m.x,max(m.y,m.z));
    return .25*(
      textureCube(uLocal,ray+vec3( r, r, r)).rgb+
      textureCube(uLocal,ray+vec3(-r,-r, r)).rgb+
      textureCube(uLocal,ray+vec3( r,-r,-r)).rgb+
      textureCube(uLocal,ray+vec3(-r, r,-r)).rgb
    );
  }
`;

// Paint sees the local platform, canopy, buildings and tree line. Update one
// small face at a time and never include the train that owns the probe. The
// sky HDR continues to supply diffuse lighting and rough reflections.
export function rollingStock(renderer, scene) {
  const probe = new T.WebGLCubeRenderTarget(192, { generateMipmaps: false });
  const cube = new T.CubeCamera(0.5, 185, probe);
  cube.coordinateSystem = renderer.coordinateSystem;
  cube.updateCoordinateSystem();
  const cabin = { value: probe.texture },
    weight = { value: 0 },
    footprint = { value: 0 },
    lamps = { value: 0 },
    wet = { value: 0 };
  let face = 0,
    ready = false,
    last = -Infinity,
    weather = '',
    shadowCell,
    scenery,
    active;
  const location = new T.Vector3();
  const coatingPass = { value: 1 };
  const fireTime = { value: 0 };
  // Reflected scenery compiles a separate linear-output program. A train
  // can travel for kilometres before the first city enters a cube face.
  // The first load waits for linking. A later wetland ticket only
  // queues its extra programs and warms them over the opening frames.
  function prime(samples, wait = true) {
    const target = renderer.getRenderTarget();
    try {
      renderer.setRenderTarget(probe, 0);
      if (wait) return renderer.compileAsync(samples, cube.children[0], scene);
      renderer.compile(samples, cube.children[0], scene);
    } finally {
      renderer.setRenderTarget(target);
    }
  }
  function capture(compact, t, train, s) {
    fireTime.value = t;
    footprint.value = s.shift?.scenery && !compact ? 1 / probe.width : 0;
    coatingPass.value = s.shift?.install?.coating ?? 1;
    wet.value = raining(s.shift) ? 1 : 0;
    lamps.value = s.shift?.sky === 2 ? 1 : s.shift?.sky === 1 ? 0.21 : 0;
    const near =
      s.office || s.editing || s.view === 3 || s.view === 4 || s.view === 6 || (s.view === 0 && !s.onboard);
    if (!train || !near || compact) {
      weight.value = 0;
      return;
    }
    const cell = Math.floor(s.position / 160);
    // Crossing a bridge or a portal on the same short ticket doesn't
    // invalidate the reflection. Keep the last view in the glass while
    // the six new faces arrive, so it never goes dark for six frames.
    const structure = s.shift?.scenery ? 'short' : (s.shift?.profile[cell]?.[2] ?? 0);
    const key = (s.shift?.sky ?? 0) + '/' + structure;
    // A new short ride can reuse the same train, weather and local
    // coordinates. Never keep half a cube of the previous landscape
    // (or a reflected passing service) in its windscreen.
    if (active !== train || weather !== key || scenery !== s.shift?.scenery) {
      scenery = s.shift?.scenery;
      weather = key;
      face = 0;
      active = train;
      ready = false;
      shadowCell = undefined;
    }
    // The reflection borrows the main camera's shadow map. At boarding
    // or after a 160 m origin shift it still describes the old scenery.
    // Let the normal frame refresh it before drawing the next cube face.
    if (scenery && shadowCell !== cell) {
      shadowCell = cell;
      weight.value = ready ? 1 : 0;
      return;
    }
    const focus = train.focus();
    if (!face) {
      if (ready && location.distanceTo(focus) < 9 && t - last < 1) {
        weight.value = 1;
        return;
      }
      location.copy(focus);
    }
    // The floating rail origin can change partway through six faces.
    cube.position.copy(focus);
    cube.updateMatrixWorld();
    const shadows = renderer.shadowMap.autoUpdate;
    const target = renderer.getRenderTarget();
    try {
      renderer.shadowMap.autoUpdate = false;
      renderer.setRenderTarget(probe, face);
      renderer.render(scene, cube.children[face]);
    } finally {
      renderer.setRenderTarget(target);
      renderer.shadowMap.autoUpdate = shadows;
    }
    if (++face === 6) {
      last = t;
      ready = true;
      face = 0;
    }
    weight.value = ready ? 1 : 0;
  }

  // Moving embers behind the steam locomotive's iron doors. The rising
  // pattern uses the paused ride clock, so it never wakes an idle viewer.
  function hearth(s) {
    const casting = s.name === 'FireDoor';
    const m = casting
      ? new T.MeshStandardMaterial({
          name: s.name,
          color: s.rgb,
          metalness: s.metal,
          roughness: s.rough,
          side: T.DoubleSide,
        })
      : new T.MeshBasicMaterial({ name: s.name, toneMapped: false, side: T.DoubleSide });
    m.customProgramCacheKey = () => s.name;
    m.onBeforeCompile = (shader) => {
      shader.uniforms.uHearth = fireTime;
      shader.vertexShader =
        'varying vec2 vCoal;\n' +
        shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvCoal=position.yz;');
      shader.fragmentShader =
        'varying vec2 vCoal; uniform float uHearth;\n' +
        shader.fragmentShader.replace(
          '#include <opaque_fragment>',
          `
          float y = vCoal.y - 1.814;
          float v = y * 32. - uHearth * 3.88;
          float u = vCoal.x * 83. + 2.25 * sin(v * .41) + 1.8 * sin(1.2 * uHearth + y * 24.);
          float heat = .53 + .23 * cos(u + sin(v)) + .19 * sin(v * 1.91 - u * .42) + .11 * cos(u * 1.74 + v);
          heat += .14 * cos(y * 9.2) - .19 * smoothstep(.09, .26, abs(y));
          ${
            casting
              ? `
          vec2 p = vec2(abs(vCoal.x)-.044, y);
          float gap = max(0., p.x) * 17.;
          float rim = (1. - smoothstep(.235, .355, abs(y))) / (1. + gap*gap);
          // Each casting has a row of four round draught holes.
          float a = clamp(floor(atan(p.y, max(p.x,.0001))/.619)+.5,-1.5,1.5)*.619;
          vec2 hole = p - .223*vec2(cos(a),sin(a));
          float vents = 1. - smoothstep(.012,.069,length(hole));
          float grain = fract(52.983 * fract(dot(floor(p*630.), vec2(.06711,.00584))));
          outgoingLight *= (.81 + .22*grain) * (1.-.33*smoothstep(.261,.338,length(p)));
          outgoingLight += vec3(.47,.071,.01)*(.71+.34*heat)*(.64*rim+.41*vents);
          `
              : `
          outgoingLight = mix(vec3(.36,.012,.001), vec3(1.,.173,.007), smoothstep(.02,.46,heat));
          outgoingLight = mix(outgoingLight, vec3(1.,.928,.442), smoothstep(.37,1.,heat));
          `
          }
          #include <opaque_fragment>
          `,
        );
    };
    return m;
  }
  function finish(s, steam = false, series = '') {
    const window = s.name === 'Glass',
      plum = series === 'E233' && s.name === 'Carmine',
      cloth = s.name === 'Fabric' || plum,
      osaka = cloth && series === '323',
      green = cloth && series === 'E235',
      fleck = cloth && series === 'E233',
      dusk = series === 'Ginga' ? ['Body', 'Indigo', 'CabBlue', 'Safflower'].indexOf(s.name) : -1,
      safflower = dusk < 0 && s.name === 'Safflower',
      panel = dusk >= 0 || safflower || s.name === 'Paint' || s.name === 'Ribbon' || s.name === 'Body';
    const coating = window ? 0.91 : cloth ? 0 : s.name === 'Zinc' ? 0.13 : steam ? 0.28 : 0.64;
    const m = new T.MeshPhysicalMaterial({
      name: plum ? 'Plum' : s.name,
      color: window ? 0x195363 : s.rgb,
      side: T.DoubleSide,
      roughness: window ? 0.097 : s.rough,
      metalness: window ? 0.32 : s.metal,
      clearcoat: coating,
      clearcoatRoughness: window ? 0.062 : steam ? 0.29 : 0.128,
      transparent: window,
      opacity: window ? 0.71 : 1,
      depthWrite: !window,
      sheen: cloth ? 0.56 : 0,
      sheenColor: cloth ? 0xb3bed1 : 0x000000,
      sheenRoughness: 0.83,
    });
    if (window) m.forceSinglePass = true;
    // The body, nose and stripes use the same coating, reflections and
    // assembly sweep. Each finish keeps its own colour and metalness.
    const key =
      dusk >= 0
        ? 'Galaxy'
        : panel && !safflower
          ? 'Paint'
          : osaka
            ? 'osaka'
            : green
              ? 'lime'
              : fleck
                ? 'fleck'
                : s.name;
    m.customProgramCacheKey = () => 'car/' + key + (steam ? '/steam' : '');
    m.onBeforeCompile = (shader) => {
      Object.assign(shader.uniforms, { uLocal: cabin, uReflection: weight, uRaining: wet });
      if (window) {
        // Negative U belongs to the passenger panes only. Keep the
        // headlights, cab glass and driver view independent of the saloon.
        shader.uniforms.uFootprint = footprint;
        shader.uniforms.uLamps = lamps;
        shader.vertexShader =
          'varying vec2 vPane;\n' +
          shader.vertexShader.replace('#include <uv_vertex>', '#include <uv_vertex>\nvPane = uv;');
        shader.fragmentShader = 'varying vec2 vPane;uniform float uLamps;\n' + shader.fragmentShader;
      }
      if (dusk >= 0) {
        // Use local coordinates on the moving doors as well as the car
        // sides. Matched stops at the gangways carry the blue across joints.
        const blue = [0x1483d8, 0x1068bb, 0x164f91, 0x18386d, 0x172849];
        shader.uniforms.uDawn = { value: new T.Color(blue[dusk]) };
        shader.uniforms.uDusk = { value: new T.Color(blue[dusk + 1]) };
        shader.fragmentShader =
          'uniform vec3 uDawn, uDusk;\n' +
          shader.fragmentShader.replace(
            '#include <color_fragment>',
            'diffuseColor.rgb=mix(uDawn,uDusk,clamp(-vRail.x/19.5,0.,1.));\n#include <color_fragment>',
          );
      }
      if (safflower) {
        // The brush follows the E3's two ribbons at different rates.
        // Mirrored tail panels retain the same red-to-yellow transition.
        shader.uniforms.uGold = { value: new T.Color(0xf69923) };
        shader.vertexShader =
          'varying float vGold;\n' +
          shader.vertexShader.replace('#include <uv_vertex>', '#include <uv_vertex>\nvGold = uv.x;');
        shader.fragmentShader =
          'varying float vGold; uniform vec3 uGold;\n' +
          shader.fragmentShader.replace(
            '#include <color_fragment>',
            'diffuseColor.rgb = mix(diffuseColor.rgb, uGold, vGold);\n#include <color_fragment>',
          );
      }
      if (panel) {
        shader.uniforms.uCoat = coatingPass;
        shader.fragmentShader =
          'uniform float uCoat;\n' +
          shader.fragmentShader.replace(
            '#include <color_fragment>',
            `
          #include <color_fragment>
          if(uCoat<1.) {
            float stripe=sin(vRail.z*84.)*.022+sin(vRail.x*12.)*.013;
            vec3 bare=vec3(.381,.406,.423)+stripe;
            float sweep=abs(vRail.x)+2.+vRail.z*.29-uCoat*33.;
            diffuseColor.rgb=mix(diffuseColor.rgb,bare,smoothstep(-1.,.46,sweep));
          }
        `,
          );
      }
      shader.vertexShader =
        'varying vec3 vRail;\n' +
        shader.vertexShader.replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        vRail=position;
      `,
        );
      const paint = `
        vec3 reflected=inverseTransformDirection(reflect(-normalize(vViewPosition),normal),viewMatrix);
        float edge=pow(1.-max(0.,dot(normalize(vViewPosition),normal)),3.);
        vec3 reflection=${window ? 'landscapeReflection(reflected)' : 'textureCube(uLocal,reflected).rgb'};
        float occlusion=1.-smoothstep(.15,1.17,vRail.z);
        float film=(1.+.34*uRaining)*uReflection;
        ${
          window
            ? `
          outgoingLight=mix(outgoingLight*.26,reflection*vec3(.285,.439,.468),(.32+.52*edge)*film);
          diffuseColor.a=clamp(.789+edge*.177,.79,.98);
          if(vPane.x < -2.5) {
            outgoingLight=mix(outgoingLight,vec3(.482,.526,.511),.75);
            diffuseColor.a=.38;
          } else if(uLamps>0. && vPane.x<0.) {
            vec3 temp=mix(vec3(.77,.91,1.),vec3(1.,.636,.312),-vPane.x-1.);
            float glow=uLamps*(1.-.72*edge);
            float ceiling=smoothstep(.24,1.,vPane.y);
            float shade=.83+.17*cos(vRail.x*2.821);
            outgoingLight+=temp*glow*shade*(.156+.55*ceiling);
            diffuseColor.a-=glow*.353;
          }
          // In the shop, a visitor standing inside sees the studio
          // through the panes with much less exterior reflection.
          if(vPane.x<0.) diffuseColor.a*=opacity/.71;
        `
            : `
          float lines=.54+.39*sin(vRail.x*.92)+.067*sin(vRail.x*31.14);
          outgoingLight=mix(outgoingLight,reflection,(.062+.174*edge)*film*${steam ? '.24' : '1.'});
          outgoingLight*=1.-occlusion*(.68+.087*lines);
          outgoingLight*=1.-.13*(1.-smoothstep(.13,1.36,vRail.z))*lines*vec3(.29,.48,.67);
        `
        }
      `;
      shader.fragmentShader =
        'varying vec3 vRail;\nuniform samplerCube uLocal;\nuniform float uReflection,uRaining;\n' +
        (window ? glassReflection : '') +
        shader.fragmentShader.replace(
          '#include <opaque_fragment>',
          (cloth
            ? `
          vec2 section=(vRail.xz+vec2(vRail.y*.31,vRail.y))*885.;
          float mask=1.-smoothstep(.5,2.4,max(fwidth(section.x),fwidth(section.y)));
          outgoingLight*=.978+.096*sin(section.x)*cos(section.y)*mask;
          ${
            osaka
              ? `
          // Woven runners on alternating rows of green moquette. Use the
          // bench's curved section as the vertical axis across base and back.
          vec2 yarn=vec2(vRail.x,abs(vRail.y)+vRail.z-1.2)*vec2(8.1,7.4);
          float fade=1.-smoothstep(.15,.96,max(fwidth(yarn.x),fwidth(yarn.y)));
          yarn.x+=.51*floor(yarn.y);
          float dye=mod(floor(yarn.x)+floor(yarn.y)*3.,5.);
          vec2 p=fract(yarn)-.5;
          p.x+=p.y*.31;
          float head=length(p-vec2(-.043,.213))-.061;
          float line=max(length(vec2(p.x-.018,p.y*1.8))-.165,abs(p.y)-.069);
          float foot=length(vec2(abs(p.x)-.086,p.y+.116)*vec2(1.,.4))-.039;
          float yarnMask=1.-smoothstep(-.021,.021,min(head,min(line,foot)));
          vec3 ink=dye<1.?vec3(.046,.28,.69):dye<2.?vec3(.92,.57,.07):dye<3.?vec3(.8,.052,.047):dye<4.?vec3(.37,.62,.16):vec3(.06,.41,.315);
          outgoingLight = mix(outgoingLight,ink*(.21+2.5*outgoingLight.g),yarnMask*fade);
          `
              : green
                ? `
          vec2 cloth=vec2(vRail.x*62.,vRail.z*51.);
          vec2 bias=vec2(cloth.x+cloth.y,cloth.x-cloth.y);
          vec2 check=abs(fract(bias)-.5);
          float thread=1.-smoothstep(.11,.79,max(fwidth(cloth.x),fwidth(cloth.y)));
          float dots=smoothstep(.186,.244,max(check.x,check.y));
          outgoingLight*=vec3(.93,1.05,.714)*(.92+.327*thread*(dots-.63));
          `
                : fleck
                  ? `
          // Short coloured tufts woven in alternating diamond rows.
          // Sampling in coach space anchors the pattern to moving seats.
          vec2 yarn = vec2(vRail.y-.213*vRail.x, vRail.z+vRail.x*.54);
          float close = 1.-smoothstep(.002,.011,max(fwidth(yarn.x),fwidth(yarn.y)));
          vec2 lattice=vec2(yarn.x+yarn.y,yarn.y-yarn.x)*49.;
          vec2 a=floor(lattice);
          vec2 b=fract(lattice)-.5;
          float seed=fract(sin(dot(a,vec2(34.23,5.143)))*479.43);
          float tuft=1.-smoothstep(.19,.57,length(b));
          float glint=sin(316.*yarn.y+17.*cos(yarn.x*64.))*cos(yarn.x*152.);
          float dye=tuft*(seed-.5)*.77+glint*.126;
          float fold= .937+.063*cos(45.*yarn.x+16.*sin(yarn.y*13.));
          outgoingLight*=fold*(.786+.89*close*dye);
          outgoingLight+=vec3(.029,.033,.049)*tuft*step(.63,seed)*close;
          `
                  : ''
          }
        `
            : paint) + '\n#include <opaque_fragment>',
        );
    };
    return m;
  }

  function saloon(base, code, length) {
    const floor = base.name === 'Carpet';
    const kyushu = code === '800' && floor;
    const river = code === 'E8' && floor;
    const akita = code === 'E6' && floor;
    const grand = code === '100';
    const city = ['E235', 'E233', 'Chuo', '323'].includes(code);
    const m = base.clone();
    const offset = ['E5', 'H5'].includes(code) || (code === 'N700S' && length < 27) ? 0.255 : 0;
    if (kyushu) {
      m.color.setHex(0xc7b48f);
      m.roughness = 0.637;
    }
    if (floor && offset) m.color.setHex(0x65605d);
    if (river) m.color.setHex(0x914735);
    if (akita) m.color.setHex(0x423e4e);
    if (floor && code === 'E3') m.color.setHex(0x865e3f);
    if (floor && city) {
      m.color.setHex(0x676c70);
      m.roughness = 0.41;
      m.metalness = 0.12;
    }
    m.customProgramCacheKey = () =>
      (floor ? 'aisle' : 'soffit') +
      (kyushu ? '/kyushu' : grand ? '/v9' : city ? '/loop' : river ? '/river' : akita ? '/akita' : '');
    m.onBeforeCompile = (shader) => {
      shader.uniforms.uAisle = { value: offset };
      shader.uniforms.uLength = { value: length };
      shader.vertexShader =
        'varying vec3 vLocal;\n' +
        shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvLocal=position;');
      shader.fragmentShader =
        'varying vec3 vLocal;uniform float uAisle,uLength;\n' +
        shader.fragmentShader.replace(
          '#include <opaque_fragment>',
          (floor
            ? `
          float d=abs(vLocal.y-uAisle);
          float fuzzy=(sin(vLocal.x*971.)*sin(vLocal.y*843.)+.5*cos(vLocal.x*216.))*(1.-smoothstep(.0008,.009,fwidth(vLocal.x)));
          float aisle=1.-smoothstep(.15,.74,d);
          float pool=.91+.09*cos(vLocal.x*4.3);
          ${
            city
              ? `
          float brushed=1.-smoothstep(.001,.019,fwidth(vLocal.x));
          float dapple=fract(sin(dot(floor(vLocal.xy*228.),vec2(.167,1.543)))*6553.)-.5;
          aisle=.71-.44*smoothstep(.48,.945,d);
          outgoingLight+=.063*(1.+.479*dapple*brushed)+.087*exp(-8.*abs(d-.54));
          `
              : ''
          }
          outgoingLight=(outgoingLight+vec3(.049,.038,.025))*pool*(.26+.91*aisle+.063*fuzzy);
          ${
            river
              ? `
          // Winding bands inspired by the Mogami River in the aisle.
          float flow=vLocal.y+.029*sin(vLocal.x*3.183)+.013*sin(vLocal.x*7.76);
          float trace=flow+.053*sin(vLocal.x*2.213+flow*6.1);
          float yarn=1.-smoothstep(.002,.036,fwidth(flow));
          float band=cos(trace*32.6)*.08+.096*cos(trace*137.)*yarn;
          outgoingLight*=vec3(1.092,.634,.614)*(.899+band+.391*exp(-17.*trace*trace));
          `
              : akita
                ? `
          float thread=1.-smoothstep(.002,.025,fwidth(vLocal.y));
          outgoingLight*=.794+.107*thread*cos(vLocal.y*271.);
          `
                : ''
          }
          ${
            kyushu
              ? `
          // Narrow strips of dark flooring under the seat frames.
          vec2 tile=vLocal.xy*19.4;
          vec2 grout=abs(fract(tile)-.5),texel=max(fwidth(tile),vec2(.001));
          vec2 joint=1.-smoothstep(vec2(.008),texel+.021,grout);
          vec2 grid=joint*(1.-smoothstep(.1,.49,texel));
          float line=max(grid.x,grid.y);
          float edge=smoothstep(.482,.503,d);
          outgoingLight*=mix(vec3(1.14,1.02,.863),vec3(.217,.142,.121),edge)*(1.-.411*line);
          `
              : ''
          }
          ${
            grand
              ? `
          // Mirrored fronds woven into the upper deck runner. Fade the
          // small details before they alias at the other end of the car.
          float thread=max(fwidth(vLocal.x),fwidth(vLocal.y));
          vec2 weave=vec2(vLocal.x*3.27,abs(vLocal.y)*3.58);
          vec2 cell=fract(weave-vec2(.37*floor(weave.y),0.))-.5;
          vec2 leaf=vec2(.87*cell.y+.49*cell.x,.87*cell.x-.49*cell.y);
          float outline=abs(leaf.y-.062*cos(leaf.x*6.1))+.69*leaf.x*leaf.x;
          float sprig=1.-smoothstep(.173,.198,outline);
          float ribs=.77+.21*cos(72.*(leaf.x-abs(leaf.y)*.81))*(1.-smoothstep(.001,.008,thread));
          float pattern=mix(.135,sprig*ribs,1.-smoothstep(.012,.058,thread));
          vec3 wool=vec3(.53,.29,.236)+pattern*vec3(2.1,1.47,.824);
          if(vLocal.z>2.5) outgoingLight*=wool;
          `
              : ''
          }
        `
            : `
          // Headrest covers use the same linen, in the seat's local
          // frame. Keep the ceiling's warm light off their fabric.
          if (vLocal.z > 1.1) {
          float height=smoothstep(1.41,3.38,vLocal.z);
          float shelf=smoothstep(1.02,1.16,abs(vLocal.y));
          float n=abs(abs(vLocal.y)-.66);
          float light=height*exp(-n*6.2);
          float occlusion=min(abs(vLocal.x),abs(vLocal.x+uLength));
          float shade=1.-.35*(1.-smoothstep(0.,.6,occlusion));
          outgoingLight=outgoingLight*shade*(.39+.22*height-.13*shelf)*vec3(1.,.88,.74)+
             vec3(1.,.77,.53)*shade*(.15+.26*height+light*2.7);
          outgoingLight+=.16*smoothstep(3.13,3.16,vLocal.z)*shelf;
          ${city ? 'outgoingLight*=vec3(.812,.938,1.22);' : ''}
          }
          ${
            grand
              ? `
          // The upper deck has a shallow ceiling with warm strips
          // beside the windows. Keep the cloth on the tables diffuse.
          float upper=smoothstep(3.87,4.,vLocal.z);
          float wash=exp(-abs(abs(vLocal.y)-.98)*8.);
          outgoingLight=mix(outgoingLight,outgoingLight*.37+vec3(.72,.52,.28)*wash,upper);
          outgoingLight*=.72+.28*upper;
          `
              : ''
          }
        `) + '\n#include <opaque_fragment>',
        );
    };
    return m;
  }
  // A low, feathered contact layer is present even when the device has
  // disabled shadow maps. Keep the shadow on the ballast during articulated turns.
  const data = new Uint8Array(512 * 96 * 4);
  for (let y = 0; y < 96; y++)
    for (let x = 0; x < 512; x++) {
      const a = (x + 0.5) / 256 - 1,
        b = (y + 0.5) / 48 - 1;
      const e = Math.max(0, 1 - Math.pow(a, 12) - b * b);
      const inner = Math.max(0, 1 - Math.pow(a, 32) - Math.pow(b * 1.48, 4));
      data.set([4, 7, 12, Math.floor(126 * Math.sqrt(e) + 76 * inner)], 4 * (x + 512 * y));
    }
  const texture = new T.DataTexture(data, 512, 96);
  texture.minFilter = texture.magFilter = T.LinearFilter;
  texture.needsUpdate = true;
  const shadow = new T.MeshBasicMaterial({
    map: texture,
    transparent: true,
    depthWrite: false,
    toneMapped: false,
  });
  function contact(body, length) {
    const foot = new T.Mesh(new T.PlaneGeometry(length + 2.9, 5.26), shadow);
    foot.position.set(-length * 0.5, 0, 0.022);
    foot.renderOrder = 1;
    body.add(foot);
  }
  // Local light scatter on the actual projector centres. All the lenses
  // on one end share a single depth-tested draw. Keep the geometry in
  // the car frame so curves, suspension and the moving origin agree.
  const scatter = new T.ShaderMaterial({
    transparent: true,
    depthWrite: false,
    toneMapped: false,
    blending: T.AdditiveBlending,
    uniforms: { uStrength: { value: 1 } },
    vertexShader: `
      attribute float radius;
      varying vec2 point;
      varying vec3 tint;
      varying float power;
      void main() {
        vec4 p = modelViewMatrix * vec4(position,1.);
        vec3 axis = sign(radius)*normalize(modelViewMatrix[0].xyz);
        float facing = max(0.,dot(axis,normalize(-p.xyz)));
        // A lamp on the far cheek can be behind the hood while the
        // train itself still faces us. Fade the whole patch together.
        float exposed = dot(normalize(normalMatrix*normal),normalize(-p.xyz));
        float distanceToLens = length(p.xyz);
        // A distant lens can shrink below a pixel. Bound its apparent
        // size on small screens and let it die away with distance.
        float physical = radius<0. ? max(.26,-radius*5.1) : radius*5.1;
        float apparent = max(physical, -.032*p.z/projectionMatrix[1][1]);
        power = smoothstep(.04,.43,facing)*(.42+.58*facing*facing);
        power *= smoothstep(.018,.276,exposed);
        power *= (1.-smoothstep(68.,295.,distanceToLens))*smoothstep(.1,.65,distanceToLens);
        power *= min(1., .38 + physical/apparent);
        point = uv;
        tint = radius<0. ? vec3(1.,.056,.012) : vec3(1.,.89,.711);
        // Put the centre just above the curved glass. Closer scenery
        // and other cars still occlude it through the depth buffer.
        p.xyz *= 1.-min(.018,(.012+.48*abs(radius))/max(.1,distanceToLens));
        p.xy += uv*apparent;
        gl_Position = projectionMatrix*p;
      }`,
    fragmentShader: `
      uniform float uStrength;
      varying vec2 point;
      varying vec3 tint;
      varying float power;
      void main(){
        float r = dot(point,point);
        float light = .37*exp(-r*6.)+1.12*exp(-r*37.);
        gl_FragColor = vec4(tint,light*power*uStrength);
      }`,
  });
  function headlamps(body, lenses, rear) {
    const xyz = [],
      uv = [],
      normals = [],
      radii = [],
      indices = [];
    for (let i = 0; i < lenses.length; i += 7) {
      const v = radii.length;
      for (let j = 0; j < 4; j++) {
        xyz.push(lenses[i], lenses[i + 1], lenses[i + 2]);
        radii.push(lenses[i + 3] * (rear ? -1 : 1));
        normals.push(lenses[i + 4], lenses[i + 5], lenses[i + 6]);
      }
      uv.push(-1, -1, 1, -1, 1, 1, -1, 1);
      indices.push(v, v + 1, v + 2, v, v + 2, v + 3);
    }
    const g = new T.BufferGeometry();
    g.setAttribute('position', new T.Float32BufferAttribute(xyz, 3));
    g.setAttribute('normal', new T.Float32BufferAttribute(normals, 3));
    g.setAttribute('uv', new T.Float32BufferAttribute(uv, 2));
    g.setAttribute('radius', new T.Float32BufferAttribute(radii, 1));
    g.setIndex(indices);
    g.computeBoundingSphere();
    g.boundingSphere.radius += 1;
    const lights = new T.Mesh(g, scatter);
    lights.renderOrder = 2;
    lights.visible = false;
    lights.userData.strength = 1;
    lights.userData.direction = rear ? -1 : 1;
    lights.onBeforeRender = () => {
      scatter.uniforms.uStrength.value = lights.userData.strength;
      scatter.uniformsNeedUpdate = true;
    };
    body.add(lights);
    return lights;
  }
  // The camera and the car pose are both in railway coordinates before
  // the root group turns them into Three coordinates. Use the local
  // sight line to skip a whole bank before it reaches the renderer.
  function facesViewer(lights, eye) {
    const m = lights.parent.matrix.elements;
    const x = eye.x - m[12],
      y = eye.y - m[13],
      z = eye.z - m[14];
    const bounds = lights.geometry.boundingSphere;
    const along = x * m[0] + y * m[1] + z * m[2] - bounds.center.x;
    return along * lights.userData.direction > -bounds.radius && Math.abs(along) < 295 + bounds.radius;
  }
  function dispose() {
    scatter.dispose();
    probe.dispose();
    texture.dispose();
    shadow.dispose();
  }
  return { capture, prime, finish, hearth, contact, saloon, headlamps, facesViewer, dispose };
}
