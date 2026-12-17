// An E233 checkpoint in each direction, in percent of the actual ticket.
// These are viewing positions, measured from the boarding station. A
// curve, portal or station roof rarely frames a sight at 100 - outbound.
// A fifth field selects a different sight on the return approach.
export const moments = [
  [0, 'toji', 72, 5],
  [1, 'cosmo', 41, 4],
  [2, 'd51', 62, 21],
  [3, 'hanging', 64, 12],
  [4, 'wineCellar', 58, 20],
  [5, 'vermilion', 41, 42],
  [6, 'jet', 57, 5],
  [7, 'brickStation', 51, 31],
  [8, 'dairySilos', 25, 54],
  [9, 'festival', 53, 38],
  [10, 'E6', 55, 34],
  [11, 'appleBarn', 76, 14],
  [12, 'seikan', 28, 28],
  [13, 'furnaces', 58, 20.75, 'hakucho'],
  [14, 'topiary', 84, 2],
  [15, 'otonrui', 57, 7],
  [16, 'twinLodges', 26, 48],
  [17, 'ropeway', 39, 45],
  [18, 'brickArches', 14, 62],
  [19, 'kurobe', 66, 15],
  [20, 'tsuzumi', 61, 3],
  [21, 'raptor fukuisaurus longNeck', 43, 40],
  [22, 'waterGate', 43, 36],
  [23, 'crowCastle', 61, 7],
  [24, 'switchback', 50, 30],
  [25, 'postTown', 16, 76],
  [26, 'bentenjima', 40, 39],
  [27, 'sekigahara', 34, 56],
  [28, 'casks', 30, 35],
  [29, 'deer', 74, 23],
  [30, 'inari', 24, 68],
  [31, 'airportSpur', 24, 56],
  [32, 'portTower', 38, 16],
  [33, 'akashi', 18, 47.5],
  [34, 'dryDock', 46, 26.25],
  [35, 'greatGate', 12, 68],
  [36, 'blastFurnace', 21, 48.5],
  [37, 'liftBridge', 31, 43],
  [38, 'kagoFerry', 61, 13],
  [39, 'balloons', 8, 52],
  [40, 'springs', 71, 20],
  [41, 'nabeshima', 44.5, 38.5],
  [42, 'mill', 38, 42],
  [43, 'vineWalk', 44, 40],
  [44, 'cave', 28, 54],
  [45, 'sandLift', 69, 15.5],
  [46, 'koiShelters', 59, 32],
  [47, 'hoist', 35, 45],
  [48, 'falls', 27, 48],
  [49, 'beamTrain', 72, 10],
  [50, 'flock', 37.5, 25.5],
];

// Apply the same visibility test to live measurements and saved samples.
// Count pixels beyond the five per cent margin at each side so a thin
// sliver at the edge of the screen cannot pass.
export function inView({ visible, inner, drift, total }) {
  return visible > Math.max(2 * drift, total * 0.0005) && inner >= total * 0.0003;
}
