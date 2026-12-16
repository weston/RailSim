// A stationary inspection track. Build only the train, rail section and
// light rig. The ride renderer, terrain and timetable stay asleep.
import * as T from 'three';
import { roundhouse } from './roundhouse.js';
import { parcels } from './ohani.js';
import { snowplow } from './snowplow.js';
import { counterView, iceCream } from './nozomi-counter.js';
import { privateView, ekiben } from './rail-star.js';
import { boothView, publicPhone } from './nozomi-phone.js';
import { coachBatches, fittingBatches, recliners, slidingDoors } from './coach.js';
import { isSeatFinish, seatFinish } from './tsubame.js';
import { weave, chairRows, windowBlinds, hokkaidoCarpet } from './mini-cars.js';
import { armrestTables } from './armrest-tables.js';
import { joiningDisplay } from './morioka.js';
import { cargoYard } from './cargo-yard.js';
import { railGeometry } from './sculpt.js';
import { commuterSigns, inspectionStop } from './commuter.js';
import { carriageSigns } from './side-boards.js';
import { kihaTour, tickets } from './kiha.js';
import { osakaTour } from './osaka400.js';
import { ginzaTour, ginzaLights } from './ginza.js';
import { rollingStock, veneer } from './finish.js';
import { arrivalLights, hinotoriTour } from './hinotori.js';
import { instrumentPanel } from './panel.js';
import { panoramaTour, accessLadders } from './observation-lounge.js';
import { inspectionDesk, surveyCamera } from './east-i.js';
import { drinksMachine, skylinerTour } from './skyliner.js';
import { laviewTour, privacyGlass } from './laview.js';
import { naritaTour, suitcaseService } from './narita.js';
import { balconyView, mizukazeTour } from './mizukaze.js';
import { stepOutside, workbench, yamaguchiTour } from './yamaguchi.js';
import { kyotoTour, deckSeats, rainCurtains } from './umekoji.js';
import { maxTour } from './max.js';
import { cartLift } from './cart-lift.js';
import { azusaTour } from './azusa.js';
import { sonicTour, sonicTables, sonicGallery } from './sonic.js';
import { suspension } from './body-tilt.js';
import { imperialTour, teaService } from './imperial.js';
import { swallowTour, diningService } from './swallow.js';
import { hitoyoshiTour, stampDesk } from './hitoyoshi.js';
import { gingaTour, starlight } from './ginga.js';
import { winterTour, grillService } from './kushiro.js';
import { isMizuFabric } from './mizukaze-fabric.js';
import { ceilingFans, chuoTour, yamanoteTour, yate25Tour, tipUpSeats } from './kokuden.js';
import { upright } from './piano.js';
import { roomLight } from './room-light.js';
import { shikiTour } from './shiki.js';
import { sevenStarsTour, sleeperBeds } from './seven-stars.js';
import { saphirTour } from './saphir.js';
import { spaciaTour, ceilingArt } from './spacia.js';
import { islandTour, trayService } from './shimakaze.js';
import { hatRacks } from './hat-racks.js';
import { bedLinen, cabinWindows } from './sleepers.js';

// Long diffusers trace the curvature of the bodywork. The environment is
// for specular and indirect light only. It never sits behind the train.
function studioLight() {
  const w = 512,
    h = 256;
  const data = new Uint16Array(w * h * 4);
  for (let j = 0; j < h; j++) {
    const pitch = Math.PI * ((j + 0.5) / h - 0.5);
    for (let i = 0; i < w; i++) {
      const azimuth = (Math.PI * 2 * (i + 0.5)) / w;
      const y = Math.sin(pitch);
      const x = Math.cos(pitch) * Math.sin(azimuth);
      const z = Math.cos(pitch) * Math.cos(azimuth);
      const soft = 0.095 + 0.37 * Math.max(0, y) + 0.13 * Math.max(0, -y);
      const panel = y > 0.19 && y < 0.62 && Math.abs(z) > 0.49 && Math.abs(x % 0.28) > 0.019;
      const strip = y > 0.849 && Math.abs(x) > 0.095 && Math.abs(x) < 0.19;
      const side = y > -0.03 && y < 0.073 && z < -0.65;
      const fill = panel ? 2.95 : strip ? 7.9 : side ? 1.84 : 0;
      const n = (j * w + i) * 4;
      data[n] = T.DataUtils.toHalfFloat(soft + fill * (z < 0 ? 0.931 : 1.06));
      data[n + 1] = T.DataUtils.toHalfFloat(soft + fill);
      data[n + 2] = T.DataUtils.toHalfFloat(soft * 1.08 + fill * (z < 0 ? 1.12 : 0.916));
      data[n + 3] = T.DataUtils.toHalfFloat(1);
    }
  }
  const map = new T.DataTexture(data, w, h, T.RGBAFormat, T.HalfFloatType);
  map.mapping = T.EquirectangularReflectionMapping;
  map.colorSpace = T.LinearSRGBColorSpace;
  map.minFilter = map.magFilter = T.LinearFilter;
  map.needsUpdate = true;
  return map;
}

