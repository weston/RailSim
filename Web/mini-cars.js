import * as T from 'three';
import { starCloth } from './seven-stars-fabric.js';
import { mizuCloth } from './mizukaze-fabric.js';
import { osakaWeave } from './osaka400.js';
import { brickSeats, retroVelvet } from './ginza.js';
import { chuoCloth } from './kokuden.js';
import { maxCloth } from './max.js';
import { Sculpt } from './sculpt.js';
import { swivels } from './tsubame.js';

function shikiCloth(name) {
  if (name === 'SandWeave')
    return `
    // Raised rice-straw mats, with a wider binding near the short edges.
    vec2 v=vec2(vTuft.x+.31*vTuft.z,vTuft.y-.17*vTuft.z);
    vec2 pitch=v*vec2(682.,83.);
    float braid=sin(pitch.x+.81*sin(pitch.y))*(1.-smoothstep(1.,4.,fwidth(pitch.x)));
    float rib=sin(pitch.y)*(1.-smoothstep(.15,2.23,fwidth(pitch.y)));
    float selvedge=1.-smoothstep(.017,.046,abs(fract((vTuft.x+10.392)/.842)-.5));
    float room=1.-smoothstep(.015,.028,abs(vTuft.z-2.25));
    diffuseColor.rgb*=mix(vec3(1.),vec3(.836,.921,.69),room)
      *(.957+.115*braid+.053*rib-.228*room*selvedge);
  `;
  if (name === 'RiverWeave')
    return `
    float course=vTuft.x*113.+sin(vTuft.y*24.+vTuft.z*17.);
    float braid=1.-smoothstep(.037,.162,abs(fract(course*.13)-.5));
    diffuseColor.rgb*=.907+.138*braid*(1.-smoothstep(.162,.41,fwidth(course)*.13));
  `;
  return `
    vec2 st=vec2(vTuft.x+.16*vTuft.y,vTuft.y+vTuft.z);
    float n=sin(st.x*59.+3.*cos(st.y*38.))+sin(st.x*73.-st.y*39.);
    float thread=sin(st.x*1792.)*sin(st.y*1253.);
    diffuseColor.rgb*=.978+.104*thread*(1.-smoothstep(.00075,.003,length(fwidth(st))))+
      .026*n*(1.-smoothstep(.012,.026,length(fwidth(st))));
  `;
}

function izuCloth(name) {
  if (name === 'IvoryWeave')
    return `
    float course=(vTuft.z-.64*vTuft.x-.017*vTuft.y)*8.64;
    float pin=sin(course*6.283)+.27*cos(course*12.566)+.58*sin(course*3.142);
    diffuseColor.rgb*=.89+.158*smoothstep(.134,.745,vTuft.z)+
      .109*pin*(1.-smoothstep(.119,.439,fwidth(course)));
  `;
  if (name === 'CocoaWeave')
    return `
    vec2 leather=vec2(vTuft.y*11.,(vTuft.z-vTuft.x)*7.3);
    vec2 q=vec2(leather.x+leather.y,leather.x-leather.y);
    vec2 cord=abs(fract(q)-.5);
    float cell=min(cord.x,cord.y), detail=1.-smoothstep(.215,.612,length(fwidth(q)));
    float stitch=1.-smoothstep(.028,.096,cell);
    float padding=cos(6.28*q.x)+cos(6.28*q.y);
    float local=1.-smoothstep(.402,.51,abs(vTuft.x));
    diffuseColor.rgb*=.825+.154*smoothstep(-.073,.573,vTuft.z)
      -detail*local*(.279*stitch+.121*padding);
  `;
  return `diffuseColor.rgb*=.79+.202*smoothstep(.047,.753,vTuft.z);`;
}

// Scattered lozenges on the standard seats, subtle faceted fabric
// on the gold premium shells, and a lattice on the headrests.
function spaciaCloth(name) {
  const seat = name === 'CharcoalWeave' || name === 'GoldWeave';
  if (!seat && name !== 'CocoaWeave')
    return `
    vec2 weaveAt=(vTuft.xy+vec2(.5,1.)*vTuft.z)*218.;
    float fibre=sin(6.28*weaveAt.x)*sin(6.28*weaveAt.y);
    diffuseColor.rgb*=.832+.139*smoothstep(1.42,2.21,vTuft.z)+
      .131*fibre*(1.-smoothstep(.23,.973,length(fwidth(weaveAt))));
  `;
  return `
    vec2 braid=vec2(vTuft.y,vTuft.z-.58*vTuft.x)*${name === 'GoldWeave' ? '12.6' : '22.1'};
    vec2 knot=vec2(dot(braid,vec2(.9,.57)),dot(braid,vec2(.9,-.57)));
    float visibleKnot=1.-smoothstep(.181,1.11,length(fwidth(knot)));
    float variation=fract(52.982*fract(dot(floor(knot),vec2(.06711,.005837))));
    diffuseColor.rgb*=.834+.102*smoothstep(.028,.791,vTuft.z)+.069*smoothstep(-.21,.12,vTuft.x);
    ${
      seat
        ? `diffuseColor.rgb*=1.+visibleKnot*(variation-.5)*${name === 'GoldWeave' ? '.244' : '.318'};`
        : `
    vec2 skew=abs(fract(knot)-.5);
    float seams=1.-smoothstep(.031,.084,min(skew.x,skew.y));
    diffuseColor.rgb+=vec3(.116,.085,.07)*seams*visibleKnot;`
    }
  `;
}

// Y1 has a different upholstery in each reserved car. Use the mesh
// coordinates so a flower never slides across a moving seat. Fade the
// motif before it becomes smaller than a pixel on a distant seat.
function kamomeCloth(name) {
  if (name === 'SandWeave')
    return `
    vec2 tile=(vTuft.xy+vec2(.18,.29))*15.;
    vec2 edge=abs(fract(tile)-.5);
    float join=smoothstep(.413,.493,max(edge.x,edge.y));
    float walk=1.-smoothstep(.19,.998,abs(vTuft.y));
    diffuseColor.rgb*=(.685+.295*walk)*(1.-.23*join*(1.-smoothstep(.11,.46,length(fwidth(tile)))));
  `;
  const base = `
    vec2 fabric=vec2(vTuft.y,vTuft.z-vTuft.x*.47);
    float high=smoothstep(-.096,.629,vTuft.z);
    float side=smoothstep(.113,.284,abs(vTuft.y));
    float occluded=(1.-smoothstep(.015,.26,vTuft.z))*(1.-smoothstep(-.09,.306,vTuft.x));
    diffuseColor.rgb*=.694+.243*high+.16*side-.418*occluded;
  `;
  if (name === 'GoldWeave')
    return (
      base +
      `
    float line=6.28*(fabric.y*92.+.21*sin(fabric.x*88.));
    diffuseColor.rgb*=.906+.089*sin(line)*(1.-smoothstep(.18,3.2,fwidth(line)));
  `
    );
  const motif = {
    CharcoalWeave: `
      float petal=cos(13.*atan(d.y,d.x)+3.*r);
      float motif=smoothstep(.126,.521,petal)*(1.-smoothstep(.311,.404,r));
    `,
    RiverWeave: `
      float motif=sin(11.*d.x+sin(16.*d.y))*sin(12.*d.y+sin(11.*d.x));
      motif+=.71*cos(47.*r)*(1.-smoothstep(.137,.418,r));
    `,
    IvoryWeave: `
      float loop=cos(29.*r+2.*atan(d.y,d.x));
      float motif=smoothstep(.315,.752,loop)*(1.-smoothstep(.336,.501,r));
    `,
  }[name];
  if (!motif) return '';
  return (
    base +
    `
    vec2 tile=fabric*10.62;
    float detail=1.-smoothstep(.038,.191,length(fwidth(tile)));
    tile.x+=.5*floor(tile.y);
    vec2 d=fract(tile)-.5;
    float r=length(d);
    ${motif}
    diffuseColor.rgb*=.939+.298*detail*motif;
    if(vTuft.z>.558 && abs(vTuft.y)<.155)diffuseColor.rgb*=.792;
  `
  );
}

