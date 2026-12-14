import { Color } from 'three';

// Each lamp is still part of the same instanced box, cylinder or truss.
// The linear daytime paint occupies [0,1] in each float. Pack a second
// RGB triplet into multiples of two, leaving room between adjacent codes.
// The vertex shader decodes it before fog and tone mapping. This avoids
// another buffer for every instance and another draw for every lit mesh.
const output = new Color();
const channel = (c) => 2 * Math.min(127, Math.round(32 * c));
export function lit(paint, power = 1, hue = paint, daytime = false) {
  output.setHex(hue).multiplyScalar(power);
  const color = new Color(paint);
  color.r += channel(output.r) + (daytime ? 256 : 0);
  color.g += channel(output.g);
  color.b += channel(output.b);
  return color;
}

export const decodeLight = `
  vLotGlow=vec3(0.);
  #ifdef USE_INSTANCING_COLOR
    vec3 code=floor(.5*instanceColor);
    vColor.rgb-=2.*code*color.rgb;
    float daytime=step(128.,code.r);
    code.r-=daytime*128.;
    // Keep the sewn panels on lit balloon envelopes.
    vLotGlow=code*color.rgb*(max(daytime,uLate)/32.);
  #endif
`;
