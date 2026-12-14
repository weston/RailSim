// Percentages in the unmodified and revised builds are identical within
// each pair. The Outside camera looks back towards the last landmark.
export const frames = {
  0: [
    [32, 43, 74],
    [12, 46, 64],
  ],
  2: [
    [17, 42, 56],
    [26, 49, 69],
  ],
  5: [
    [24, 47, 71],
    [33, 55, 81],
  ],
  6: [
    [24, 60, 66],
    [32, 63, 76],
  ],
  7: [
    [36, 51, 77],
    [41, 66, 83],
  ],
  8: [
    [30, 42, 60],
    [32, 47, 63],
  ],
  9: [
    [36, 47, 60],
    [30, 48, 61],
  ],
  10: [
    [10, 47, 60],
    [26, 41, 59],
  ],
  11: [
    [28, 41, 76],
    [32, 47, 81],
  ],
  12: [
    [9, 26, 60],
    [22, 49, 78],
  ],
  1: [
    [15, 50, 64],
    [25, 55, 77],
  ],
  3: [
    [20, 54, 66],
    [28, 61, 81],
  ],
  4: [
    [30, 53, 61],
    [25, 58, 72],
  ],
  41: [
    [16, 34, 48],
    [29, 49, 76],
  ],
  50: [
    [22, 48, 70],
    [28, 53, 78],
  ],
};

export function shots(id) {
  const [driver, outside] = frames[id] ?? [
    [20, 45, 70],
    [30, 55, 80],
  ];
  return [...driver.map((point) => [point, 1]), ...outside.map((point) => [point, 3])];
}