// GSE seats are covered in paired geometric swatches. Vary the phase
// per row while keeping the weave rigidly attached to the seat frame.
const hakone = `
  vec2 swatchGse=vec2(vTuft.y+.227*vTuft.z, vTuft.z-vTuft.x*.857);
  swatchGse.x+=.104*step(.52,swatchGse.y);
  float j=floor((swatchGse.x+.023)*5.39);
  float k=floor((swatchGse.y-.033)*7.846+j*.217);
  float dye=fract((j*2.+k*3.)*.143+vRepeat);
  vec3 yarn=dye<.136 ? vec3(.012,.041,.064) :
            dye<.297 ? vec3(.036,.321,.508) :
            dye<.46 ? vec3(.069,.054,.256) :
            dye<.672 ? vec3(.036,.379,.389) :
            dye<.809 ? vec3(.521,.127,.049) :
            dye<.94 ? vec3(.309,.256,.051) : vec3(.086,.127,.033);
  float seam=smoothstep(.211,.267,abs(vTuft.y));
  float repeatFade=smoothstep(.015,.055,length(fwidth(swatchGse)));
  diffuseColor.rgb=mix(yarn,vec3(.051,.139,.196),repeatFade);
  diffuseColor.rgb*=.825+.16*seam+.104*smoothstep(.016,.512,vTuft.z);
`;

// Each patterned interior supplies one shader fragment per fabric.
// Kushiro's box-seat cloth carries a repeated winter medallion. Use the
// dominant plane so the same weave wraps the tops and backs of the seats.
function craneCloth(name) {
  if (name === 'SandWeave') return '';
  return `
    vec3 nCloth=abs(cross(dFdx(vTuft),dFdy(vTuft)));
    vec2 field=nCloth.z>=max(nCloth.x,nCloth.y)?vTuft.xy:
        (nCloth.x>nCloth.y?vTuft.yz:vTuft.xz);
    vec2 repeatAt=field*4.13;
    float pixel=max(.004,max(length(dFdx(repeatAt)),length(dFdy(repeatAt))));
    vec2 snow=fract(repeatAt+.5)-.5;
    vec2 badge=abs(fract(repeatAt)-.5);
    float spoke=dot(badge,vec2(.5,.866));
    float flake=1.-smoothstep(.017,.017+pixel,min(badge.x,abs(spoke-badge.x)));
    flake*=1.-smoothstep(.098,.113+pixel,length(badge));
    float r=length(snow);
    float angle=atan(snow.y,abs(snow.x)+.00001);
    float dots=length(vec2(r-.379,.379*(mod(angle+.09817,.19635)-.09817)));
    float stitch=1.-smoothstep(.017,.018+pixel,dots);
    float edge=1.-smoothstep(.004,.004+pixel,abs(r-.323));
    float x=abs(snow.x);
    float wing=abs(snow.y+.024-.128*sin(x*11.39));
    float bird=(1.-smoothstep(.006,.006+pixel,wing-.061*max(0.,1.-x*4.1)))*
      (1.-smoothstep(.218,.25,x));
    bird=max(bird,1.-smoothstep(.024,.024+pixel,abs(snow.x+.091*snow.y) + max(0.,abs(snow.y+.069)-.061)));
    float blossom=(1.-smoothstep(.011,.01+pixel,abs(r-.186)))*smoothstep(.1,.96,cos(angle*12.));
    float silk=${name === 'MossFabric' ? '.27*(stitch+flake)' : '.419*bird+.277*edge+.516*stitch+.715*flake+.368*blossom'};
    diffuseColor.rgb*=${name === 'PlumWeave' ? 'vec3(1.46,1.27,1.06)' : 'vec3(1.)'};
    diffuseColor.rgb+=vec3(.72,.538,.38)*silk*(1.-smoothstep(.022,.074,pixel));
    diffuseColor.rgb*=.94+.058*cos(field.x*1326.)*(1.-smoothstep(.007,.023,pixel));
  `;
}

function kumaCloth(name) {
  const leather = ['PlumWeave', 'IndigoWeave', 'CocoaWeave'].includes(name);
  const brocade = ['RiverWeave', 'GoldWeave'].includes(name);
  if (leather)
    return `
    vec2 thread=vec2(vTuft.y,vTuft.z-vTuft.x*.72)*116.;
    float luster=.071*cos(thread.x*6.28)*cos(thread.y*5.6);
    diffuseColor.rgb*=1.+luster*(1.-smoothstep(.183,.822,length(fwidth(thread))));
  `;
  return `
    vec2 field=vec2(vTuft.y+vTuft.x*.257,vTuft.z+vTuft.x*.943);
    vec2 tile=field*vec2(21.,19.);
    vec2 d=abs(fract(tile)-.5);
    float pixel=length(fwidth(tile));
    float cut=max(d.x,d.y);
    float gold=1.-smoothstep(.017,.065,abs(cut-.306));
    float check=mod(dot(floor(tile),vec2(1.)),2.);
    float veil=1.-smoothstep(.222,1.,pixel);
    diffuseColor.rgb*=1.+veil*(check*.463-.222);
    diffuseColor.rgb+=vec3(.871,.578,.226)*veil*gold*${brocade ? '.211' : '.089'};
    diffuseColor.rgb*=1.+veil*.071*sin(126.*tile.x);
  `;
}

// A faint pair of gold threads runs through the loom. Fade them at
// distance so the tightly spaced third-class backs stay still in motion.
function expressCloth(name) {
  const lounge = name === 'PlumWeave' || name === 'GoldWeave';
  return `
    vec2 warp=vec2(vTuft.y+.293*vTuft.x, vTuft.z-.956*vTuft.x);
    vec2 grid=warp*vec2(21.,18.);
    float pixel=length(fwidth(grid));
    vec2 offset=abs(fract(grid)-.5);
    float seam=${lounge ? 'min(abs(offset.x-.414),abs(offset.y-.414))' : 'abs(offset.x-.392)'};
    float edge=1.-smoothstep(.011,.035+pixel*.292,seam);
    float light=1.-smoothstep(.178,.75,pixel);
    diffuseColor.rgb+=vec3(.789,.57,.232)*edge*light*${lounge ? '.247' : '.117'};
    diffuseColor.rgb*=1.+.076*cos(grid.x*25.133)*sin(grid.y*31.416)*light;
  `;
}