function floorFinish() {
  const floor = new T.MeshStandardMaterial({ color: 0x9baeb5, metalness: 0.12, roughness: 0.69 });
  floor.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec2 vSite;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvSite=position.xy;');
    shader.fragmentShader =
      'varying vec2 vSite;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      // Inlaid edge strips, concrete panel joints and a darker track bed.
      vec2 tile=abs(fract(vSite/3.5+.5)-.5)*3.5;
      float joint=min(tile.x,tile.y);
      float width=max(.002,fwidth(joint));
      float seam=1.-smoothstep(.005,.005+width,joint);
      float d=abs(vSite.y);
      float stripe=1.-smoothstep(.027,.027+fwidth(d),abs(d-2.069));
      diffuseColor.rgb*=1.-.18*seam/(1.+width*12.);
      diffuseColor.rgb*=.36+.64*smoothstep(1.256,1.314,d);
      diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.72,.82,.8),stripe*.74);
      diffuseColor.rgb*=.78+.22*smoothstep(1.,3.5,d);
    `,
      );
  };
  return floor;
}

// Inspect one side of a covered bogie. Clip the shell alone, keeping the
// opposite skirt intact behind the moving axles and suspension. A shared
// material on a coach further down the train must never acquire this cut.
function wheelHatch(shell, inset, trash) {
  const outside = new T.Plane(new T.Vector3(0, 0, -1), 0.08);
  const planes = [
    outside,
    new T.Plane(new T.Vector3(0, 1, 0), -1.127),
    new T.Plane(new T.Vector3(1, 0, 0), inset - 2.106),
    new T.Plane(new T.Vector3(-1, 0, 0), -inset - 2.106),
  ];
  const body = shell.children.filter((part) => part.isMesh && !part.material.transparent);
  const panels = body.map((part) => {
    const original = part.material;
    const cut = original.clone();
    cut.onBeforeCompile = original.onBeforeCompile;
    cut.customProgramCacheKey = original.customProgramCacheKey;
    cut.clipIntersection = true;
    cut.clippingPlanes = planes;
    trash.add(cut);
    return { part, original, cut };
  });
  return (open, across) => {
    outside.normal.z = across < 0 ? -1 : 1;
    for (const { part, original, cut } of panels) part.material = open ? cut : original;
  };
}

// Inspection views use the same local axes as the vehicle mesh.
// A loop train can be inspected in any car. At the far end turn
// around to keep the cab partition ahead of the viewer.
function interiorTour(cars, body, code, head) {
  if (code === 'E353' && cars.length === 9) return azusaTour(cars);
  if (code === '885' && cars.length === 6) return sonicTour(cars);
  if (code === 'KiHa40' && cars.length === 2) return kihaTour(cars);
  if (code === 'OM400' && cars.length === 6) return osakaTour(cars);
  if ((code === 'G1000' || code === 'G1140') && cars.length === 6) return ginzaTour(cars, code === 'G1140');
  if (code === 'E926' && cars.length === 6) return inspectionDesk(cars);
  if (cars[3]?.vending) return skylinerTour(cars);
  if (cars[2]?.museum) return kyotoTour(cars);
  if (cars.at(-1)?.hitoyoshi) return hitoyoshiTour(cars);
  if (cars.at(-1)?.ginga) return gingaTour(cars);
  if (cars.at(-1)?.marsh) return winterTour(cars);
  if (cars.at(-1)?.coach35) return yamaguchiTour(cars);
  if (cars.at(-1)?.maxFloors) return maxTour(cars, code);
  if (cars.at(-1)?.imperial) return imperialTour(cars);
  if (cars.at(-1)?.salon) return swallowTour(cars);
  if (cars.at(-1)?.balcony) return mizukazeTour(cars);
  if (code === '201' && cars.length === 10) return chuoTour(cars);
  if (cars[9]?.tipUp) return yate25Tour(cars);
  if (cars[4]?.fan) return yamanoteTour(cars);
  if (cars[1]?.piano) return sevenStarsTour(cars);
  if (cars[4]?.piano) return shikiTour(cars);
  if (cars[0]?.ocean) return saphirTour(cars);
  if (cars[0]?.skylight) return spaciaTour(cars);
  if (cars[0]?.partition) return laviewTour(cars);
  if (cars[0].luggage) return naritaTour(cars);
  if (code === 'K80000' && cars.length === 8) return hinotoriTour(cars);
  if (code === 'K50000' && cars.length === 6) return islandTour(cars);
  if (cars[0].gallery) return panoramaTour(cars, code);
  if (cars[0].lid) {
    return {
      title: 'Inside',
      label: 'Move through the Rapi:t',
      icon: 'coach',
      unit: 'Row',
      special: 4,
      offsets: cars.map((car) => (car.style ? 0.226 : 0)),
      motion: { id: 'locker', title: 'Open bins', back: 'Close bins', icon: 'up', duration: 1.069 },
      path(car) {
        const { offset, span, pitch, rows, start, style } = cars[car];
        const x = car === cars.length - 1 ? start + pitch * (rows - 1) - span : -start;
        return {
          car,
          start: x - offset + 0.359,
          distance: -(rows - 1) * pitch,
          eye: 2.511,
          tilt: -0.117,
          yaw: Math.PI,
          turn: -1.4,
          lookDown: 0.268,
          count: rows,
          title: style ? 'Super Seat' : 'Regular',
          hasMotion: true,
        };
      },
    };
  }
  if (cars[0].rooms) {
    const rooms = cars.flatMap((car) => car.rooms);
    return {
      title: 'Inside',
      icon: 'coach',
      label: 'Explore the sleeping cars',
      rooms,
      count: rooms.length,
      path(car) {
        const i = rooms.findIndex((room) => room.car === car);
        const room = rooms[i];
        return { ...room, start: room.x, initial: Math.round((1000 * i) / (rooms.length - 1)) };
      },
    };
  }
  const restaurant = cars.findIndex((c) => c.restaurant);
  const pitch = body + 0.55;
  const suite = cars.findIndex((car) => car.recliner);
  if (cars[1]?.vintage)
    return {
      title: 'Inside',
      icon: 'coach',
      firstNumber: 0,
      unit: 'Bay',
      label: 'Move along the seats',
      pass: 'pagoda',
      vintage: true,
      baggage: cars[1].parcels ? -cars[1].offset - cars[1].parcels.hatch : undefined,
      turntable: code === '9600',
      path(selected) {
        const car = Math.max(1, selected),
          c = cars[car];
        return {
          car,
          count: c.rows,
          start: -c.offset - c.start + 0.38,
          distance: -(c.rows - 1) * c.pitch,
          eye: 2.53,
          tilt: -0.19,
          yaw: Math.PI - 0.157,
          turn: -1.284,
        };
      },
    };
  if (cars[1]?.sash) {
    return {
      title: 'Inside',
      icon: 'coach',
      firstNumber: 0,
      label: code === 'Paleo' ? 'Move along the red seats' : 'Move along the blue seats',
      pass: code === 'Paleo' ? 'kuma' : undefined,
      unit: 'Bay',
      motion: { id: 'sash', title: 'Open windows', back: 'Close windows', icon: 'shade', duration: 0.78 },
      path(selected) {
        const car = Math.max(1, selected);
        const { start, rows, pitch: spacing } = cars[car];
        return {
          car,
          count: rows,
          hasMotion: true,
          start: -(cars[car].offset ?? car * pitch) - start + 0.395,
          distance: -(rows - 1) * spacing,
          eye: 2.552,
          tilt: -0.173,
          yaw: Math.PI - 0.177,
          turn: -1.297,
        };
      },
    };
  }
  if (cars[0].comfort) {
    const compartments = !!cars[7]?.fixedPlaces;
    const counter = !!cars[6]?.kiosk;
    return {
      title: 'Inside',
      icon: 'coach',
      label: compartments ? 'Move along the Rail Star aisle' : 'Move along the Nozomi aisle',
      phone: !!cars[14]?.phone,
      compartments,
      snow: code === '200',
      counter,
      pass:
        code === '200'
          ? 'kitakami'
          : compartments
            ? 'miyajima'
            : cars[14]?.phone || counter
              ? 'biwa'
              : undefined,
      rollers: true,
      unit: 'Row',
      offsets: cars.map((c) => (c.style ? -0.25 : 0)),
      motion: {
        id: 'recline',
        title: 'Recline',
        back: 'Sit up',
        icon: 'coach',
        duration: 1.14,
        shortcut: compartments ? 'Saloon' : 'Green Car',
        target: cars.findIndex((c) => c.style === 0),
        everyRow: true,
      },
      path(car, feature) {
        if (feature === 'box' && counter) return counterView(cars[6]);
        if (feature === 'box' && compartments) return privateView(cars[7]);
        if (feature === 'phone' && cars[14]?.phone) return boothView(cars[14].offset);
        const { offset, start, pitch, span, style } = cars[car];
        const rows = cars[car].rows - (cars[car].fixedPlaces ? 4 : 0);
        const first =
          car === cars.length - 1 ? start + (cars[car].rows - 0.5) * pitch - span : -start - 0.5 * pitch;
        return {
          car,
          count: rows,
          title: style ? 'Inside' : compartments ? 'Saloon' : 'Green Car',
          hasMotion: true,
          start: -offset + first + 0.425,
          distance: -(rows - 1) * pitch,
          eye: 2.521,
          tilt: style ? -0.161 : -0.284,
          yaw: Math.PI - (style ? 0 : 0.352),
        };
      },
    };
  }
  if (suite >= 0) {
    const anchors = cars[suite].seats;
    const through = !!cars[0].chair;
    return {
      title: through ? 'Inside' : 'GranClass',
      icon: 'coach',
      label: through ? 'Move along the Hayabusa aisle' : 'Move along the GranClass aisle',
      rollers: through,
      unit: 'Row',
      offsets: cars.map((c) => (c.recliner ? 0.361 : c.style ? -0.25 : 0)),
      motion: {
        id: 'recline',
        title: 'Recline',
        back: 'Sit up',
        icon: 'coach',
        duration: 0.935,
        shortcut: through ? 'GranClass' : undefined,
        target: suite,
      },
      path(car) {
        if (through && car !== suite) {
          const { offset, start, rows, pitch: step, style } = cars[car];
          return {
            car,
            count: rows,
            title: style ? 'Inside' : 'Green Car',
            start: -offset - start - step * 0.5 + 0.38,
            distance: -(rows - 1) * step,
            eye: 2.56,
            tilt: -0.167,
            yaw: Math.PI,
          };
        }
        return {
          car: suite,
          title: 'GranClass',
          count: anchors.length / 12,
          hasMotion: true,
          start: -(cars[suite].offset ?? suite * pitch) + anchors[0] - 1.305,
          distance: anchors[anchors.length - 4] - anchors[0],
          eye: 2.736,
          tilt: -0.341,
          yaw: 0,
        };
      },
    };
  }
  if (cars[0].chair) {
    const series500 = code === '500' || code === '500W';
    const kamome = code === 'Kamome';
    const green = code === '500W' ? cars.findIndex((c) => c.style === 3) : -1;
    const junior = cars.at(-1).junior;
    return {
      title: 'Inside',
      icon: 'coach',
      label: 'Move along the ' + code + ' aisle',
      unit: 'Row',
      junior,
      meter: !!junior,
      pass: code === '400L' ? 'kitakami' : undefined,
      rollers: kamome,
      motion:
        green >= 0 || kamome
          ? {
              id: 'table',
              title: 'Open tables',
              back: 'Fold tables',
              icon: 'dining',
              duration: 1.49,
              shortcut: kamome ? 'Tables' : 'Green Car',
              target: kamome ? 1 : green,
            }
          : series500
            ? undefined
            : { id: 'shade', title: 'Lower blinds', back: 'Raise blinds', icon: 'shade', duration: 0.97 },
      firstNumber: series500 || kamome ? undefined : 11,
      offsets: kamome
        ? cars.map((v, i) => (i < 3 ? 0 : -0.25))
        : series500
          ? cars.map((v) => (v.style ? 0 : -0.24))
          : undefined,
      path(car) {
        const { start, rows, pitch: step } = cars[car];
        const rear = car === cars.length - 1;
        const tables = kamome ? car < 3 : green >= 0 && cars[car].style === 3;
        return {
          car,
          count: rows,
          // Open past the luggage rack. Row 1 stays at the start of the slider.
          initial: kamome ? Math.round(3000 / (rows - 1)) : 0,
          title: kamome
            ? tables
              ? 'Reserved'
              : 'Inside'
            : tables || (!car && !series500)
              ? 'Green Car'
              : 'Inside',
          hasMotion: tables,
          start:
            -(cars[car].offset ?? car * pitch) +
            (rear ? start + (rows - 0.5) * step - body : -start - 0.5 * step) +
            (tables ? 0.633 : 0.38),
          distance: -(rows - 1) * step,
          turn: kamome && car === 2 ? 1.416 : rear && junior ? 0.778 : 0,
          lookDown: kamome && car === 2 ? 0.51 : 0,
          recess: rear && !!junior,
          eye: tables ? (kamome ? 2.635 : 2.858) : 2.563,
          tilt: tables ? (kamome ? -0.398 : -0.812) : -0.17,
          yaw: Math.PI - (tables ? (kamome ? 0.586 : 1.014) : 0),
        };
      },
    };
  }
  if (cars[0].swivel) {
    return {
      title: 'Inside',
      icon: 'coach',
      label: 'Move along the 800 Series aisle',
      unit: 'Row',
      motion: { id: 'turn', title: 'Turn seats', back: 'Turn back', icon: 'return', duration: 1.84 },
      path(car) {
        const { seats, rows } = cars[car];
        const first = seats[0],
          last = seats[seats.length - 4];
        return {
          car,
          count: rows,
          start: -car * pitch + Math.max(first, last) + 0.49,
          distance: -Math.abs(last - first),
          eye: 2.578,
          tilt: -0.169,
          yaw: Math.PI,
        };
      },
    };
  }
  const counters = cars.flatMap((car, i) => (car.buffet ? [i] : []));
  if (counters.length) {
    return {
      title: 'Café car',
      icon: 'dining',
      label: 'Move along the window counter',
      unit: 'Stool',
      count: 13,
      meter: true,
      path(selected) {
        const car = counters.reduce((a, b) => (Math.abs(a - selected) <= Math.abs(b - selected) ? a : b));
        return {
          car,
          start: -car * pitch - 10.378,
          distance: 12 * 0.613,
          eye: 2.622,
          tilt: -0.163,
          yaw: -0.141,
          turn: -0.658,
          meter: -car * pitch - 3.069,
        };
      },
    };
  }
  if (restaurant >= 0) {
    return {
      title: 'Dining car',
      icon: 'dining',
      label: 'Move through the dining car',
      unit: 'Row',
      count: 6,
      path() {
        // Stop with the last pair of tables in sight.
        return {
          car: restaurant,
          start: -restaurant * pitch - body + 4.55,
          distance: 5 * 2.665,
          eye: 3.703,
          tilt: -0.176,
          yaw: 0,
        };
      },
    };
  }
  const quick = code === 'Chuo' && cars.length === 12;
  const shonan = code === 'E233' && cars.length === 10;
  const commuter = shonan || quick;
  const osaka = code === '323' && cars.length === 8;
  if (commuter || osaka || (code === 'E235' && cars.length === 11)) {
    return {
      title: 'Inside',
      icon: 'coach',
      label: 'Move along the aisle',
      unit: 'Section',
      count: osaka ? 3 : 4,
      doorTest: osaka || code === 'E235',
      motion: quick
        ? {
            id: 'turn',
            title: 'Turn seats',
            back: 'Turn back',
            icon: 'return',
            duration: 2.24,
            deckOnly: true,
          }
        : undefined,
      green: commuter ? cars.findIndex((car) => car.upperWindows) : -1,
      path(car, downstairs = false) {
        if (commuter && cars[car].upperWindows) {
          return {
            car,
            title: downstairs ? 'Downstairs' : 'Upstairs',
            count: quick ? 10 : 9,
            unit: 'Row',
            hasMotion: quick,
            start: -car * pitch - body + (quick ? 5.635 : 6.14),
            distance: quick ? 8.73 : 7.76,
            eye: downstairs ? 1.804 : 3.594,
            tilt: quick ? -0.261 : -0.153,
            yaw: quick ? 0.24 : 0,
          };
        }
        const gates = cars[car].entries;
        const direction = gates[0] > gates.at(-1) ? 1 : -1;
        const start = gates.at(-1) - direction * 0.713;
        const stop = gates[0] - direction * 1.47;
        return {
          car,
          start: start - head(car),
          distance: stop - start,
          eye: 2.572,
          tilt: -0.114,
          yaw: direction < 0 ? Math.PI : 0,
        };
      },
    };
  }
  return null;
}

// On the DD51 the wheels stay still while the cutaway is turning.
// Share one mesh for the twelve pistons and one for the rods.
function openDiesel(data, body, build, core) {
  const block = build(data.block),
    shaft = build(data.shaft);
  block.name = 'DML61Z';
  body.add(block);
  block.add(shaft);
  shaft.name = 'Crankshaft';
  shaft.matrixAutoUpdate = false;
  shaft.traverse((piece) => {
    piece.castShadow = false;
  });
  function copies(parts, name) {
    return build(parts).children.map((piece) => {
      const bank = new T.InstancedMesh(piece.geometry, piece.material, 12);
      bank.name = name;
      bank.frustumCulled = false;
      bank.castShadow = false;
      bank.receiveShadow = true;
      block.add(bank);
      return bank;
    });
  }
  const wrist = copies(data.piston, 'Diesel pistons'),
    rods = copies(data.link, 'Connecting rods');
  const fan = build(data.fan),
    second = fan.clone();
  fan.name = second.name = 'Cooling fan';
  fan.position.set(data.fanX, 0, 2.777);
  second.position.set(-18 - data.fanX, 0, 2.777);
  body.add(fan, second);
  for (const rotor of [fan, second])
    rotor.traverse((piece) => {
      piece.castShadow = false;
    });
  let last;
  const matrix = new T.Matrix4();
  return function turn(visible, angle) {
    block.visible = visible;
    if (!visible || angle === last) return;
    last = angle;
    const pose = core.dieselPose(angle);
    fan.rotation.z = angle;
    second.rotation.z = -angle;
    shaft.matrix.fromArray(pose);
    shaft.matrixWorldNeedsUpdate = true;
    for (const [j, banks] of [rods, wrist].entries()) {
      for (let i = 0; i < 12; i++) {
        matrix.fromArray(pose, (1 + 2 * i + j) * 16);
        for (const bank of banks) bank.setMatrixAt(i, matrix);
      }
      for (const bank of banks) bank.instanceMatrix.needsUpdate = true;
    }
  };
}

export function displayTrack(canvas, core, index, entry, route, invalidate) {
  const gl = canvas.getContext('webgl2', {
    antialias: true,
    alpha: false,
    powerPreference: 'high-performance',
  });
  if (!gl) throw Error('3D requires WebGL 2');
  const renderer = new T.WebGLRenderer({ canvas, context: gl, antialias: true });
  const scene = new T.Scene(),
    track = new T.Group();
  scene.add(track);
  track.rotation.x = -Math.PI / 2;
  const camera = new T.PerspectiveCamera(40, 1, 0.051, 610);
  const stock = rollingStock(renderer, scene);
  const sun = new T.DirectionalLight(0xfff3dd, 2.336);
  const rim = new T.DirectionalLight(0xcae6ff, 1.32);
  const trash = new Set();
  let batches,
    discarded = false;
  function discard() {
    if (discarded) return;
    discarded = true;
    core.showModel(-1);
    batches?.dispose();
    scene.traverse((obj) => {
      if (obj.isMesh) trash.add(obj.geometry);
      if (obj.isInstancedMesh) trash.add(obj);
    });
    for (const item of trash) item.dispose();
    sun.shadow.dispose();
    stock.dispose();
    renderer.dispose();
    // This renderer owns a short-lived canvas. Release its context even
    // when browsing the entire fleet on a low-memory phone.
    if (!gl.isContextLost()) renderer.forceContextLoss();
  }
  try {
    const data = core.showModel(index);
    if (!data?.cars?.length) throw Error('Unknown train');
    const { cars, length, nose, rearNose, body, spacing, inset, cab, rearCab } = data;
    const head = (i) => cars[i].offset ?? i * (body + 0.55);
    const tour = interiorTour(cars, body, entry.code, head);
    const shutters = tour?.screen && rainCurtains(scene, cars, trash);
    const teapot = tour?.tea && teaService(cars, scene, trash);
    const trolley = tour?.cart && cartLift(scene, trash);
    const meal = tour?.service && diningService(cars, scene, trash);
    const stationery = tour?.souvenirs && stampDesk(cars, scene, trash);
    const planet = tour?.planetarium && starlight(scene, trash, cars);
    const stove = tour?.grill && grillService(scene, trash);
    const dessert = tour?.cafe && tour.rooms ? trayService(scene, trash) : null;
    const activity = tour?.choices;
    let machine, inspector, shadeRoom, balcony, beds, fans, benches;
    const ceiling =
      tour &&
      (tour.icon === 'dining' || tour.motion || tour.rooms
        ? new T.HemisphereLight(0xffe6c2, 0x9b705a, 0)
        : new T.HemisphereLight(0xf6fbff, 0x958b7e, 0));
    if (ceiling) scene.add(ceiling);
    const downlight =
      (cars[0].comfort ||
        entry.code === 'Kamome' ||
        tour?.rooms ||
        tour?.special ||
        tour?.panorama ||
        activity) &&
      new T.PointLight(tour?.rooms ? 0xffdb9f : 0xffefd5, 0, 5, 1.75);
    if (downlight) scene.add(downlight);
    const [origin, destination] = route.stops;
    const panel = instrumentPanel(renderer);
    trash.add(panel);
    const mobile = matchMedia('(pointer:coarse)').matches;
    const sky = studioLight();
    trash.add(sky);
    scene.environment = sky;
    scene.environmentIntensity = 0.907;
    scene.background = new T.Color(0xd6e4eb);
    scene.fog = new T.Fog(scene.background, 32, 118);
    renderer.toneMapping = T.ACESFilmicToneMapping;
    renderer.toneMappingExposure = 1.04;
    renderer.shadowMap.enabled = true;
    renderer.shadowMap.type = T.PCFShadowMap;
    renderer.shadowMap.autoUpdate = false;
    sun.castShadow = true;
    const resolution = mobile ? 1024 : 2048;
    sun.shadow.mapSize.set(resolution, resolution);
    sun.shadow.normalBias = 0.024;
    sun.shadow.bias = -0.00014;
    sun.shadow.radius = 2.45;
    rim.position.set(-3, 7, -9);
    scene.add(sun, sun.target, rim);
    const floor = new T.Mesh(new T.PlaneGeometry(1300, 1100), floorFinish());
    floor.position.z = -0.281;
    floor.receiveShadow = true;
    track.add(floor);
    trash.add(floor.material);
    const series = entry.code;
    const steam = entry.family === 1;
    const arrival = series === 'K80000' && cars.length === 8 ? arrivalLights() : null;
    const privacy = tour?.privacy || tour?.pendulum ? privacyGlass(scene, trash) : null;
    const keyboard = tour?.board
      ? upright(
          scene,
          cars.find((car) => car.piano),
          trash,
          invalidate,
        )
      : null;
    const canopy = tour?.skylight ? ceilingArt(scene, trash, cars) : null;
    const lookout = !!(tour?.pass || tour?.panorama || arrival || privacy || canopy);
    const cabins =
      (tour?.rooms && !tour.desk) || tour?.special || lookout || activity
        ? cabinWindows(scene, floor, trash, invalidate, {
            forward: lookout,
            islands: !!dessert,
            ocean: tour?.ocean,
            pass: tour?.pass,
          })
        : null;
    const finish = (s, series) => {
      if (s.name === 'Panel') return panel.material;
      let m;
      if (
        ((tour?.miniature ||
          tour?.service ||
          tour?.screen ||
          tour?.grill ||
          tour?.planetarium ||
          tour?.souvenirs) &&
          ['CherryWood', 'CamphorWood', 'PersimmonWood', 'Timber'].includes(s.name)) ||
        (tour?.compartments && s.name === 'Oak') ||
        ((series === 'Paleo' || tour?.vintage) &&
          ['Timber', 'Oak', 'CamphorWood', 'CherryWood'].includes(s.name)) ||
        (['E261', 'E001', '87', 'Stars', 'G1140', '885'].includes(series) &&
          ['CherryWood', 'CamphorWood'].includes(s.name))
      )
        m = veneer(s);
      else if (arrival && s.name === 'CabMist') m = arrival.material;
      else if (series === 'E001' && s.name === 'MossFabric') m = bedLinen(s);
      else if (series === '285' && tour?.rooms && ['Linen', 'Fabric', 'IvoryWeave'].includes(s.name))
        m = bedLinen(s);
      else if (
        ((tour?.miniature || tour?.service || tour?.grill) && s.name === 'MossFabric') ||
        s.name.endsWith('Weave') ||
        (series === '87' && isMizuFabric(s.name))
      )
        m = weave(s, series);
      else if (series === 'H5' && s.name !== 'Carpet' && s.name.endsWith('Carpet')) m = hokkaidoCarpet(s);
      else if ((series === '800' || series === '285') && isSeatFinish(s.name)) m = seatFinish(s);
      else if (s.name === 'Hearth' || s.name === 'FireDoor') m = stock.hearth(s);
      else if (
        (series === 'Ginga' && ['Indigo', 'CabBlue'].includes(s.name)) ||
        ['Paint', 'Ribbon', 'Body', 'Fabric', 'Glass', 'Zinc', 'Safflower'].includes(s.name) ||
        ((series === 'E233' || series === 'Chuo') && s.name === 'Carmine')
      )
        m = stock.finish(s, steam, series);
      else {
        m = new T.MeshStandardMaterial({
          name: s.name,
          color: s.rgb,
          metalness: s.metal,
          roughness: s.rough,
          side: T.DoubleSide,
          emissive: s.rgb,
          emissiveIntensity: s.glow,
        });
        if (series !== '285' && (s.name === 'Linen' || s.name === 'Carpet'))
          m = stock.saloon(m, series, body);
      }
      trash.add(m);
      return m;
    };
    const materials = data.surfaces.map((s) => finish(s, series));
    const shape = (parts, palette = materials) => {
      const g = new T.Group();
      for (const p of parts) {
        const m = palette[p.id],
          item = new T.Mesh(railGeometry(p), m);
        item.castShadow = !m.transparent;
        item.receiveShadow = true;
        g.add(item);
      }
      return g;
    };
    const rails = shape(data.rail);
    track.add(rails);
    // Rolling test. Only instance the sleepers and clips near the eye.
    const bed = new T.Group();
    const template = new T.Matrix4();
    const ties = (parts, repeats) => {
      for (const p of parts) {
        const m = new T.InstancedMesh(railGeometry(p), materials[p.id], 2 * repeats + 1);
        for (let i = -repeats; i <= repeats; i++)
          m.setMatrixAt(i + repeats, template.makeTranslation(i * spacing, 0, 0));
        m.receiveShadow = true;
        bed.add(m);
      }
    };
    ties(core.world('sleeper', 0, 0), 126);
    ties(data.clip, 25);
    track.add(bed);
    const train = new T.Group(),
      nodes = [],
      lamps = [],
      boxes = [],
      coaches = [];
    track.add(train);
    const merge = fittingBatches(materials, (m) => trash.add(m));
    let pair, lastJoin;
    function joining() {
      pair ??= joiningDisplay(core, track, stock, (car) => {
        if (car.code === series) return (parts) => shape(merge(parts));
        // Only the partner's paint and trim need a different palette.
        const other = car.surfaces.map((s, i) => {
          const own = data.surfaces[i];
          return s.rgb === own.rgb &&
            s.metal === own.metal &&
            s.rough === own.rough &&
            !['Glass', 'Paint', 'Ribbon', 'Body'].includes(s.name)
            ? materials[i]
            : finish(s, car.code);
        });
        const pack = fittingBatches(other, (m) => trash.add(m));
        return (parts) => shape(pack(parts), other);
      });
      return pair.seconds;
    }
    let tiltSeats, platform, telephone, lunchbox, drifts;
    const turn = [];
    const arms = [];
    const detail = chairRows(
      series,
      data.surfaces,
      (parts) => shape(merge(parts)),
      (m) => trash.add(m),
    );
    batches = coachBatches(train, (parts) => shape(merge(parts)), false);
    const handles = [];
    const sashes = [];
    const { cars: packed, update: updateDoors } = slidingDoors(cars, materials);
    for (const [i, car] of packed.entries()) {
      const shell = batches.piece(car.body, i);
      if (car.cargo)
        for (const box of batches.cargo(car, i, shell))
          boxes.push({
            ...box,
            center: box.x - head(i),
            length: car.cargoLength,
            width: car.cargoWidth,
            height: car.cargoHeight,
          });
      if (car.recliner) tiltSeats = recliners(batches, car, i, shell, core);
      const rotate = detail.fit(car, shell, i);
      if (rotate) turn.push(rotate);
      if (car.windows) shell.add(batches.piece(car.windows, i, shell));
      if (car.insignia) shell.add(batches.piece(car.insignia, i, shell));
      if (car.tipSeats) benches = deckSeats(car, shell, (parts) => shape(merge(parts)));
      if (car.tipUp) benches = tipUpSeats(car, shell, (parts) => shape(merge(parts)));
      if (car.fan) fans = ceilingFans(car.fan, shell, (parts) => shape(merge(parts)));
      if (car.beds) beds = sleeperBeds(car, shell, (parts) => shape(merge(parts)));
      if (car.balcony) {
        balcony = batches.piece(car.balcony, i, shell);
        balcony.name = 'Balcony door';
        balcony.matrixAutoUpdate = false;
        shell.add(balcony);
      }
      if (car.sash) {
        const sash = batches.piece(car.sash, i, shell);
        sash.name = 'Lower sash';
        sash.matrixAutoUpdate = false;
        shell.add(sash);
        sashes.push(sash);
      }
      if (car.links) {
        const links = car.links.map((part, index) => {
          const link = batches.piece(part, i, shell);
          link.name = index === car.links.length - 1 ? 'Contact head' : index % 2 ? 'Upper arm' : 'Lower arm';
          link.matrixAutoUpdate = false;
          shell.add(link);
          return link;
        });
        arms.push({ links, car: i, raised: car.raised });
      }
      train.add(shell);
      nodes.push(shell);
      const trucks = car.trucks && shape(car.trucks);
      if (trucks) {
        shell.add(trucks);
        if (tour?.tilting) trucks.name = tour.pendulum ? 'Sonic trucks' : 'Azusa trucks';
      }
      if (car.pantograph) {
        const mount = tour?.pendulum && trucks ? trucks : shell;
        const part = batches.piece(car.pantograph, i, mount);
        if (tour?.pendulum) part.name = 'Sonic collector';
        mount.add(part);
      }
      coaches.push({
        body: shell,
        trucks,
        length: car.span ?? body,
        width: car.width,
        entries: car.entries,
        singleDoors: car.singleDoors,
        folding: car.folding,
        aftOnly: car.aftOnly,
        upperWindows: car.upperWindows,
        rows: car.rows,
        pitch: car.pitch,
        start: car.start,
        style: car.style,
      });
      stock.contact(shell, car.span ?? body);
      if (car.lamps) lamps.push(stock.headlamps(shell, car.lamps, i > 0));
      for (const [j, piece] of batches.parts(car, i, shell).entries()) {
        if (car.junior && j >= car.junior.first && j < car.junior.first + 2) handles.push(piece);
        (tour?.tilting && trucks && j < car.axles ? trucks : shell).add(piece);
        nodes.push(piece);
      }
    }
    const blinds =
      tour?.rollers || tour?.motion?.id === 'shade' ? windowBlinds(cars, coaches, body, series, trash) : null;
    const ladders = cars[0].ladder && accessLadders(cars, train, (parts) => shape(merge(parts)));
    const bins = cars[0].lid ? hatRacks(train, cars, (parts) => shape(merge(parts))) : null;
    const trays = tour?.motion?.id === 'table' ? armrestTables(cars, coaches, series === 'Kamome') : null;
    const leaves = tour?.pendulum && sonicTables(cars[0], coaches[0].body, (m) => trash.add(m));
    const prints = tour?.pendulum && sonicGallery(coaches, trash, invalidate);
    const signs = [];
    const service = cars[0].sign && commuterSigns(coaches, series, destination, signs, cars[0].sign);
    const covers = materials.filter((m) => m.userData.originalFabric);
    const updateSigns = carriageSigns(train, coaches, series, destination, signs, origin, true);
    for (const item of signs) trash.add(item);
    for (const obj of nodes) obj.matrixAutoUpdate = false;
    batches.finish();
    const relight = tour?.lamps ? ginzaLights(train, ceiling, downlight) : null;
    const hatch = cars[0].trucks || cars[0].doorPart ? wheelHatch(coaches[0].body, inset, trash) : null;
    const diesel =
      cars[0].diesel && openDiesel(cars[0].diesel, coaches[0].body, (parts) => shape(merge(parts)), core);
    const jacket = cars[0].jacket && shape(merge(cars[0].jacket));
    if (jacket) {
      jacket.name = 'Cylinder jacket';
      coaches[0].body.add(jacket);
    }
    const far = diesel && jacket.clone();
    const workLight = diesel && new T.PointLight(0xffebcf, 0, 3.52, 1.62);
    if (far) {
      far.scale.y = -1;
      far.name = 'Far hood';
      coaches[0].body.add(far, workLight);
    }
    const museum =
      tour?.miniature && workbench(cars, coaches, nodes, jacket, (parts) => shape(merge(parts)), trash);
    const glass = (coach) => coach.body.children.filter((m) => m.material?.name === 'Glass');
    const mail = cars[1]?.parcels && parcels(cars[1], coaches[1].body, (parts) => shape(merge(parts)), trash);
    const frontPanes = glass(coaches[0]);
    const backPanes = rearCab ? glass(coaches.at(-1)) : [];
    const windows = materials.find((m) => m.name === 'Glass');
    const cabAt = (x) => (rearCab && x <= body - length ? rearCab : cab);
    renderer.localClippingEnabled = !!hatch;
    const eyeRail = new T.Vector3();
    let firstFrame = true;
    let gantry, shed;
    let lastDistance, lastDoor, lastX, night, lastSpeed, lastRear, lastMotion, lastLift, lastBlind, lastLean;
    function draw({
      x,
      z,
      distance,
      door,
      azimuth,
      elevation,
      zoom,
      radius,
      dark,
      span,
      front,
      snow,
      wheels,
      pistons,
      yard,
      table,
      packing,
      arm,
      inside,
      join,
      touring,
      room,
      lounge,
      doorway,
      recess = 0,
      aisleTurn = 0,
      motion,
      lean = 0,
      crank = 0,
      fanAngle = 0,
      roller = 0,
      headboard,
      signPosition = 0,
      lift = 0,
      meter,
      speed,
    }) {
      const w = canvas.clientWidth,
        h = canvas.clientHeight;
      if (!w || !h) return;
      const dpr = Math.min(devicePixelRatio, 2, Math.sqrt((mobile ? 1.68e6 : 3e6) / (w * h)));
      if (canvas.width !== Math.floor(w * dpr) || canvas.height !== Math.floor(h * dpr)) {
        renderer.setPixelRatio(dpr);
        renderer.setSize(w, h, false);
      }
      if (dark !== night) {
        night = dark;
        arrival?.update(dark ? 1 : 0);
        stock.capture(true, 0, null, { shift: { sky: night ? 2 : 0 } });
        scene.environmentIntensity = dark ? 0.133 : 0.907;
        sun.intensity = dark ? 0.45 : 2.336;
        rim.intensity = dark ? 0.646 : 1.32;
        scene.background.setHex(dark ? 0x132b40 : 0xd6e4eb);
        scene.fog.color.copy(scene.background);
      }
      // Bounce a little platform light into the coupling pockets.
      if (ceiling) ceiling.intensity = touring ? (dark ? 1.98 : 0.64) : join ? (dark ? 0.98 : 0.32) : 0;
      if (downlight) {
        if (room) {
          downlight.position.set(room.lamp.x, room.lamp.eye, room.lamp.side);
          downlight.intensity = room.keys ? (dark ? 0.16 : 0.081) : dark ? 1.211 : 0.826;
          ceiling.intensity = dark ? 0.576 : 0.718;
          if (room.miniature) {
            // A small work lamp on the visitor side reaches under
            // the shelf and catches the edges of the driving rods.
            const side = tour.turned ? -1 : 1;
            downlight.position.set(room.x - side * 0.911, 2.404, -side * 0.219);
            downlight.intensity = dark ? 0.876 : 0.625;
          }
        } else {
          const premium = arrival && cars[carAt(x)].style === 0;
          downlight.position.set(x - 0.49, premium ? 3.741 : 3.249, -0.019);
          if (arrival) {
            ceiling.color.setHex(premium && dark ? 0x7798ff : 0xffe6c2);
            downlight.color.setHex(premium && dark ? 0x617dff : 0xffefd5);
          }
          downlight.intensity = touring ? (dark ? 2.41 : 1.15) : 0;
        }
        scene.environmentIntensity = dark ? 0.133 : touring ? 0.603 : 0.907;
        relight?.set(room, motion, scene);
      }
      if (windows) windows.opacity = touring ? (tour?.souvenirs || tour?.service ? 0.099 : 0.266) : 0.71;
      const rear = inside && cabAt(x) === rearCab;
      if (lastSpeed !== speed || rear !== lastRear) {
        lastRear = rear;
        panel.update(
          {
            code: series,
            speed,
            acceleration: core.modelAcceleration(speed),
            from: rear ? destination : origin,
            to: rear ? origin : destination,
            km: route.km,
            cars: cars.length,
            limit: entry.speed,
            freight: entry.freight,
            manifest: 'TEST',
          },
          steam,
        );
      }
      if (doorway && !platform) {
        platform = inspectionStop(origin, destination, series, trash);
        track.add(platform);
      }
      if (platform) {
        platform.visible = doorway;
        if (doorway) platform.position.x = x;
      }
      const seatsMoved = lastMotion !== motion;
      diesel?.(pistons, crank);
      fans?.spin(fanAngle);
      shutters?.draw(room?.screen, motion, dark);
      if (benches && seatsMoved) {
        benches.fold(shutters && !room?.tip ? 0 : motion);
        renderer.shadowMap.needsUpdate = true;
      }
      if (beds?.fold(room?.beds ? motion : 0)) renderer.shadowMap.needsUpdate = true;
      if (jacket) {
        // Lift only the panel facing the camera. Keep the rear wall
        // in place as a backdrop for the crank and connecting rods.
        const side = Math.sin(azimuth) > 0 ? 1 : -1;
        const left = !pistons || !!(diesel && side > 0);
        const right = !pistons || side < 0;
        if (workLight) {
          workLight.intensity = pistons ? (dark ? 1.96 : 0.62) : 0;
          workLight.position.set(cars[0].cylinder, side * 0.926, 2.38);
        }
        if (jacket.visible !== left || (far && far.visible !== right)) {
          jacket.visible = left;
          if (far) far.visible = right;
          renderer.shadowMap.needsUpdate = true;
        }
      }
      lastMotion = motion;
      if (trays && seatsMoved) trays(motion);
      if (leaves && leaves(room?.table ? motion : 0)) renderer.shadowMap.needsUpdate = true;
      if (prints) prints(room, tour.album ?? 0);
      if (ladders && seatsMoved) {
        ladders(motion);
        renderer.shadowMap.needsUpdate = true;
      }
      if (bins && seatsMoved) {
        bins(motion);
        renderer.shadowMap.needsUpdate = true;
      }
      if (sashes.length && seatsMoved) {
        for (const pane of sashes) {
          pane.matrix.makeTranslation(0, 0, 0.445 * motion);
          pane.matrixWorldNeedsUpdate = true;
        }
        batches.update();
        renderer.shadowMap.needsUpdate = true;
      }
      const stroll =
        room?.deck && (tour.miniature || tour.service ? stepOutside(motion) : balconyView(motion));
      if (balcony && balcony.matrix.elements[13] !== -(stroll?.slide ?? 0)) {
        balcony.matrix.makeTranslation(0, -(stroll?.slide ?? 0), 0);
        balcony.matrixWorldNeedsUpdate = true;
        renderer.shadowMap.needsUpdate = true;
      }
      const shade = tour?.rollers ? roller : motion;
      if (blinds && lastBlind !== shade) {
        blinds(shade);
        lastBlind = shade;
        renderer.shadowMap.needsUpdate = true;
      }
      if (turn.length && seatsMoved) {
        const poses =
          tour?.panorama || tour?.ocean
            ? motion
            : cars[0].comfort
              ? arrival
                ? core.shellSeats(motion)
                : core.comfort(motion)
              : core.turnSeats(motion);
        for (const update of turn) update(poses);
        renderer.shadowMap.needsUpdate = true;
      }
      if (arms.length && lastLift !== lift) {
        lastLift = lift;
        const frames = core.roofPose(lift);
        let offset = 0;
        for (const { links } of arms) {
          for (const link of links) {
            link.matrix.fromArray(frames, offset);
            link.matrixWorldNeedsUpdate = true;
            offset += 16;
          }
        }
        batches.update();
        renderer.shadowMap.needsUpdate = true;
      }
      if (
        lastDistance !== distance ||
        lastDoor !== door ||
        lastSpeed !== speed ||
        (seatsMoved && tiltSeats) ||
        (tour?.tilting && lean !== lastLean)
      ) {
        if (seatsMoved) tiltSeats?.(motion);
        const frames = core.modelPose(distance, door, speed);
        if (frames?.length !== nodes.length * 16) throw Error('Train pose changed during inspection');
        for (let i = 0; i < nodes.length; i++) {
          nodes[i].matrix.fromArray(frames, i * 16);
          nodes[i].matrixWorldNeedsUpdate = true;
        }
        lastSpeed = speed;
        lastDistance = distance;
        lastDoor = door;
        if (tour?.tilting) {
          for (const coach of coaches) suspension(coach, lean, tour.pendulum);
          lastLean = lean;
        }
        updateDoors(nodes);
        batches.update();
        updateSigns?.();
        renderer.shadowMap.needsUpdate = true;
      }
      if (museum && museum.update(!!room?.miniature)) renderer.shadowMap.needsUpdate = true;
      if (series === 'LSE' || series === 'Paleo') updateSigns?.(signPosition);
      if (yard) gantry ??= cargoYard(track, trash, length, boxes);
      if (gantry?.pose(yard, dark)) {
        batches.update();
        renderer.shadowMap.needsUpdate = true;
      }
      if (service) service(signPosition);
      if (table) shed ??= roundhouse(track, trash, train, coaches, batches);
      if (shed?.move(table)) renderer.shadowMap.needsUpdate = true;
      if (mail?.pose(packing, dark)) renderer.shadowMap.needsUpdate = true;
      let shuntY = 0;
      if (table) {
        const follow = table.follow;
        const d = table.distance * 0.762;
        z += 1.204 * follow;
        x = -d * Math.cos(table.angle);
        shuntY = 0.91 * (1 - follow) - d * Math.sin(table.angle);
        azimuth += follow * (table.angle + Math.PI / 2) * 0.895;
        elevation -= 0.196 * follow;
        span -= 18 * follow;
        radius -= 15 * follow;
      }
      for (const m of covers) m.userData.originalFabric.value = motion;
      if (lastJoin !== join?.time) {
        renderer.shadowMap.needsUpdate = true;
        lastJoin = join?.time;
      }
      train.visible = !join;
      if (pair) pair.root.visible = !!join;
      if (join) {
        const gap = pair.set(join.time);
        // See inside the selected nose, then come square to the gap
        // before contact. Both pins stay in shot over the last metre.
        if (!join.both) {
          const opening = T.MathUtils.smoothstep(gap, 0.96, 5.5);
          azimuth += (series === 'E6' || series === '400L' ? 0.578 : -0.578) * opening;
          elevation += 0.196 * (1 - opening);
        }
        x = 0.049 - 0.5 * gap;
        z = join.both ? 1.967 : series === '400L' || series === '200' ? 1.583 : 1.202;
        span = join.both ? 28.5 + gap : 3.48 + gap * 1.16;
        radius = join.both ? 29 + gap : 6.56 + gap * 0.75;
        distance = 0;
      }
      const size = Math.min(25, Math.max(join ? 6.8 : 12, span * 0.74));
      if (x !== lastX || sun.shadow.camera.right !== size || sun.target.position.z !== -shuntY) {
        sun.target.position.x = lastX = x;
        sun.target.position.z = -shuntY;
        sun.position.set(x + 14, 29, 16 - shuntY);
        Object.assign(sun.shadow.camera, {
          left: -size,
          right: size,
          bottom: -size,
          top: size,
          near: 1,
          far: 95,
        });
        sun.shadow.camera.updateProjectionMatrix();
        renderer.shadowMap.needsUpdate = true;
      }
      // At rail height the tread moves towards the rear of the model.
      // Wrap only by a whole sleeper pitch to preserve rolling contact.
      bed.position.x = spacing * Math.round((x + distance) / spacing) - distance;
      if (snow && !drifts) drifts = snowplow(track, trash);
      drifts?.(snow, dark, speed, distance, canvas.height * 0.754);
      camera.aspect = w / h;
      const tall = T.MathUtils.smoothstep(h / w, 1.12, 1.96);
      const compact = 1 - T.MathUtils.smoothstep(h, 340, 605);
      // The exterior coating reflects the studio lights. Look straight
      // through it in both the driver and observation seats.
      const throughGlass =
        inside ||
        ((lookout || tour?.ocean) && touring) ||
        (dessert && room && (room.car === 0 || room.car === 5));
      canopy?.frame(room, tour.season);
      keyboard?.frame(!!room?.keys);
      const lightShow = planet?.show(room?.planet, motion, ceiling, downlight);
      if (trolley && trolley.position(room, motion)) renderer.shadowMap.needsUpdate = true;
      if (teapot && teapot.set(room?.tea || room?.place, motion, tour.serviceSet, tour.firstCup))
        renderer.shadowMap.needsUpdate = true;
      if (meal && meal.serve(room?.lunch, motion, tour.dish)) renderer.shadowMap.needsUpdate = true;
      if (stationery && stationery.press(room?.stamp, motion, tour.design))
        renderer.shadowMap.needsUpdate = true;
      if (stove && stove.serve(room?.grill, motion)) renderer.shadowMap.needsUpdate = true;
      dessert?.(room?.meal, motion);
      if (activity && lounge?.item !== undefined && !machine)
        machine = (tour.printer ? tickets : tour.luggage ? suitcaseService : drinksMachine)(
          scene,
          trash,
          tour,
        );
      machine?.move(lounge?.item ?? -1, motion);
      if (lounge?.phone && !telephone) {
        telephone = publicPhone(coaches[14].body, shape(merge(cars[14].phone)), trash);
      }
      telephone?.move(lounge, tall);
      if (lounge?.box && !lunchbox)
        lunchbox = lounge.counter
          ? iceCream(coaches[6].body, shape(merge(cars[6].kiosk)), trash)
          : ekiben(scene, trash);
      lunchbox?.set(lounge);
      const fromRear = throughGlass && cabAt(x) === rearCab;
      for (const pane of frontPanes) pane.visible = !throughGlass || fromRear;
      for (const pane of backPanes) pane.visible = !fromRear;
      if (touring) {
        hatch?.(false, 0);
        const child = meter && tour.junior;
        let side = doorway
          ? 0.827
          : child
            ? -child.y
            : meter
              ? 1.013
              : (lounge?.side ?? room?.side ?? tour.offsets?.[carAt(x)] ?? tour.side ?? 0);
        if (series === 'Kamome' && carAt(x) < 3) {
          // Aim between the cushion and the tray on narrow portrait screens.
          const frame = tall * (1 - aisleTurn);
          elevation -= 0.221 * frame;
          azimuth -= 0.307 * frame;
        }
        if (bins) {
          const look = motion * motion * (3 - 2 * motion);
          elevation += (0.721 + 0.316 * aisleTurn) * look;
          azimuth -= (0.794 + 0.133 * tall) * look * (1 - aisleTurn);
        }
        if (child) azimuth += Math.PI;
        if (lounge?.mode === 'drinks') elevation += compact * 0.104;
        if (lounge?.counter) {
          const t = lounge.progress;
          x -= (lounge.index - 1) * 0.212 * t;
          side += 0.643 * t;
          z += 0.049 * t;
          elevation -= t * 0.621;
          downlight.position.set(x, 3.159, side + 0.247);
          downlight.intensity = dark ? 0.519 : 0.366;
        } else if (lounge?.box) {
          const t = lounge.progress;
          z -= 0.019 * t;
          side += lounge.dir * 0.588 * t;
          elevation -= t * (0.509 + 0.065 * tall);
          downlight.position.set(x + 0.259, 2.936, side + 0.041 * lounge.dir);
          downlight.intensity = dark ? 0.871 : 0.465;
        }
        if (lounge?.phone) {
          x += 0.079 - 0.047 * tall;
          elevation += 0.063 * compact + 0.038 * tall;
        }
        if (recess) {
          x -= recess * 0.794;
          z += recess * 0.2;
          elevation -= recess * 0.344;
        }
        if (room) {
          // Rotate about the berth, with no drift or automatic movement
          // after the player's finger comes off the glass.
          if (room.seated && tour.ocean) {
            azimuth += (T.MathUtils.smootherstep(motion, 0, 1) * Math.PI) / 6;
          }
          if (room.planet) {
            z += lightShow * 0.174;
            elevation += lightShow * 0.422;
          }
          if (room.lift) {
            const { floor, near } = trolley.follow();
            const up = floor - room.lift.boarding;
            const atCounter = T.MathUtils.smootherstep(near, -0.515, 0.493);
            const sight = x - room.lift.x - near;
            side += 0.481 * atCounter;
            z += up * 0.698 + 0.278 * atCounter;
            azimuth -= Math.atan2(side, sight);
            elevation += Math.atan2(floor + 0.427 + 0.051 * tall - z, Math.hypot(sight, side));
            downlight.position.set(room.lift.x + near + 0.403, Math.min(floor + 1.439, 3.445), -0.245);
            downlight.intensity = dark ? 0.786 : 0.53;
          }
          if (room.meal) {
            const close = motion * motion * (3 - 2 * motion);
            // Follow the serving tray without taking orbit or zoom away.
            x += (room.meal.x + 0.362 - x) * close;
            side += (0.537 - side) * close;
            z += (room.meal.z + 0.418 - z) * close;
            elevation -= (0.344 + tall * 0.071) * close;
            azimuth += 0.378 * close;
          }
          const away = 0.5 - 0.5 * Math.cos(azimuth - room.yaw);
          const sweep = away * away * (3 - 2 * away);
          x += (room.across.x - x) * sweep;
          z += (room.across.eye - z) * sweep;
          side += (room.across.side - side) * sweep;
          if (stroll) {
            x -= stroll.distance;
            side += stroll.side;
            z += stroll.rise;
            elevation += stroll.tilt;
            azimuth += stroll.yaw;
            downlight.position.set(x - 0.42, Math.min(3.04, z + 0.33), side);
            downlight.intensity *= 1 - T.MathUtils.smoothstep(motion, 0.52, 0.86) * 0.868;
          }
        }
        camera.position.set(x, z, side);
        camera.lookAt(x + Math.cos(azimuth), z + Math.tan(elevation), side - Math.sin(azimuth));
        const field = room?.lift
          ? Math.max(0.401 / camera.aspect, 0.646 + 0.233 * compact)
          : lounge?.counter
            ? T.MathUtils.lerp(
                Math.max(0.566 / camera.aspect, 0.623 + compact * 0.126),
                Math.max(0.252 / camera.aspect, 0.323 + compact * 0.087),
                lounge.progress,
              )
            : lounge?.box
              ? T.MathUtils.lerp(
                  Math.max(0.763 / camera.aspect, 0.785 + 0.14 * compact),
                  Math.max(0.432 / camera.aspect, 0.492 + 0.104 * compact),
                  lounge.progress,
                )
              : lounge?.phone
                ? Math.max(0.507 / camera.aspect, 0.822 + 0.249 * compact)
                : room?.tea
                  ? Math.max(0.505 / camera.aspect, 0.531 + 0.214 * compact)
                  : room?.lunch
                    ? Math.max(0.391 / camera.aspect, 0.386 + 0.054 * compact)
                    : room?.stamp
                      ? Math.max(0.365 / camera.aspect, 0.29 + compact * 0.058)
                      : room?.planet
                        ? Math.max(0.419 / camera.aspect, 0.479 + compact * 0.142)
                        : room?.grill
                          ? Math.max(0.419 / camera.aspect, 0.394 + 0.061 * compact)
                          : room?.fan
                            ? Math.max(0.408 / camera.aspect, 0.383 + 0.089 * compact)
                            : room?.keys
                              ? Math.max(0.333 / camera.aspect, 0.245 + compact * 0.059)
                              : room?.sky
                                ? Math.max(0.601 / camera.aspect, 0.543 + 0.248 * compact)
                                : room && tour.desk
                                  ? Math.max(0.745 / camera.aspect, 0.681 + 0.204 * compact)
                                  : lounge?.mode === 'tickets'
                                    ? Math.max(0.455 / camera.aspect, 0.524 + compact * 0.198)
                                    : lounge?.mode === 'drinks'
                                      ? T.MathUtils.clamp(
                                          0.826 / camera.aspect,
                                          1.019 + 0.235 * compact,
                                          1.421,
                                        )
                                      : lounge?.mode === 'bags'
                                        ? T.MathUtils.clamp(
                                            0.849 / camera.aspect,
                                            0.917 + 0.213 * compact,
                                            1.363,
                                          )
                                        : lounge?.mode === 'cafe'
                                          ? T.MathUtils.clamp(1.18 / camera.aspect, 0.808, 1.239)
                                          : lounge?.mode === 'front'
                                            ? T.MathUtils.clamp(1.316 / camera.aspect, 0.642, 1.297)
                                            : lounge?.mode === 'ladder'
                                              ? T.MathUtils.clamp(0.961 / camera.aspect, 0.616, 1.167)
                                              : room
                                                ? T.MathUtils.clamp(
                                                    1.129 / camera.aspect,
                                                    0.724 + compact * 0.193,
                                                    1.51,
                                                  )
                                                : doorway
                                                  ? T.MathUtils.clamp(
                                                      0.496 / camera.aspect,
                                                      0.68 + 0.154 * compact,
                                                      1.28,
                                                    )
                                                  : child
                                                    ? T.MathUtils.clamp(
                                                        0.809 / camera.aspect,
                                                        0.545 + compact * 0.154,
                                                        1.99,
                                                      )
                                                    : meter
                                                      ? T.MathUtils.clamp(0.53 / camera.aspect, 0.294, 1.285)
                                                      : T.MathUtils.clamp(
                                                          1.021 / camera.aspect,
                                                          0.514,
                                                          0.938,
                                                        );
        camera.fov = T.MathUtils.radToDeg(2 * Math.atan((field + recess * 0.219) / zoom));
      } else if (inside) {
        // Look from a fixed seat rather than orbiting through the shell.
        // A slight downward pitch keeps the controls above the dock.
        hatch?.(false, 0);
        const seat = cabAt(x);
        const facing = rear ? azimuth + Math.PI : azimuth;
        camera.position.set(seat.x, seat.z, -seat.y);
        camera.lookAt(seat.x + Math.cos(facing), seat.z + Math.tan(elevation), -seat.y - Math.sin(facing));
        const field = T.MathUtils.clamp(0.97 / camera.aspect, 0.48, 0.663);
        camera.fov = T.MathUtils.radToDeg(2 * Math.atan(field / zoom));
      } else {
        if (!pistons) elevation += tall * 0.07;
        // Frame the loading lane above the controls on landscape phones.
        if (yard) z -= 0.43 + 1.816 * compact;
        const reach = radius * Math.cos(elevation);
        if (packing) z -= 0.293 * compact;
        const focusY = packing
          ? -1.536
          : table
            ? shuntY
            : yard
              ? -2.58
              : pistons && !diesel
                ? 1.184 * Math.tanh(5 * Math.sin(azimuth))
                : 0;
        const forward = x + reach * Math.cos(azimuth),
          across = focusY + reach * Math.sin(azimuth);
        const eye = z + radius * Math.sin(elevation);
        // Stay above the roof as an orbit crosses the train centreline.
        const beyond = join ? 0 : Math.max(0, forward, -length - forward);
        const clear = 1 - T.MathUtils.smoothstep(Math.hypot(across, beyond), 1.64, 3.92);
        camera.position.set(forward, Math.max(eye, 0.42 + 5.49 * clear), -across);
        camera.lookAt(x, z, -focusY);
        hatch?.(wheels, across);
        // Leave the dock below the axles, even on short landscape phones.
        const field = packing
          ? 3.156
          : table
            ? span * 0.659
            : yard
              ? 18.352 + 2.574 * compact
              : headboard
                ? 2.307
                : pistons
                  ? diesel
                    ? 2.206
                    : 1.804
                  : join && !join.both
                    ? 2.974
                    : wheels || arm
                      ? 4.48
                      : 6.32;
        const fit = Math.max(span / camera.aspect, field) * (1 + 0.201 * compact - 0.121 * tall);
        camera.fov = T.MathUtils.radToDeg(2 * Math.atan(fit / (2 * zoom * radius)));
      }
      cabins?.(
        room || (inside && dessert) || ((bins || activity) && touring) || (lookout && (inside || touring)),
        dark,
        camera.position,
        room?.screen && motion > 0.196,
      );
      if (lookout || tour?.ocean) rails.visible = bed.visible = floor.visible;
      if (table) rails.visible = bed.visible = floor.visible = false;
      eyeRail.set(camera.position.x, -camera.position.z, camera.position.y);
      if (!join && detail.update(eyeRail, mobile)) renderer.shadowMap.needsUpdate = true;
      for (const lights of lamps)
        lights.visible = dark && !inside && !touring && stock.facesViewer(lights, eyeRail);
      camera.updateProjectionMatrix();
      // On a phone the zoom rail sits over the headboard or the
      // open cylinder. Leave room for it while the engine is centred.
      if ((steam || diesel) && ((front && steam) || pistons)) {
        const margin = 1 - T.MathUtils.smoothstep(w, 324, 525);
        camera.projectionMatrix.elements[8] = (diesel ? 0.031 : pistons ? 0.207 : 0.188) * margin;
      }
      camera.projectionMatrix.elements[9] = inside
        ? -0.076 - 0.117 * compact
        : -0.185 * compact - 0.056 * tall;
      camera.projectionMatrixInverse.copy(camera.projectionMatrix).invert();
      // Submit all the train's shader programs before the first draw
      // waits for one of them. In WebKit, linking and immediately using
      // each program in turn can serialize the entire first frame.
      if (firstFrame) {
        renderer.compile(scene, camera);
        firstFrame = false;
      }
      if (room && tour.desk && !inspector) inspector = surveyCamera(scene, trash, tour.desk);
      inspector?.frame(renderer, room, dark);
      privacy?.frame(
        renderer,
        touring && (tour.privacy || room?.partition) ? cars[carAt(x)].partition : undefined,
        fromRear,
        dark,
        motion,
      );
      const detailedRoom = room || lounge?.box || lounge?.phone;
      if (detailedRoom && tour.pass) shadeRoom ??= roomLight(renderer, trash);
      // The projector lights the ceiling independently of the house lights.
      if (detailedRoom && shadeRoom) shadeRoom(scene, camera, lightShow ? 1 - 0.92 * lightShow : 1);
      else renderer.render(scene, camera);
    }
    // Position the two touch targets over the actual grips. Their pivots
    // move independently, and the viewer can turn, zoom or resize.
    const tip = new T.Vector3();
    function gripAt(i) {
      tip.set(-0.023, 0, 0.254).applyMatrix4(handles[i].matrixWorld).project(camera);
      if (Math.abs(tip.z) > 1) return null;
      return { x: (1 + tip.x) * 0.5 * canvas.clientWidth, y: (1 - tip.y) * 0.5 * canvas.clientHeight };
    }
    const carAt = (x) => {
      for (let i = cars.length - 1; i > 0; --i) if (-x >= head(i)) return i;
      return 0;
    };
    const carCenter = (i) => -head(i) - (cars[i].span ?? body) * 0.5;
    function roofAt(x) {
      let i = carAt(x);
      // From either cab, frame the nearest collector. On a specific
      // coach, stay by the equipment the player just selected.
      if (i === 0 || i === cars.length - 1) {
        const step = i === 0 ? 1 : -1;
        for (let j = i; cars[j]; j += step) {
          if (cars[j].pantograph || cars[j].links) {
            i = j;
            break;
          }
        }
      }
      if (cars[i].collectorD !== undefined)
        return { center: -head(i) - cars[i].collectorD, reverse: cars[i].links ? i === 1 : i > 7 };
      // Locate the high parts of the detachable instruments and collector.
      // This also follows a reversed observation dome or an offset cooler
      // without keeping another table of car dimensions in the viewer.
      let front = -body,
        back = 0;
      for (const parts of [cars[i].pantograph, cars[i].windows]) {
        if (!parts) continue;
        for (const { vertices } of parts) {
          for (let j = 0; j < vertices.length; j += 8) {
            if (vertices[j + 2] < 4.02) continue;
            front = Math.max(front, vertices[j]);
            back = Math.min(back, vertices[j]);
          }
        }
      }
      const target =
        front > back ? (front + back) / 2 : steam && i === 0 ? -5.8 : -(cars[i].span ?? body) / 2;
      return { center: -head(i) + target, reverse: i >= cars.length / 2 };
    }
    function nearestDoor(x) {
      let i = carAt(x);
      // A sealed observation or duplex car boards through the central lounge.
      if (['E001', '87'].includes(series) && !cars[i].singleDoors?.length) i = 4;
      // The dining car has no passenger door of its own.
      if (series === 'C62' && i === 9) i = 8;
      const gates = cars[i].entries ?? cars[i].singleDoors ?? cars[i].folding;
      if (!gates?.length) return { center: -nose - 1.6, reverse: false };
      const doors = gates.map((d) => d - head(i));
      const center = doors.reduce((a, b) => (Math.abs(a - x) <= Math.abs(b - x) ? a : b));
      if (cars[i].folding)
        return { center, reverse: !!cars[i].aftOnly || center === doors[1], folding: true };
      // Look through either end toward the saloon and the deck stairs.
      const aftDoor =
        (!!cars[i].singleDoors || !!cars[i].deckRows) && (cars[i].aftOnly || center === doors[1]);
      if (cars[i].coach35 || cars[i].swing) return { center, reverse: center + head(i) < -10 };
      const tail = (i === cars.length - 1 && series !== 'Stars') || (series === 'Max16' && i === 7);
      const reverse = tail !== aftDoor;
      return { center, reverse };
    }
    return {
      length,
      nose,
      rearNose,
      body,
      steam,
      engine: jacket && {
        diesel: !!diesel,
        radius: cars[0].driverRadius,
        x: cars[0].cylinder,
        stroke: cars[0].stroke,
      },
      boxes,
      caseAt(clientX, clientY) {
        const r = canvas.getBoundingClientRect();
        return mail?.pick(camera, {
          x: (2 * (clientX - r.left)) / r.width - 1,
          y: 1 - (2 * (clientY - r.top)) / r.height,
        });
      },
      bayAt(clientX, clientY) {
        const r = canvas.getBoundingClientRect();
        return shed?.pick(camera, {
          x: (2 * (clientX - r.left)) / r.width - 1,
          y: 1 - (2 * (clientY - r.top)) / r.height,
        });
      },
      boxAt(clientX, clientY) {
        const r = canvas.getBoundingClientRect();
        return (
          gantry?.pick(
            camera,
            (2 * (clientX - r.left)) / r.width - 1,
            1 - (2 * (clientY - r.top)) / r.height,
          ) ?? -1
        );
      },
      inset,
      tour,
      keyboard,
      signAt(clientX, clientY) {
        const rect = canvas.getBoundingClientRect();
        const ray = new T.Raycaster();
        ray.setFromCamera(
          {
            x: (2 * (clientX - rect.left)) / rect.width - 1,
            y: 1 - (2 * (clientY - rect.top)) / rect.height,
          },
          camera,
        );
        return [coaches[0], coaches.at(-1)].some(({ body }) => {
          const sheet = body.getObjectByName(series === 'Paleo' ? 'Seasonal headboard' : 'Service curtain');
          return sheet && ray.intersectObject(sheet, false).length;
        });
      },
      itemAt(clientX, clientY) {
        const box = canvas.getBoundingClientRect();
        if (
          leaves ||
          telephone ||
          lunchbox ||
          tour?.windowSeats ||
          teapot ||
          trolley ||
          stationery ||
          planet ||
          stove ||
          relight ||
          fans ||
          benches ||
          tour?.cloth ||
          balcony ||
          (beds && !keyboard?.live)
        ) {
          const ray = new T.Raycaster();
          ray.setFromCamera(
            { x: (2 * (clientX - box.left)) / box.width - 1, y: 1 - (2 * (clientY - box.top)) / box.height },
            camera,
          );
          if (leaves && (prints.hit(ray) || leaves.hit(ray))) return 'sonic';
          if (lunchbox && tour.counter) return lunchbox.hit(ray.ray);
          if (lunchbox) return lunchbox.hit(ray.ray) ? 'box' : undefined;
          if (telephone) return telephone.pick(ray.ray);
          if (tour?.windowSeats) return tour.seatAt(ray.ray);
          if (relight) return relight.hit(ray) ? 'lamps' : undefined;
          if (tour?.cloth) {
            const d = ray.ray.direction;
            const side = Math.sign(d.z);
            if (!side) return;
            const p = ray.ray.at((side * 0.961 - camera.position.z) / d.z, new T.Vector3());
            const i = carAt(p.x),
              c = cars[i],
              local = c.offset + p.x;
            const x = i === cars.length - 1 ? -c.span - local : local;
            return p.y > 1.46 &&
              p.y < 2.52 &&
              c.entries.every((gate) => Math.abs(gate - local) > 0.718) &&
              x < -(i === 0 || i === cars.length - 1 ? 2.35 : 0)
              ? 'cloth'
              : undefined;
          }
          if (teapot) return teapot.hit(ray.ray);
          if (trolley) return trolley.hit(ray.ray) ? 'cart' : undefined;
          if (stationery) return stationery.hit(ray.ray) ? 'stamp' : undefined;
          if (planet) return planet.hit(ray.ray) ? 'stars' : undefined;
          if (stove) return stove.hit(ray.ray) ? 'grill' : undefined;
          if (shutters?.hit(ray.ray)) return 'screen';
          if (benches) return benches.hit(ray) ? 'tip' : undefined;
          if (fans) return fans.hit(ray.ray) ? 'fans' : undefined;
          if (meal && meal.hit(ray.ray)) return 'lunch';
          if (museum && museum.hit(ray.ray)) return 'miniature';
          if (balcony) return ray.intersectObject(balcony, true).length ? 'deck' : undefined;
          if (beds && ray.intersectObjects(beds.units, true).length) return 'beds';
        }
        return (machine ?? inspector ?? privacy ?? canopy ?? keyboard ?? (tour?.ocean ? detail : null))?.pick(
          camera,
          {
            x: (2 * (clientX - box.left)) / box.width - 1,
            y: 1 - (2 * (clientY - box.top)) / box.height,
          },
        );
      },
      gripAt,
      cabAt,
      draw,
      joining,
      discard,
      carAt,
      carCenter,
      roofAt,
      arms,
      nearestDoor,
    };
  } catch (e) {
    discard();
    throw e;
  }
}
