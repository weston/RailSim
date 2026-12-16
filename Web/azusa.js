import { roomList, roomTour } from './rooms.js';

export function azusaTour(cars) {
  const { rooms, stop } = roomList(cars);
  for (const [car, c] of cars.entries()) {
    const standard = !!c.style;
    const tail = car === cars.length - 1;
    const edge = tail ? c.span - c.start : c.start;
    const end = tail ? edge - (c.rows - 1) * c.pitch : edge + (c.rows - 1) * c.pitch;
    const middle = (edge + end) * 0.5;
    const sign = car % 2 ? 1 : -1;
    stop(car, standard ? 'Azusa seats' : 'Green Car', Math.min(edge, end) - 0.219, 2.378, 0, Math.PI, -0.172);
    stop(
      car,
      'Window seat',
      middle + (c.rows % 2 ? 0 : c.pitch * 0.5) - 0.043,
      2.279,
      sign * 0.974,
      sign * 1.219,
      -0.176,
    );
    if ([1, 3, 6, 8].includes(car))
      stop(car, 'Suitcase rack', Math.max(edge, end) - 0.852, 2.324, 0.095, 2.292, -0.33);
  }
  return roomTour('E353 Azusa', rooms, { tilting: true, firstNumber: 4, pass: 'suwa' });
}