// On C sets a row of short chevrons works across each moquette roll.
// Use seat space so the colours travel with the moving cushion.
function nozomiCloth(name) {
  if (name === 'IvoryWeave')
    return `
    float gather=cos(vTuft.y*104.+vTuft.z*11.)+.4*sin(vTuft.y*62.);
    diffuseColor.rgb=vec3(.862,.838,.813)*(.956+.044*gather);
  `;
  if (name === 'SandWeave')
    return `
    vec2 q=vTuft.xy*10.;
    vec2 edge=abs(fract(q)-.5);
    float block=1.-smoothstep(.267,.334+fwidth(q.x)*.5,max(edge.x,edge.y));
    float light=1.-smoothstep(.153,.724,abs(vTuft.y-.25));
    diffuseColor.rgb=vec3(.36,.196,.103)*(1.-block*.263)*(.247+.753*light);
  `;
  const pattern =
    name === 'CocoaWeave'
      ? `
    vec2 q=cloth*vec2(25.,49.);
    float fade=1.-smoothstep(.102,.71,length(fwidth(q)));
    float silk=sin(q.y*6.283)+cos(q.x*6.283)*.51+sin(q.y*3.142)*.42;
    diffuseColor.rgb=vec3(.127,.071,.034)*(1.+.293*silk*fade);
    diffuseColor.rgb+=vec3(.027,.011,.006)*cos(q.x*2.0944);
  `
      : `
    vec2 q=cloth*vec2(7.61,8.4);
    float fade=1.-smoothstep(.122,.782,length(fwidth(q)));
    float v=q.y+.727*abs(fract(q.x)-.5);
    vec2 tile=vec2(floor(2.*q.x),floor(2.*v));
    float dye=fract(dot(tile,vec2(.716,.583)));
    vec3 wool=mix(vec3(.044,.091,.192),vec3(.094,.172,.307),dye);
    wool=mix(wool,vec3(.167,.102,.171),smoothstep(.723,.929,dye));
    float silk=1.-smoothstep(.011,.043+fwidth(v),abs(fract(v)-.5));
    diffuseColor.rgb=mix(vec3(.09,.133,.226),wool+vec3(.054,.052,.048)*silk,fade);
  `;
  return `
    vec2 cloth=vec2(vTuft.y,vTuft.z-vTuft.x);
    ${pattern}
    float low=1.-smoothstep(.006,.264,vTuft.z);
    float seam=smoothstep(.173,.242,abs(vTuft.y));
    diffuseColor.rgb*=.938-.4*low*(1.-smoothstep(-.037,.206,vTuft.x))-.166*seam;
  `;
}

function railStarCloth(name) {
  if (name === 'IvoryWeave') return nozomiCloth(name);
  if (name === 'CocoaWeave')
    return `
    vec2 q=vec2(vTuft.x+vTuft.y*.27,vTuft.z-vTuft.y*.64)*vec2(42.,24.);
    float tuft=1.-smoothstep(.194,.815,length(fwidth(q)));
    float curl=sin(6.28*q.x+2.32*cos(q.y*3.142))*cos(6.28*q.y);
    diffuseColor.rgb*=.928+tuft*.087*curl;
    diffuseColor.rgb*=.771+.229*smoothstep(1.491,2.366,vTuft.z);
  `;
  if (name === 'SandWeave')
    return `
    float edge=smoothstep(.313,.72,abs(vTuft.y));
    float fleck=sin(vTuft.y*327.)*(1.-smoothstep(.003,.031,fwidth(vTuft.y)));
    diffuseColor.rgb*=.73-.49*edge+.06*fleck;
  `;
  if (name !== 'IndigoWeave') return '';
  // Slanted streaks of indigo, ochre and violet over a midnight pile.
  return `
    vec2 p=vec2(vTuft.y,vTuft.z-vTuft.x);
    vec2 q=vec2(p.x-.372*p.y,p.y+.496*p.x)*vec2(67.,12.);
    float fade=1.-smoothstep(.1,.89,length(fwidth(q)));
    float feather=clamp(.812-length((fract(q)-.5)*vec2(2.9,1.9)),0.,1.);
    float stitch=fract(dot(floor(q),vec2(.421,.763)));
    vec3 thread=stitch<.42?vec3(.053,.097,.19):stitch<.69?vec3(.112,.073,.094):vec3(.198,.084,.029);
    float shade=1.-.47*(1.-smoothstep(.0,.28,vTuft.z))*(1.-smoothstep(-.05,.217,vTuft.x));
    diffuseColor.rgb=(vec3(.024,.032,.061)+thread*fade*feather*.47)*shade;
  `;
}

function firstNozomi(name) {
  if (name === 'IvoryWeave') return nozomiCloth(name);
  if (name === 'SandWeave')
    return `
    vec2 q=vec2(vTuft.x-vTuft.y,vTuft.x+vTuft.y)*13.;
    float fade=1.-smoothstep(.11,.73,length(fwidth(q)));
    float tile=cos(q.x*6.283)*cos(q.y*6.283);
    float aisle=1.-smoothstep(.15,.54,abs(vTuft.y+.253));
    diffuseColor.rgb=mix(vec3(.176,.122,.079),vec3(.428,.294,.117),aisle)*(1.+.185*tile*fade);
  `;
  if (name !== 'GoldWeave' && name !== 'CocoaWeave') return '';
  return `
    vec2 p=vec2(vTuft.y,vTuft.z-vTuft.x);
    vec2 q=vec2(p.x+abs(fract(p.y*33.)-.5)*.009,p.y)*vec2(76.,33.);
    float fade=1.-smoothstep(.129,.727,length(fwidth(q)));
    float fill=.77*cos(q.x*6.28)+.28*cos(q.y*6.28);
    float sheen=sin(8.3*p.y)*.043+cos(23.*p.y)*.031;
    float shading=1.-.165*smoothstep(.119,.229,abs(p.x))-.293*(1.-smoothstep(.013,.18,vTuft.z))*(1.-smoothstep(-.059,.159,vTuft.x));
    diffuseColor.rgb*=shading*(.93+.19*fill*fade+sheen);
  `;
}

function moquette(name) {
  if (name !== 'IndigoWeave' && name !== 'RiverWeave') return '';
  return `
    vec2 p=vec2(vTuft.y,vTuft.z-vTuft.x);
    vec2 q=p*vec2(27.,58.);
    float fade=1.-smoothstep(.124,.703,length(fwidth(q)));
    float nap=.084*cos(q.x*6.283+sin(.463*q.y))+.052*sin(6.283*q.y);
    float stripe=.058*cos(63.1*p.x)+.023*cos(9.3*p.y);
    diffuseColor.rgb*=vec3(1.1,1.176,1.272)*(.902+stripe+fade*nap);
  `;
}

