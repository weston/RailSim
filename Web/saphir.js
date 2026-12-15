import { roomList, roomTour } from './rooms.js';

export function saphirTour(cars) {
  const { rooms, stop } = roomList(cars);
  const lead = cars[0];
  const row = 4;
  stop(0, 'Premium', 4.493, 2.826, 0.718, Math.PI - 0.593, -0.327, { swivel: true });
  stop(
    0,
    'Window seat',
    lead.start + row * lead.pitch - 0.04,
    2.507,
    -lead.seats[row * 8 + 1],
    0.722,
    -0.074,
    { swivel: true, seated: true },
  );
  stop(1, 'Six seats', cars[1].suites[0], 2.328, 0.382, Math.PI / 2, -0.248);
  stop(1, 'Sea view', cars[1].suites[0] + 1.391, 2.285, -0.764, -0.28, -0.246);
  stop(2, 'Four seats', cars[2].suites[2], 2.293, 0.411, Math.PI / 2, -0.236);
  stop(2, 'Corridor', 15.627, 2.439, 0.944, 0.017, -0.128);
  stop(3, 'Café', 19.116, 2.374, 0.068, -0.021, -0.178);
  stop(3, 'Counter', 16.612, 2.532, -0.523, 1.201, -0.362);
  stop(4, 'Green Car', 8.907, 2.439, 0.312, Math.PI - 0.065, -0.144);
  stop(5, 'Green Car', 1.681, 2.43, 0.291, Math.PI - 0.016, -0.134);
  stop(6, 'Skylights', 4.79, 2.363, 0.325, 2.263, 0.755);
  stop(7, 'Tokyo end', cars[7].span - 14.435, 2.492, 0.296, Math.PI - 0.008, -0.154);
  return roomTour('Saphir Odoriko', rooms, { ocean: true });
}
