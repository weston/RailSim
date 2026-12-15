import * as T from 'three';
import { Sculpt } from './sculpt.js';
import { swivels } from './tsubame.js';

export function weave(s, series) {
  const cloth = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    side: T.DoubleSide,
    metalness: s.metal,
    roughness: s.rough,
  });
  const sun = s.name === 'SafflowerWeave';
  const green = s.name === 'RiverWeave';
  const twill = series === 'E5' && s.name === 'CharcoalWeave';
  const diamond = series === 'E5' && s.name === 'CocoaWeave';
  cloth.customProgramCacheKey = () =>
    'mini/' + (sun ? 'safflower' : green ? 'river' : twill ? 'twill' : diamond ? 'diamond' : 'dots');
  cloth.onBeforeCompile = (shader) => {
    // Local chair coordinates keep the weave fixed as the car travels.
    shader.vertexShader =
      'varying vec3 vTuft;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvTuft=position;');
    const paint = sun
      ? `
        // Red seat pans, orange backs, almost yellow headrests.
        float t=smoothstep(-.064,.78,vTuft.z);
        diffuseColor.rgb=mix(vec3(.482,.006,.008),vec3(1.,.151,.004),smoothstep(.04,.55,t));
        diffuseColor.rgb=mix(diffuseColor.rgb,vec3(1.,.724,.013),smoothstep(.46,1.,t));
        `
      : green
        ? `
          float r = vTuft.z-vTuft.x;
          float wave=sin(44.*r+sin(23.*vTuft.y))*sin(109.*r);
          diffuseColor.rgb*=.94+.079*wave+.092*cos(35.*vTuft.y);
          `
        : twill || diamond
          ? `
          vec2 q=vec2(vTuft.y+vTuft.x*.22,vTuft.z-vTuft.x)*${twill ? 'vec2(68.,43.)' : 'vec2(37.,28.)'};
          float loom=1.-smoothstep(.11,.7,length(fwidth(q)));
          float thread=${twill ? 'cos(6.28318*(q.x+abs(fract(q.y)-.5)))' : 'cos(6.28318*q.x)*cos(6.28318*q.y)'};
          diffuseColor.rgb*=1.+${twill ? '.168' : '.108'}*loom*thread;
         `
          : '';
    shader.fragmentShader =
      'varying vec3 vTuft;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
        #include <color_fragment>
        ${paint}
        vec2 uv=vec2(vTuft.y+vTuft.x*.22,vTuft.z-vTuft.x)*vec2(92.,56.);
        float fade=1.-smoothstep(.11,.74,length(fwidth(uv)));
        uv.x+=.5*floor(uv.y);
        vec2 grid=fract(uv)-.5;
        float dotStitch=1.-smoothstep(.053,.221,length(grid));
        diffuseColor.rgb+=vec3(.057,.049,.036)*fade*dotStitch;
        diffuseColor.rgb*=.95+.051*fade*cos(grid.x*6.28318);
      `,
      );
  };
  return cloth;
}

// At a distance only the top half of each chair is visible through
// the window. Keep the seat's colours, shape and exact transform,
// but draw an entire car's seats as a single instanced mesh.
const fabrics = {
  500: [
    ['LilacWeave', 'Console', 'Porcelain'],
    ['IndigoWeave', 'Plaster', 'Porcelain'],
    ['IvoryWeave', 'Iron', 'Porcelain'],
    ['SandWeave', 'CherryWood', 'Porcelain'],
  ],
  // Upholstery, seat shell and head cloth, using the model palette.
  800: [
    ['MossFabric', 'CherryWood', 'Plaster'],
    ['VioletFabric', 'PersimmonWood', 'Plaster'],
    ['RedFabric', 'CamphorWood', 'Plaster'],
  ],
  E3: [
    ['CharcoalWeave', 'Console', 'Tactile'],
    ['PlumWeave', 'Iron', 'Plaster'],
  ],
  E5: [
    ['CocoaWeave', 'Plaster', 'Linen'],
    ['CharcoalWeave', 'Plaster', 'Linen'],
  ],
  E6: [
    ['CocoaWeave', 'Console', 'CabMist'],
    ['GoldWeave', 'Linen', 'Plaster'],
  ],
  E8: [
    ['RiverWeave', 'Console', 'Linen'],
    ['SafflowerWeave', 'CabSlate', 'SafflowerWeave'],
  ],
};

function distantChair(series, variant, finishes) {
  const s = new Sculpt();
  const tsubame = series === '800',
    old = series === 'E3';
  const green = variant === 0 && !tsubame && series !== '500' && series !== '500W';
  const safflower = series === 'E8' && !green;
  const [cloth, shell, linen] = fabrics[series === '500W' ? '500' : series][variant].map(
    (name) => finishes[name],
  );
  const base = old ? finishes.CharcoalWeave : safflower ? 0xbb1419 : cloth;
  const head =
    green && series !== 'E8' && series !== 'E5' ? finishes.CharcoalWeave : safflower ? 0xffdb25 : cloth;
  const cover = safflower ? head : linen;
  s.box([0.054, 0, -0.062], [0.435, 0.478, 0.135], base);
  s.box([-0.202, 0, 0.296], [0.045, 0.481, 0.875], shell, 0, -0.13);
  s.box([-0.131, 0, 0.219], [0.142, 0.473, 0.692], cloth, 0, -0.13);
  s.box([-0.171, 0, 0.69], [0.161, 0.483, 0.26], head, 0, -0.13);
  for (const k of [-1, 1]) {
    s.box(
      [0.021, k * 0.254, 0.17],
      [0.392, 0.047, 0.061],
      series === 'E5' ? finishes.Console : green && !old ? finishes.Oak : shell,
    );
    if (!tsubame) s.box([-0.108, k * 0.24, 0.652], [0.145, 0.066, 0.275], head, 0, -0.13);
  }
  s.box(
    [old || tsubame ? -0.091 : -0.045, 0, 0.662],
    [old || tsubame ? 0.051 : 0.134, 0.293, 0.218],
    cover,
    0,
    -0.13,
  );
  if (green) s.box([0.246, 0, -0.28], [0.104, 0.463, 0.29], base);
  return s.finish();
}

function placeRows(car, master) {
  const matrix = new T.Matrix4(),
    scale = new T.Vector3(1, car.width, 1);
  const { seats } = car;
  for (let i = 0; i < seats.length; i += 4) {
    matrix.makeRotationZ(seats[i + 3]);
    matrix.scale(scale);
    matrix.setPosition(seats[i], seats[i + 1], seats[i + 2]);
    master.setMatrixAt(i / 4, matrix);
  }
}

// Shared by the tour and ride. Swivels, doors and the passing service
// use the same body transform in both levels of detail.
export function chairRows(series, surfaces, build, dispose, light) {
  const templates = new Map(),
    silhouettes = new Map(),
    targets = [];
  let mat, finishes;
  const location = new T.Vector3(),
    heading = new T.Vector3();
  return {
    fit(car, body, index) {
      const parts = car.chair ?? car.swivel;
      if (!parts) return;
      if (!mat) {
        mat = new T.MeshStandardMaterial({
          name: 'Distant seats',
          vertexColors: true,
          roughness: 0.76,
          side: T.DoubleSide,
        });
        light?.(mat);
        dispose(mat);
        finishes = Object.fromEntries(surfaces.map(({ name, rgb }) => [name, rgb]));
      }
      if (!templates.has(parts)) templates.set(parts, build(parts));
      const template = templates.get(parts);
      const count = car.seats.length / 4;
      const near = new T.Group();
      const meshes = template.children.map(({ geometry, material, castShadow }) => {
        const m = new T.InstancedMesh(geometry, material, count);
        m.castShadow = castShadow;
        m.receiveShadow = true;
        near.add(m);
        return m;
      });
      const variant = car.style ?? (car.swivel ? [0, 1, 2, 0, 2, 1][index] : Math.min(1, index));
      if (!silhouettes.has(variant)) silhouettes.set(variant, distantChair(series, variant, finishes));
      const far = new T.InstancedMesh(silhouettes.get(variant), mat, count);
      far.receiveShadow = true;
      far.castShadow = true;
      body.add(near, far);
      meshes.push(far);
      for (const m of meshes) {
        m.instanceMatrix = meshes[0].instanceMatrix;
        dispose(m);
      }
      const first = car.seats[0],
        last = car.seats[car.seats.length - 4];
      targets.push({ body, near, far, index, mid: (first + last) / 2, half: Math.abs(first - last) / 2 });
      if (car.swivel) return swivels(car, meshes);
      placeRows(car, meshes[0]);
    },
    update(eye, compact, interior = -1) {
      let changed = false;
      for (const { body, near, far, index, mid, half } of targets) {
        // Measure from the closest row, even as this car rotates
        // independently on a bend. Hysteresis avoids flicker at the seam.
        location.set(mid, 0, 2.17).applyMatrix4(body.matrix);
        heading.setFromMatrixColumn(body.matrix, 0);
        location.addScaledVector(
          heading,
          T.MathUtils.clamp(heading.dot(eye) - heading.dot(location), -half, half),
        );
        const distance = location.distanceTo(eye);
        const high = interior === index || distance < (compact ? 12 : 19) + (near.visible ? 2 : 0);
        const low = !high && distance < 190;
        changed ||= near.visible !== high || far.visible !== low;
        near.visible = high;
        far.visible = low;
      }
      return changed;
    },
  };
}

// Two blinds per window row. The spring roller is fixed in the roof.
// Scale about its lower lip as the blind winds down. A single transform
// per car keeps the bottom rails level even during an interrupted move.
export function windowBlinds(cars, coaches, body, code, trash) {
  const cloth = new T.MeshStandardMaterial({ color: 0xdfd7c6, roughness: 0.83 });
  cloth.name = 'Sun blind';
  cloth.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec2 vScreen;\n' +
      shader.vertexShader.replace(
        '#include <uv_vertex>',
        '#include <uv_vertex>\nvScreen=vec2(uv.x,1.+position.z/.75);',
      );
    shader.fragmentShader =
      'varying vec2 vScreen;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      float mesh=1.-smoothstep(.21,.67,fwidth(vScreen.x)*116.);
      diffuseColor.rgb*=.98+mesh*.05*cos(vScreen.x*719.);
      float edge=smoothstep(.021,.03,vScreen.y);
      diffuseColor.rgb*=mix(vec3(.315,.291,.222),vec3(1.),edge);
      if(vScreen.y<.063 && abs(vScreen.x-.5)<.112)diffuseColor.rgb*=.54;
    `,
      );
  };
  const old = code === 'E3';
  const panel = new T.BoxGeometry(old ? 0.757 : 0.711, 0.009, 0.75);
  panel.translate(0, 0, -0.375);
  trash.add(panel);
  trash.add(cloth);
  const shades = cars.map((car, i) => {
    const mesh = new T.InstancedMesh(panel, cloth, 2 * car.rows);
    const frame = new T.Matrix4();
    mesh.position.z = 3.01;
    mesh.receiveShadow = true;
    mesh.castShadow = true;
    for (let j = 0; j < car.rows; j++) {
      const d = car.start + (j + 0.5) * car.pitch;
      const x = i === cars.length - 1 ? d - body : -d;
      for (let side = 0; side < 2; side++)
        mesh.setMatrixAt(2 * j + side, frame.makeTranslation(x, (side ? 1 : -1) * 1.577 * car.width, 0));
    }
    coaches[i].body.add(mesh);
    trash.add(mesh);
    return mesh;
  });
  return (fraction) => {
    const t = fraction * fraction * (3 - 2 * fraction);
    for (const shade of shades) {
      shade.visible = t > 0.001;
      shade.scale.z = Math.max(t, 0.001);
    }
  };
}