const patterns = {
  9600: moquette,
  D51: moquette,
  Paleo(name) {
    if (name !== 'PlumWeave') return '';
    return `
      vec3 normalField=abs(cross(dFdx(vTuft),dFdy(vTuft)));
      vec2 p=normalField.z>normalField.x?vTuft.xy:vTuft.yz;
      vec2 q=p*vec2(23.,18.);
      float fade=1.-smoothstep(.093,.547,length(fwidth(q)));
      float ribs=.068*cos(q.x*8.44+sin(1.674*q.y));
      vec2 mark=fract(q)-.5;
      float diamond=1.-smoothstep(.054,.148,abs(abs(mark.x)+abs(mark.y)-.38));
      float fleck=1.-smoothstep(.019,.082,length(mark));
      diffuseColor.rgb*=.939+fade*(ribs+.122*diamond+.294*fleck);
    `;
  },
  '400L'(name) {
    if (!['CharcoalWeave', 'PlumWeave', 'RiverWeave'].includes(name)) return '';
    return `
      vec2 p=vec2(vTuft.y,vTuft.z-vTuft.x);
      vec2 q=p*vec2(62.,21.);
      float fade=1.-smoothstep(.181,.887,length(fwidth(q)));
      float yarn=.107*cos(6.28*q.x)*cos(6.28*q.y);
      float stripe=${name === 'CharcoalWeave' ? '.133*cos(2.33*q.y)+.052*cos(7.01*q.y+.519*sin(q.x))' : '.049*cos(1.96*q.y+1.289*sin(1.11*q.x))'};
      float piping=smoothstep(.193,.23,abs(p.x))*.197;
      diffuseColor.rgb*=(.949+yarn*fade+stripe-piping);
    `;
  },
  200(name) {
    if (name === 'IvoryWeave') return nozomiCloth(name);
    if (name === 'SandWeave') return railStarCloth(name);
    if (name !== 'CocoaWeave' && name !== 'IndigoWeave') return '';
    return `
      vec2 p=vec2(vTuft.y,vTuft.z-vTuft.x);
      vec2 q=p*vec2(48.,14.);
      float fade=1.-smoothstep(.11,.786,length(fwidth(q)));
      float yarn=cos(6.28*q.x+sin(3.14*q.y)*1.876)*cos(12.56*q.y);
      float pile=cos(8.329*q.y+14.94*p.x)*.088;
      ${name === 'CocoaWeave' ? 'diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.241,.377,.174),vSage);' : ''}
      float dip=1.-smoothstep(.063,.172,vTuft.z);
      float seam=1.-smoothstep(.008,.027,abs(abs(p.x)-.144));
      diffuseColor.rgb*=(.948+.133*yarn*fade+pile*fade)*(1.-.163*seam-.37*dip*(1.-smoothstep(-.07,.171,vTuft.x)));
    `;
  },
  E1: (name) => maxCloth(name, false),
  E4: (name) => maxCloth(name, true),
  Max16: (name) => maxCloth(name, true),
  885: (name) => {
    if (!['PlumWeave', 'CocoaWeave', 'CharcoalWeave'].includes(name)) return '';
    return `
      vec2 p=vec2(vTuft.y,vTuft.z+.236*vTuft.x);
      float q=75.*p.x+26.*sin(6.23*p.y+5.37*p.x);
      float seam=sin(q+1.31*cos(59.*p.y))*.49+.38*cos(146.*p.y+q);
      float hide=fract(52.982*fract(dot(floor(p*426.),vec2(.06711,.00584))));
      float closeUp=1.-smoothstep(.12,1.7,length(fwidth(p*105.)));
      diffuseColor.rgb*=1.+(.091*seam+.114*(hide-.5))*closeUp;
    `;
  },
  E353: (name) => {
    if (name === 'SandWeave')
      return `
      vec2 p = vTuft.xy*88.;
      float speck = fract(52.982 * fract(dot(floor(p),vec2(.06711,.00584))));
      diffuseColor.rgb*=1.+(speck-.5)*.71*(1.-smoothstep(.288,1.3,length(fwidth(p))));
    `;
    if (!['IndigoWeave', 'CocoaWeave'].includes(name)) return '';
    return `
      vec2 p=vec2(vTuft.y,vTuft.z+.146*vTuft.x);
      vec2 q=p*vec2(24.,71.);
      float thread=sin(6.283*q.y+1.85*sin(2.86*q.x));
      float yarn=cos(12.566*q.x)*cos(6.283*q.y);
      float turn=1.-smoothstep(.18,.914,length(fwidth(q)));
      float fold = .035*sin(13.69*p.x+.378)+.007*cos(38.*p.x);
      float streak=sin(76.34*(p.y+fold))+.672*sin(341.*p.y-10.71*p.x);
      float dots=smoothstep(.202,.37,length(fract(q*.58)-.5));
      diffuseColor.rgb*=${name === 'CocoaWeave' ? '1.+turn*(.13*yarn+.36*(.67-dots))' : '1.+turn*(.081*thread-.132*yarn)+.098*streak'};
    `;
  },
  300: firstNozomi,
  RailStar: railStarCloth,
  700: nozomiCloth,
  C62: expressCloth,
  Hito: kumaCloth,
  C11: craneCloth,
  OM400: osakaWeave,
  G1000: brickSeats,
  G1140: retroVelvet,
  201: chuoCloth,
  Stars: starCloth,
  87: mizuCloth,
  E001: shikiCloth,
  E261: izuCloth,
  N100: spaciaCloth,
};

