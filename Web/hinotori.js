import * as T from 'three';

// Over the two raised decks the indirect light gradually changes from
// warm white to cobalt on the approach to the destination. In the shop
// the night switch previews the same arrival scene.
export function arrivalLights() {
  const material = new T.MeshStandardMaterial({
    name: 'CabMist',
    side: T.DoubleSide,
    roughness: 0.73,
    emissiveIntensity: 0.76,
  });
  const blue = new T.Color(0x193bff);
  const warm = new T.Color(0xffebcf);
  function update(amount) {
    material.color.copy(warm).lerp(blue, amount);
    material.emissive.copy(material.color);
  }
  update(0);
  return { material, update };
}

export function hinotoriTour(cars) {
  return {
    title: 'Inside',
    icon: 'coach',
    label: 'Move along the Hinotori aisle',
    unit: 'Row',
    offsets: cars.map((c) => (c.style ? 0 : -0.31)),
    motion: {
      id: 'recline',
      title: 'Recline',
      back: 'Sit up',
      icon: 'coach',
      duration: 1.44,
      shortcut: 'Premium',
      target: 0,
      everyRow: true,
    },
    path(car) {
      const { offset, start, rows, pitch, span, style } = cars[car];
      const first = car === 7 ? span - start - (rows - 1) * pitch : start;
      return {
        car,
        count: rows,
        title: style ? 'Regular' : 'Premium',
        hasMotion: true,
        start: -offset - first + 0.49,
        distance: -(rows - 1) * pitch,
        eye: style ? 2.578 : 3.257,
        tilt: style ? -0.174 : -0.262,
        yaw: Math.PI - (style ? 0.101 : 0.368),
      };
    },
  };
}
