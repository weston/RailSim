import * as T from 'three';

// Panoramas face away from the middle of the set. Sitting in the
// observation seats leaves the normal driving cameras alone.
export function panoramaTour(cars) {
  return {
    title: 'Inside',
    icon: 'coach',
    label: 'Move through the saloon',
    unit: 'Row',
    panorama: true,
    motion: { id: 'ladder', title: 'Ladder', back: 'Fold up', icon: 'descend', duration: 1.326 },
    path(selected, mode) {
      const cabin = mode === 'front' || mode === 'ladder';
      const car = cabin ? (selected >= cars.length / 2 ? cars.length - 1 : 0) : selected;
      const info = cars[car];
      const { offset, span, rows, start, pitch, gallery, ladder, seats } = info;
      const back = car === cars.length - 1;
      const angle = back ? Math.PI : 0;
      const at = (d) => -offset + (back ? d - span : -d);
      if (mode === 'front') {
        return {
          car,
          mode,
          title: 'Front row',
          count: 4,
          unit: 'Seat',
          label: 'Choose a front-row seat',
          initial: 333,
          start: at(gallery - 0.034),
          distance: 0,
          eye: 2.429,
          yaw: angle,
          tilt: -0.062,
          // Use the actual seat anchors to move from A through D.
          lateral: [seats[1], seats[5], seats[9], seats[13]].map((y) => -y),
        };
      }
      if (mode === 'ladder') {
        return {
          car,
          mode,
          title: 'Cab ladder',
          count: 3,
          unit: 'View',
          label: 'Look around the ladder',
          initial: 500,
          hasMotion: true,
          start: at(-ladder.x + 2.711),
          distance: back ? -0.932 : 0.932,
          eye: 2.417,
          yaw: angle - 0.55,
          tilt: -0.063,
          turn: -0.42,
          lateral: [0, 0.28, 0.49].map((y) => (back ? y : -y)),
        };
      }
      return {
        car,
        title: 'Seats',
        count: rows,
        start: at(start + (back ? (rows - 1) * pitch : 0)) + 0.418,
        distance: -(rows - 1) * pitch,
        eye: 2.514,
        tilt: -0.114,
        yaw: Math.PI,
        turn: -1.31,
        lookDown: 0.21,
      };
    },
  };
}

export function accessLadders(cars, train, make) {
  const hinges = [];
  for (const [i, car] of cars.entries()) {
    if (!car.ladder) continue;
    const { parts, x, y, z, extension } = car.ladder;
    const back = i === cars.length - 1;
    const base = new T.Group();
    base.position.set((back ? -car.span - x : x) - car.offset, (back ? -y : y) * car.width, z);
    base.scale.y = car.width;
    if (back) base.rotation.z = Math.PI;
    const hatch = make(parts[0]),
      rail = make(parts[1]);
    hatch.name = 'Cab ladder hinge';
    rail.name = 'Cab ladder lower section';
    hatch.add(rail);
    base.add(hatch);
    train.add(base);
    hinges.push({ hatch, rail, extension });
  }
  return (fraction) => {
    for (const { hatch, rail, extension } of hinges) {
      hatch.rotation.y = -1.535 * T.MathUtils.smoothstep(fraction, 0, 0.611);
      rail.position.x = -extension * T.MathUtils.smoothstep(fraction, 0.577, 1);
    }
  };
}