export function weave(s, series) {
  const cloth = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    side: T.DoubleSide,
    metalness: s.metal,
    roughness: s.rough,
  });
  const sun = s.name === 'SafflowerWeave';
  const green = s.name === 'RiverWeave';
  const hayabusa = series === 'E5' || series === 'H5';
  const twill = hayabusa && s.name === 'CharcoalWeave';
  const supreme = series === 'N700S';
  const kamome = series === 'Kamome';
  const rapid = series === 'Chuo';
  const lounge = series === 'GSE' && green;
  const airport = series === 'E259';
  const cobalt = series === 'AE' && s.name === 'SandWeave';
  const laview = series === '001';
  if (series === 'Hito' && ['PlumWeave', 'IndigoWeave', 'CocoaWeave'].includes(s.name))
    cloth.roughness = 0.47;
  const pattern = patterns[series];
  const seatCheck = airport && s.name === 'CharcoalWeave';
  const floorCheck = airport && s.name === 'SandWeave';
  const checkedFloor = series === 'K80000' && s.name === 'PlumWeave';
  const ash = series === 'K80000' && s.name === 'SandWeave';
  const checks = series === 'LSE' && s.name === 'IndigoWeave';
  const sunset = (series === 'VSE' || series === 'K50000') && sun;
  const flecks = series === 'Rapit' && ['GoldWeave', 'IvoryWeave', 'SandWeave'].includes(s.name);
  const blue = supreme && s.name === 'IndigoWeave';
  const floor = supreme && s.name === 'SandWeave';
  const diamond = (hayabusa || supreme) && s.name === 'CocoaWeave';
  cloth.customProgramCacheKey = () =>
    (laview ? '001/' + s.name + '/' : '') +
    (pattern ? series + '/' + s.name + '/' : '') +
    (cobalt ? 'AE01/tiles/' : '') +
    (seatCheck ? 'Ne008/seat/' : floorCheck ? 'Ne008/floor/' : '') +
    (checkedFloor
      ? 'HV51/'
      : ash
        ? 'HV51/ash/'
        : checks
          ? '7004/'
          : lounge
            ? '70051/'
            : sunset
              ? '50001/'
              : 'mini/') +
    (supreme
      ? s.name + '/J1/'
      : kamome
        ? s.name + '/Y1/'
        : rapid
          ? s.name + '/T1/'
          : flecks
            ? '/50706/'
            : '') +
    (sun ? 'safflower' : green ? 'river' : twill ? 'twill' : diamond ? 'diamond' : blue ? 'blue' : 'dots');
  if (series === '201') cloth.userData.originalFabric = { value: 0 };
  cloth.onBeforeCompile = (shader) => {
    if (series === '201') {
      shader.uniforms.originalFabric = cloth.userData.originalFabric;
      shader.fragmentShader = 'uniform float originalFabric;\n' + shader.fragmentShader;
    }
    // Local chair coordinates keep the weave fixed as the car travels.
    shader.vertexShader =
      'varying vec3 vTuft;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvTuft=position;');
    if (series === '200' && s.name === 'CocoaWeave') {
      shader.vertexShader =
        'varying float vSage;\n' +
        shader.vertexShader.replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        vSage=0.;
        #ifdef USE_INSTANCING
          float place=instanceMatrix[3].y*sign(instanceMatrix[0].x);
          vSage=(abs(place+.794)<.1 || place>1.19)?1.:0.;
        #endif
      `,
        );
      shader.fragmentShader = 'varying float vSage;\n' + shader.fragmentShader;
    }
    if (lounge) {
      shader.vertexShader =
        'varying float vRepeat;\n' +
        shader.vertexShader.replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        vRepeat=0.;
        #ifdef USE_INSTANCING
          vRepeat=fract(instanceMatrix[3].x*.395+instanceMatrix[3].y*.653);
        #endif
      `,
        );
      shader.fragmentShader = 'varying float vRepeat;\n' + shader.fragmentShader;
    }
    if (series === '885') {
      // Leather gets soft highlights in the folds without the woven dots.
      shader.fragmentShader =
        'varying vec3 vTuft;\n' +
        shader.fragmentShader.replace(
          '#include <color_fragment>',
          '#include <color_fragment>\n{' + pattern(s.name) + '}',
        );
      return;
    }
    const paint = pattern
      ? '{' + pattern(s.name) + '}'
      : laview
        ? s.name === 'CocoaWeave'
          ? `
      vec2 net=(vTuft.yy+vec2(-1.,1.)*vTuft.z*1.27)*22.;
      vec2 d=abs(fract(net)-.5);
      float mesh=min(d.x,d.y);
      float f=1.-smoothstep(.24,.84,length(fwidth(net)));
      diffuseColor.rgb=mix(vec3(.76,.456,.012),vec3(.019,.014,.006),
         mix(.341,1.-smoothstep(.041,.107,mesh),f));
    `
          : `
      float h=smoothstep(-.05,.4,vTuft.z);
      float seam=smoothstep(.123,.286,abs(vTuft.y));
      float shade=smoothstep(-.197,.217,vTuft.x);
      float wave=903.*vTuft.y+sin(101.*vTuft.z)*.49;
      diffuseColor.rgb*=.452+.452*h+.116*seam+.228*shade+
        .057*sin(wave)*(1.-smoothstep(.44,3.14,fwidth(wave)));
    `
        : cobalt
          ? `
      // Blue pixels fade to dark, both along and across the aisle.
      vec2 cell=vTuft.xy*vec2(69.,68.);
      vec2 tile=floor(cell);
      float value=fract(52.982*(fract(dot(tile,vec2(.0671,.00584)))));
      float stripe=.5+.5*cos(tile.x*.094+tile.y*.016);
      float strength=value*.78+stripe*.62;
      float scale=1.-smoothstep(.36,1.16,length(fwidth(cell)));
      diffuseColor.rgb=mix(diffuseColor.rgb,mix(vec3(.006,.011,.046),vec3(.019,.147,.552),
        smoothstep(.49,1.29,strength)),scale);
    `
          : seatCheck || floorCheck
            ? `
      // Broad checks in the aisle, silver threads in the moquette.
      vec2 cell=${floorCheck ? 'vTuft.xy*vec2(7.1,6.1)' : 'vec2(vTuft.y,vTuft.z+vTuft.x*.91)*vec2(21.,24.)'};
      float scale=1.-smoothstep(.21,.96,length(fwidth(cell)));
      vec2 repeatMask=abs(fract(cell)-.5);
      float yarn=smoothstep(.397,.477,max(repeatMask.x,repeatMask.y));
      float shade=mod(dot(floor(cell),vec2(1.)),2.);
      diffuseColor.rgb*=1.+scale*(.195*shade-.125+.154*yarn);
      ${seatCheck ? 'diffuseColor.rgb+=vec3(.032,.034,.039)*yarn*scale;' : ''}
    `
            : checkedFloor
              ? `
      vec2 checks = vTuft.xy * vec2(9.4, 8.);
      vec2 rib = abs(fract(checks)-.5);
      float squareTone=mod(dot(floor(checks),vec2(1.)),2.);
      float edge=1.-smoothstep(.007,.04,min(rib.x,rib.y));
      float visible=1.-smoothstep(.16,.74,length(fwidth(checks)));
      diffuseColor.rgb*=1.+visible*(.22*squareTone-.14-.164*edge);
    `
              : ash
                ? `
      float thread=(vTuft.z+vTuft.x*.15)*528.;
      diffuseColor.rgb*=1.+(.079*sin(thread)+.044*cos(thread*.28))*(1.-smoothstep(2.,6.,fwidth(thread)));
    `
                : checks
                  ? `
      // Paired pale blue and rust dashes between the woven seat ribs.
      vec2 cloth=vec2(vTuft.y,vTuft.z+vTuft.x)*vec2(44.,58.);
      float scale=1.-smoothstep(.28,1.,length(fwidth(cloth)));
      vec2 dash=abs(fract(cloth+vec2(.34*floor(cloth.y),0.))-.5);
      float fill=(1.-smoothstep(.06,.18,dash.x))*(1.-smoothstep(.31,.43,dash.y));
      vec3 yarn=mix(vec3(.094,.157,.213),vec3(.201,.076,.021),mod(floor(cloth.x),2.));
      diffuseColor.rgb+=yarn*fill*scale;
      diffuseColor.rgb*=.96+.116*cos(cloth.x*1.51)*scale;
    `
                  : sunset
                    ? `
      vec2 p=vec2(vTuft.y, vTuft.z-vTuft.x*.19)*vec2(84.,115.);
      float fadeTuft=1.-smoothstep(.24,1.22,length(fwidth(p)));
      float yarn=sin(6.2831*p.x)*cos(6.2831*p.y+sin(p.x));
      diffuseColor.rgb*=.964+.028*cos(p.y*.31)+fadeTuft*(.087*yarn+.055*sin(p.y*3.142));
    `
                    : lounge
                      ? hakone
                      : flecks
                        ? `
      // Two-tone rosettes on the seat inserts and rolled side bolsters.
      vec2 yarn=vec2(vTuft.y+vTuft.x*.34,vTuft.z-vTuft.x)*vec2(51.,64.);
      float speckleFade=1.-smoothstep(.23,1.12,length(fwidth(yarn)));
      float seed=fract(31.4159*fract(dot(floor(yarn),vec2(.06711,.005837))));
      vec2 at=(fract(yarn)-.5)+.16*vec2(cos(seed*12.),sin(seed*6.));
      float dotSize=.178+.15*seed;
      float fleck=1.-smoothstep(dotSize-.065,dotSize+.045,length(at));
      float stitch=1.-smoothstep(.037,.171,length(at+.06));
      diffuseColor.rgb*=1.+speckleFade*(.082-.541*fleck+.366*stitch);
    `
                        : rapid
                          ? s.name === 'PlumWeave'
                            ? `
        vec2 p=vec2(vTuft.y,vTuft.z-vTuft.x)*12.;
        float motifFade=1.-smoothstep(.12,.684,length(fwidth(p)));
        float a=sin((p.y+p.x)*6.2831+sin(6.2831*p.x));
        float b=cos((p.y-.4*p.x)*6.2831);
        diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.081,.008,.077),motifFade*.72*smoothstep(-.6,.61,b-.4*a));
        diffuseColor.rgb+=vec3(.108,.013,.003)*motifFade*smoothstep(.26,.893,a);
        diffuseColor.rgb*=.722+.315*smoothstep(-.09,.247,vTuft.x);
      `
                            : `
        float q=692.*vTuft.y+28.*vTuft.z;
        float rib=sin(q)*(1.-smoothstep(.52,3.14,fwidth(q)));
        diffuseColor.rgb*=.732+.211*smoothstep(.183,.654,vTuft.z)+.085*rib;
      `
                          : kamome
                            ? kamomeCloth(s.name)
                            : sun
                              ? `
        // Red seat pans, orange backs, almost yellow headrests.
        float t=smoothstep(-.064,.78,vTuft.z);
        diffuseColor.rgb=mix(vec3(.482,.006,.008),vec3(1.,.151,.004),smoothstep(.04,.55,t));
        diffuseColor.rgb=mix(diffuseColor.rgb,vec3(1.,.724,.013),smoothstep(.46,1.,t));
        `
                              : green
                                ? `
          float r = vTuft.z-vTuft.x;
          float wave=sin(44.*r+sin(23.*vTuft.y))*sin(109.*r);
          diffuseColor.rgb*=.94+.079*wave+.092*cos(35.*vTuft.y);
          `
                                : blue
                                  ? `
          // Horizontally streaked blue moquette. Suppress the small
          // threads as their spacing falls below a pixel on distant rows.
          vec2 q=vec2(vTuft.y,vTuft.z-vTuft.x)*vec2(11.,152.);
          float loom=1.-smoothstep(.21,1.16,length(fwidth(q)));
          float dye=sin(6.28*q.y+2.1*sin(q.x+.18*q.y))+.41*cos(2.73*q.y+3.*sin(.26*q.x));
          diffuseColor.rgb*=1.+.164*loom*dye;
          `
                                  : twill || diamond
                                    ? `
          vec2 q=vec2(vTuft.y+vTuft.x*.22,vTuft.z-vTuft.x)*${twill ? 'vec2(68.,43.)' : 'vec2(37.,28.)'};
          float loom=1.-smoothstep(.11,.7,length(fwidth(q)));
          float thread=${twill ? 'cos(6.28318*(q.x+abs(fract(q.y)-.5)))' : 'cos(6.28318*q.x)*cos(6.28318*q.y)'};
          diffuseColor.rgb*=1.+${twill ? '.168' : '.108'}*loom*thread;
         `
                                    : '';
    const shade = floor
      ? `
      float dist=abs(vTuft.y-.25);
      float aisle=1.-smoothstep(.16,.71,dist);
      float ripple=cos(vTuft.x*6.1);
      float thread=sin(vTuft.x*752.+vTuft.y*.45)*(1.-smoothstep(.001,.011,fwidth(vTuft.x)));
      diffuseColor.rgb*=(.84+.045*ripple+.075*thread)*(.18+.82*aisle);
      `
      : blue || (supreme && diamond)
        ? `
      float height=vTuft.z;
      float wing=abs(vTuft.y);
      float trim=smoothstep(.17,.259,wing);
      float pillow=1.-smoothstep(.132,.162,wing);
      float under=1.-smoothstep(.015,.26,height);
      float occlusion=under*(1.-smoothstep(.0,.19,vTuft.x));
      float headShade=smoothstep(.512,.589,height)*pillow;
      diffuseColor.rgb*=.868+.169*trim-.426*occlusion-.426*headShade;
      diffuseColor.rgb*=.831+.192*smoothstep(.085,.721,height);
      `
        : '';
    shader.fragmentShader =
      'varying vec3 vTuft;\n' +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
        #include <color_fragment>
        ${paint}
        vec2 uv=vec2(vTuft.y+vTuft.x*.22,vTuft.z-vTuft.x)*vec2(92.,56.);
        float fade=1.-smoothstep(.11,.74,length(fwidth(uv)));
        uv.x+=.5*floor(uv.y);
        vec2 grid=fract(uv)-.5;
        float dotStitch=1.-smoothstep(.053,.221,length(grid));
        diffuseColor.rgb+=vec3(.057,.049,.036)*fade*dotStitch;
        diffuseColor.rgb*=.95+.051*fade*cos(grid.x*6.28318);
        ${shade}
      `,
      );
  };
  return cloth;
}

// At a distance only the top half of each chair is visible through
// the window. Keep the seat's colours, shape and exact transform,
// but draw an entire car's seats as a single instanced mesh.
const maxFabrics = [
  ['RiverWeave', 'Console', 'GoldWeave'],
  ['CharcoalWeave', 'CharcoalWeave', 'IvoryWeave'],
  ['IndigoWeave', 'CabMist', 'IvoryWeave'],
  ['CocoaWeave', 'CabMist', 'IvoryWeave'],
  ['PlumWeave', 'CabMist', 'IvoryWeave'],
];
const fabrics = {
  E1: maxFabrics,
  E4: maxFabrics,
  Max16: maxFabrics,
  AE: [['IndigoWeave', 'Silver', 'RiverWeave']],
  '001': [['GoldWeave', 'GoldWeave', 'GoldWeave']],
  E261: [
    ['CocoaWeave', 'CharcoalWeave', 'CharcoalWeave'],
    ['IvoryWeave', 'IvoryWeave', 'SandWeave'],
  ],
  N100: [
    ['GoldWeave', 'Body', 'CocoaWeave'],
    ['CharcoalWeave', 'CherryWood', 'CocoaWeave'],
  ],
  885: [
    ['PlumWeave', 'CharcoalWeave', 'PlumWeave'],
    ['CocoaWeave', 'CharcoalWeave', 'CocoaWeave'],
  ],
  E353: [
    ['CocoaWeave', 'CabSlate', 'PlumWeave'],
    ['IndigoWeave', 'CharcoalWeave', 'IvoryWeave'],
  ],
  E259: [
    ['CocoaWeave', 'Console', 'PlumWeave'],
    ['CharcoalWeave', 'Console', 'PlumWeave'],
  ],
  K80000: [
    ['IvoryWeave', 'CocoaWeave', 'IvoryWeave'],
    ['SandWeave', 'CharcoalWeave', 'CharcoalWeave'],
  ],
  K50000: [['IvoryWeave', 'GoldWeave', 'Linen']],
  LSE: [['IndigoWeave', 'IndigoWeave', 'Linen']],
  VSE: [['SafflowerWeave', 'CharcoalWeave', 'SafflowerWeave']],
  GSE: [['RiverWeave', 'CharcoalWeave', 'SandWeave']],
  Rapit: [
    ['SandWeave', 'IvoryWeave', 'Linen'],
    ['IvoryWeave', 'GoldWeave', 'CocoaWeave'],
  ],
  500: [
    ['LilacWeave', 'Console', 'Porcelain'],
    ['IndigoWeave', 'Plaster', 'Porcelain'],
    ['IvoryWeave', 'Iron', 'Porcelain'],
    ['SandWeave', 'CherryWood', 'Porcelain'],
  ],
  // Upholstery, seat shell and head cloth, using the model palette.
  800: [
    ['MossFabric', 'CherryWood', 'Plaster'],
    ['VioletFabric', 'PersimmonWood', 'Plaster'],
    ['RedFabric', 'CamphorWood', 'Plaster'],
  ],
  '400L': [
    ['CharcoalWeave', 'Console', 'Tactile'],
    ['PlumWeave', 'CabMist', 'Plaster'],
    ['RiverWeave', 'CabMist', 'Plaster'],
  ],
  E3: [
    ['CharcoalWeave', 'Console', 'Tactile'],
    ['PlumWeave', 'Iron', 'Plaster'],
  ],
  E5: [
    ['CocoaWeave', 'Plaster', 'Linen'],
    ['CharcoalWeave', 'Plaster', 'Linen'],
  ],
  RailStar: [
    ['IndigoWeave', 'Plaster', 'IvoryWeave'],
    ['IndigoWeave', 'Console', 'IvoryWeave'],
  ],
  200: [
    ['IndigoWeave', 'CabMist', 'IvoryWeave'],
    ['CocoaWeave', 'Console', 'IvoryWeave'],
  ],
  300: [
    ['GoldWeave', 'Timber', 'IvoryWeave'],
    ['CocoaWeave', 'Plaster', 'IvoryWeave'],
  ],
  700: [
    ['CocoaWeave', 'Console', 'IvoryWeave'],
    ['IndigoWeave', 'Console', 'IvoryWeave'],
  ],
  N700S: [
    ['CocoaWeave', 'Plaster', 'Linen'],
    ['IndigoWeave', 'Plaster', 'Linen'],
  ],
  Chuo: [['PlumWeave', 'Shell', 'Linen']],
  Kamome: [
    ['CharcoalWeave', 'Oak', 'Timber'],
    ['RiverWeave', 'Oak', 'Timber'],
    ['IvoryWeave', 'Oak', 'Timber'],
    ['GoldWeave', 'Plaster', 'GoldWeave'],
  ],
  E6: [
    ['CocoaWeave', 'Console', 'CabMist'],
    ['GoldWeave', 'Linen', 'Plaster'],
  ],
  E8: [
    ['RiverWeave', 'Console', 'Linen'],
    ['SafflowerWeave', 'CabSlate', 'SafflowerWeave'],
  ],
};

function distantChair(series, variant, finishes) {
  if (series === 'H5') series = 'E5';
  const s = new Sculpt();
  const tsubame = series === '800',
    old = series === 'E3';
  const green =
    series === 'Rapit'
      ? variant === 1
      : variant === 0 &&
        !tsubame &&
        !['500', '500W', 'Kamome', 'Chuo', 'GSE', 'VSE', 'LSE', '001', 'N100', 'E261'].includes(series);
  const safflower = series === 'E8' && !green;
  const [cloth, shell, linen] = fabrics[series === '500W' ? '500' : series][variant].map(
    (name) => finishes[name],
  );
  const base = old
    ? finishes.CharcoalWeave
    : safflower
      ? 0xbb1419
      : series === '001'
        ? finishes.SandWeave
        : cloth;
  const head =
    series === 'Chuo'
      ? finishes.IvoryWeave
      : green &&
          series !== 'E8' &&
          series !== 'E5' &&
          series !== 'N700S' &&
          series !== '200' &&
          series !== '300' &&
          series !== '700' &&
          series !== 'RailStar'
        ? finishes.CharcoalWeave
        : safflower
          ? 0xffdb25
          : cloth;
  const cover = safflower ? head : linen;
  s.box([0.054, 0, -0.062], [0.435, 0.478, 0.135], base);
  s.box([-0.202, 0, 0.296], [0.045, 0.481, 0.875], shell, 0, -0.13);
  s.box([-0.131, 0, 0.219], [0.142, 0.473, 0.692], series === 'Chuo' ? head : cloth, 0, -0.13);
  s.box([-0.171, 0, 0.69], [0.161, 0.483, 0.26], head, 0, -0.13);
  for (const k of [-1, 1]) {
    s.box(
      [0.021, k * 0.254, 0.17],
      [0.392, 0.047, 0.061],
      series === 'E5' ? finishes.Console : green && !old ? finishes.Oak : shell,
    );
    if (!tsubame) s.box([-0.108, k * 0.24, 0.652], [0.145, 0.066, 0.275], head, 0, -0.13);
  }
  s.box(
    [old || tsubame ? -0.091 : -0.045, 0, 0.662],
    [old || tsubame ? 0.051 : 0.134, 0.293, 0.218],
    cover,
    0,
    -0.13,
  );
  if (green) s.box([0.246, 0, -0.28], [0.104, 0.463, 0.29], base);
  const geometry = s.finish();
  if (series === 'E1' || series === 'E4' || series === 'Max16')
    geometry.scale(1, variant === 1 ? 0.756 : green ? 1 : 0.842, 0.872);
  return geometry;
}

// On the VSE the first four rows can face the aisle in pairs. The
// fixed pivot beneath each pair lines up with its counterpart in VseInterior.
function observationSeats({ seats, width }, meshes) {
  const pose = new T.Matrix4(),
    size = new T.Vector3(1, width, 1);
  const master = meshes[0];
  master.name = 'Observation pairs';
  return (fraction) => {
    const turn = (T.MathUtils.smootherstep(fraction, 0, 1) * Math.PI) / 2;
    for (let i = 0; i < 64; i += 8) {
      const x = seats[i],
        y = 0.5 * (seats[i + 1] + seats[i + 5]);
      const angle = turn * Math.sign(Math.cos(seats[i + 3]) * -y);
      for (let j = i; j < i + 8; j += 4) {
        const d = seats[j + 1] - y;
        pose.makeRotationZ(seats[j + 3] + angle);
        pose.scale(size);
        pose.setPosition(x - d * Math.sin(angle), y + d * Math.cos(angle), seats[j + 2]);
        master.setMatrixAt(j / 4, pose);
      }
    }
    master.instanceMatrix.needsUpdate = true;
    for (const mesh of meshes) mesh.boundingSphere = null;
  };
}
function placeRows(car, master, turn = 0) {
  const matrix = new T.Matrix4(),
    scale = new T.Vector3(1, car.width, 1);
  const { seats } = car;
  for (let i = 0; i < seats.length; i += 4) {
    matrix.makeRotationZ(seats[i + 3] + turn);
    matrix.scale(scale);
    matrix.setPosition(seats[i], seats[i + 1], seats[i + 2]);
    master.setMatrixAt(i / 4, matrix);
  }
}

// Shared by the tour and ride. Swivels, doors and the passing service
// use the same body transform in both levels of detail.
export function chairRows(series, surfaces, build, dispose, light) {
  const templates = new Map(),
    silhouettes = new Map(),
    targets = [];
  let mat, finishes;
  const location = new T.Vector3(),
    heading = new T.Vector3();
  // All materials on a moving part share one instance transform.
  // The stationary base and distant silhouette share a second one.
  function seats(parts, count, near) {
    if (!templates.has(parts)) templates.set(parts, build(parts));
    const group = templates.get(parts).children.map(({ geometry, material, castShadow }) => {
      const mesh = new T.InstancedMesh(geometry, material, count);
      mesh.castShadow = castShadow;
      mesh.receiveShadow = true;
      near.add(mesh);
      dispose(mesh);
      return mesh;
    });
    for (const m of group) m.instanceMatrix = group[0].instanceMatrix;
    return group;
  }
  return {
    fit(car, body, index) {
      if (car.maxFloors || car.seatGroups) {
        for (const floor of car.maxFloors ?? car.seatGroups) {
          const { start, count } = floor;
          const anchors = car.seats.subarray(start * 4, (start + count) * 4);
          this.fit({ ...floor, seats: anchors, width: car.width }, body, index);
        }
        return;
      }
      const parts = car.chair ?? car.swivel;
      if (!parts) return;
      if (!mat) {
        mat = new T.MeshStandardMaterial({
          name: 'Distant seats',
          vertexColors: true,
          roughness: 0.76,
          side: T.DoubleSide,
        });
        light?.(mat);
        dispose(mat);
        finishes = Object.fromEntries(surfaces.map(({ name, rgb }) => [name, rgb]));
      }
      // The fixed benches in private rooms were built into the body.
      // Their real seats remain in the simulation for boarding.
      if (car.fixedPlaces) car = { ...car, seats: car.seats.slice(4 * car.fixedPlaces) };
      const count = car.seats.length / 4;
      const near = new T.Group();
      const meshes = seats(parts, count, near);
      const variant = car.style ?? (car.swivel ? [0, 1, 2, 0, 2, 1][index] : Math.min(1, index));
      if (!silhouettes.has(variant)) silhouettes.set(variant, distantChair(series, variant, finishes));
      const far = new T.InstancedMesh(silhouettes.get(variant), mat, count);
      far.receiveShadow = true;
      far.castShadow = true;
      body.add(near, far);
      meshes.push(far);
      far.instanceMatrix = meshes[0].instanceMatrix;
      dispose(far);
      const first = car.seats[0],
        last = car.seats[car.seats.length - 4];
      targets.push({ body, near, far, index, mid: (first + last) / 2, half: Math.abs(first - last) / 2 });
      if (car.swivel) return swivels(car, meshes);
      placeRows(car, meshes[0]);
      if (car.ocean) {
        meshes[0].name = 'Saphir premium seats';
        return (fraction) => {
          placeRows(car, meshes[0], (T.MathUtils.smootherstep(fraction, 0, 1) * Math.PI) / 6);
          meshes[0].instanceMatrix.needsUpdate = true;
          for (const mesh of meshes) mesh.boundingSphere = null;
        };
      }
      if (car.gallery && series === 'VSE') return observationSeats(car, meshes);
      if (car.comfort) {
        const links = car.comfort.map((part) => seats(part, count, near));
        const matrix = new T.Matrix4(),
          pose = new T.Matrix4();
        return (frames) => {
          for (const [index, group] of links.entries()) {
            pose.fromArray(frames, 16 * (links.length * car.style + index));
            for (let i = 0; i < count; i++) {
              meshes[0].getMatrixAt(i, matrix);
              group[0].setMatrixAt(i, matrix.multiply(pose));
            }
            group[0].instanceMatrix.needsUpdate = true;
            for (const mesh of group) mesh.boundingSphere = null;
          }
        };
      }
    },
    pick(camera, pointer) {
      // Only the premium rows on the E261 opt into this interaction.
      // A tap on the actual curved shell works in the space between buttons.
      const row = targets.find((t) => !t.index && t.near.visible);
      if (!row) return;
      const ray = new T.Raycaster();
      ray.setFromCamera(pointer, camera);
      ray.far = 4.85;
      return ray.intersectObjects(row.near.children, false)[0]?.instanceId;
    },
    update(eye, compact, interior = -1) {
      let changed = false;
      for (const { body, near, far, index, mid, half } of targets) {
        // Measure from the closest row, even as this car rotates
        // independently on a bend. Hysteresis avoids flicker at the seam.
        location.set(mid, 0, 2.17).applyMatrix4(body.matrix);
        heading.setFromMatrixColumn(body.matrix, 0);
        location.addScaledVector(
          heading,
          T.MathUtils.clamp(heading.dot(eye) - heading.dot(location), -half, half),
        );
        const distance = location.distanceTo(eye);
        const high = interior === index || distance < (compact ? 12 : 19) + (near.visible ? 2 : 0);
        const low = !high && distance < 190;
        changed ||= near.visible !== high || far.visible !== low;
        near.visible = high;
        far.visible = low;
      }
      return changed;
    },
  };
}

// Use the same six-point motif on the woven runner and translucent
// rollers. Input is one repeat, independent of the camera or world.
const snowflake = `
  float crystal(vec2 p){
    vec2 a=abs(p);
    if(a.y>1.73205*a.x)a=abs(vec2(.5*a.x+.866025*a.y,.866025*a.x-.5*a.y));
    if(a.y>.57735*a.x)a=abs(vec2(.5*a.x+.866025*a.y,.866025*a.x-.5*a.y));
    float spike=max(a.y-.021,a.x-.414);
    float twig=max(abs((a.x-.196)-a.y*.812)-.025,a.y-.124);
    float center=abs(a.x-.103)-.019;
    return 1.-smoothstep(-.006,.016,min(center,min(spike,twig)));
  }
