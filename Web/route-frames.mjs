// Percentages in the unmodified and revised builds are identical within
// each pair. The Outside camera looks back towards the last landmark.
export const frames = {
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
