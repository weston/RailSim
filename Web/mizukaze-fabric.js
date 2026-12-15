// The 87 has three scales of textile detail. Fade individual threads
// before the shapes, then the shapes before they can turn into moiré.
export function isMizuFabric(name) {
  return ['MossFabric', 'DriftIceCarpet', 'Carpet'].includes(name);
}

export function mizuCloth(name) {
  const fibres = `
    vec2 yarn=vec2(vTuft.x+.67*vTuft.y,vTuft.z-.88*vTuft.y)*1089.;
    float thread=sin(yarn.x)*sin(1.52*yarn.y);
    diffuseColor.rgb*=.996+.143*thread*(1.-smoothstep(.47,3.46,length(fwidth(yarn))));
  `;
  if (name === 'CharcoalWeave')
    return (
      `
    // Three folded sails around a pin, across the backs and cushions.
    vec2 p=vec2(vTuft.x-.58*vTuft.y,vTuft.z+.79*vTuft.y)*5.71;
    vec2 st=vec2(p.x-p.y*.57735,p.y*1.1547);
    float aa=clamp(length(fwidth(st)),.014,.37);
    float fade=1.-smoothstep(.077,.397,aa);
    vec2 t=fract(st);
    float odd=step(1.,t.x+t.y);
    t=mix(t,1.-t,odd);
    vec3 bary=vec3(t,1.-t.x-t.y);
    vec3 split=bary-bary.yzx;
    vec3 sails=smoothstep(vec3(-aa),vec3(aa),split);
    float cut=sails.x+sails.y+sails.z-1.;
    cut=mix(cut,1.-cut,odd);
    float dye=.837*cut+.052;
    diffuseColor.rgb=mix(vec3(.367,.369,.39),vec3(dye*.937,dye*.966,dye),fade);
    diffuseColor.rgb*=.602+.386*smoothstep(2.19,2.98,vTuft.z);
  ` + fibres
    );
  if (name === 'DriftIceCarpet')
    return (
      `
    vec2 st=vec2(vTuft.x,vTuft.y)*vec2(1.55,2.19);
    float chevron=st.x+.93*abs(fract(st.y)-.5);
    float striped=fract(chevron);
    float hem=smoothstep(.377,.414,striped)*(1.-smoothstep(.573,.608,striped));
    float edge=1.-smoothstep(.016,.043,abs(striped-.255));
    float fade=1.-smoothstep(.091,.524,length(fwidth(st)));
    vec3 colour=mix(vec3(.039,.126,.362),vec3(.014,.079,.221),hem);
    diffuseColor.rgb=mix(vec3(.033,.111,.297),colour+edge*vec3(.008,.067,.126),fade);
    diffuseColor.rgb*=1.-.438*smoothstep(.31,.896,abs(vTuft.y));
  ` + fibres
    );
  if (name === 'GoldWeave' || name === 'Carpet' || name === 'CocoaWeave')
    return (
      `
    vec2 p=vec2(vTuft.x-.63*vTuft.y,vTuft.z+.96*vTuft.y)*${name === 'Carpet' ? '4.42' : '14.42'};
    vec2 uv=abs(fract(p)-.5);
    float fade=1.-smoothstep(.059,.357,length(fwidth(p)));
    vec2 leaf=vec2(uv.x-uv.y,uv.x+uv.y-.25);
    float gold=1.-smoothstep(.072,.119,length(leaf));
    float offset=cos(6.283185*p.x)*cos(6.283185*p.y);
    diffuseColor.rgb*=.873+.16*offset*fade;
    diffuseColor.rgb+=vec3(.319,.182,.057)*gold*fade;
  ` + fibres
    );
  if (name === 'MossFabric')
    return (
      `
    vec2 a=vec2(vTuft.y+vTuft.z,vTuft.x)*29.3;
    float fade=1.-smoothstep(.115,.48,length(fwidth(a)));
    float stitch=smoothstep(.811,.971,abs(sin(3.142*(a.x+a.y))*cos(3.142*(a.x-a.y))));
    diffuseColor.rgb*=.852+.311*stitch*fade;
  ` + fibres
    );
  return fibres;
}