`;

export function hokkaidoCarpet(s) {
  const kind = ['SnowflakeCarpet', 'DriftIceCarpet', 'StraitCarpet'].indexOf(s.name);
  const m = new T.MeshStandardMaterial({
    name: s.name,
    color: s.rgb,
    roughness: s.rough,
    side: T.DoubleSide,
  });
  m.customProgramCacheKey = () => 'H5/carpet';
  m.onBeforeCompile = (shader) => {
    shader.uniforms.uCabin = { value: kind };
    shader.vertexShader =
      'varying vec2 vRunner;\n' +
      shader.vertexShader.replace('#include <begin_vertex>', '#include <begin_vertex>\nvRunner=position.xy;');
    shader.fragmentShader =
      'varying vec2 vRunner;uniform float uCabin;\n' +
      snowflake +
      `
      float floe(vec2 p){
        vec3 q=fract(p.xyx*vec3(.1099,.1275,.1784));
        q+=dot(q,q.yzx+19.87);
        return fract((q.x+q.y)*q.z);
      }
    ` +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      float detail=length(fwidth(vRunner));
      float fade=1.-smoothstep(.008,.038,detail);
      vec2 thread=vRunner*282.;
      float yarn=(floe(floor(thread))-.5)*(1.-smoothstep(.0007,.004,detail));
      if(uCabin<.5){
        vec2 q=vec2(vRunner.x,vRunner.y-.25)*vec2(7.45,8.93);
        q.x+=.5*mod(floor(q.y),2.);
        float tint=floe(floor(q));
        float flake=crystal(fract(q)-.5)*fade;
        float sheen=exp(-9.*pow(abs(vRunner.y-.25),2.));
        diffuseColor.rgb*=.776+.63*sheen+.49*yarn;
        diffuseColor.rgb+=flake*mix(vec3(.137,.086,.039),vec3(.155,.151,.139),tint);
      }else{
        // Short fractured triangles in Green, longer glints in GranClass.
        vec2 q=vRunner*(uCabin>1.5?vec2(4.43,3.58):vec2(6.21,5.38));
        q.x+=.27*sin(q.y*2.3);
        vec2 cell=floor(q);
        vec2 uv=fract(q);
        if(floe(cell)<.5)uv.x=1.-uv.x;
        float face=floe(cell+vec2(8.1,33.6)*step(uv.x,uv.y));
        diffuseColor.rgb*=.998+fade*(face-.5)*1.32+.428*yarn;
        diffuseColor.rgb+=vec3(.068,.060,.125)*fade*face*face;
      }
    `,
      );
  };
  return m;
}

