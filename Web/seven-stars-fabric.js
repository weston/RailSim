// A diamond carpet in the passage, straw matting in the tea room,
// turned grain in Blue Moon, and a seven-petal motif in the brocade.
// Work in each piece's local space so flowers move with the seat backs.
export function starCloth(name) {
  if (name === 'SandWeave')
    return `
    vec2 thread=vTuft.xy*vec2(115.,19.);
    vec2 rib=abs(fract(thread)-.5);
    float highlight=sin(thread.y*6.283-.41*sin(thread.x*6.283));
    diffuseColor.rgb*=.97+.116*highlight*(1.-smoothstep(.19,1.17,length(fwidth(thread))));
    diffuseColor.rgb*=1.-.09*(1.-smoothstep(.014,.091,rib.y));
  `;
  if (name === 'CocoaWeave')
    return `
    vec2 grain=vTuft.xy*vec2(1.1,5.6);
    grain.x-=floor(grain.y)*.468;
    vec2 join=abs(fract(grain)-.5);
    float dist=length(fwidth(grain));
    float shade=fract(sin(dot(floor(grain),vec2(13.,.08)))*681.4);
    float line=1.-smoothstep(.486,.499,max(join.x,join.y));
    float w=grain.y*93.+.81*sin(grain.x*13.+shade*7.);
    diffuseColor.rgb=vec3(.242,.088,.034)*mix(1.,(.654+.23*shade+.255*line+
      .071*sin(w)*(1.-smoothstep(.4,2.,fwidth(w)))),1.-smoothstep(.12,.36,dist));
    diffuseColor.rgb*=.51+.53*(1.-smoothstep(.38,1.2,abs(vTuft.y)));
  `;
  if (name === 'IndigoWeave') return `diffuseColor.rgb=vec3(.014,.103,.217);`;
  if (name === 'RiverWeave') return `diffuseColor.rgb=vec3(.017,.103,.092);`;
  return `
    // Pick the two visible axes of the cushion. A top becomes a
    // backrest in 301, so the choice must follow the local surface.
    vec3 nCloth=abs(cross(dFdx(vTuft),dFdy(vTuft)));
    vec2 field=nCloth.z>=max(nCloth.x,nCloth.y)?vTuft.xy:
      (nCloth.x>nCloth.y?vTuft.yz:vTuft.xz);
    vec2 tile=field*${name === 'GoldWeave' ? '14.6' : '8.24'};
    float scale=1.-smoothstep(.081,.441,length(fwidth(tile)));
    tile.x+=floor(tile.y)*.5;
    vec2 p=fract(tile)-.5;
    float r=length(p);
    float petal=cos(7.*atan(p.y,p.x+.000001));
    float rose=1.-smoothstep(.014,.052,abs(r-.233-.056*petal));
    float middle=1.-smoothstep(.026,.066,r);
    float lattice=1.-smoothstep(.007,.037,abs(abs(p.x)+abs(p.y)-.498));
    vec3 thread=vec3(.399,.229,.088)*(lattice*.31+rose*.68+middle);
    diffuseColor.rgb=mix(diffuseColor.rgb*.976+vec3(.018,.009,.003),
       diffuseColor.rgb*(.996+.106*petal*(1.-smoothstep(.223,.385,r)))+thread,scale*.726);
  `;
}
