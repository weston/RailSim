// Exercise the actual packaged bridge. Sample once per simulated second,
// including the transfer between a saved trip and a fresh Wasm dispatch.
import assert from 'node:assert/strict';

export async function rideSpeeds(page, engine) {
  const results = await page.evaluate(async () => {
    const { Rides } = await import('./rides.js');
    const { rideTrip } = await import('./ride-trip.js');
    const { testTrip } = await import('./production.js');
    const { dolly } = await import('./works-motion.js');
    const { railGeometry } = await import('./sculpt.js');
    const { carriageSigns } = await import('./side-boards.js');
    const { coachBatches, fittingBatches, slidingDoors } = await import('./coach.js');
    const { chairRows } = await import('./mini-cars.js');
    const { rollingStock } = await import('./finish.js');
    const { underground } = await import('./underground.js');
    const {
      Group,
      Matrix4,
      Mesh,
      MeshStandardMaterial,
      PerspectiveCamera,
      ShaderLib,
      Vector3,
      WebGLCoordinateSystem,
    } = await import('three');
    const { frameView } = await import('./scene.js');
    const core = await (await import('./core.mjs')).default();
    const { models } = core.catalogue();
    const { paintPanel } = await import('./instruments.js');
    const oneHandle = new Set([
      'E233',
      'Chuo',
      'E235',
      'G1000',
      'G1140',
      'OM400',
      'M250',
      'E259',
      'E353',
      '885',
      'GSE',
      'VSE',
      'LSE',
      '001',
      'E261',
      'AE',
      'N100',
      'E001',
      '87',
    ]);
    // Read the rotating part's matrix in the correct direction. Older
    // local trains can have two cranks or a crank paired with a stick.
    const couplingGap = (code) =>
      ['EF210', 'EH500', 'Annaka', 'M250', 'DD51'].includes(code)
        ? 0.8
        : code === 'OM400'
          ? 0.7
          : code === 'LSE'
            ? 0.4
            : [
                  '103',
                  'C57',
                  'Ginga',
                  'Hito',
                  'C62',
                  '8620',
                  '9600',
                  'D51',
                  'C58',
                  'C11',
                  'Yama',
                  '201',
                  '205',
                  'KiHa40',
                  'G1000',
                  'G1140',
                  'Stars',
                  '87',
                  'E001',
                  'E261',
                  'N100',
                  '001',
                  'AE',
                  'E259',
                  'E353',
                  '885',
                  'K80000',
                ].includes(code)
              ? 0.5
              : 0.55;
    const split = (m) => m.family !== 1 && !oneHandle.has(m.code);
    const twinEntrances = (m) =>
      (m.family !== 0 &&
        ![
          '87',
          'E001',
          'E261',
          'N100',
          '285',
          'Rapit',
          'GSE',
          'VSE',
          'LSE',
          'K50000',
          'K80000',
          'AE',
          '001',
          '885',
        ].includes(m.code)) ||
      [
        'E1',
        'E4',
        'Max16',
        'E2',
        'E5',
        'H5',
        'E7',
        'N700S',
        'Kamome',
        '0',
        '100',
        '200',
        '300',
        '500',
        '500W',
        '700',
        'RailStar',
        '800',
      ].includes(m.code);
    const deck = (m, i) => m.code === '100' && i >= 6 && i <= 9;
    const miniSet = (m) => ['400L', 'E3', 'E6', 'E8'].includes(m.code);
    const aftOnly = (m, i) =>
      (m.code === 'E353' && i > 0 && i < 8) ||
      (m.code === 'Rapit' && (i % 2 === 0 || i === 5)) ||
      (['K50000', 'GSE'].includes(m.code) && (!i || i >= 4)) ||
      (['K80000', '001'].includes(m.code) && (i === 0 || i === 7)) ||
      (m.code === 'Stars' && [2, 3, 5].includes(i)) ||
      (m.code === '87' && i >= 2 && i <= 7) ||
      (m.code === 'E001' && [1, 5, 8].includes(i)) ||
      (m.code === 'E261' && i !== 3 && i !== 4) ||
      (m.code === 'N100' && i !== 1) ||
      (m.code === 'AE' && i === 7) ||
      (m.code === 'LSE' && i >= 5) ||
      (m.code === 'VSE' && i >= 5 && i < 9) ||
      (['400L', 'E3', 'E6', '285'].includes(m.code) && (i === 0 || i === 6)) ||
      (['E2', '200'].includes(m.code) && i === 8) ||
      (['E5', 'H5'].includes(m.code) && i >= 8) ||
      (m.code === 'E7' && i === 10) ||
      (m.code === '800' && (i === 0 || i === 5)) ||
      (m.code === '500' && (i === 0 || i === 7)) ||
      (m.code === '500W' && (i === 0 || i === 15 || (i >= 7 && i <= 9))) ||
      deck(m, i);
    const foreOnly = (m, i) =>
      (m.code === 'E353' && i === 8) ||
      (m.code === 'E259' && i === 5) ||
      (miniSet(m) && !aftOnly(m, i)) ||
      (m.code === '0' && (i === 6 || i === 7));
    const powerAxis = (m) => (['103', '201', 'KiHa40', 'DD51'].includes(m.code) ? 1 : 8);
    const brakeAxis = (m) => (m.family === 0 ? 4 : ['103', '201', '205', 'KiHa40'].includes(m.code) ? 1 : 8);
    const desk = {
      code: 'DD51',
      speed: 47,
      acceleration: 0.82,
      from: 'Tokyo',
      to: 'Yokohama',
      km: 1.6,
      analogue: true,
    };
    const draw = (state, part = false) =>
      paintPanel(document.createElement('canvas'), state, part).getContext('2d');
    const pixels = (ctx, x, y, w, h) => ctx.getImageData(x, y, w, h).data;
    const changes = (a, b) => a.reduce((n, v, i) => n + (Math.abs(v - b[i]) > 8 ? 1 : 0), 0);
    const panel = draw(desk),
      full = pixels(panel, 168, 240, 448, 72);
    const meters = (state) => pixels(draw(state, 'meters'), 0, 0, 448, 72);
    const card = (ctx) => pixels(ctx, 0, 203, 768, 32);
    const braking = { ...desk, acceleration: -1.25 };
    if (changes(pixels(panel, 168, 240, 88, 72), pixels(draw(braking), 168, 240, 88, 72)) < 50)
      throw Error('Locomotive meters did not respond to the controller');
    if (changes(full, meters(desk)) > full.length * 0.02 || changes(meters(desk), meters(braking)) < 100)
      throw Error('Instrument patch disagrees with the full dashboard or does not respond to braking');
    if (
      changes(card(panel), card(draw(braking))) > 0 ||
      changes(card(panel), card(draw({ ...desk, from: desk.to, to: desk.from }))) < 100
    )
      throw Error('Trip card should update on reversal and stay still under braking');
    if (core.showModel(models.length) !== null || core.modelPose(0, 0, 0) !== null)
      throw Error('Unknown train in showroom');
    const stock = rollingStock({ coordinateSystem: WebGLCoordinateSystem });
    // Compare actual draw buffers with the separate Wasm door transforms.
    // A shared shell can have a different number of openings on car nine.
    function checkSeatRange(code, cars) {
      const trash = new Set();
      const palette = core.surfaces(0);
      const material = new MeshStandardMaterial();
      trash.add(material);
      const build = (parts) => {
        const group = new Group();
        for (const p of parts) {
          const geometry = railGeometry(p);
          trash.add(geometry);
          group.add(new Mesh(geometry, material));
        }
        return group;
      };
      const detail = chairRows(code, palette, build, (m) => trash.add(m));
      const turns = core.turnSeats(1);
      const bodies = cars.map((car, i) => {
        const body = new Group();
        body.matrix.makeRotationZ(0.34 * i).setPosition(80 - 21 * i, 5 * i, 0.126 * i);
        detail.fit(car, body, i)?.(turns);
        return body;
      });
      for (const [i, car] of cars.entries()) {
        const body = bodies[i];
        const [near, far] = body.children;
        trash.add(far.geometry);
        if (
          (far.count + (car.fixedPlaces ?? 0)) * 4 !== car.seats.length ||
          far.geometry.index.count / 3 > 150 ||
          !far.geometry.attributes.color.array.every(Number.isFinite) ||
          near.children.some((m) => m.instanceMatrix !== far.instanceMatrix) ||
          (car.swivel && far.instanceMatrix.array[0] !== -1)
        )
          throw Error('Distant seats lost a row, colour or rotation on ' + code);
        for (const [dy, high, low] of [
          [1, true, false],
          [13, true, false],
          [16, false, true],
          [13, false, true],
          [11, true, false],
          [220, false, false],
        ]) {
          const eye = new Vector3(car.seats[4 * (car.fixedPlaces ?? 0)], dy, 2.17).applyMatrix4(body.matrix);
          detail.update(eye, true);
          if (near.visible !== high || far.visible !== low)
            throw Error('Seat detail on a curve ' + code + ' ' + i);
          if (detail.update(eye, true)) throw Error('Static seats invalidated the shadow map');
          if (dy === 220) {
            detail.update(eye, true, i);
            if (!near.visible || far.visible) throw Error('Interior seats hidden ' + code);
          }
        }
      }
      for (const a of trash) a.dispose();
    }
    function checkMotion({ cars, surfaces }, poses, code) {
      const engine = cars[0];
      const { start, end } = engine.rods;
      if (end - start !== 20 || cars.slice(code === 'Yama' ? 2 : 1).some((c) => c.rods))
        throw Error('Incorrect steam linkage range on ' + code);
      const finishes = surfaces.map(({ name }) => new MeshStandardMaterial({ name }));
      const merge = fittingBatches(finishes, () => {});
      const car = new Group(),
        railway = new Group();
      const batches = coachBatches(
        railway,
        (parts) => {
          const group = new Group();
          for (const p of merge(parts)) group.add(new Mesh(railGeometry(p), finishes[p.id]));
          return group;
        },
        false,
      );
      railway.add(car);
      const moving = batches.parts(engine, 0, car);
      for (const piece of moving) {
        piece.matrixAutoUpdate = false;
        car.add(piece);
      }
      batches.finish();
      const layers = car.children.filter((c) => c.isSkinnedMesh);
      if (layers.length !== 1) throw Error('Unbatched motion on ' + code);
      const mesh = layers[0];
      const { position, skinIndex, skinWeight } = mesh.geometry.attributes;
      const seen = new Set();
      const fixed = new Vector3(),
        actual = new Vector3(),
        expected = new Vector3();
      const matrices = moving.map(() => new Matrix4());
      // Compare sampled vertices at all four quarters of a turn. Include
      // a translated and rotated parent, as on a curving route.
      for (const [j, pose] of poses.entries()) {
        car.rotation.z = 0.73 * j;
        car.position.set(170 - 19 * j, 86 * j, 0.42 * j);
        for (const [i, piece] of moving.entries()) {
          piece.matrix.fromArray(pose, 16 * (i + 1));
          piece.matrixWorldNeedsUpdate = true;
          matrices[i].copy(piece.matrix);
        }
        railway.updateMatrixWorld(true);
        for (let i = 0; i < position.count; i += 7) {
          const joint = skinIndex.getX(i);
          if (joint >= end - start || skinWeight.getX(i) !== 1 || skinWeight.getY(i) !== 0)
            throw Error('Steam gear lost its rigid transform on ' + code);
          seen.add(joint);
          fixed.fromBufferAttribute(position, i);
          mesh.applyBoneTransform(i, actual.copy(fixed));
          expected.copy(fixed).applyMatrix4(matrices[start + joint]);
          if (!(expected.distanceTo(actual) < 1e-5) || !mesh.boundingSphere.containsPoint(actual))
            throw Error('Invalid link pose or bounds on ' + code);
        }
      }
      if (seen.size !== 20) throw Error('Missing links on ' + code);
      batches.dispose();
      railway.traverse((p) => p.geometry?.dispose());
      for (const material of finishes) material.dispose();
    }
    function checkDoors({ cars, surfaces }, code, frames, opened, closed) {
      const finishes = surfaces.map(
        ({ name }) => new MeshStandardMaterial({ name, transparent: name === 'Glass' }),
      );
      const merge = fittingBatches(finishes, () => {});
      const joined = slidingDoors(cars, finishes);
      const moving = new Map(),
        templates = new Set(),
        buffers = new Set();
      const nodes = Array.from({ length: frames }, () => ({ matrix: new Matrix4() }));
      let i = 0;
      for (const [j, car] of cars.entries()) {
        const shell = joined.cars[j];
        const groups = car.folding
          ? car.folding.length * 2
          : car.entries
            ? 2
            : (car.singleDoors?.length ?? 0) + Number(!!car.step);
        for (let leaf = 0; leaf < groups; leaf++) {
          const slot = (car.doorPart ?? 4) + leaf;
          const panels = car.parts[slot];
          const loose = shell.parts[slot];
          for (const part of panels) {
            if ((!j || j === cars.length - 1) && finishes[part.id].transparent) {
              if (!loose.includes(part)) throw Error(code + ' lost separate cab door glass');
              continue;
            }
            const p = shell.body.find((p) => p.drive && p.vertices === part.vertices);
            if (!p || loose.includes(part)) throw Error(code + ' lost or doubled a door panel');
            moving.set(p, i + 1 + slot);
          }
        }
        i += 1 + car.parts.length;
        if (!groups || templates.has(shell.body)) continue;
        templates.add(shell.body);
        const packed = merge(shell.body);
        for (const part of packed)
          if (part.dynamic) {
            const g = railGeometry(part);
            buffers.add(g.attributes.position.data);
            g.dispose();
          }
      }
      if (templates.size && !buffers.size) throw Error(code + ' missing sliding doors');
      for (const pose of [opened, closed, opened]) {
        nodes.forEach((node, index) => node.matrix.fromArray(pose, 16 * index));
        joined.update(nodes);
        for (const [part, index] of moving) {
          const range = part.drive.ranges.find((r) => r.source === part.vertices);
          if (!range || !buffers.has(range.motion.data)) throw Error(code + ' missing door buffer');
          const {
            motion: { data },
            offset,
            source,
          } = range;
          const x = pose[index * 16 + 12],
            y = pose[index * 16 + 13];
          for (let v = 0; v < source.length; v += 8) {
            if (part.drive.folding) {
              const matrix = nodes[index].matrix;
              const p = new Vector3().fromArray(source, v).applyMatrix4(matrix);
              const normal = new Vector3().fromArray(source, v + 3).transformDirection(matrix);
              if (
                new Vector3().fromArray(data.array, offset + v).distanceTo(p) > 0.000002 ||
                new Vector3().fromArray(data.array, offset + v + 3).distanceTo(normal) > 0.000002
              )
                throw Error(code + ' loose folding panel or normal');
              continue;
            }
            if (
              data.array[offset + v] !== Math.fround(source[v] + x) ||
              data.array[offset + v + 1] !== Math.fround(source[v + 1] + y) ||
              data.array[offset + v + 2] !== source[v + 2]
            )
              throw Error(code + ' door left its track');
          }
        }
        for (const data of buffers) {
          const [range] = data.updateRanges;
          if (data.updateRanges.length !== 1 || range.start + range.count !== data.array.length)
            throw Error(code + ' invalid door upload');
          data.clearUpdateRanges();
        }
        joined.update(nodes);
        for (const data of buffers) if (data.updateRanges.length) throw Error(code + ' idle door upload');
      }
      finishes.forEach((m) => m.dispose());
    }
    const rides = models.map((m, index) => {
      let book = new Rides(models);
      book.unlimited = true;
      if (book.model !== m && !book.buyTrain(m.code)) throw Error(m.code);
      const depart = () => {
        const run = rideTrip(book);
        if (
          !core.beginRun(run.t.model, run.limit, run.t.load, true) ||
          !core.useRoute(run) ||
          !core.command('journeyPower', 1)
        )
          throw Error('Dispatch failed ' + m.code);
        core.command('warp', 8);
        return run;
      };
      let run = depart(),
        peak = 0,
        seconds = 0,
        last = 0,
        resumed = false;
      const cars = core.assemble(0),
        frames = core.pose(0).slice(),
        design = core.status().design;
      if (
        cars.length !== m.rideCars ||
        (['E5', 'H5'].includes(m.code) && design.nose !== 1200) ||
        design.cars !== m.rideCars ||
        design.capacity !== m.rideCapacity ||
        run.t.load > design.capacity ||
        (m.family === 0
          ? cars.length < 6 || cars.length > 16
          : cars.length !==
            (['EH500', 'Annaka', 'C62'].includes(m.code)
              ? 14
              : ['EF210', 'DD51'].includes(m.code)
                ? 13
                : m.code === 'E353'
                  ? 9
                  : m.code === 'M250'
                    ? 16
                    : ['E235', 'LSE', '205'].includes(m.code)
                      ? 11
                      : ['103', '201', 'E233', 'VSE', 'E001', '87'].includes(m.code)
                        ? 10
                        : m.code === 'Chuo'
                          ? 12
                          : ['Gunma', '285', 'GSE', 'Yama', 'D51'].includes(m.code)
                            ? 7
                            : ['323', 'K80000', 'AE', '001', 'E261', 'Stars', 'RailStar'].includes(m.code)
                              ? 8
                              : [
                                    'Rapit',
                                    'K50000',
                                    'E259',
                                    '885',
                                    'N100',
                                    'G1000',
                                    'G1140',
                                    'OM400',
                                    'C11',
                                    'C57',
                                    'C58',
                                  ].includes(m.code)
                                ? 6
                                : m.code === 'Hito'
                                  ? 4
                                  : ['Ginga', 'Paleo'].includes(m.code)
                                    ? 5
                                    : m.cars))
      )
        throw Error('Wrong formation ' + m.code);
      const yate70 = m.code === '103';
      const yate25 = m.code === '205';
      const ginza = ['G1000', 'G1140'].includes(m.code);
      const kiha = m.code === 'KiHa40';
      const parcel = m.code === 'M250';
      const momotaro = m.code === 'EF210';
      const kintaro = ['EH500', 'Annaka'].includes(m.code);
      const osaka400 = m.code === 'OM400';
      const kokuden = yate70 || m.code === '201' || yate25;
      const s51 = m.code === 'E926';
      const testSet = m.code === 'E956' || m.code === '923';
      const yamabiko = m.code === 'E2';
      const kagayaki = m.code === 'E7';
      const hayabusa = ['E5', 'H5'].includes(m.code);
      const tsubame = m.code === '800';
      const mini = miniSet(m);
      const pairMax = m.code === 'Max16';
      const maxSet = m.code === 'E1' || m.code === 'E4' || pairMax;
      const kodama = m.code === '500';
      const w9 = m.code === '500W';
      const supreme = ['N700S', '700', '300', '200', 'RailStar'].includes(m.code);
      const kamome = m.code === 'Kamome';
      if (
        tsubame ||
        mini ||
        kodama ||
        w9 ||
        supreme ||
        kamome ||
        ['Rapit', 'GSE', 'VSE', 'LSE', 'K80000', 'E259', 'E353', 'AE', '001'].includes(m.code)
      )
        checkSeatRange(m.code, cars);
      const n1 = m.code === '0';
      const hikari = m.code === '100';
      const yamanote = m.code === 'E235';
      const shonan = m.code === 'E233';
      const rapid = m.code === 'Chuo';
      const ls01 = m.code === '323';
      const seto = m.code === '285';
      const shiki = m.code === 'E001';
      const mizu = m.code === '87';
      const stars = m.code === 'Stars';
      const saphir = m.code === 'E261';
      const spacia = m.code === 'N100';
      const laview = m.code === '001';
      const skyliner = m.code === 'AE';
      const narita = m.code === 'E259';
      const azusa = m.code === 'E353';
      const sonic = m.code === '885';
      const hinotori = m.code === 'K80000';
      const shima = m.code === 'K50000';
      const kansai = m.code === 'Rapit';
      const gse = m.code === 'GSE';
      const vse = m.code === 'VSE';
      const lse = m.code === 'LSE';
      const articulated = vse || lse;
      if (
        (!testSet &&
          !yamabiko &&
          !kagayaki &&
          !hayabusa &&
          !tsubame &&
          !mini &&
          !kodama &&
          !w9 &&
          !supreme &&
          !kamome &&
          !hikari &&
          !n1 &&
          !seto &&
          !kansai &&
          !hinotori &&
          !narita &&
          !azusa &&
          !sonic &&
          !shiki &&
          !mizu &&
          !stars &&
          !saphir &&
          !spacia &&
          !laview &&
          !skyliner &&
          !kintaro &&
          !momotaro &&
          m.code !== 'DD51' &&
          !maxSet &&
          m.code !== '8620' &&
          m.code !== '9600' &&
          m.code !== 'D51' &&
          m.code !== 'C58' &&
          m.code !== 'C62' &&
          m.code !== 'Hito' &&
          m.code !== 'Ginga' &&
          m.code !== 'Paleo' &&
          m.code !== 'C11' &&
          m.code !== 'C57' &&
          m.code !== 'Yama' &&
          !parcel &&
          !kokuden &&
          !ginza &&
          !osaka400 &&
          !s51 &&
          !shima &&
          !gse &&
          !articulated &&
          new Set(m.code === 'Gunma' || ls01 ? cars.map((c) => c.body) : cars).size >
            (m.code === 'Gunma' ? 5 : yamanote ? 6 : shonan ? 9 : rapid ? 8 : 4)) ||
        cars[0] === cars.at(-1)
      )
        throw Error('Coach templates were lost ' + m.code);
      const middle = cars.slice(1, -1);
      for (const [i, car] of cars.entries()) {
        const tail = i === cars.length - 1;
        const active = !i || (tail && !['EF210', 'EH500', 'Annaka', 'DD51'].includes(m.code));
        if (!!car.lamps !== active) throw Error('Wrong lit end on ' + m.code);
        if (!active) continue;
        const lights = car.lamps;
        if (!lights.length || lights.length % 7 || !lights.every(Number.isFinite))
          throw Error('Invalid lamp list on ' + m.code);
        const body = new Group();
        const halo = stock.headlamps(body, lights, tail);
        const g = halo.geometry;
        const n = lights.length / 7;
        if (['E5', 'H5'].includes(m.code) && (n !== (tail ? 2 : 4) || Math.abs(lights[4]) < 0.604))
          throw Error('Hayabusa projector count or orientation on ' + m.code);
        if (
          (m.code === 'E8' && n !== (tail ? 6 : 4)) ||
          (['400L', 'E3'].includes(m.code) && n !== (tail ? 2 : 4))
        )
          throw Error('Wrong Tsubasa lights on ' + m.code);
        if (g.index.count !== 6 * n || g.attributes.position.count !== 4 * n || halo.visible)
          throw Error('Invalid light batch on ' + m.code);
        const sight = (distance) =>
          stock.facesViewer(halo, {
            x: g.boundingSphere.center.x + (tail ? -distance : distance),
            y: 1.2,
            z: 2.4,
          });
        if (sight(-15) || !sight(15) || sight(320)) throw Error('Lamp visibility mismatch on ' + m.code);
        for (let j = 0; j < n; j++) {
          const v = 4 * j;
          const axis = g.attributes.normal;
          const norm = Math.hypot(axis.getX(v), axis.getY(v), axis.getZ(v));
          if (Math.abs(norm - 1) > 1e-5 || Math.sign(g.attributes.radius.getX(v)) !== (tail ? -1 : 1))
            throw Error('Invalid light direction or colour on ' + m.code);
        }
        g.dispose();
      }
      if (
        !shonan &&
        !rapid &&
        !seto &&
        !kansai &&
        !hinotori &&
        !narita &&
        !azusa &&
        !sonic &&
        !shiki &&
        !mizu &&
        !stars &&
        !saphir &&
        !spacia &&
        !laview &&
        !skyliner &&
        !kintaro &&
        !parcel &&
        !kokuden &&
        !s51 &&
        !shima &&
        !gse &&
        !articulated &&
        m.code !== 'Gunma' &&
        !maxSet &&
        m.code !== '8620' &&
        m.code !== '9600' &&
        m.code !== 'D51' &&
        m.code !== 'C58' &&
        m.code !== 'C62' &&
        m.code !== 'Hito' &&
        m.code !== 'Ginga' &&
        m.code !== 'Paleo' &&
        m.code !== 'C11' &&
        m.code !== 'C57' &&
        m.code !== 'Yama' &&
        middle.some(
          (car, i) =>
            !deck(m, i + 1) &&
            !(n1 && (i === 3 || i === 7)) &&
            !(yamanote && i === 8) &&
            !(ls01 && i === 2) &&
            !(osaka400 && i === 2) &&
            (car.body !== middle[0].body ||
              (!kamome && !aftOnly(m, i + 1) && !foreOnly(m, i + 1) && car.parts !== middle[0].parts)),
        )
      )
        throw Error('Duplicated intermediate car geometry on ' + m.code);
      if (
        parcel &&
        (m.speed !== 130 ||
          m.rideCapacity !== 322 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 327.2) > 0.0001 ||
          new Set(cars.map((c) => c.body)).size !== 6 ||
          !cars[0].cargo ||
          cars.flatMap((c) => c.bays).length !== 28 ||
          cars[0].parts[0] === cars[2].parts[0] ||
          cars.some((c, i) => {
            const motor = i < 2 || i > 13;
            return (
              c.cargo.length !== c.bays.length ||
              c.cargo.some((box) => box !== cars[0].cargo[0]) ||
              c.deck !== 1 ||
              c.span !== (i === 0 || i === 15 ? 19.9 : motor ? 19.5 : 19.7) ||
              c.bays.length !== (motor ? 1 : 2) ||
              c.bays.some((x) => x > -4.705 || x < 4.705 - c.span) ||
              !!c.collectorD !== motor ||
              c.parts[0] !== cars[motor ? 0 : 2].parts[0] ||
              (!i && c.lamps.length !== 28) ||
              (i === 15 && c.lamps.length !== 14)
            );
          }))
      )
        throw Error('M250 container, lamps or wheel set');
      if (kintaro) {
        const wagons = cars.slice(2),
          mineral = m.code === 'Annaka';
        if (
          m.speed !== (mineral ? 95 : 110) ||
          m.rideCapacity !== (mineral ? 483 : 256) ||
          cars[0].span !== 12.1 ||
          cars[1].span !== 11.7 ||
          cars[0].lamps.length !== 28 ||
          cars[1].lamps ||
          cars[0].body === cars[1].body ||
          cars[1].body === cars[2].body ||
          cars[1].offset !== 12.9 ||
          cars[2].offset !== 25.4 ||
          new Set(wagons.map((w) => w.insignia)).size !== 12 ||
          new Set(wagons.map((w) => w.body)).size !== 2 ||
          wagons.some(
            (w, i) =>
              w.parts[0] !== cars[2].parts[0] ||
              w.lamps ||
              Math.abs(w.span - (mineral ? 10.5 : 19.6) - (i === 11 ? 0.4 : 0)) > 0.001 ||
              (mineral
                ? w.cargo
                : w.cargo.length !== 2 ||
                  w.cargo[0] !== cars[2].cargo[1] ||
                  w.bays.some((x, j) => Math.abs(x + (j ? 14.44 : 4.848)) > 0.001)),
          )
        )
          throw Error('EH500 twin unit or freight on ' + m.code);
      }
      if (m.code === 'DD51') {
        const wagons = cars.slice(1);
        if (
          m.speed !== 95 ||
          m.rideCapacity !== 540 ||
          cars[0].span !== 17.6 ||
          Math.abs(wagons[0].offset - 18.4) > 0.0001 ||
          cars[0].lamps.length !== 14 ||
          Math.abs(wagons.at(-1).offset + wagons.at(-1).span - 180.84) > 0.0001 ||
          new Set(wagons.map((w) => w.insignia)).size !== 12 ||
          new Set(wagons.map((w) => w.body)).size !== 2 ||
          cars[0].parts[0] === cars[1].parts[0] ||
          wagons.some(
            (w, i) =>
              w.lamps ||
              w.parts[0] !== cars[1].parts[0] ||
              Math.abs(w.span - (i === 11 ? 13.17 : 12.77)) > 0.0001,
          )
        )
          throw Error('DD51 or Taki 1000 oil wagons');
      }
      if (momotaro) {
        const wagons = cars.slice(1),
          loads = wagons.flatMap((w) => w.cargo);
        if (
          m.speed !== 110 ||
          m.rideCapacity !== 300 ||
          cars[0].span !== 17.8 ||
          Math.abs(wagons.at(-1).offset + wagons.at(-1).span - 263) > 0.0001 ||
          loads.length !== 60 ||
          new Set(loads).size !== 3 ||
          new Set(wagons.map((w) => w.insignia)).size !== 12 ||
          new Set(wagons.map((w) => w.body)).size !== 2 ||
          cars[0].cargo ||
          cars[0].lamps.length !== 14 ||
          cars[0].parts[0] === cars[1].parts[0] ||
          wagons.some(
            (w, i) =>
              w.lamps ||
              w.bays.length !== 5 ||
              w.parts[0] !== cars[1].parts[0] ||
              w.span !== (i === 11 ? 20 : 19.6) ||
              w.deck !== 1 ||
              w.cargoLength !== 3.715 ||
              w.cargoWidth !== 2.45 ||
              w.cargoHeight !== 2.5 ||
              w.bays.some((x, j) => Math.abs(x + 2.0055 + 3.776 * j) > 0.001),
          )
        )
          throw Error('EF210 traction or Koki 107 wagon');
      }
      if (
        kiha &&
        (m.speed !== 95 ||
          m.rideCapacity !== 192 ||
          cars.length !== 2 ||
          cars.some(
            (c, i) =>
              c.span !== 21.05 ||
              c.offset !== i * 21.55 ||
              c.lamps.length !== 14 ||
              c.seats.length !== 66 * 4 ||
              c.singleDoors.some(
                (d, j) =>
                  Math.abs(
                    d +
                      [
                        [2.718, 18.582],
                        [2.468, 18.332],
                      ][i][j],
                  ) > 0.0001,
              ),
          ))
      )
        throw Error('KiHa 40 paired cabs, seats, lights or vestibules');
      if (
        osaka400 &&
        (m.speed !== 95 ||
          m.rideCapacity !== 807 ||
          new Set(cars.map((c) => c.body)).size !== 4 ||
          cars[0].lamps.length !== 16 * 7 ||
          cars.at(-1).lamps.length !== 8 * 7 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '27,39,39,27,39,27' ||
          cars.some(
            (c, i) =>
              Math.abs(c.offset - (i ? 18.7 * i + 0.55 : 0)) > 1e-6 ||
              c.span !== (i === 0 || i === 5 ? 18.55 : 18),
          ))
      )
        throw Error('Osaka 400 formation, lamps or cross seats');
      if (ginza) {
        const heritage = m.code === 'G1140';
        if (
          m.speed !== 65 ||
          m.rideCapacity !== 610 ||
          new Set(cars.map((c) => c.body)).size !== 3 ||
          cars[0].lamps.length !== (heritage ? 7 : 14) ||
          cars[5].lamps.length !== 14 ||
          cars.some(
            (c, i) =>
              c.offset !== (i ? 16 * i + 0.25 : 0) ||
              c.span !== (i === 0 || i === 5 ? 15.75 : 15.5) ||
              c.seats.length / 4 !== (i === 0 || i === 5 ? 28 : heritage ? 36 : 40),
          )
        )
          throw Error('Ginza lamps, seating or length ' + m.code);
      }
      if (kokuden) {
        const motor = [1, 2, 4, 5, 7, 8];
        if (
          cars.map((c) => c.seats.length / 4).join(',') !==
            (yate25 ? '48,54,54,54,54,54,54,54,54,30,48' : '48,54,54,54,54,54,54,54,54,48') ||
          m.rideCapacity !== (yate25 ? 1578 : 1424) ||
          m.speed !== 100 ||
          new Set(cars.map((c) => c.body)).size !== (yate70 ? 8 : 6) ||
          (cars[0].parts[0] === cars[1].parts[0]) === yate70 ||
          cars.some(
            (c, i) =>
              c.parts[0] !== cars[+(yate70 && motor.includes(i))].parts[0] ||
              c.offset !== (i ? 20 * i + 0.25 : 0) ||
              c.span !== (i === 0 || i === cars.length - 1 ? 19.75 : 19.5) ||
              c.fan,
          )
        )
          throw Error(m.code + ' bench, axle, fan or offset mismatch');
      }
      if (
        s51 &&
        (cars.map((c) => c.seats.length / 4).join(',') !== '6,8,12,4,12,4' ||
          m.rideCapacity !== 46 ||
          m.speed !== 275 ||
          Math.abs(cars[5].offset + cars[5].span - 128) > 0.001 ||
          new Set(cars.map((c) => c.body)).size !== 6 ||
          cars[2].parts[0] === cars[1].parts[0] ||
          cars[1].parts[0] !== cars[3].parts[0] ||
          cars.some((c, i) => c.singleDoors.length !== 1 || c.span !== (i === 0 || i === 5 ? 22.725 : 19.95)))
      )
        throw Error('East i seating, instrument cars, wheels or dimensions');
      if (lse) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '50,44,30,36,44,44,44,36,32,44,50' ||
          m.rideCapacity !== 454 ||
          m.speed !== 110 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 145.2) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 1 ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.gallery ||
              c.width !== 1.45 / 1.65 ||
              c.folding?.length !== 1 ||
              c.span !== (!i || i === 10 ? 16.15 : 12.1) ||
              c.style !== 0 ||
              c.pitch !== 0.97 ||
              !!c.aftOnly !== aftOnly(m, i) ||
              c.doorPart !== (i ? 3 : 6) ||
              c.parts[0] !== c.parts[1] ||
              c.parts[0] !== cars[0].parts[0],
          )
        )
          throw Error('7004 seating, axle sharing or gates');
        if (
          cars[1].parts[2] !== cars[2].parts[2] ||
          cars[1].parts[2] !== cars[7].parts[2] ||
          cars[1].parts[2] === cars[3].parts[2]
        )
          throw Error('FS008 bogies need unpowered frames');
      }
      if (vse) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '48,40,12,40,40,40,40,10,40,48' ||
          m.rideCapacity !== 358 ||
          m.rideCars !== 10 ||
          m.speed !== 110 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 146.8) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 1 ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.gallery ||
              c.width !== 1.4 / 1.65 ||
              c.singleDoors.length !== 1 ||
              c.span !== (!i || i === 9 ? 17.925 : 13.25) ||
              c.style !== 0 ||
              c.pitch !== 1.05 ||
              !!c.aftOnly !== aftOnly(m, i) ||
              c.doorPart !== (i ? 3 : 6) ||
              c.parts[0] !== c.parts[1] ||
              c.parts[0] !== (!i || i === 9 ? cars[0].parts[0] : cars[0].parts[2]),
          )
        )
          throw Error('50001 seating, pivots or gate positions');
        if (
          Math.abs(cars[0].seats[67] - (5 * Math.PI) / 180) > 0.0001 ||
          cars[0].parts[2] === cars[0].parts[0] ||
          cars[0].parts[5] !== cars[1].parts[2] ||
          cars[4].parts[2] === cars[5].parts[2] ||
          cars.at(-1).parts[2] !== cars[0].parts[4]
        )
          throw Error('VSE seat turn or running gear');
      }
      if (gse) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '56,60,64,40,64,60,56' ||
          m.rideCapacity !== 400 ||
          m.speed !== 110 ||
          m.rideCars !== 7 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 142.6) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 1 ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.ladder ||
              c.width !== 1.439 / 1.65 ||
              c.singleDoors.length !== 1 ||
              c.span !== (!i || i === 6 ? 21.025 : 19.45) ||
              c.style !== 0 ||
              c.pitch !== 0.983 ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('GSE cabin layout, deck or entrance');
      }
      if (stars) {
        if (
          cars.map((c) => c.seats?.length / 4 || 0).join() !== '0,0,0,2,4,6,4,4' ||
          m.rideCapacity !== 20 ||
          m.speed !== 100 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 163.5) > 1e-4 ||
          cars.some(
            (car, i) =>
              car.chair ||
              car.chairs ||
              car.beds ||
              car.piano ||
              !!car.aftOnly !== aftOnly(m, i) ||
              (i && (car.singleDoors.length !== 1 || car.parts.length !== 5)),
          )
        )
          throw Error('Seven Stars rooms, running gear or boarding doors');
      }
      if (mizu) {
        if (
          cars.map((c) => c.seats?.length / 4 || 0).join() !== '0,6,6,6,0,0,4,6,6,0' ||
          m.rideCapacity !== 34 ||
          m.speed !== 110 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 208) > 1e-4 ||
          cars.some((c, i) => c.chair || c.chairs || c.balcony || !!c.aftOnly !== aftOnly(m, i)) ||
          cars.map((c) => c.singleDoors.length).join() !== '0,1,1,1,1,1,1,1,1,0'
        )
          throw Error('Mizukaze dimensions, beds or car doors');
      }
      if (shiki) {
        if (
          cars.map((c) => c.seats?.length / 4 || 0).join() !== '0,6,6,6,0,0,4,6,6,0' ||
          m.rideCapacity !== 34 ||
          m.speed !== 110 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 213.13) > 0.0001 ||
          cars.some((c, i) => c.chair || c.chairs || c.piano || !!c.aftOnly !== aftOnly(m, i)) ||
          cars.map((c) => c.singleDoors.length).join() !== '0,1,1,1,2,1,0,1,1,0'
        )
          throw Error('Shiki-shima berths, entrance or equipment');
      }
      if (saphir) {
        if (
          cars.map((c) => c.seats?.length / 4 || 0).join(',') !== '20,20,20,0,14,36,30,24' ||
          m.rideCapacity !== 164 ||
          m.speed !== 120 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 165.37) > 0.0001 ||
          cars.some(
            (c, i) =>
              !!c.chair !== (!i || i >= 4) ||
              c.ocean ||
              c.suites ||
              c.singleDoors?.length !== 1 ||
              (c.chair && c.pitch !== (i ? 1.16 : 1.25)) ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('Saphir RS1 consist');
      }
      if (spacia) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '20,35,56,56,22,23' ||
          m.rideCapacity !== 212 ||
          m.speed !== 120 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 122.66) > 0.0001 ||
          cars.some(
            (c, i) =>
              !!c.chair !== (i >= 1 && i <= 3) ||
              c.skylight ||
              c.singleDoors?.length !== 1 ||
              (c.chair && c.pitch !== (i === 1 ? 1.2 : 1.1)) ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('Tobu N101 consist');
      }
      if (laview) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '26,60,60,60,48,60,60,48' ||
          m.rideCapacity !== 422 ||
          m.speed !== 105 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 160.6) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 1 ||
          cars.some(
            (c, i) =>
              !c.chair ||
              c.partition ||
              c.singleDoors?.length !== 1 ||
              c.pitch !== 1.07 ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('Seibu 001-A consist');
      }
      if (skyliner) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '40,56,56,52,42,56,56,40' ||
          m.rideCapacity !== 398 ||
          m.speed !== 160 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 153) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 1 ||
          cars.some(
            (c, i) =>
              !c.chair ||
              c.vending ||
              c.singleDoors?.length !== 1 ||
              c.pitch !== 1.05 ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('AE01 airport consist');
      }
      if (sonic) {
        const [green, ordinary] = cars[0].seatGroups;
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '40,46,60,60,60,48' ||
          m.rideCapacity !== 314 ||
          m.speed !== 130 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 125.3) > 0.0001 ||
          green.start !== 0 ||
          green.count !== 12 ||
          !green.chair?.length ||
          ordinary.start !== 12 ||
          ordinary.count !== 28 ||
          ordinary.chair !== cars[1].chair ||
          green.chair === ordinary.chair ||
          cars[0].greenPitch !== 1.15 ||
          cars.some(
            (c, i) =>
              c.bogies?.length !== 2 ||
              c.pitch !== 0.98 ||
              c.singleDoors?.length !== 1 ||
              c.singleDoors[0] !== (i ? -3.39 : -12.595) ||
              c.axles !== 4 ||
              (i > 0 && c.chair !== ordinary.chair),
          )
        )
          throw Error('SM11 White Sonic compartments');
        // Exercise the two material and detail groups independently.
        const first = cars[0];
        const rows = first.seatGroups.map((g) => ({
          ...g,
          width: first.width,
          seats: first.seats.subarray(4 * g.start, 4 * (g.start + g.count)),
        }));
        checkSeatRange('885', [...rows, ...cars.slice(1)]);
      }
      if (azusa) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '48,66,64,66,64,30,64,64,58' ||
          m.rideCapacity !== 524 ||
          m.speed !== 130 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 186.36) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          cars.some(
            (c, i) =>
              !c.chair ||
              c.number !== i + 4 ||
              c.singleDoors?.length !== (i ? 1 : 2) ||
              c.style !== (i === 5 ? 0 : 1) ||
              c.pitch !== (c.style ? 0.96 : 1.16) ||
              !!c.aftOnly !== (i > 0 && i < 8),
          )
        )
          throw Error('S103 Chuo formation');
      }
      if (narita) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '40,56,56,56,54,28' ||
          m.rideCapacity !== 290 ||
          m.speed !== 130 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 124.5) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          cars.some(
            (c, i) =>
              !c.chair ||
              c.luggage ||
              c.singleDoors?.length !== (i === 5 ? 1 : 2) ||
              c.style !== (i === 5 ? 0 : 1) ||
              c.pitch !== (c.style ? 1.02 : 1.16) ||
              c.aftOnly,
          )
        )
          throw Error('Ne008 airport consist');
      }
      if (hinotori) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '21,52,52,40,48,41,52,21' ||
          m.rideCapacity !== 327 ||
          m.speed !== 130 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 166.2) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          cars.some(
            (c, i) =>
              !c.chair ||
              c.comfort ||
              c.chairs ||
              c.singleDoors?.length !== 1 ||
              c.style !== (i === 0 || i === 7 ? 0 : 1) ||
              c.pitch !== (c.style ? 1.16 : 1.3) ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('HV51 raised premium and accessible seating');
      }
      if (shima) {
        if (
          cars.map((c) => (c.seats?.length || 0) / 4).join(',') !== '27,28,0,26,30,27' ||
          m.rideCapacity !== 138 ||
          m.speed !== 130 ||
          cars.length !== 6 ||
          Math.abs(cars[5].offset + cars[5].span - 125.2) > 0.0001 ||
          cars.some((c, i) => !!c.chair !== (i !== 2 && i !== 3) || c.chairs || c.singleDoors?.length !== 1)
        )
          throw Error('Kintetsu SV01 coach or seat layout');
      }
      if (kansai) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '44,60,46,48,31,23' ||
          m.rideCapacity !== 252 ||
          m.speed !== 120 ||
          m.rideCars !== 6 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 125.5) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.lid ||
              c.width !== 1.425 / 1.65 ||
              c.singleDoors.length !== 1 ||
              c.upperWindows ||
              c.span !== (!i || i === 5 ? 21.475 : 19.95) ||
              c.style !== Number(i >= 4) ||
              c.pitch !== (i >= 4 ? 1.2 : 1.03) ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('Incorrect 50706 seating, locker or entrance');
      }
      if (seto) {
        if (
          cars.map((c) => c.seats.length / 4).join(',') !== '21,26,20,14,30,26,21' ||
          m.rideCapacity !== 158 ||
          m.speed !== 130 ||
          m.rideCars !== 7 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 149.84) > 0.0001 ||
          cars.some(
            (c, i) =>
              c.chairs ||
              c.rooms ||
              c.width !== 1.4675 / 1.65 ||
              c.singleDoors.length !== 1 ||
              c.span !== (i === 0 || i === 6 ? 21.395 : 20.75) ||
              !c.upperWindows ||
              !!c.aftOnly !== aftOnly(m, i),
          )
        )
          throw Error('Incorrect Sunrise sleeper formation, entrances or berths');
      }
      if (m.code === 'Yama') {
        if (
          m.speed !== 85 ||
          m.rideCapacity !== 245 ||
          cars[0].driverRadius !== 0.7 ||
          cars[1].driverRadius !== 0.875 ||
          cars[1].doorPart !== cars[1].rods?.end ||
          cars[0].span !== 19.23 ||
          cars[1].span !== 20.03 ||
          cars[1].offset !== 19.73 ||
          !cars[1].rods ||
          cars[1].lamps ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 146.51) > 0.00001 ||
          cars.map((c) => c.seats?.length / 4 || 0).join(',') !== '0,0,23,64,40,72,46' ||
          cars
            .slice(2)
            .some(
              (c, i) =>
                c.coach35 !== i + 1 ||
                c.chairs ||
                c.balcony ||
                c.parts.length !== 5 + (i % 2) ||
                !!c.aftOnly !== (i === 0 || i === 2),
            )
        )
          throw Error('Incorrect double-header, gates, or return-trip coach order');
      }
      if (maxSet) {
        const e1 = m.code === 'E1';
        const unit = [75, 133, 119, 124, 110, 122, 91, 43];
        const counts = e1
          ? [86, 121, 121, 135, 124, 110, 110, 91, 75, 91, 91, 80]
          : pairMax
            ? [...unit, ...unit]
            : unit;
        const leaves = new Map();
        if (
          m.speed !== 240 ||
          cars.length !== counts.length ||
          m.rideCapacity !== (e1 ? 1235 : pairMax ? 1634 : 817) ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - (e1 ? 302.1 : pairMax ? 402.4 : 201.4)) > 0.0001 ||
          cars.some(
            (c, i) =>
              (pairMax &&
                (c.maxUnit !== (i < 8 ? 1 : 2) ||
                  Math.abs(c.offset - cars[i % 8].offset - (i < 8 ? 0 : 201)) > 0.0001)) ||
              c.seats.length !== 4 * counts[i] ||
              c.singleDoors.length !== 2 ||
              !c.maxFloors?.[1] ||
              c.kioskAt !== undefined,
          )
        )
          throw Error(m.code + ' changed double deck population');
        let green = 0;
        for (const c of cars) {
          let seen = 0;
          for (const [i, level] of c.maxFloors.entries()) {
            const { start, count, rows, style, chair } = level;
            if (style === 0) green += count;
            const section = Array.from({ length: count }, (_, k) =>
              Array.from(c.seats.slice((k + start) * 4, (k + start) * 4 + 4)),
            );
            if (
              seen !== start ||
              !count ||
              !rows ||
              new Set(section.map((a) => a[0])).size !== rows ||
              section.some(
                ([x, y, z]) =>
                  x > 0 ||
                  x < -c.span ||
                  Math.abs(y) > 1.41 ||
                  Math.abs(z - [1.301, 2.936, 1.66][i]) > 0.0001,
              ) ||
              (leaves.has(style) && leaves.get(style) !== chair)
            )
              throw Error(m.code + ' mismatched chair template or floor');
            leaves.set(style, chair);
            seen += count;
          }
        }
        if (green !== (e1 ? 102 : pairMax ? 108 : 54) || leaves.size !== 5)
          throw Error(m.code + ' Green Car or moquette count');
      }
      if (m.code === 'C58') {
        const coaches = cars.slice(1);
        if (
          m.speed !== 85 ||
          m.rideCapacity !== 109 ||
          cars[0].span !== 18.025 ||
          Math.abs(cars[5].offset + cars[5].span - 118.275) > 1e-5 ||
          coaches.map((c) => (c.seats?.length || 0) / 4).join(',') !== '28,25,10,46,0' ||
          new Set(coaches.map((c) => c.body)).size !== 5 ||
          coaches.some(
            (c, i) =>
              !c.swing ||
              c.imperial ||
              c.parts.length !== (i === 0 || i === 4 ? 7 : 5) ||
              c.doorPart !== c.parts.length - 1 ||
              c.singleDoors.length !== 1,
          )
        )
          throw Error('C58 1 ceremonial train axle or seat layout');
      }
      if (m.code === 'D51') {
        const coaches = cars.slice(1);
        if (
          m.speed !== 85 ||
          m.rideCapacity !== 472 ||
          cars[0].span !== 19.25 ||
          Math.abs(cars[6].offset + cars[6].span - 139.5) > 1e-5 ||
          coaches.map((c) => c.seats.length / 4).join(',') !== '48,88,88,80,88,80' ||
          new Set(coaches.map((c) => c.body)).size !== 4 ||
          new Set(coaches.map((c) => c.insignia)).size !== 6 ||
          coaches.some(
            (c, i) =>
              !c.swing ||
              c.vintage ||
              c.parcels ||
              c.parts.length !== (i ? 6 : 5) ||
              c.singleDoors.length !== (i ? 2 : 1),
          )
        )
          throw Error('D51 1 OHaNi, OHa, SuHaFu or coach plaques');
      }
      if (m.code === '9600') {
        if (
          m.speed !== 65 ||
          m.rideCapacity !== 168 ||
          cars.map((c) => c.span).join(',') !== '16.313,19.5,19.75' ||
          Math.abs(cars[2].offset + cars[2].span - 56.563) > 1e-5 ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.seats.length !== 4 * (i ? 80 : 88) ||
                !c.swing ||
                c.parts.length !== 6 ||
                c.singleDoors.length !== 2 ||
                c.vintage,
            )
        )
          throw Error('Kyuroku tender, OHa and OHaFu coaches');
      }
      if (m.code === '8620') {
        if (
          m.speed !== 95 ||
          m.rideCapacity !== 208 ||
          cars[0].span !== 16.679 ||
          Math.abs(cars[2].offset + cars[2].span - 52.929) > 0.00001 ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.seats.length !== 4 * (i ? 100 : 108) ||
                c.parts.length !== 13 ||
                !c.swing ||
                c.singleDoors.length !== 9 ||
                c.museum ||
                c.tipSeats ||
                c.singleDoors.some(
                  (d, j) => Math.abs(d + (i && j === 8 ? 15.814 : 1.23 + 1.88 * j)) > 0.00001,
                ),
            )
        )
          throw Error('Kyoto Steam Train seating or hinged gates');
      }
      if (m.code === 'C62') {
        const coaches = cars.slice(1);
        if (
          m.speed !== 110 ||
          m.rideCapacity !== 682 ||
          cars[0].span !== 21.225 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 281.475) > 1e-5 ||
          coaches.map((c) => c.seats?.length / 4 || 0).join(',') !==
            '48,80,80,80,80,80,44,44,0,44,44,44,14' ||
          new Set(coaches.map((c) => c.body)).size !== 5 ||
          new Set(coaches.map((c) => c.insignia)).size !== 13 ||
          cars[13].doorPart !== 6 ||
          coaches.some(
            (c, i) =>
              !c.insignia ||
              c.chairs ||
              c.salon ||
              c.balcony ||
              c.parts.length !== (i === 12 ? 7 : i === 8 ? 4 : 5) ||
              !!c.aftOnly !== (i === 0) ||
              !!c.swing !== (i !== 8) ||
              c.singleDoors.length !== (i === 8 ? 0 : 1),
          )
        )
          throw Error('Tsubame order, seating plan, swing doors or coach templates');
      }
      if (m.code === 'Hito') {
        if (
          m.speed !== 85 ||
          m.rideCapacity !== 132 ||
          cars[0].span !== 16.515 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 76.765) > 1e-5 ||
          cars.map((c) => c.seats?.length / 4 || 0).join(',') !== '0,40,48,44' ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.chairs ||
                c.hitoyoshi ||
                c.parts.length !== 5 ||
                !!c.aftOnly !== (i === 0) ||
                c.singleDoors.length !== 1,
            )
        )
          throw Error('SL Hitoyoshi tender, seating plan or entrances');
      }
      if (m.code === 'Ginga') {
        if (
          m.speed !== 85 ||
          m.rideCapacity !== 176 ||
          cars[0].span !== 18.025 ||
          cars.at(-1).span !== 19.75 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 98.275) > 1e-5 ||
          cars.map((c) => c.seats?.length / 4 || 0).join(',') !== '0,32,62,64,18' ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.chairs ||
                c.ginga ||
                c.parts.length !== (i === 0 ? 6 : 5) ||
                !!c.aftOnly !== i > 0 ||
                c.singleDoors.length !== (i ? 1 : 2),
            )
        )
          throw Error('SL Ginga galleries, spacing, or accessibility bay');
      }
      if (m.code === 'C11') {
        if (
          m.speed !== 75 ||
          m.rideCapacity !== 240 ||
          cars[0].span !== 12.4 ||
          cars[2].span !== 19.5 ||
          cars.at(-1).span !== 21.05 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 117.85) > 1e-5 ||
          cars.map((c) => c.seats?.length / 4 || 0).join(',') !== '0,36,40,64,64,36' ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.chairs ||
                c.grill ||
                c.marsh ||
                c.parts.length !== (i === 0 || i === 4 ? 5 : 6) ||
                !!c.aftOnly !== (i === 0) ||
                c.singleDoors.length !== (i === 0 || i === 4 ? 1 : 2),
            )
        )
          throw Error('Wrong SL Winter Marsh consist, doors or seating');
      }
      if (m.code === 'C57') {
        if (
          m.speed !== 100 ||
          m.rideCapacity !== 245 ||
          !cars.every((c, i) => Math.abs(c.offset - (i ? 20.53 + 21.3 * (i - 1) : 0)) < 0.00001) ||
          cars[0].span !== 20.03 ||
          cars.at(-1).span !== 21.05 ||
          cars.map((c) => c.seats?.length / 4 || 0).join(',') !== '0,46,72,40,64,23' ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.coach35 !== 5 - i ||
                c.chairs ||
                c.balcony ||
                c.singleDoors.length !== (i % 2 ? 2 : 1) ||
                c.parts.length !== 5 + (i % 2) ||
                !!c.aftOnly !== (i === 0),
            )
        )
          throw Error('SL Yamaguchi seating, pitch or gates');
      }
      if (m.code === 'Paleo') {
        if (
          m.rideCapacity !== 324 ||
          cars.map((c) => (c.seats?.length ?? 0) / 4).join(',') !== '0,80,88,88,68' ||
          cars
            .slice(1)
            .some(
              (c, i) =>
                c.folding?.length !== 2 ||
                c.parts.length !== 8 ||
                !c.insignia?.length ||
                Math.abs(c.offset - 18.55 - i * 21.3) > 0.001 ||
                c.sash ||
                c.chairs,
            ) ||
          Math.abs(cars.at(-1).span + cars.at(-1).offset - 103.475) > 0.001
        )
          throw Error('Paleo counter, 12 Series doors or coach spacing');
      }
      if (m.code === 'Gunma') {
        if (
          m.rideCapacity !== 512 ||
          cars.map((c) => (c.seats?.length ?? 0) / 4).join(',') !== '0,80,88,88,88,88,80' ||
          cars
            .slice(1)
            .some(
              (c) =>
                !c.insignia?.length || c.folding?.length !== 2 || c.parts.length !== 8 || c.chairs || c.sash,
            )
        )
          throw Error('Wrong Gunma consist, glazing or seating');
        for (const j of [2, 4]) {
          const a = cars[j],
            b = cars[j + 1];
          if (a.body !== b.body || a.parts !== b.parts || a.insignia === b.insignia)
            throw Error('Middle Oha 12 pair lost shared shell or individual numbers');
        }
      }
      if (rapid) {
        if (
          m.rideCapacity !== 1739 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '39,54,54,86,94,48,54,54,54,54,54,39' ||
          cars.some(
            (c, i) =>
              !!c.upperWindows !== [3, 4].includes(i) || c.entries.length !== (c.upperWindows ? 2 : 4),
          ) ||
          cars[3].deckRows !== 10 ||
          !cars[3].swivel ||
          cars[3].swivel !== cars[4].swivel ||
          cars[2].body === cars[5].body ||
          cars[6] !== cars[9] ||
          cars[6].pantograph === cars[1].pantograph ||
          cars[2] !== cars[7]
        )
          throw Error('Incorrect T1 saloons, shared furniture or collector layout');
      }
      if (shonan) {
        if (
          m.rideCapacity !== 1412 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '40,60,54,90,90,54,54,54,60,40'
        )
          throw Error('Lost E-01 facing seats, end saloons or seats between the wheels');
        if (
          cars[1].body !== cars[8].body ||
          cars[5] !== cars[7] ||
          [5, 6, 7].some((i) => cars[i].body !== cars[2].body || cars[i].parts !== cars[2].parts) ||
          cars[2].body === cars[1].body ||
          new Set(middle.map((c) => c.body)).size !== 4 ||
          cars.some((c, i) => !!c.upperWindows !== (i === 3 || i === 4)) ||
          cars[6].pantograph === cars[2].pantograph
        )
          throw Error('Incorrect Shonan coach reuse or Green Car placement');
      }
      if (ls01) {
        if (
          m.rideCapacity !== 1197 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '43,49,49,49,49,49,49,35' ||
          cars[1].pantograph === cars[4].pantograph ||
          cars[2].body === cars[3].body ||
          new Set(middle.map((c) => c.body)).size !== 2
        )
          throw Error('Incorrect LS01 seat allocation, car 4 or standby arm');
      }
      if (yamanote) {
        const pattern = cars.map((c) => c.seats.length / 4).join(',');
        if (
          pattern !== '39,51,51,51,51,51,51,51,51,48,39' ||
          m.rideCapacity !== 1724 ||
          cars[8].body === cars[9].body ||
          cars[8].entries[3] + 0.9 >= cars[9].entries[3] ||
          cars[2].pantograph !== cars[8].pantograph ||
          cars[5].pantograph === cars[2].pantograph
        )
          throw Error('Yamanote layout, car 10 doors or standby collector mismatch');
      }
      if (hikari) {
        const low = middle.filter((_, i) => !deck(m, i + 1));
        if (
          low.some((c) => !c.windows?.length || !c.chairs) ||
          new Set(low.map((c) => c.windows)).size !== 4 ||
          new Set(middle.map((c) => c.body)).size !== 4 ||
          cars[6] !== cars[8] ||
          cars.some(
            (c, i) =>
              !!c.restaurant !== (i === 7) || !!c.upperWindows !== deck(m, i) || !!c.aftOnly !== deck(m, i),
          )
        )
          throw Error('Incorrect Grand Hikari car order or template reuse');
      } else if (n1) {
        const panes = middle.filter((c) => !c.buffet).map((c) => c.windows);
        if (
          new Set(middle.map((c) => c.body)).size !== 2 ||
          cars[4] !== cars[8] ||
          cars.some((c, i) => !!c.buffet !== (i === 4 || i === 8)) ||
          cars[4].singleDoors.join(',') !== '-11.16,-21.08' ||
          cars[6].parts.at(-1) !== cars[1].parts[4] ||
          cars[7].singleDoors.join(',') !== '-1.6' ||
          panes.some((p) => !p?.length) ||
          new Set(panes).size !== 4
        )
          throw Error('N1 lost a shared coach, first-class entrance or buffet');
      } else if (kodama) {
        if (
          m.speed !== 285 ||
          m.rideCapacity !== 557 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '53,100,78,78,74,68,51,55' ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.span !== (i === 0 || i === 7 ? 26.65 : 24.45) ||
              c.offset === undefined,
          ) ||
          cars[1].pantograph === cars[6].pantograph ||
          new Set(cars.map((c) => c.chair)).size !== 3
        )
          throw Error('Kodama car lengths, chairs or pantographs changed');
      } else if (kamome) {
        if (
          m.rideCapacity !== 391 ||
          m.speed !== 260 ||
          cars.map((c) => c.rows).join(',') !== '11,20,12,18,18,13' ||
          cars.map((c) => c.seats.length / 4).join(',') !== '40,76,42,86,86,61' ||
          cars.some(
            (c, i) =>
              !c.chair?.length || c.chairs || c.style !== Math.min(i, 3) || c.singleDoors.length !== 2,
          ) ||
          middle.some((c) => c.parts[0] !== middle[0].parts[0] || !c.windows?.length) ||
          new Set(middle.map((c) => c.parts)).size !== 4 ||
          new Set(cars.map((c) => c.chair)).size !== 4 ||
          Math.abs(cars[2].singleDoors[0] + 3.637) > 0.001 ||
          Math.abs(cars[4].singleDoors[1] + 21.44) > 0.001 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 154.7) > 0.001
        )
          throw Error('Kamome Y1 layout, doors, capacity or chair sharing changed');
      } else if (m.code === 'RailStar') {
        if (
          m.speed !== 285 ||
          m.rideCapacity !== 571 ||
          design.nose !== 920 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '65,100,80,80,72,72,50,52' ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.comfort ||
              c.style !== (i >= 3 ? 0 : 1) ||
              c.singleDoors.length !== 2 ||
              (c.fixedPlaces ?? 0) !== (i === 7 ? 16 : 0),
          ) ||
          Math.abs(cars[7].offset + cars[7].span - 204.7) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          cars[1].windows === cars[3].windows ||
          cars[4].windows !== cars[5].windows
        )
          throw Error('E1 saloons, compartments or doors changed');
      } else if (m.code === '200') {
        if (
          m.rideCapacity !== 700 ||
          design.nose !== 556 ||
          cars.map((c) => c.seats.length / 4).join(',') !== '50,80,70,80,95,80,58,80,52,55' ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.comfort ||
              c.style !== (i === 8 ? 0 : 1) ||
              c.singleDoors.length !== (i === 8 ? 1 : 2) ||
              c.span !== (!i || i === 9 ? 24.875 : 24.45),
          ) ||
          Math.abs(cars[9].offset + cars[9].span - 250.3) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2
        )
          throw Error('K47 doors and seats');
      } else if (supreme) {
        if (
          m.rideCapacity !== 1323 ||
          design.nose !== (m.code === '700' ? 920 : m.code === '300' ? 666 : 768) ||
          cars.map((c) => c.seats.length / 4).join(',') !==
            '65,100,85,100,90,100,75,68,64,68,63,100,90,100,80,75' ||
          cars.some(
            (c, i) =>
              c.chairs ||
              !c.chair?.length ||
              c.comfort ||
              c.style !== (i >= 7 && i <= 9 ? 0 : 1) ||
              c.singleDoors.length !== 2 ||
              c.span !== (i === 0 || i === 15 ? (m.code === '300' ? 25.775 : 27.075) : 24.45) ||
              c.offset === undefined,
          ) ||
          Math.abs(cars[15].offset + cars[15].span - (m.code === '300' ? 402.1 : 404.7)) > 0.0001 ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          new Set(middle.map((c) => c.windows)).size !== 8
        )
          throw Error('Tokaido seat maps, doors or end cars changed');
      } else if (w9) {
        if (
          m.speed !== 300 ||
          m.rideCapacity !== 1324 ||
          cars.map((c) => c.seats.length / 4).join(',') !==
            '53,100,90,100,95,100,75,68,64,68,63,100,95,100,90,63' ||
          cars.some(
            (c, i) =>
              c.junior ||
              c.chairs ||
              !c.chair?.length ||
              c.style !== (i >= 7 && i <= 9 ? 3 : 0) ||
              c.span !== (i === 0 || i === 15 ? 26.65 : 24.45) ||
              c.offset === undefined,
          ) ||
          !cars[4].pantograph ||
          cars[4].pantograph !== cars[12].pantograph ||
          new Set(cars.map((c) => c.chair)).size !== 2 ||
          new Set(middle.map((c) => c.windows)).size !== 7
        )
          throw Error('W9 car lengths, Green Cars, shared parts or seat maps changed');
      } else if (tsubame) {
        const turning = core.turnSeats(0.5);
        if (
          cars.some((c, i) => !c.swivel?.length || c.chairs || !!c.aftOnly !== aftOnly(m, i)) ||
          cars.map((c) => c.rows).join(',') !== '12,20,18,18,17,14' ||
          cars.map((c) => c.seats.length / 4).join(',') !== '46,80,72,72,66,56' ||
          cars[1].pantograph === cars[4].pantograph ||
          Math.abs(cars[0].singleDoors[0] + 23.52) > 0.001 ||
          Math.abs(cars[5].singleDoors[0] + 1.48) > 0.001 ||
          turning.length !== 32 ||
          turning[0] !== -1 ||
          turning[16] !== 1
        )
          throw Error('Lost rotating seats, doors or staggered pantographs on U001');
      } else if (hayabusa) {
        const other = cars.slice(0, -1);
        checkSeatRange(m.code, other);
        if (
          m.rideCapacity !== 723 ||
          new Set(middle.map((c) => c.windows)).size !== 4 ||
          cars.map((c) => c.rows).join(',') !== '6,20,17,20,12,20,17,20,14,6' ||
          cars.map((c) => c.seats.length / 4).join(',') !== '29,98,85,98,59,98,85,98,55,18' ||
          cars.some(
            (c, i) =>
              c.span !== (i === 0 || i === 9 ? 26.225 : 24.45) || c.chairs || !!c.aftOnly !== aftOnly(m, i),
          ) ||
          other.some((c, i) => !c.chair?.length || c.style !== (i === 8 ? 0 : 1) || c.recliner) ||
          other.slice(0, 8).some((c) => c.chair !== other[0].chair) ||
          other[8].chair === other[0].chair ||
          cars.at(-1).recliner?.length !== 4 ||
          Math.abs(cars.at(-1).offset + cars.at(-1).span - 253) > 0.001
        )
          throw Error('U38 lost a seat, instrumented recliner, window, door or shared part');
      } else if (kagayaki) {
        const windows = middle.map((c) => c.windows);
        if (
          windows.some((w) => !w?.length) ||
          new Set(windows).size !== 5 ||
          windows[0] !== windows[2] ||
          windows[1] !== windows[3] ||
          cars[10].parts.at(-1) !== cars[1].parts.at(-1)
        )
          throw Error('Missing E7 Green Car or duplicate windows');
        if (
          cars.at(-1).chairs ||
          cars.at(-1).recliner?.length !== 4 ||
          cars.filter((c) => c.recliner).length !== 1
        )
          throw Error('E7 GranClass seats missing');
        const flat = core.recline(0),
          tilt = core.recline(1);
        if (
          flat.length !== 64 ||
          !tilt.every(Number.isFinite) ||
          tilt[28] - flat[28] < 0.2 ||
          Math.abs(tilt[34] - Math.SQRT1_2) > 1e-6 ||
          tilt[50] < 0.5
        )
          throw Error('GranClass slide, recline or leg rest failed');
      } else if (yamabiko) {
        const windows = middle.map((c) => c.windows);
        if (
          windows.some((w) => !w?.length) ||
          new Set(windows).size !== 4 ||
          windows[0] !== windows[2] ||
          windows[0] !== windows[4] ||
          windows[0] !== windows[6] ||
          windows[1] !== windows[5] ||
          cars[8].parts.at(-1) !== cars[1].parts.at(-1)
        )
          throw Error('Missing or duplicated E2 panels or door');
      } else if (mini) {
        const layout = {
          '400L': '20,67,60,68,64,64,56',
          E3: '23,67,60,68,64,60,52',
          E6: '22,32,58,58,66,58,30',
          E8: '26,36,66,62,62,58,42',
        }[m.code];
        const gateCount = { '400L': 1, E3: 1, E6: 2, E8: 3 }[m.code];
        const silver = m.code === '400L';
        if (
          silver &&
          (cars[5].chair === cars[1].chair ||
            cars[0].span !== 22.8 ||
            cars[1].span !== 19.95 ||
            Math.abs(cars[6].offset + cars[6].span - 148.65) > 0.001)
        )
          throw Error('400 Series reserved car or body mismatch');
        if (
          new Set(middle.map((c) => c.parts)).size !== gateCount ||
          cars.map((c) => c.places).join(',') !== layout ||
          cars.some(
            (c, i) =>
              !c.chair?.length ||
              c.chairs ||
              !!c.aftOnly !== aftOnly(m, i) ||
              (i && i !== 6 && !c.windows?.length) ||
              c.singleDoors.length !== 1 ||
              c.seats.length / 4 !== c.places - (m.code === 'E8' && i === 1 ? 2 : 0),
          ) ||
          cars[0].chair === cars[1].chair ||
          cars.slice(1).some((c, i) => c.chair !== cars[silver && i >= 4 ? 5 : 1].chair) ||
          Math.abs(cars[1].singleDoors[0] + (silver || m.code === 'E3' ? 1.6 : 6.084)) > 0.001
        )
          throw Error('Mini-Shinkansen cabin, wheelchair bay, seat or entry mismatch on ' + m.code);
      } else if (testSet) {
        const strips = middle.map((c) => c.windows);
        const alfa = m.code === 'E956';
        if (
          strips.some((w) => !w?.length) ||
          new Set(strips).size !== (alfa ? 7 : 5) ||
          (alfa && strips[2] !== strips[4])
        )
          throw Error('Missing test panels on ' + m.code);
      } else if (cars.some((c) => c.windows)) throw Error('Unexpected test windows on ' + m.code);
      const arms = cars.flatMap((car, index) => (car.pantograph ? [index + 1] : []));
      const expectedArms = {
        100: '4,6,12,14',
        500: '2,7',
        '500W': '5,13',
        E2: '4,6',
        E1: '6,10',
        E4: '4,6',
        Max16: '4,6,12,14',
        '400L': '2,4',
        E3: '2,4',
        E6: '2,6',
        E8: '2,6',
        E7: '3,7',
        E5: '3,7',
        H5: '3,7',
        E956: '3,7',
        E926: '2,4,6',
        923: '2,6',
        200: '2,4,8,10',
        300: '6,9,12',
        700: '5,12',
        RailStar: '2,7',
        800: '2,5',
        N700S: '5,12',
        Kamome: '2,5',
        E233: '3,7,9',
        Chuo: '2,7,10',
        323: '2,5,8',
        285: '3,5',
        Rapit: '2,5',
        K50000: '2,4,5',
        K80000: '2,3,5,7',
        E259: '3,5',
        E353: '2,4,7',
        885: '2,5',
        AE: '2,4,6,8',
        '001': '2,4,6',
        N100: '3,5',
        E001: '2,3,8,9',
        E261: '3,5,7',
        GSE: '2,4,6',
        VSE: '3,8',
        LSE: '2,5,7,10',
        103: '3,6,9',
        201: '2,5,8',
        205: '3,6,9',
        E235: '3,6,9',
        OM400: '',
        G1000: '',
        G1140: '',
        0: '2,4,6,8,10,12',
      }[m.code];
      if (expectedArms !== undefined && arms.join(',') !== expectedArms)
        throw Error('Wrong cars fitted with pantographs on ' + m.code);
      if (m.code === '300') {
        const touch = (c) =>
          c.pantograph.some((p) => p.vertices.some((v, i) => i % 8 === 2 && Math.abs(v - 5.288) < 0.0001));
        if (
          touch(cars[5]) ||
          !touch(cars[8]) ||
          !touch(cars[11]) ||
          cars.some((c, i) => !!c.insignia !== [4, 7, 10].includes(i))
        )
          throw Error('J21 arms and fairings');
      }
      if (['E5', 'H5'].includes(m.code)) {
        if (new Set(middle.map((car) => car.body)).size !== 1 || cars[2].parts !== cars[6].parts)
          throw Error('Changing the collector should keep the shared Hayabusa coach');
        const atWire = (car) =>
          car.pantograph.some((part) =>
            part.vertices.some((v, i) => i % 8 === 2 && Math.abs(v - 5.288) < 0.0001),
          );
        if (cars[2].links || cars[6].links || atWire(cars[2]) || !atWire(cars[6]))
          throw Error('E5 needs a folded arm on 3 and a raised arm on 7 during rides');
      }
      // The same mesh may appear in many poses. Check each distinct
      // template once, including the fallback to 32-bit indices.
      const tunnel = underground(),
        colours = [];
      const palette = core.surfaces(0).map((surface, id) => {
        const { name } = surface;
        if (shonan || rapid) {
          const expected = { Paint: shonan ? 0xf2771d : 0xf97915, Ribbon: shonan ? 0x18723e : 0xf97915 };
          if (expected[name] && surface.rgb !== expected[name])
            throw Error('Incorrect E233 livery on ' + m.code);
        }
        if (name === 'Safflower' && m.code === 'E3') {
          const mat = stock.finish(surface);
          const shader = { ...ShaderLib.physical, uniforms: {} };
          mat.onBeforeCompile(shader);
          const fragment = shader.fragmentShader;
          if (
            !shader.uniforms.uGold ||
            !shader.uniforms.uCoat ||
            !shader.vertexShader.includes('vGold = uv.x') ||
            !fragment.includes('uGold, vGold') ||
            fragment.indexOf('uGold, vGold') > fragment.indexOf('if(uCoat<1.') ||
            ![cars[0], cars.at(-1)].every((car) => car.body.some((part) => part.id === id))
          )
            throw Error('Tsubasa lost its safflower gradient or assembly sweep');
          return mat;
        }
        const panel = ['Paint', 'Ribbon', 'Body'].includes(name);
        if (panel) colours.push(id);
        const mat = panel ? stock.finish(surface, design.steam) : new MeshStandardMaterial({ name });
        tunnel.apply(mat);
        return mat;
      });
      const merge = fittingBatches(palette, (material) => {
        if (material.name !== 'Livery') return;
        const shader = { ...ShaderLib.physical, uniforms: {} };
        material.onBeforeCompile(shader);
        const { uCoat, uRaining, uLocal, uTrimPBR, uTrimColours } = shader.uniforms;
        // The factory paints over brushed metal. Selecting the colour
        // after the sweep makes a finished car appear from the first frame.
        const tint = shader.fragmentShader.indexOf('diffuseColor.rgb=vTrimColour;');
        if (
          !uCoat ||
          !uLocal ||
          !uRaining ||
          tint < 0 ||
          shader.fragmentShader.indexOf('diffuseColor.rgb=mix(') < tint
        )
          throw Error('Lost factory paint or reflections on ' + m.code);
        colours.forEach((id, slot) => {
          const finish = palette[id];
          const surface = uTrimPBR.value[slot];
          if (
            !finish.color.equals(uTrimColours.value[slot]) ||
            material.clearcoat !== finish.clearcoat ||
            surface.x !== finish.roughness ||
            surface.y !== finish.metalness ||
            surface.z !== 0
          )
            throw Error('Changed finish on ' + m.code);
        });
      });
      const pieces = new Set(
        cars.flatMap((c) =>
          [
            c.body,
            ...c.parts,
            ...(c.bogies ?? []),
            c.pantograph,
            c.windows,
            c.swivel,
            ...(c.recliner ?? []),
          ].filter(Boolean),
        ),
      );
      const size = (parts, key) => parts.reduce((n, p) => n + p[key].length, 0);
      for (const original of pieces) {
        const packed = merge(original);
        if (
          size(original, 'vertices') !== size(packed, 'vertices') ||
          size(original, 'indices') !== size(packed, 'indices') ||
          (original === cars[0].body && packed.length >= original.length)
        )
          throw Error('Lost parts or batching on ' + m.code);
        const panels = original.filter((p) => colours.includes(p.id));
        const combined = packed.find((p) => palette[p.id].name === 'Livery');
        if (panels.length > 1 !== !!combined) throw Error('Lost livery batch on ' + m.code);
        if (combined) {
          let v = 0;
          for (const part of panels) {
            const slot = colours.indexOf(part.id);
            for (let i = 0; i < part.vertices.length; i++, v++) {
              const expected = i % 8 === 6 ? slot : part.vertices[i];
              if (combined.vertices[v] !== expected)
                throw Error('Panel moved or changed colour on ' + m.code);
            }
          }
          if (v !== combined.vertices.length) throw Error('Extra panels on ' + m.code);
        }
        for (const part of packed) {
          const count = part.vertices.length / 8;
          if (count <= 65535 !== part.indices instanceof Uint16Array)
            throw Error('Wrong width for index buffer on ' + m.code);
          if (!['Fittings', 'Livery'].includes(palette[part.id].name)) continue;
          for (const index of part.indices) if (index >= count) throw Error('Bad fitting on ' + m.code);
        }
      }
      palette.forEach((p) => p.dispose());
      for (const part of [...cars[0].body, ...core.world('route', design.series % 8, 0)]) {
        const geometry = railGeometry(part);
        const before = geometry.boundingSphere.clone();
        geometry.computeBoundingSphere();
        if (!before.equals(geometry.boundingSphere)) throw Error('Visibility changed on ' + m.code);
        geometry.dispose();
      }
      const pitch = (m.length + 0.55) / m.cars;
      let offset = 3;
      const linear = ['0', '100', '200'].includes(m.code);
      function checkSlider() {
        const motion = core.pose(0);
        const pointer = 3 + cars[0].parts.length * 16;
        const expected =
          (m.code === '200' ? 1.69 / 1.65 : 1) * (0.22 + 0.54 * (0.5 - Math.min(1, (motion[2] * 3.6) / 300)));
        if (Math.abs(motion[pointer + 13] - expected) > 0.0001 || motion[pointer + 10] !== 1)
          throw Error('Cab speed strip disagrees with ' + m.code + ' at ' + motion[2] + ' m/s');
      }
      if (linear) checkSlider();
      // Use the shipped camera, the first bogie-aligned car and the actual
      // needle pivot. Include both endpoints of a horizontal speed strip.
      const pose = core.step(0, 0, 0, false, false, 0, 0).slice();
      const camera = new PerspectiveCamera(50, 1, 0.035, 1650);
      camera.position.fromArray(pose);
      camera.up.fromArray(pose, 7);
      camera.lookAt(...pose.slice(3, 6));
      camera.updateMatrixWorld();
      const frame = new Matrix4().fromArray(frames, 3);
      const center = new Vector3().fromArray(frames, 3 + cars[0].parts.length * 16 + 12);
      const extent = linear ? 0.076 : shonan || yamanote || rapid ? 0.108 : 0.135;
      const point = (y, z) => new Vector3(0, y, z).add(center).applyMatrix4(frame).project(camera);
      // The bottom inset includes the safe area and 10 px of clearance.
      for (const [w, h, inset] of [
        [320, 568, 123],
        [568, 320, 86],
        [375, 886, 152],
        [390, 844, 149],
        [844, 390, 87],
        [916, 414, 98],
        [768, 1024, 111],
        [1024, 768, 111],
        [1360, 820, 109],
      ]) {
        frameView(camera, { view: 1, shift: run, design }, pose[6], w, h, 0, inset);
        if (
          point(linear ? 0.027 : extent, 0).x < -0.98 ||
          point(linear ? -0.564 : -extent, 0).x > 0.98 ||
          point(0, extent).y > 0.25 ||
          point(0, -extent).y < (2 * inset) / h - 1
        )
          throw Error('Instrument obscured in ' + m.code + ' at ' + w + 'x' + h);
      }
      for (const [n, car] of cars.entries()) {
        if (Math.abs(frames[offset + 12] - frames[15] + (car.offset ?? pitch * n)) > 0.001)
          throw Error('Misplaced car ' + (n + 1) + ' on ' + m.code);
        offset += (car.parts.length + 1) * 16;
      }
      const independent = !articulated && !m.freight && m.code !== 'Stars' && m.family !== 1;
      const pivots = independent ? 32 * cars.length : 0;
      if (offset + pivots !== frames.length || !frames.every(Number.isFinite))
        throw Error('Missing poses ' + m.code);
      if (independent) {
        let carFrame = 3;
        for (const [i, c] of cars.entries()) {
          if (c.trucks || c.axles !== 4 || c.bogies?.length !== 2 || c.bogies.some((t) => !t.length))
            throw Error('Missing pivot pair on ' + m.code + ' car ' + (i + 1));
          for (let j = 0; j < 2; j++) {
            const pivot = offset + 32 * i + 16 * j;
            const center = carFrame + 16 + 32 * j;
            const rear = i === cars.length - 1 || (m.code === 'Max16' && i === 7);
            if (
              Math.abs(frames[pivot + 12] - (frames[center + 12] + frames[center + 28]) / 2) > 0.0001 ||
              Math.abs(frames[pivot + 5] - (rear ? -1 : 1)) > 0.001
            )
              throw Error('Bogie detached at ' + m.code + ' car ' + (i + 1));
          }
          carFrame += 16 * (1 + c.parts.length);
        }
      }
      // One board batch per train. Exercise both sides and the reversed
      // cab with deliberately different headings and a floating origin.
      if (lse) {
        const local = [],
          group = new Group();
        const coaches = cars.map((car) => ({ ...car, length: car.span, body: new Group() }));
        const update = carriageSigns(group, coaches, m.code, 'Tokyo', local, 'Yokohama');
        const first = coaches[0].body.children[0],
          last = coaches.at(-1).body.children[0];
        if (!first || !last || first.material !== last.material) throw Error('Missing service curtain');
        const sheet = first.material.map;
        const y = sheet.offset.y;
        update(1);
        if (Math.abs(y - sheet.offset.y - 1 / 3) > 0.0001) throw Error('Curtain has not advanced');
        first.geometry.dispose();
        last.geometry.dispose();
        local.forEach((x) => x.dispose());
      } else if (m.family !== 1 && !m.freight && m.code !== 'Stars') {
        const train = new Group(),
          local = [];
        const coaches = cars.map((car) => ({ ...car, length: car.span, body: new Group() }));
        const update = carriageSigns(train, coaches, m.code, 'Tokyo', local, 'Yokohama');
        if (!update || train.children.length !== 1) throw Error('Missing side boards on ' + m.code);
        const geom = train.children[0].geometry,
          pos = geom.attributes.position;
        const inv = new Matrix4(),
          p = new Vector3();
        for (const dx of [0, 35]) {
          coaches.forEach(({ body }, i) =>
            body.matrix.makeRotationZ(0.07 * i).setPosition(dx - i * pitch, 4 * i, 0),
          );
          update();
          let seen = 0;
          for (const [i, car] of coaches.entries()) {
            inv.copy(car.body.matrix).invert();
            if (kokuden) {
              const uv = geom.attributes.uv;
              for (const side of [-1, 1]) {
                if (side > 0 ? !i : i === cars.length - 1) continue;
                for (let v = 0; v < 4; v++) {
                  p.fromBufferAttribute(pos, seen).applyMatrix4(inv);
                  const x = side > 0 ? -0.127 : 0.127 - car.length;
                  const col = Math.floor(uv.getX(seen) * 8);
                  const row = Math.floor(((1 - uv.getY(seen)) * 512 - 176) / 128);
                  if (
                    8 * row + col !== i ||
                    Math.abs(p.x - x) > 0.0002 ||
                    Math.abs(p.y) > 0.087 ||
                    Math.abs(p.z - 3.401) > 0.088
                  )
                    throw Error(m.code + ' wrong gangway number in car ' + (i + 1));
                  seen++;
                }
              }
            }
            if (laview) {
              for (const end of [-1, 1]) {
                const wall =
                  end === -1
                    ? i === 0 || i === 7
                      ? 3.732
                      : car.start - 0.58
                    : car.start + (i === 0 ? 8.5 : car.rows - 0.5) * 1.07 + 0.044;
                const x = i === 7 ? wall - end * 0.095 - car.length : -wall + end * 0.095;
                for (let v = 0; v < 8; v++) {
                  p.fromBufferAttribute(pos, seen++).applyMatrix4(inv);
                  if (
                    Math.abs(p.x - x) > 0.0002 ||
                    Math.abs(Math.abs(p.z - 3.235) - 0.141) > 0.0002 ||
                    Math.abs(p.y) > 0.516
                  )
                    throw Error('Laview partition displays out of place on car ' + (i + 1));
                }
              }
            }
            if ((hayabusa && i < 9) || supreme || kamome)
              for (const end of [-1, 1]) {
                const front =
                  i === cars.length - 1 ? car.start + car.rows * car.pitch - car.length : -car.start;
                const x =
                  front -
                  (end > 0 ? car.rows * car.pitch : 0) +
                  end * 0.006 +
                  (kamome && i === 2 && end < 0 ? 1.086 : 0);
                for (let v = 0; v < 8; v++) {
                  p.fromBufferAttribute(pos, seen++).applyMatrix4(inv);
                  if (
                    Math.abs(p.x - x) > 0.0002 ||
                    Math.abs(p.y / car.width - ((kamome ? i >= 3 : car.style) ? 0.25 : 0)) > 0.5672 ||
                    Math.abs(Math.abs(p.z - 3.157) - 0.079) > 0.0002
                  )
                    throw Error(m.code + ' destination screen left the vestibule wall');
                }
              }
            if (m.code === 'G1000') {
              const start = i === 0 ? 2.24 : 0;
              const end = car.span - (i === 5 ? 2.24 : 0);
              for (let j = 0; j < 3; j++) {
                const x = -start - ((j + 0.5) * (end - start)) / 3;
                for (let v = 0; v < 8; v++) {
                  p.fromBufferAttribute(pos, seen++).applyMatrix4(inv);
                  if (
                    Math.abs(p.x - x - (v < 4 ? -0.022 : 0.022)) > 0.0002 ||
                    Math.abs(Math.abs(p.y) - 0.5255 * car.width) > 0.0002 ||
                    Math.abs(Math.abs(p.z - 3.221) - 0.1645) > 0.0002
                  )
                    throw Error('Ginza hanging poster left the frame');
                }
              }
            }
            const markers =
              shiki || mizu
                ? 2 + Number(i === 0 || i === 9 ? shiki : mizu)
                : s51
                  ? 2
                  : narita || azusa
                    ? 2 + car.singleDoors.length
                    : car.entries
                      ? (rapid && car.upperWindows ? 3 : 2) + car.entries.length
                      : (shonan ? 3 : maxSet ? 1 : 2) * car.singleDoors.length +
                        1 +
                        (kamome ? [3, 2, 4, 3, 3, 2][i] : 0) +
                        Number(
                          (yamabiko && i === 8) ||
                            (kagayaki && i === 10) ||
                            (mini && !i) ||
                            (hayabusa && i >= 8),
                        );
            const firstMarker = seen;
            const firstScreen = firstMarker + 8 * markers;
            const perDoor =
              osaka400 || yamanote || ls01 || (rapid && !car.upperWindows) ? 16 : shonan ? 8 : 0;
            const last = firstScreen + (car.entries?.length ?? 0) * perDoor;
            for (; seen < last; seen++) {
              p.fromBufferAttribute(pos, seen).applyMatrix4(inv);
              const side = (seen - firstMarker) % 8 < 4 ? -1 : 1;
              if (seen >= firstScreen) {
                const monitor = seen - firstScreen;
                const dx = (p.x - car.entries[Math.floor(monitor / perDoor)]) * side;
                const offset =
                  (shonan ? 0 : monitor % 16 < 8 ? -0.263 : 0.263) +
                  (shonan ? 0.3455 : 0.241) * ([0, 3].includes(monitor % 4) ? -1 : 1);
                if (
                  Math.abs(dx - offset) > 0.0002 ||
                  Math.abs(p.y - side * car.width * 1.16) > 0.0002 ||
                  Math.abs(
                    Math.abs(p.z - (shonan ? 3.239 : osaka400 ? 3.352 : 3.236)) - (shonan ? 0.099 : 0.1275),
                  ) > 0.0002
                )
                  throw Error('Misaligned interior display ' + m.code);
                continue;
              }
              if (
                !(
                  p.x < 0 &&
                  p.x > -(car.span ?? pitch - 0.55) &&
                  p.z > 1 &&
                  p.z < 4 &&
                  Math.abs(p.y - side * car.width * (seto ? 1.659 : 1.678)) < 0.0002
                )
              )
                throw Error('Detached side board on ' + m.code);
              if (maxSet && seen < firstMarker + 16) {
                const gate = seen < firstMarker + 8 ? 0 : 1;
                const rear = i === coaches.length - 1 || (pairMax && i === 7);
                const vent = m.code === 'E1' && (rear || !i) && gate === 0;
                const inset = (p.x - car.singleDoors[gate]) * (rear !== (gate === 1) ? 1 : -1);
                if (
                  Math.abs(Math.abs(inset - (vent ? 1.329 : 0.05)) - 0.5365) > 0.0002 ||
                  Math.abs(Math.abs(p.z - 3.624) - 0.098) > 0.0002
                )
                  throw Error('Max destination board outside its header panel on ' + m.code);
              }
              if (m.code === 'E8' && !i && p.x > car.singleDoors[0] + 0.6)
                throw Error('Green Car badge overlaps the G7 crew hatch');
              // A sliding single door occupies its full width and sweeps
              // another 1.346 m. All signs must be visible throughout.
              if (
                car.singleDoors &&
                p.z > 1.24 &&
                p.z < (shima ? 3.126 : gse ? 3.146 : kansai ? 3.181 : 3.5) &&
                car.singleDoors.some((x, j) => {
                  const sweep =
                    (p.x - x) * ((i === coaches.length - 1) !== (j === 1 || aftOnly(m, i)) ? 1 : -1);
                  if (kiha) return Math.abs(sweep) < 0.484;
                  if (s51) return Math.abs(sweep) < (i === 2 ? 1.962 : 1.455);
                  if (mizu) return Math.abs(sweep) < (i === 3 || i === 4 ? 0.524 : 0.423);
                  if (shiki) return Math.abs(sweep) < (i === 4 ? 1.878 : 0.538);
                  if (saphir) return Math.abs(sweep) < 0.508;
                  if (spacia) return Math.abs(sweep) < 0.47;
                  if (laview) return Math.abs(sweep) < (i ? 0.45 : 0.5);
                  if (skyliner) return Math.abs(sweep) < 0.5;
                  if (narita) return Math.abs(sweep) < 0.463;
                  if (azusa || sonic) return Math.abs(sweep) < 0.45;
                  if (hinotori) return Math.abs(sweep) < 0.45;
                  if (shima) return sweep > -0.45 && sweep < 1.386;
                  if (vse) {
                    const end = !i || i === 9,
                      cafe = i === 2 || i === 7;
                    const half = end ? 0.4495 : cafe ? 0.5715 : 0.512;
                    return sweep > -half && sweep < half + (end ? 0.969 : cafe ? 1.207 : 1.078);
                  }
                  const half = gse
                    ? i === 3
                      ? 0.469
                      : 0.4365
                    : kansai
                      ? 0.5
                      : seto
                        ? i === 1
                          ? 0.508
                          : 0.375
                        : 0.66;
                  return (
                    sweep > -half &&
                    sweep <
                      half +
                        (gse
                          ? i === 3
                            ? 1.019
                            : 0.958
                          : kansai
                            ? 1.029
                            : seto
                              ? i === 1
                                ? 1.041
                                : 0.781
                              : 1.34)
                  );
                })
              )
                throw Error(
                  'Door obscures a side board on ' + m.code + ' car ' + (i + 1) + ' at ' + p.x.toFixed(3),
                );
            }
          }
          if (seen !== pos.count) throw Error('Unassigned side board on ' + m.code);
          const version = pos.version;
          update();
          if (version !== pos.version) throw Error('Unnecessary upload of parked side boards');
        }
        geom.dispose();
        local.forEach((m) => m.dispose());
      }
      // Preview a different, possibly unowned train without touching an
      // assembled ride. Cycle the complete roster including both end cars.
      const next = (index + 1) % models.length;
      const display = core.showModel(next);
      const expected = models[next];
      const engine = display.cars[0];
      if (display.cars.slice(1).some((c) => c.jacket) || cars.some((c) => c.jacket))
        throw Error('Detached cylinder sleeve outside the showroom');
      if (expected.family === 1) {
        const wide = ['D51', 'Gunma', 'C62', 'C57', 'Yama'].includes(expected.code);
        if (!engine.jacket?.length || engine.stroke !== (wide ? 660 : 610) || engine.cylinder !== -2.063)
          throw Error('Missing cylinder sleeve or wrong stroke on ' + expected.code);
        // Both pistons and their valves live in separate translating frames.
        // Find the frames by their motion instead of assuming an axle count.
        const poses = Array.from({ length: 5 }, (_, j) =>
          core.modelPose((engine.driverRadius * j * Math.PI) / 2, 0, 0).slice(),
        );
        checkMotion(display, poses, expected.code);
        if (expected.code === 'Yama') {
          const start = 16 * (1 + engine.parts.length);
          checkMotion(
            { ...display, cars: display.cars.slice(1) },
            poses.map((p) => p.subarray(start)),
            'C57',
          );
        }
        const piston = [];
        for (let j = 0; j < engine.parts.length; j++) {
          const start = 16 * (1 + j),
            x = start + 12;
          if (
            poses.some(
              (p) =>
                p[start] !== 1 ||
                Math.abs(p[x + 2] - engine.driverRadius) > 0.001 ||
                Math.abs(Math.abs(p[x + 1]) - 1.184) > 0.001,
            )
          )
            continue;
          const track = poses.map((p) => p[x]);
          const stroke = Math.max(...track) - Math.min(...track);
          if (Math.abs(stroke * 1000 - engine.stroke) > 0.01 || track[0] !== track[4])
            throw Error('Incorrect piston travel on ' + expected.code);
          piston.push(track.indexOf(Math.max(...track)));
        }
        if (piston.sort().join(',') !== '0,3') throw Error('Crankpins out of phase on ' + expected.code);
      } else if (expected.code === 'DD51') {
        const end = core.dieselPose((2 * Math.PI) / 3)?.slice(),
          start = core.dieselPose((5 * Math.PI) / 3)?.slice();
        if (
          !engine.jacket?.length ||
          !engine.diesel?.block.length ||
          !engine.diesel.shaft.length ||
          engine.stroke !== 200 ||
          engine.cylinder !== -4.655 ||
          start.length !== 25 * 16 ||
          end.length !== start.length ||
          Math.abs(start[12] - engine.cylinder) > 0.00001 ||
          end[44] !== start[44] ||
          Math.abs(end[46] - start[46] - 0.2 * Math.cos(Math.PI / 6)) > 0.00001 ||
          core.dieselPose(NaN) !== null
        )
          throw Error('DD51 crankshaft or wrist travel');
      } else if (engine.jacket) throw Error('Cylinder on ' + expected.code);
      if (
        cars.some((c) => c.diesel) ||
        display.cars.slice(1).some((c) => c.diesel) ||
        (expected.code !== 'DD51' && (engine.diesel || core.dieselPose(0) !== null))
      )
        throw Error('Diesel outside DD51 preview');
      if (display.cars.some((c, i) => !!c.phone !== (expected.code === '700' && i === 14)))
        throw Error('700 public phone should be in car 15 only');
      if (['N700S', '700', '300', '200', 'RailStar'].includes(expected.code)) {
        const tilt = core.comfort(1);
        if (
          tilt.length !== 64 ||
          tilt[18] < 0.26 ||
          tilt[50] < 0.19 ||
          tilt[18] <= tilt[50] ||
          display.cars.some((c) => c.comfort?.length !== 2 || !c.chair?.length) ||
          new Set(display.cars.map((c) => c.comfort)).size !== 2
        )
          throw Error('Tokaido set failed to split pans and tilting backs');
      }
      if (['E5', 'H5'].includes(expected.code) && (display.nose !== 12 || display.rearNose !== 12))
        throw Error('Both Hayabusa cabs should match the 12 m driving geometry');
      if (['E5', 'H5'].includes(expected.code)) {
        const front = display.cars[2],
          back = display.cars[6];
        if (
          front.links?.length !== 3 ||
          front.links !== back.links ||
          front.pantograph !== back.pantograph ||
          front.raised ||
          !back.raised
        )
          throw Error('PS208 hardware missing or duplicated in the shop');
        let last = 0;
        for (let i = 0; i <= 20; ++i) {
          const pose = core.roofPose(i / 20);
          if (
            pose.length !== 96 ||
            pose[46] < last ||
            pose[46] > 5.15 ||
            pose[94] > 5.15 ||
            Math.min(pose[46], pose[94]) > 4.9 ||
            pose[42] !== 1 ||
            pose[90] !== 1
          )
            throw Error('Invalid E5 pantograph pose');
          last = pose[46];
        }
        if (last < 5.14 || core.roofPose(NaN) !== null) throw Error('E5 shoe missed the contact wire');
      } else if (['Annaka', 'EH500'].includes(expected.code)) {
        const [front, back] = display.cars;
        if (front.links?.length !== 5 || front.links !== back.links || front.raised || !back.raised)
          throw Error('Missing crossover frame on ' + expected.code);
        let previous = 0;
        for (let j = 0; j <= 20; j++) {
          const pose = core.roofPose(j / 20);
          if (
            pose.length !== 160 ||
            pose[78] < previous ||
            pose[74] !== 1 ||
            pose[154] !== 1 ||
            Math.max(pose[78], pose[158]) > 5.138 ||
            Math.min(pose[78], pose[158]) > 4.9 ||
            Math.abs(pose[76] + front.collectorD) > 0.0001 ||
            Math.abs(pose[156] + back.collectorD) > 0.0001
          )
            throw Error('PS22E missed its roof or the wire');
          previous = pose[78];
        }
        if (previous < 5.136 || core.roofPose(NaN) !== null) throw Error('PS22E did not rise');
      } else if (expected.code === '300') {
        const c = display.cars;
        if (
          !c[6].kiosk?.length ||
          c[5].links?.length !== 5 ||
          c[11].links !== c[5].links ||
          c[8].links ||
          c[5].raised ||
          !c[11].raised
        )
          throw Error('Nozomi kiosk or end collectors missing');
        for (let i = 0; i <= 20; i++) {
          const f = core.roofPose(i / 20);
          if (
            f.length !== 160 ||
            f[78] < 4.5179 ||
            f[158] < 4.5179 ||
            f[78] > 5.1721 ||
            f[158] > 5.1721 ||
            (i === 0 && f[158] < 5.1719) ||
            (i === 20 && f[78] < 5.1719)
          )
            throw Error('J21 roof arms off the wire');
        }
      } else if (core.roofPose(0) !== null) throw Error('Unexpected roof control on ' + expected.code);
      if (
        core.modelAcceleration(-1) !== -1.28 ||
        core.modelAcceleration(expected.speed / 2) !== 0 ||
        core.modelAcceleration(expected.speed) !== 1.08 ||
        core.modelAcceleration(NaN) !== 0
      )
        throw Error('Invalid cab test drive range on ' + expected.code);
      const base = core.modelPose(0, 0, 0).slice();
      const rolled = core.modelPose(0.25, 0, 0).slice();
      const open = core.modelPose(0.25, 1, 0).slice();
      const gauge = core.modelPose(0, 0, expected.speed).slice();
      const needle = display.cars[0].parts.length * 16;
      const doubleEnded =
        expected.family !== 1 && (!expected.freight || expected.code === 'M250') && expected.code !== 'Stars';
      if (doubleEnded !== !!display.rearCab) throw Error('Incorrect rear cab access on ' + expected.code);
      if (doubleEnded) {
        const rear = display.rearCab;
        const inset = display.length + rear.x;
        if (!(inset > 0 && inset < display.body && rear.z === display.cab.z && rear.y === -display.cab.y))
          throw Error('Rear seat is outside the driving compartment on ' + expected.code);
        const difference = expected.code === 'E956' ? 6 : expected.code === '500' ? -1.02 : 0;
        if (Math.abs(inset + display.cab.x - difference) > 0.001)
          throw Error('Cab separation does not match the two noses on ' + expected.code);
      }
      const pointers = new Set([needle]);
      if (doubleEnded) pointers.add(gauge.length - 16);
      if (
        expected.code === 'M250' &&
        Math.abs(gauge[needle + 12] + gauge[gauge.length - 4] + display.body) > 1e-5
      )
        throw Error('Powered cabs must be the same length at both ends of the M250');
      if (expected.family === 1) {
        const pivot = needle - 16;
        pointers.add(pivot);
        if (
          Math.abs(gauge[pivot + 12] + display.nose + 0.413) > 0.00001 ||
          Math.abs(gauge[pivot + 13] - 0.417) > 0.00001 ||
          gauge[pivot + 4] >= -0.9 ||
          base[pivot + 4] < -0.08
        )
          throw Error('Steam regulator did not move about its hinge on ' + expected.code);
      }
      if (oneHandle.has(expected.code)) {
        for (const dial of [...pointers]) {
          const handle = dial - 16;
          pointers.add(handle);
          const sign = dial === needle ? 1 : -1;
          if (Math.abs(base[dial + 12] - base[handle + 12] - sign * 0.27) > 1e-6)
            throw Error('Controller pivot detached from desk');
          if (base[handle + 8] * sign < 0.49 || gauge[handle + 8] * sign > -0.49)
            throw Error('Master controller did not travel from brake to power');
        }
      }
      if (split(expected)) {
        for (const dial of [...pointers]) {
          const power = dial - 32;
          const brake = dial - 16;
          pointers.add(power);
          pointers.add(brake);
          const sign = dial === needle ? 1 : -1;
          const pa = powerAxis(expected);
          const ba = brakeAxis(expected);
          if (
            base[power + pa] !== 0 ||
            gauge[brake + ba] !== 0 ||
            base[brake + ba] * sign < 0.49 ||
            gauge[power + pa] * sign > -0.49
          )
            throw Error('Power and brake should engage independently on ' + expected.code);
          if (expected.family === 0 && (base[power + 13] * sign >= 0 || base[brake + 13] * sign < 0.6))
            throw Error('Shinkansen power and brake controls are on the wrong side');
        }
      }
      if (expected.code === '500') {
        const junior = display.cars.at(-1).junior;
        const first = gauge.length - 9 * 16;
        if (
          !junior ||
          junior.first !== 5 ||
          junior.x < display.rearCab.x + 1 ||
          junior.z >= 2.48 ||
          display.cars.filter((c) => c.junior).length !== 1 ||
          gauge[first + 8] < 0.38 ||
          base[first + 24] > -0.38
        )
          throw Error('Kodama play desk or controls are missing');
        pointers.add(first);
        pointers.add(first + 16);
        pointers.add(first + 5 * 16);
        for (const speed of [1, 99, 100, 176, expected.speed]) {
          const trial = core.modelPose(0, 0, speed);
          for (const [n, divisor] of [100, 10, 1].entries()) {
            const offset = first + (2 + n) * 16;
            const digit = Math.trunc(speed / divisor) % 10;
            if (speed === expected.speed && digit) pointers.add(offset);
            if (
              Math.abs(trial[offset] + Math.cos((Math.PI * digit) / 5)) > 1e-5 ||
              Math.abs(trial[offset + 2] - Math.sin((Math.PI * digit) / 5)) > 1e-5
            )
              throw Error('Incorrect Kodama speed digit at ' + speed);
          }
        }
      }
      if (expected.code === '0') {
        let start = 0;
        for (const [i, car] of display.cars.entries()) {
          start += (1 + car.parts.length) * 16;
          if (i !== 4 && i !== 8) continue;
          // Both wall gauges move from zero toward 210 km/h, including
          // the copy in the second buffet on the same shared mesh.
          const dial = start - 16;
          if (!car.buffet || base[dial + 9] < 0.7 || gauge[dial + 9] > -0.5)
            throw Error('Stuck wall gauge in café car ' + (i + 1));
          pointers.add(dial);
        }
      }
      const seat = display.cab;
      if (
        !(
          seat.x < 0 &&
          seat.x > -display.body &&
          (expected.code === 'AE' ? Math.abs(seat.z - 2.706) < 0.0001 : seat.z > 2.8) &&
          seat.z < 4 &&
          seat.y < 1.45 &&
          Math.abs(seat.yaw) < 0.6 &&
          seat.pitch < 0 &&
          seat.pitch > -0.8
        ) ||
        !gauge.every(Number.isFinite) ||
        !gauge.every((v, i) => pointers.has(i - (i % 16)) || v === base[i]) ||
        [...pointers].some((p) => gauge.subarray(p, p + 16).every((v, i) => v === base[p + i])) ||
        !core.modelPose(0, 0, 1000).every((v, i) => v === gauge[i]) ||
        !core.modelPose(0, 0, -1).every((v, i) => v === base[i]) ||
        core.modelPose(0, 0, NaN) !== null
      )
        throw Error('Invalid cab test position or speedometer on ' + expected.code);
      const gap = couplingGap(expected.code);
      const count = display.cars.reduce((sum, c) => sum + c.parts.length + 1, 0);
      if (
        display.cars.length !== expected.rideCars ||
        Math.abs(
          display.length -
            display.cars.reduce((d, c, i) => {
              const separation = !i ? 0 : expected.code === 'Max16' && i === 8 ? -0.4 : gap;
              return d + (c.span ?? display.body) + separation;
            }, 0),
        ) > 0.001 ||
        (expected.family === 0 && !display.cars[0].trucks?.length) ||
        (expected.code === 'E353' || expected.code === '885'
          ? display.cars.some((c) => !c.trucks?.length || c.axles !== 4)
          : display.cars.slice(1).some((c) => c.trucks)) ||
        base.length !== count * 16 ||
        base.every((v, i) => v === rolled[i]) ||
        rolled.every((v, i) => v === open[i]) ||
        !open.every(Number.isFinite) ||
        core.modelPose(Infinity, 0, 0) !== null
      )
        throw Error('Invalid showroom assembly for ' + expected.code);
      if (expected.family === 2 && expected.code !== 'KiHa40') {
        let start = 0;
        for (const [j, car] of display.cars.entries()) {
          // Four axles, then the two sliding groups in the car's frame.
          const left = start + 5 * 16 + 12,
            right = left + 16;
          if (expected.code === 'E233' && [3, 4].includes(j)) {
            if (
              car.entries ||
              car.singleDoors?.length !== 2 ||
              car.singleDoors[0] !== -4.063 ||
              rolled[left] !== 0 ||
              rolled[right] !== 0 ||
              open[left] > -0.94 ||
              open[right] < 0.94 ||
              open[left + 1] < 0.1 ||
              open[right + 1] < 0.1
            )
              throw Error('Green Car plug doors did not clear both vestibules');
          } else if (
            car.entries.length !==
              (expected.code === '205' && j === 9
                ? 6
                : ['G1000', 'G1140', '323'].includes(expected.code)
                  ? 3
                  : expected.code === 'Chuo' && car.upperWindows
                    ? 2
                    : 4) ||
            car.entries.some((d) => !(d < -1 && d > 1 - display.body)) ||
            rolled[left] !== 0 ||
            rolled[right] !== 0 ||
            open[left] > -0.66 ||
            open[right] < 0.66 ||
            (['103', '201', '205', 'G1000', 'G1140', 'OM400'].includes(expected.code)
              ? open[left + 1] !== 0
              : open[left + 1] > -0.09) ||
            open[left + 1] !== open[right + 1]
          )
            throw Error('Door panels did not clear the opening on ' + expected.code);
          start += (1 + car.parts.length) * 16;
        }
      } else if (expected.code === 'LSE') {
        let start = 0;
        for (const [i, car] of display.cars.entries()) {
          const index = start + (1 + car.doorPart) * 16;
          if ((!i || i === 10) && car.gallery !== 1.936) throw Error('7004 panorama');
          if (
            car.folding?.length !== 1 ||
            rolled[index] !== 1 ||
            Math.abs(open[index] - Math.cos(1.442)) > 0.0001 ||
            Math.abs(open[index + 1] + open[index + 17]) > 0.0001 ||
            (i < 5 ? 1 : -1) * open[index + 1] < 0.98
          )
            throw Error('Incorrect folding gate on LSE car ' + (i + 1));
          start += 16 * (car.parts.length + 1);
        }
      } else if (doubleEnded && !expected.freight) {
        if (expected.code === 'GSE') {
          const end = display.cars.filter((c) => c.ladder);
          if (
            end.length !== 2 ||
            end[0].ladder.parts !== end[1].ladder.parts ||
            end.some(
              (car) =>
                car.gallery !== 1.895 ||
                car.ladder.extension !== 0.801 ||
                car.ladder.parts.length !== 2 ||
                car.ladder.parts.some((part) => !part.length),
            )
          )
            throw Error('70051 panoramic ladder or gallery');
        }
        if (expected.code === 'Rapit') {
          const c = display.cars;
          if (
            c.some((car) => !car.lid?.length || car.hinge !== 0.742 || car.hingeHeight !== 3.483) ||
            new Set(c.map((car) => car.lid)).size !== 2 ||
            c.reduce((n, car) => n + car.rows * 2, 0) !== 138
          )
            throw Error('Incorrect Rapi:t bin hinges');
        }
        if (expected.code === '285') {
          const stops = display.cars.flatMap((car) => car.rooms);
          if (
            stops.length !== 12 ||
            !stops.every(({ x, side, eye, car, lamp }) => {
              const { offset, span } = display.cars[car];
              return (
                [x, side, eye, lamp.x, lamp.eye, lamp.side].every(Number.isFinite) &&
                x < -offset &&
                x > -offset - span &&
                Math.abs(side) < 1.4675 &&
                eye > 0.4 &&
                eye < 4.09
              );
            })
          )
            throw Error('Sunrise cabin tour clipped outside the train');
        }
        const stepReady = miniSet(expected) ? core.modelPose(0.25, 0.156, 0).slice() : null;
        let start = 0;
        for (const [j, car] of display.cars.entries()) {
          const rear = j === display.cars.length - 1 || (expected.code === 'Max16' && j === 7);
          const aft = aftOnly(expected, j);
          const two = !aft && !foreOnly(expected, j) && twinEntrances(expected);
          if (expected.code === '87') {
            if (!!car.balcony?.length !== rear || car.singleDoors.length !== (!j || rear ? 0 : 1))
              throw Error('Mizukaze deck door or passenger gates');
          } else if (expected.code === 'E001') {
            if (!!car.piano !== (j === 4) || car.singleDoors.length !== [0, 1, 1, 1, 2, 1, 0, 1, 1, 0][j])
              throw Error('Shiki-shima moving parts');
          } else if (car.singleDoors.length !== (two ? 2 : 1))
            throw Error('Missing entry on ' + expected.code);
          if (!!car.step !== !!stepReady) throw Error('Wrong footboard on ' + expected.code);
          if (stepReady) {
            const tray = start + 6 * 16 + 12;
            if (
              !car.parts[5]?.length ||
              car.parts[5] !== display.cars[0].parts[5] ||
              Math.abs(rolled[tray] - car.singleDoors[0]) > 1e-5 ||
              Math.abs(rolled[tray + 1] - (car.width * 1.65 + 0.019)) > 1e-5 ||
              Math.abs(open[tray + 1] - 1.744) > 1e-5 ||
              rolled[tray] !== open[tray] ||
              stepReady[tray - 16] !== 0 ||
              stepReady[tray + 1] !== open[tray + 1]
            )
              throw Error(
                'Footboard failed to span the platform gap on ' + expected.code + ' car ' + (11 + j),
              );
          }
          for (const [i, d] of car.singleDoors.entries()) {
            const index = start + ((car.doorPart ?? 4) + 1 + i) * 16 + 12;
            const side =
              expected.code === '885'
                ? -1
                : expected.code === 'E001'
                  ? j === 4
                    ? i
                      ? -1
                      : 1
                    : aft
                      ? 1
                      : -1
                  : expected.code === 'E261'
                    ? j === 3 || j === 4 || j === 7
                      ? -1
                      : 1
                    : expected.code === 'N100'
                      ? j === 1 || j === 5
                        ? 1
                        : -1
                      : expected.code === '001'
                        ? j
                          ? 1
                          : -1
                        : expected.code === 'E926'
                          ? j && !rear
                            ? 1
                            : -1
                          : expected.code === 'KiHa40'
                            ? i
                              ? 1
                              : -1
                            : rear !== (i === 1 || aft)
                              ? 1
                              : -1;
            if (
              d >= 0 ||
              d <= -display.body ||
              rolled[index] !== 0 ||
              open[index] * side <
                (expected.code === '87'
                  ? j === 3 || j === 4
                    ? 1.078
                    : 0.872
                  : expected.code === 'E001'
                    ? j === 4
                      ? 0.952
                      : 1.105
                    : expected.code === 'E261'
                      ? 1.045
                      : expected.code === 'N100'
                        ? 1.026
                        : expected.code === '001'
                          ? j
                            ? 0.974
                            : 1.078
                          : expected.code === 'E926'
                            ? !j
                              ? 0.853
                              : j === 2
                                ? 1.325
                                : 0.947
                            : expected.code === 'VSE'
                              ? !j || rear
                                ? 0.968
                                : j === 2 || j === 7
                                  ? 1.206
                                  : 1.077
                              : expected.code === 'GSE'
                                ? j === 3
                                  ? 1.018
                                  : 0.957
                                : expected.code === 'AE'
                                  ? 1.031
                                  : expected.code === '885'
                                    ? 0.956
                                    : expected.code === 'E353'
                                      ? 0.942
                                      : expected.code === 'E259'
                                        ? 0.957
                                        : expected.code === 'K80000'
                                          ? 0.925
                                          : expected.code === 'K50000'
                                            ? 0.935
                                            : expected.code === 'Rapit'
                                              ? 1.028
                                              : expected.code === '285'
                                                ? j === 1
                                                  ? 1.04
                                                  : 0.78
                                                : expected.code === 'KiHa40'
                                                  ? 1.024
                                                  : 1.32) ||
              (expected.code === 'KiHa40'
                ? open[index + 1] !== 0
                : expected.code === 'E261'
                  ? Math.abs(open[index + 1] + 0.109) > 0.0001
                  : expected.code === 'N100'
                    ? Math.abs(open[index + 1] + 0.103) > 0.0001
                    : expected.code === '001'
                      ? Math.abs(open[index + 1] + 0.112) > 0.0001
                      : expected.code === 'AE'
                        ? Math.abs(open[index + 1] + 0.104) > 0.0001
                        : expected.code === '885'
                          ? Math.abs(open[index + 1] + 0.098) > 0.0001
                          : expected.code === 'E353'
                            ? Math.abs(open[index + 1] + 0.105) > 0.0001
                            : expected.code === 'E259'
                              ? Math.abs(open[index + 1] + 0.101) > 0.0001
                              : expected.code === 'K80000'
                                ? Math.abs(open[index + 1] + 0.099) > 0.0001
                                : open[index + 1] < (expected.code === '285' ? 0.083 : 0.1)) ||
              !car.parts[(car.doorPart ?? 4) + i]?.length
            )
              throw Error('Single sliding panel on ' + expected.code + ' car ' + (j + 1));
          }
          start += (1 + car.parts.length) * 16;
        }
      }
      if (expected.code === '103') {
        const fans = display.cars.map((c) => c.fan);
        if (fans.filter(Boolean).length !== 1 || fans[4]?.centers.length !== 6 || !fans[4].rotor.length)
          throw Error('103 ceiling fans missing');
      }
      if (
        expected.code === '8620' &&
        (display.cars[1].museum !== 1 || display.cars[2].tipSeats?.length !== 2)
      )
        throw Error('Kyoto folding benches');
      if (
        expected.code === '9600' &&
        display.cars.slice(1).some((c, i) => c.vintage !== i + 1 || c.rows !== 11 - i || c.pitch !== 1.47)
      )
        throw Error('Kyuroku seat bays');
      if (
        expected.code === 'D51' &&
        (display.cars
          .slice(1)
          .some((c, i) => c.vintage !== i + 1 || c.seats.length !== 32 * c.rows || !!c.parcels !== !i) ||
          display.cars[1].parcels.cases?.length !== 3)
      )
        throw Error('D51 loading door and coach rows');
      if (expected.code === 'C58' && display.cars.some((c, i) => (c.imperial || 0) !== i))
        throw Error('No. 1 saloon and generator car order');
      if (expected.code === 'C62' && (!display.cars[13]?.salon || !display.cars[13].balcony))
        throw Error('Tsubame deck');
      if (expected.code === 'Hito' && display.cars.some((c, i) => (c.hitoyoshi || 0) !== i))
        throw Error('Hitoyoshi observation room order');
      if (expected.code === 'Ginga' && display.cars.some((c, i) => (c.ginga || 0) !== i))
        throw Error('SL Ginga gallery order');
      if (expected.code === 'C11') {
        if (
          display.cars.some(
            (c, i) =>
              !!c.marsh !== i > 0 ||
              !!c.grill !== (i > 1 && i < 5) ||
              (c.grill &&
                !(
                  c.grill.x < 0 &&
                  c.grill.x > -c.span &&
                  c.grill.height > 1.7 &&
                  Math.abs(c.grill.side) < 1.34
                )),
          )
        )
          throw Error('Winter stove or observation seats missing');
      }
      if (expected.code === 'Stars') {
        const piano = display.cars[1].piano;
        const beds = display.cars[3].beds;
        if (
          !piano ||
          Math.abs(piano.pitch - 0.02358) > 1e-6 ||
          beds?.length !== 2 ||
          Math.abs(beds[1].d - beds[0].d - 2.076) > 1e-6 ||
          beds.some((b) => !b.mesh.length || b.y !== beds[0].y || b.z !== beds[0].z) ||
          display.cars.some((car, i) => !!car.piano !== (i === 1) || !!car.beds !== (i === 3))
        )
          throw Error('Seven Stars Blue Moon keys or Suite 301 hinges');
      }
      checkDoors(display, expected.code, count, open, rolled);
      core.showModel(-1);
      const after = core.pose(0);
      if (
        core.modelPose(0, 0, 0) ||
        after.length !== frames.length ||
        !after.every((v, i) => v === frames[i])
      )
        throw Error('Showroom changed a parked ' + m.code);
      const hauled = (m.freight && m.code !== 'M250') || m.code === 'Stars' || m.family === 1;
      const rearPanels =
        m.freight || shiki || mizu
          ? 0
          : twinEntrances(m) && !foreOnly(m, cars.length - 1) && !aftOnly(m, cars.length - 1)
            ? 2
            : 1;
      const handle = oneHandle.has(m.code);
      const handles = split(m) ? 2 : Number(handle);
      if (
        cars.at(-1).parts.length !==
        (m.code === '9600' || m.code === 'D51'
          ? 6
          : m.code === '8620'
            ? 13
            : m.code === 'C62' || m.code === 'C58'
              ? 7
              : ['Gunma', 'Paleo'].includes(m.code)
                ? 8
                : hauled
                  ? stars ||
                    m.code === 'Hito' ||
                    m.code === 'Ginga' ||
                    m.code === 'C11' ||
                    m.code === 'C57' ||
                    m.code === 'Yama'
                    ? 5
                    : 4
                  : (articulated ? 4 : 5) + (lse ? 2 : rearPanels) + handles + Number(mini))
      )
        throw Error('Unexpected equipment on the final wagon of ' + m.code);
      if (
        kiha ||
        ginza ||
        osaka400 ||
        kokuden ||
        yamanote ||
        shonan ||
        rapid ||
        tsubame ||
        mini ||
        kodama ||
        w9
      ) {
        for (const [i, car] of cars.entries()) {
          const count = car.seats.length / 4;
          if (!core.sit(i, count - 1) || core.sit(i, count))
            throw Error('Incorrect ' + m.code + ' seat map in car ' + (i + 1));
        }
        core.command('view', 1);
      }
      if (m.family === 0) {
        const axle = cars[0].parts[0];
        if (
          cars.some(
            (c, i) =>
              c.parts.length < 4 ||
              c.parts.slice(0, 4).some((p) => p !== (m.code === 'E926' && i === 2 ? c.parts[0] : axle)),
          )
        )
          throw Error('Wheelset template lost on ' + m.code);
        const places = cars.reduce((sum, c) => sum + (c.seats?.length ?? 0) / 4, 0);
        if (n1) {
          const counts = cars.map((c) => c.seats.length / 4);
          if (places !== 987 || counts.join(',') !== '75,100,100,110,40,110,64,68,40,100,100,80')
            throw Error('Missing N1 rows or swivel seats sold as tickets');
          for (const [i, n] of counts.entries()) {
            if (!core.sit(i, n - 1) || core.sit(i, n)) throw Error('N1 seat count at car ' + (i + 1));
          }
        }
        if (hikari) {
          const counts = cars.map((c) => (c.seats?.length ?? 0) / 4);
          if (places !== 1285 || counts.join(',') !== '65,100,90,100,80,100,80,0,80,72,73,100,90,100,90,65')
            throw Error('Dining places counted as tickets or missing Grand Hikari seats');
          for (const [i, n] of counts.entries()) {
            if ((n > 0 && !core.sit(i, n - 1)) || core.sit(i, n))
              throw Error('Wrong seat anchors in Grand Hikari car ' + (i + 1));
          }
        }
        if (m.code === '700' && (places !== 1323 || cars[1].seats.length !== 100 * 4))
          throw Error('700 Series saloon no longer fits the ticket capacity');
        if (yamabiko || kagayaki) {
          const lengths = cars.map((c) => c.seats.length / 4);
          const green = kagayaki ? 10 : 8;
          if (
            lengths.join(',') !==
              (kagayaki ? '50,100,85,100,85,90,58,100,85,100,63,18' : '54,100,85,100,75,100,85,100,51,64') ||
            cars[1].seats !== cars[3].seats ||
            cars.some((c, i) => !!c.aftOnly !== (i === green)) ||
            cars[green].singleDoors.length !== 1 ||
            Math.abs(cars[green].singleDoors[0] + 23.52) > 0.01
          )
            throw Error('Wrong seating or door layout on ' + m.code);
          for (const [i, n] of lengths.entries()) {
            if (!core.sit(i, n - 1) || core.sit(i, n))
              throw Error('Seat map mismatch on ' + m.code + ' car ' + (i + 1));
          }
        }
        const wheelchairSpaces = m.code === 'E8' ? 2 : 0;
        if (!core.sit(cars.length - 1, 0) || places + wheelchairSpaces !== m.rideCapacity)
          throw Error(m.code + ' seating ' + places + ' vs ' + m.rideCapacity);
        core.command('view', 1);
      }
      for (; seconds < 180; seconds++) {
        core.step(0.125, 0, 0, false, false, 0, 0);
        const s = core.status();
        if (linear) checkSlider();
        if (handle && Math.abs(s.acceleration) > 0.15 && s.door === 0) {
          const poses = core.pose(0);
          const front = 3 + (cars[0].parts.length - 1) * 16;
          const rear = poses.length - pivots - 32;
          if (poses[front + 8] * s.acceleration >= 0 || poses[front + 8] !== -poses[rear + 8])
            throw Error('Controller moved the wrong way on ' + m.code);
        }
        if (split(m) && Math.abs(s.acceleration) > 0.15 && s.door === 0) {
          const poses = core.pose(0);
          const power = 3 + (cars[0].parts.length - 2) * 16;
          const brake = power + 16;
          if (
            poses[power + powerAxis(m)] < 0 !== s.acceleration > 0 ||
            poses[brake + brakeAxis(m)] > 0 !== s.acceleration < 0
          )
            throw Error('Power and brake are out of sync on ' + m.code);
        }
        if (!book.update(run.trip, s) || s.position < last || s.position - last > m.speed / 3.6 + 0.001)
          throw Error('Unexpected position ' + m.code);
        last = s.position;
        peak = Math.max(s.speed, peak);
        if (s.speed === 0 && s.position >= run.km * 1000 - 2) break;
        if (!resumed && s.position >= run.km * 400) {
          core.endRun();
          const previous = book.save();
          book = new Rides(models);
          if (!book.read(previous)) throw Error('Bad checkpoint ' + m.code);
          run = depart();
          const check = core.status();
          if (Math.abs(check.position - last) > 0.01 || Math.abs(check.speed - s.speed) > 0.1)
            throw Error('Resume jumped ' + m.code);
          resumed = true;
        }
      }
      core.endRun();
      const delivery = testTrip(m, index);
      delivery.delivery = true;
      if (!core.beginRun(index, m.speed, 0, false) || !core.useRoute(delivery))
        throw Error('Factory refused ' + m.code);
      const batch = core.assemble(0);
      const track = core.pose(0).slice();
      const build = core.status().design;
      const wheels = batch[0].wheels;
      const focus =
        m.family === 1 ? wheels.includes(m.wheelFocus) : (wheels[0] + wheels[1]) / 2 === m.wheelFocus;
      if (
        !focus ||
        !dolly(9, m, 1.78, true).every(Number.isFinite) ||
        batch.length !== Math.min(4, cars.length) ||
        batch[0].span !== m.rideBody ||
        build.nose !== design.nose ||
        build.cars !== m.rideCars ||
        !track.every(Number.isFinite) ||
        !dolly(5, m, 1.78, true).every(Number.isFinite)
      )
        throw Error('Wrong delivery model for ' + m.code);
      let head = track[15],
        at = 3;
      for (const [i, car] of batch.entries()) {
        const original = cars[i];
        if (
          !car.trucks?.length ||
          !car.axles ||
          !car.wheels?.length ||
          car.wheels.some(
            (x, j) =>
              x >= 0 ||
              x <= -car.span - (vse ? 1.376 : lse ? 1.301 : 0) ||
              Math.abs(track[at + 16 * (1 + j) + 12] - x) > 0.001,
          ) ||
          !car.span ||
          car.parts.length + (articulated ? car.axles / 2 : 0) !== original.parts.length ||
          car.entries?.join() !== original.entries?.join() ||
          car.singleDoors?.join() !== original.singleDoors?.join() ||
          !!car.pantograph !== !!original.pantograph ||
          Math.abs(head - track[at + 12]) > 0.001
        )
          throw Error('Misaligned lifting cell ' + (i + 1) + ' on ' + m.code);
        at += 16 * (car.parts.length + 1);
        head -= car.span + (m.code === 'Max16' && i === 7 ? -0.4 : couplingGap(m.code));
      }
      if (at !== track.length || batch.reduce((n, c) => n + 1 + c.wheels.length * 3, 0) > 96)
        throw Error('Factory frame or contact count ' + m.code);
      core.endRun();
      return { code: m.code, peak, limit: m.speed, resumed, seconds, paid: book.finish(run.trip) };
    });
    stock.dispose();
    return rides;
  });
  assert.equal(results.length, 70);
  for (const r of results) {
    assert.ok(r.peak <= r.limit + 0.001 && Math.round(r.peak) === r.limit, JSON.stringify(r));
    assert.ok(r.resumed && r.paid === 100 && r.seconds < 170, JSON.stringify(r));
  }
  console.log(
    engine,
    `all ${results.length} formations and delivery batches, cab clearance at nine sizes, showroom poses, speed limits, distance integration, resume and station stops passed`,
  );
}
