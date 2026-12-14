// Blend tall silhouettes into the real sky and mountains over the
// last part of the streaming window. Draw before glass, lamps and
// precipitation and keep normal depth writes on the solid foreground.
// Eye distance includes the sides of a wide Outside view.
export const scenicHaze = `
#ifdef USE_FOG
  float mistWeight=1.-smoothstep(398.,540.,fogFar);
  float distanceToEye=length(vViewPosition);
  float hazeWeight=smoothstep(fogNear,fogFar,distanceToEye);
  float dissolve=smoothstep(fogFar*.64,fogFar*.965,distanceToEye);
  if(dissolve>=1.)discard;
  vec3 haze=mix(fogColor*vec3(.72,.82,.88),fogColor,mistWeight);
  gl_FragColor.rgb=mix(gl_FragColor.rgb,haze,hazeWeight*(.65+.35*mistWeight));
  gl_FragColor.a=1.-dissolve;
#endif
`;