// Two blinds per window row. The spring roller is fixed in the roof.
// Scale about its lower lip as the blind winds down. A single transform
// per car keeps the bottom rails level even during an interrupted move.
export function windowBlinds(cars, coaches, body, code, trash) {
  const north = code === 'H5';
  const express =
    north ||
    code === 'E5' ||
    code === 'N700S' ||
    code === '200' ||
    code === '300' ||
    code === '700' ||
    code === 'RailStar' ||
    code === 'Kamome';
  const drop = express ? 0.561 : 0.75;
  const cloth = new T.MeshStandardMaterial({ color: 0xdfd7c6, roughness: 0.83 });
  cloth.name = 'Sun blind';
  cloth.customProgramCacheKey = () => 'roller/' + (north ? 'snow' : express ? 'plain' : 'mini');
  cloth.onBeforeCompile = (shader) => {
    shader.vertexShader =
      'varying vec2 vScreen;\n' +
      shader.vertexShader.replace(
        '#include <uv_vertex>',
        `#include <uv_vertex>\nvScreen=vec2(uv.x,1.+position.z/${drop});`,
      );
    shader.fragmentShader =
      'varying vec2 vScreen;\n' +
      (north ? snowflake : '') +
      shader.fragmentShader.replace(
        '#include <color_fragment>',
        `
      #include <color_fragment>
      float mesh=1.-smoothstep(.21,.67,fwidth(vScreen.x)*116.);
      diffuseColor.rgb*=.98+mesh*.05*cos(vScreen.x*719.);
      ${
        north
          ? `
        vec2 q=vScreen*vec2(8.,7.);
        q.x+=.5*mod(floor(q.y),2.);
        float silk=1.-smoothstep(.044,.246,length(fwidth(q)));
        diffuseColor.rgb*=1.-.287*silk*crystal((fract(q)-.5)*1.46);
      `
          : ''
      }
      float edge=smoothstep(.021,.03,vScreen.y);
      diffuseColor.rgb*=mix(vec3(.315,.291,.222),vec3(1.),edge);
      if(vScreen.y<.063 && abs(vScreen.x-.5)<.112)diffuseColor.rgb*=.54;
    `,
      );
  };
  const old = code === 'E3' || code === '400L';
  const panel = new T.BoxGeometry(
    code === '700' || code === 'RailStar'
      ? 0.912
      : code === '200' || code === '300'
        ? 0.838
        : code === 'N700S'
          ? 0.73
          : code === 'Kamome'
            ? 0.596
            : express
              ? 0.653
              : old
                ? 0.757
                : 0.711,
    0.009,
    drop,
  );
  panel.translate(0, 0, -drop * 0.5);
  trash.add(panel);
  trash.add(cloth);
  const shades = cars.map((car, i) => {
    const mesh = new T.InstancedMesh(panel, cloth, 2 * car.rows);
    const frame = new T.Matrix4();
    mesh.position.z = express ? 2.935 : 3.01;
    mesh.receiveShadow = true;
    mesh.castShadow = true;
    for (let j = 0; j < car.rows; j++) {
      const d = car.start + (j + 0.5) * car.pitch;
      const x = i === cars.length - 1 ? d - (car.span ?? body) : -d;
      for (let side = 0; side < 2; side++)
        mesh.setMatrixAt(
          2 * j + side,
          frame.makeTranslation(x, (side ? 1 : -1) * (express ? 1.61 : 1.577) * car.width, 0),
        );
    }
    coaches[i].body.add(mesh);
    trash.add(mesh);
    return mesh;
  });
  return (fraction) => {
    const t = fraction * fraction * (3 - 2 * fraction);
    for (const shade of shades) {
      shade.visible = t > 0.001;
      shade.scale.z = Math.max(t, 0.001);
    }
  };
}
