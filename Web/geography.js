// Mercator pixel coordinates are measured from the top left of each pack.
// The detailed area uses signed deltas in metres. Split heights into two
// linear channels so texture filtering preserves the height at subpixel scale.
import { sample } from './survey.js';
import { unzlibSync } from 'fflate';
const radians = Math.PI / 180;
const earth = 40075016.686;

// A row of corrupt sea samples off Harima puts peaks up to 3,048 m
// behind the Akashi bridge. The median of the corresponding 16 × 16
// Terrarium z11 samples is sea level in each of these z7 cells. A more
// general filter would also remove real narrow islands in the Inland Sea.
export function skyline(survey) {
  const heights = survey.slice();
  for (let x = 751; x <= 766; x++) {
    const i = 1499 * 2048 + x;
    if (heights[i] >= 22) heights[i] = 0;
  }
  return heights;
}

// In the browser pack each byte is predicted by the one 256 places
// earlier, the previous row in each 256-wide height field. Treat the
// few header bytes just like samples to keep the decoder a single pass.
export function restorePeaks(bytes) {
  for (let i = 256; i < bytes.length; i++) bytes[i] += bytes[i - 256];
  return bytes;
}

// Small, independent zoom 11 windows. Keep the packed array as a view.
// The horizon uploads only the single texture used by the chosen ride.
export function readPeaks(bytes) {
  const v = new DataView(bytes);
  const size = 256,
    stride = 20 + size * size;
  if (bytes.byteLength < 4 || v.getUint32(0) !== 0x44525031 || (bytes.byteLength - 4) % stride)
    throw Error('Invalid peak data');
  const result = new Map(),
    names = new TextDecoder();
  for (let i = 4; i < bytes.byteLength; i += stride) {
    const name = names.decode(new Uint8Array(bytes, i, 12)).replace(/\0+$/, '');
    if (!/^[a-z]+$/.test(name) || result.has(name)) throw Error('Invalid peak label');
    result.set(name, {
      x: v.getUint32(i + 12, true) / 256,
      y: v.getUint32(i + 16, true) / 256,
      width: size,
      height: size,
      data: new Uint8Array(bytes, i + 20, size * size),
    });
  }
  return result;
}

export function readHeights(bytes, zoom = 11) {
  if (bytes.byteLength < 12) throw Error('Incomplete mountain data');
  const v = new DataView(bytes);
  const packed = v.getUint32(0) === 0x44524d32;
  if (!packed && v.getUint32(0) !== 0x44524d31) throw Error('Unsupported mountain data');
  const x = v.getUint16(4, true),
    y = v.getUint16(6, true),
    width = v.getUint16(8, true),
    height = v.getUint16(10, true);
  if (width < 1 || height < 1 || width * height > 4e6) throw Error('Invalid mountain area');
  const size = width * height;
  const residuals = packed ? unzlibSync(new Uint8Array(bytes, 12)) : null;
  if (packed && residuals.length !== 2 * size) throw Error('Incomplete elevation data');
  const data = new Uint8Array(size * 2);
  let p = 12,
    vertical = 0,
    h = 0,
    peak = 0,
    summit = 0;
  for (let i = 0; i < data.length; i += 2) {
    if (packed) {
      // The browser pack stores differences in both directions, with
      // separate low and high bytes. Undo zigzag and the two differences.
      const delta = residuals[i / 2] | (residuals[i / 2 + size] << 8);
      vertical += (delta >>> 1) ^ -(delta & 1);
      const above = i - 2 * width;
      h = vertical + (above < 0 ? 0 : data[above] * 256 + data[above + 1]);
    } else {
      if (p >= v.byteLength) throw Error('Incomplete mountain data');
      const code = v.getUint8(p++);
      if (code === 255) {
        if (p + 2 > v.byteLength) throw Error('Incomplete elevation sample');
        h = v.getUint16(p, true);
        p += 2;
      } else h += code - 127;
    }
    if (h < 0 || h > 4800) throw Error('Invalid elevation sample');
    if (h > peak) {
      peak = h;
      summit = i / 2;
    }
    data[i] = h >> 8;
    data[i + 1] = h & 255;
  }
  if (!packed && p !== v.byteLength) throw Error('Inconsistent elevation area');
  // Sub-pixel centre in the same z7 coordinate frame as the national grid.
  const scale = 2 ** (zoom - 7);
  const apex = [
    (x * 256 + (summit % width) + 0.5) / scale - 109 * 256,
    (y * 256 + Math.floor(summit / width) + 0.5) / scale - 45 * 256,
  ];
  return { x, y, width, height, data, peak, apex };
}

export function mercator([lon, lat], level = 7, x = 109, y = 45) {
  const size = 2 ** level * 256;
  const scale = size / (earth * Math.cos(lat * radians));
  return [
    ((lon + 180) / 360) * size - x * 256,
    (1 - Math.asinh(Math.tan(lat * radians)) / Math.PI) * 0.5 * size - y * 256,
    scale,
  ];
}

export function cameraLocation(shift) {
  const length = shift.km * 1000;
  if (shift.short) {
    // The ticket and route map span the entire line, but mountains belong
    // to one physical place. Fix the local east / north axes once. Neither
    // reversing a trip nor rounding a bend should rotate the mountains.
    const at = sample(shift.path);
    const f = shift.scenicFraction ?? 0.5;
    const origin = at(f),
      a = at(f - 0.035),
      b = at(f + 0.035);
    const lat = 360 / earth,
      lon = lat / Math.cos(origin[1] * radians);
    const heading =
      (shift.scenicBearing === undefined
        ? Math.atan2((b[1] - a[1]) / lat, (b[0] - a[0]) / lon)
        : shift.scenicBearing * radians) + (shift.reverse ? Math.PI : 0);
    const u = Math.cos(heading),
      v = Math.sin(heading);
    return (metres, side = 0) => {
      const x = metres - length / 2;
      return {
        point: [origin[0] + (x * u - side * v) * lon, origin[1] + (x * v + side * u) * lat],
        heading,
        origin,
      };
    };
  }
  const sampleAt = sample(shift.reverse ? [...shift.path].reverse() : shift.path);
  return (metres) => {
    // Blend several kilometres of survey at a time. The short railway
    // curves still come from the cab and never spin the entire skyline.
    const f = metres / length,
      w = Math.min(0.075, 3200 / length);
    const point = sampleAt(f),
      a = sampleAt(f - w),
      b = sampleAt(f + w);
    const heading = Math.atan2(b[1] - a[1], (b[0] - a[0]) * Math.cos(point[1] * radians));
    return { point, heading };
  };
}
