// Index a full formation tour by room and by vehicle. The slider,
// next button and car picker all refer to the same room records.
export function roomTour(name, rooms, features = {}) {
  return {
    title: 'Inside',
    icon: 'coach',
    label: 'Explore ' + name,
    rooms,
    count: rooms.length,
    ...features,
    path(car, shortcut = false) {
      const i = rooms.findIndex(
        (r) =>
          r.car === Math.max(car, features.startCar ?? 0) &&
          (!shortcut || !features.stopAt || r[features.stopAt]),
      );
      const room = rooms[i];
      return { ...room, start: room.x, initial: Math.round((1000 * i) / (rooms.length - 1)) };
    },
  };
}

// Room origins use the end of the car nearest car 1. Camera side is
// measured from the centreline, positive towards the mountain side.
export function roomList(cars) {
  const rooms = [];
  function stop(car, title, d, eye, side, yaw, tilt, details = {}) {
    const x = -cars[car].offset - d;
    const lamp = { x: x + 0.736 * Math.cos(yaw), side: side - 0.632 * Math.sin(yaw), eye: eye + 0.478 };
    rooms.push({ car, title, x, eye, side, yaw, tilt, lamp, across: { x, eye, side }, ...details });
  }
  return { rooms, stop };
}
