import { MathUtils } from 'three';
import { roomList, roomTour } from './rooms.js';

export function mizukazeTour(cars) {
  const { rooms, stop } = roomList(cars);
  const { PI } = Math;
  stop(0, 'Observation', 5.821, 3.063, 0.116, PI - 0.011, -0.099);
  stop(0, 'Sky windows', 9.414, 3.057, 0.139, 1.395, 0.202);
  stop(1, 'Royal Twin', 4.829, 2.344, 0.092, -0.341, -0.226);
  stop(2, 'Twin beds', 9.721, 2.307, 0.21, -0.234, -0.245);
  stop(3, 'Royal Single', 4.327, 2.267, -0.211, -0.727, -0.079);
  stop(3, 'Wide room', 13.445, 2.36, 0.319, PI + 0.097, -0.174);
  stop(4, 'Salon', 2.394, 2.539, -0.301, PI - 0.047, -0.169);
  stop(4, 'Tea counter', 10.004, 2.614, 1.128, PI - 0.695, -0.252);
  stop(5, 'Dining', 9.962, 2.508, -0.116, -0.007, -0.159);
  stop(5, 'Tea sweets', 4.804, 2.488, -1.051, -0.036, -0.692);
  stop(5, 'Open kitchen', 10.339, 2.576, -0.916, PI + 0.423, -0.306);
  stop(6, 'The Suite', 8.995, 3.334, 0.286, -0.183, -0.226);
  stop(6, 'Bedroom', 12.868, 3.303, -0.788, -0.642, -0.264);
  stop(6, 'Skylight bath', 14.681, 2.508, -0.206, PI + 0.587, -0.299);
  stop(7, 'Corridor', 17.559, 2.436, -0.938, 0.019, -0.076);
  stop(8, 'Window desk', 16.132, 2.277, 0.126, -0.874, -0.368);
  const tail = cars.at(-1);
  stop(9, 'Rear lounge', tail.span - 11.161, 3.033, -0.041, PI - 0.018, -0.097);
  stop(9, 'Deck stairs', tail.span - 5.911, 3.161, -0.768, PI - 0.05, -0.427, { deck: true });
  return roomTour('Twilight Express Mizukaze', rooms, { balcony: true, stopAt: 'deck', pass: 'miyajima' });
}

// A single continuous path past the driver's enclosure. Stay centered
// in the door until both shoulders are clear. The same curve runs in
// reverse on the way back and if a child taps again mid-step.
export function balconyView(motion) {
  const { smootherstep } = MathUtils;
  const progress = smootherstep(motion, 0.052, 1);
  const edge = smootherstep(progress, 0.754, 1);
  const steps = smootherstep(progress, 0.004, 0.319);
  return {
    distance: 4.886 * progress,
    side: -0.061 * steps + 0.586 * edge,
    rise: -0.646 * steps + 0.459 * edge,
    tilt: 0.364 * smootherstep(progress, 0, 0.45) - 0.069 * edge,
    // Turn toward the gate on the sea side as the track curves away.
    yaw: 0.871 * smootherstep(progress, 0.482, 1),
    slide: 0.875 * smootherstep(motion, 0, 0.32),
  };
}
