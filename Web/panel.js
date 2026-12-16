import * as T from 'three';
import { paintPanel } from './instruments.js';

// The ride and the inspection stand use separate textures, with the same
// artwork and upload path. Never share a WebGL texture across contexts.
export function instrumentPanel(renderer) {
  const panelCanvas = paintPanel(document.createElement('canvas'));
  const instruments = new T.CanvasTexture(panelCanvas);
  const labels = ['code', 'auto', 'cars', 'open', 'freight', 'manifest', 'from', 'to', 'km'];
  const analogue = new Set([
    '0', '100', '200', '103', '201', '205', 'KiHa40', 'DD51', 'EF210', 'EH500', 'Annaka', 'M250', 'Stars',
    'Rapit', '285', 'LSE', 'K50000', 'K80000',
  ]);
  const meterOffset = new T.Vector2(168, 240);
  instruments.colorSpace = T.SRGBColorSpace;
  instruments.flipY = false;
  instruments.anisotropy = 4;
  let lastReadings,
    slowUploads = 0,
    meters,
    displays;
  const material = new T.MeshBasicMaterial({
    name: 'Panel',
    map: instruments,
    side: T.DoubleSide,
    toneMapped: false,
  });
  function update(readings, steam) {
    readings.analogue = analogue.has(readings.code) || steam;
    // Avoid a 1024 x 512 canvas upload every eighth of a second while
    // waiting at the platform with identical readings.
    if (lastReadings && Object.keys(readings).every((key) => readings[key] === lastReadings[key])) return;
    if (
      readings.analogue &&
      lastReadings?.code === readings.code &&
      lastReadings.from === readings.from &&
      lastReadings.to === readings.to &&
      lastReadings.km === readings.km
    ) {
      // The speed pointer moves with the 3D train. Only repaint
      // the small gauges, and only when one of their inputs changed.
      if (['speed', 'acceleration', 'open'].some((key) => lastReadings[key] !== readings[key])) {
        if (!meters) {
          const patch = document.createElement('canvas');
          patch.getContext('2d', { alpha: false, willReadFrequently: true });
          meters = new T.CanvasTexture(patch);
        }
        paintPanel(meters.image, readings, 'meters');
        renderer.copyTextureToTexture(meters, instruments, null, meterOffset);
      }
    } else if (displays && labels.every((key) => lastReadings[key] === readings[key])) {
      // Only speed and position change most of the time. Keep the static
      // dials and labels intact, including their full-resolution mipmaps.
      paintPanel(displays.image, readings, true);
      renderer.copyTextureToTexture(displays, instruments);
    } else {
      paintPanel(panelCanvas, readings);
      instruments.needsUpdate = true;
      // Some browsers copy a full canvas entirely on the GPU. When this
      // repeatedly stalls, switch to a small CPU canvas for the two screens.
      if (!displays) {
        const start = performance.now();
        renderer.initTexture(instruments);
        slowUploads = Math.max(0, slowUploads + (performance.now() - start >= 2 ? 1 : -1));
        if (slowUploads >= 3) {
          const patch = document.createElement('canvas');
          patch.getContext('2d', { alpha: false, willReadFrequently: true });
          displays = new T.CanvasTexture(patch);
        }
      }
    }
    lastReadings = readings;
  }
  function dispose() {
    instruments.dispose();
    meters?.dispose();
    displays?.dispose();
    material.dispose();
  }
  return { material, update, dispose };
}
