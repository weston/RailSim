import * as T from 'three';

export function weave(s) {
  const cloth = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    side: T.DoubleSide,
    metalness: s.metal,
    roughness: s.rough,
  });
  const sun = s.name === 'SafflowerWeave';
  const green = s.name === 'RiverWeave';
  cloth.customProgramCacheKey = () => 'mini/' + (sun ? 'safflower' : green ? 'river' : 'dots');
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

// Reuse the upholstery buffers across cars 12–17. Each car keeps its
// own instance matrix, so the train only needs one draw per finish in
// a car and can still turn as it follows the track.
export function miniChairs(build, dispose) {
  const templates = new Map();
  return (car, body) => {
    if (!templates.has(car.chair)) templates.set(car.chair, build(car.chair));
    const template = templates.get(car.chair);
    const seats = car.seats;
    const count = seats.length / 4;
    const pose = new T.Matrix4();
    const scale = new T.Vector3(1, car.width, 1);
    let transforms;
    for (const part of template.children) {
      const group = new T.InstancedMesh(part.geometry, part.material, count);
      group.receiveShadow = true;
      group.castShadow = part.castShadow;
      if (!transforms) {
        for (let i = 0; i < count; i++) {
          const offset = 4 * i;
          pose.makeRotationZ(seats[offset + 3]);
          pose.scale(scale);
          pose.setPosition(seats[offset], seats[offset + 1], seats[offset + 2]);
          group.setMatrixAt(i, pose);
        }
        transforms = group.instanceMatrix;
      } else group.instanceMatrix = transforms;
      body.add(group);
      dispose(group);
    }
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
