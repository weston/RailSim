import { roomList, roomTour } from './rooms.js';

export function shikiTour(cars) {
  const { rooms, stop } = roomList(cars);
  const { PI } = Math;
  const board = cars[4].piano;
  stop(0, 'Kizashi', 8.306, 2.963, -0.221, 0.013, -0.179);
  stop(0, 'View terrace', 5.513, 2.806, 0.738, 1.195, -0.121);
  stop(1, 'Suite', 4.657, 2.327, -0.031, PI + 0.306, -0.251);
  stop(2, 'Twin beds', 9.637, 2.342, 0.151, PI + 0.195, -0.278);
  stop(3, 'Corridor', 17.714, 2.502, -0.974, 0.034, -0.079);
  stop(4, 'Komorebi', 2.478, 2.609, -0.327, PI + 0.101, -0.112);
  stop(4, 'Lounge', 10.374, 2.458, -0.616, PI + 0.332, -0.147);
  stop(4, 'Piano', board.d - 0.188, board.height + 0.254, board.side, PI, -0.926, { keys: true });
  stop(5, 'Dining', 11.463, 2.536, 0.102, 0.023, -0.117);
  stop(5, 'Window table', 6.456, 2.357, 0.652, -0.319, -0.61);
  stop(6, 'Deluxe', 6.068, 1.928, 0.196, PI + 0.114, -0.159);
  stop(6, 'Upstairs', 14.234, 3.234, 0.223, -0.196, -0.298);
  stop(6, 'Downstairs', 13.649, 1.532, 0.312, 0.021, -0.163);
  stop(6, 'Cypress bath', 16.721, 2.437, 0.406, -2.551, -0.639);
  stop(7, 'Suite', 16.201, 2.315, 0.606, 0.154, -0.207);
  stop(8, 'Window seat', 7.415, 2.292, -0.028, -0.859, -0.069);
  stop(9, 'Ibuki', cars[9].span - 7.884, 2.796, 0.026, PI - 0.122, -0.186);
  return roomTour('Train Suite Shiki-shima', rooms, { board, pass: 'sengan', stopAt: 'keys' });
}
