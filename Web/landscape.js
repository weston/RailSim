import { mirror } from './reflect.js';
import { raining } from './weather.js';

// All positions use metres. Reintroduce the rail chunk origin only for
// low-frequency variation so the high-frequency UVs stay precise on long runs.
const noise = `
float fieldHash(vec2 p){
  vec3 p3=fract(vec3(p.xyx)*vec3(.1231,.1337,.1099));
  p3+=dot(p3,p3.yzx+19.17);
  return fract((p3.x+p3.y)*p3.z);
}
float earthNoise(vec2 p){
  vec2 i=floor(p),f=fract(p);
  f=f*f*(3.-2.*f);
  return mix(mix(fieldHash(i),fieldHash(i+vec2(1,0)),f.x),
    mix(fieldHash(i+vec2(0,1)),fieldHash(i+1.),f.x),f.y);
}
`;
const surfaces = {
  Snow: `
    vec2 ground=vTerrain.xz;
    float drift=earthNoise(ground*vec2(.137,.047))*.44+earthNoise(ground*.036)*.56;
    float grain=earthNoise(ground*vec2(3.9,1.3));
    vec3 crust=texture2D(map,ground*.049).rgb;
    vec3 air=mix(vec3(.84,.965,1.09),vec3(1.11,.99,.95),drift);
    diffuseColor.rgb=mix(diffuseColor.rgb,crust,.32)*air*(.89+.17*drift+.097*grain);
    float wash=1.-smoothstep(-2.16,-1.52,vTerrain.y);
    diffuseColor.rgb*=1.-.29*wash;
  `,
  Girder: `
    vec2 mat=vec2(vTerrain.x+vTerrain.z,vTerrain.y);
    float scale=earthNoise(mat*vec2(5.3,.32));
    float flakes=smoothstep(.52,.85,scale*.68+.32*earthNoise(mat*22.));
    diffuseColor.rgb=mix(diffuseColor.rgb*(.56+.71*scale),vec3(.128,.068,.031),flakes);
  `,
  Ice: `
    vec2 p=vTerrain.xz;
    float speckles=earthNoise(p*23.);
    float cold=earthNoise(p*.59);
    float shell=smoothstep(.39,.64,.5*cold+.26*speckles+.24*earthNoise(p*2.34));
    diffuseColor.rgb=mix(vec3(.121,.194,.241),vec3(.6,.72,.84),shell);
  `,
  River: `
    vec2 p=vTerrain.xz;
    float flow=earthNoise(p*vec2(.55,.12)+uGameTime*.048);
    float scale=earthNoise(p*vec2(4.6,1.83)+uGameTime*.317);
    diffuseColor.rgb=mix(vec3(.009,.024,.029),vec3(.033,.075,.116),flow*.76+.24*scale);
  `,
  Pier: `
    vec2 p=vec2(vTerrain.x+vTerrain.z,vTerrain.y);
    float drip=earthNoise(p*vec2(4.57,.074));
    float wash=earthNoise(p*vec2(.16,.087));
    vec2 joints=abs(fract(p/vec2(4.4,2.06))-.5)*vec2(4.4,2.06);
    float joint=1.-smoothstep(.009,.045+min(.08,.1*fwidth(p.y)),min(joints.x,joints.y));
    vec3 shell=texture2D(map,p*.14).rgb;
    vec3 tint=mix(vec3(.136,.128,.11),vec3(.303,.289,.247),wash*.72+drip*.28);
    diffuseColor.rgb=(tint+shell*.31)*(.65+.26*drip+.17*wash)*(1.-.26*joint);
  `,
  Enamel: `
    vec2 p=vec2(vTerrain.x+vTerrain.z,vTerrain.y);
    float chalk=earthNoise(p*vec2(.19,.065));
    float dirt=earthNoise(p*vec2(6.82,.31));
    vec2 web=abs(fract(p*vec2(.69,.5))-.5);
    float seam=1.-smoothstep(.002,.017,min(web.x,web.y));
    float rivet=length(abs(web)-vec2(.046,.039));
    float fine=1.-smoothstep(.017,.062,fwidth(p.x));
    vec3 paint=mix(vec3(.55,.62,.68),vec3(.862,.884,.849),chalk);
    diffuseColor.rgb=paint*(.77+.27*dirt)*(.95-.31*seam*fine)*
      (1.-.48*(1.-smoothstep(.009,.023,rivet))*fine);
    float uplight=clamp(abs(vTerrain.y)*.012,.12,.8);
    totalEmissiveRadiance+=mix(vec3(.11,.125,.15),vec3(.19,.253,.31),uplight)*
      (uNight+.05)*(.58+.58*chalk);
  `,
  Cable: `
    float wear=earthNoise(vec2(vTerrain.x*.912,vTerrain.y*.677));
    diffuseColor.rgb*=.86+wear*.24;
    totalEmissiveRadiance+=vec3(.54,.41,.273)*uNight*(.58+.71*wear);
  `,
  BeamShadow: `
    float strip=abs(fract(vTerrain.x/3.2)-.5);
    float web=abs(fract(vTerrain.z/1.53)-.5);
    float edge=1.-smoothstep(.006,.026,min(strip,web));
    float wear=earthNoise(vTerrain.xz*.65);
    float dapple=earthNoise(vTerrain.xz*6.);
    vec3 base=mix(vec3(.113,.107,.088),vec3(.17,.184,.187),wear);
    diffuseColor.rgb=base*(.58+.41*wear+.19*dapple)*(1.-.47*edge);
    totalEmissiveRadiance+=vec3(.125,.097,.06)*uNight*(.37+.63*wear);
  `,
  Catwalk: `
    vec2 p=vTerrain.xz+vec2(-.039,.183)*vTerrain.y;
    float gap=abs(fract(p.x*5.)-.5);
    float slats=smoothstep(.03,.14,gap)*(1.-smoothstep(.049,.11,fwidth(p.x)));
    diffuseColor.rgb*=.53+.56*slats;
  `,
  Highway: `
    vec2 p=vTerrain.xz;
    vec3 grain=texture2D(map,p*.109).rgb;
    float tar=earthNoise(p*vec2(.076,.96));
    diffuseColor.rgb=vec3(.022,.024,.027)+grain*(.38+.38*tar);
    float halo=1.-smoothstep(0.,22.,abs(fract(p.x/64.+.5)-.5)*64.);
    totalEmissiveRadiance+=vec3(.121,.087,.042)*uNight*(.18+.82*halo);
  `,
  Hoist: `
    vec2 p=vec2(vTerrain.x+vTerrain.z,vTerrain.y);
    float grime=earthNoise(p*vec2(2.91,.76));
    float fleck=earthNoise(p*16.);
    float chips=smoothstep(.67,.86,grime*.63+fleck*.37);
    vec3 primer=vec3(.078,.048,.027);
    diffuseColor.rgb=mix(diffuseColor.rgb*(.61+.36*grime+.29*fleck),primer,chips);
  `,
  HotSteel: `
    vec2 p=vTerrain.xz;
    float edge=earthNoise(p*vec2(1.57,.62));
    float scale=earthNoise(p*vec2(12.,7.));
    float spots=smoothstep(.55,.81,scale*.68+edge*.32);
    totalEmissiveRadiance*=vec3(1.45,.47,.098)*(.64+.42*edge+.21*scale)*(1.-spots*.93);
    diffuseColor.rgb*=.73-.63*spots;
  `,
  Siding: `
    vec2 p=vec2(vTerrain.x+vTerrain.z,vTerrain.y);
    float rust=earthNoise(p*vec2(1.93,.146));
    float zinc=earthNoise(p*.392);
    float relief=cos((p.x+vTerrain.y*.036)*27.);
    float ripple=relief*(1.-smoothstep(.04,.29,fwidth(p.x)));
    float stripe=abs(fract(p.x*.37)-.5);
    float seam=1.-smoothstep(.001,.019,stripe);
    vec3 tone=mix(vec3(.95,.96,1.),vec3(.533,.322,.228),smoothstep(.45,.9,rust*.81+.19*zinc));
    diffuseColor.rgb*=tone*(.93+.21*ripple-.31*seam)*(.75+.44*zinc);
  `,
  MillGlass: `
    vec2 p=vec2(vTerrain.x+vTerrain.z,vTerrain.y)*vec2(.825,1.52);
    vec2 pane=abs(fract(p)-.5);
    vec2 rib=smoothstep(vec2(.402,.37),vec2(.48),pane);
    float frame=max(rib.x,rib.y);
    float lit=fieldHash(floor(p*vec2(.25,.5)));
    vec3 tint=mix(vec3(.15,.26,.31),vec3(.031,.04,.055),frame);
    diffuseColor.rgb=tint*(.58+.42*lit);
    totalEmissiveRadiance+=(.21+uNight)*(.2+lit)*vec3(.92,.56,.26)*(1.-frame);
  `,
  Brick: `
    vec2 p=vec2(vTerrain.x+vTerrain.z,vTerrain.y);
    float soot=earthNoise(p*vec2(1.7,.25));
    float dye=earthNoise(p*3.1);
    diffuseColor.rgb*=vec3(1.13,.91,.882)*(.48+soot*.68+dye*.235);
  `,
  Lining: `
    vec2 p=vMapUv;
    float streak=earthNoise(p*vec2(3.7,.16));
    float stain=earthNoise(p*vec2(.46,.29));
    vec3 chalk=texture2D(map,p*.34).rgb;
    float width=.013+min(.085,fwidth(p.x)*.36);
    float ring=abs(fract(p.x*.125+.5)-.5)*8.;
    float form=abs(fract((p.y-.38)*.752+.5)-.5)*1.33;
    float joint=1.-smoothstep(.011,width+.019,ring);
    float tie=length((fract(p*vec2(.71,.75))-.5)*1.36);
    float fastener=(1.-smoothstep(.017,.034+width,tie))*(1.-smoothstep(.02,.12,width));
    float pour=1.-smoothstep(.007,.026,form);
    float wet=smoothstep(.41,.71,stain*.64+streak*.36);
    float grub=smoothstep(2.,5.5,p.y)*(1.-smoothstep(6.,9.8,p.y));
    vec3 base=mix(vec3(.32,.287,.238),vec3(.126,.147,.171),wet*.76);
    diffuseColor.rgb=(base*.87+chalk*.11)*(.75+.32*streak)*
      (.73+.28*grub)*(1.-.68*joint)*(1.-.27*pour)*(1.-.48*fastener);
  `,
  Headwall: `
    vec2 p=vec2(vTerrain.x*.84+vTerrain.z,vTerrain.y);
    float pour=earthNoise(p*.43);
    float run=earthNoise(p*vec2(7.,.14));
    float dark=smoothstep(.38,.73,pour*.51+run*.49);
    vec3 chalk=texture2D(map,p*.27).rgb;
    float seam=(1.-smoothstep(.004,.021,abs(fract(p.y*.58)-.5)))*
      (1.-smoothstep(.032,.21,fwidth(p.y)));
    diffuseColor.rgb=mix(vec3(.414,.383,.328),vec3(.124,.117,.102),dark*.52)*
      (.65+.23*run+.38*chalk)*(1.-.39*seam);
  `,
  Bank: `
    vec2 p=vTerrain.xz+vTerrain.y*vec2(.33,.71);
    float weather=earthNoise(p*.26);
    float canopy=earthNoise(p*.054);
    vec3 turf=texture2D(map,p*.23+weather*.17).rgb;
    vec3 tone=mix(vec3(.041,.069,.028),vec3(.171,.197,.103),canopy*.64+weather*.36);
    diffuseColor.rgb=tone*(.4+.38*weather+turf*1.6);
  `,
  Tea: `
    vec2 p=vTerrain.xz+vTerrain.y*vec2(.65,.68);
    float season=earthNoise(p*.076);
    float harvest=earthNoise(p*vec2(1.4,.49));
    float tips=earthNoise(p*vec2(4.9,3.1));
    vec3 leaf=texture2D(map,p*.81+vec2(tips,harvest)*.027,-.53).rgb;
    float sheen=clamp(vCanopy,0.,1.);
    vec3 tint=mix(vec3(.31,.50,.34),vec3(.95,1.26,.31),season*.54+harvest*.32+tips*.14);
    diffuseColor.rgb=leaf*tint*vec3(.91,1.,1.)*(.40+.73*sheen)*(.61+tips*.71);
  `,
  Furrow: `
    vec2 p=vTerrain.xz;
    float moss=earthNoise(p*vec2(2.6,.61));
    float soil=earthNoise(p*3.5);
    float grit=earthNoise(p*24.);
    diffuseColor.rgb=mix(vec3(.069,.043,.026),vec3(.098,.126,.022),smoothstep(.49,.79,moss+.11*soil))*
      (.19+.47*soil+.52*grit);
  `,
  Grass: `
    vec2 p=vTerrain.xz;
    float bank=earthNoise(p*.24);
    float turf=earthNoise(p*.048);
    vec2 wind=vec2(.19,.32)*bank;
    vec3 a=texture2D(map,p*.422+wind).rgb;
    vec3 b=texture2D(map,mat2(.085,.163,-.163,.085)*p+vec2(.9,.1)).rgb;
    vec3 hatch=mix(a,b,.7*bank+.17);
    diffuseColor.rgb=hatch*mix(vec3(.27,.44,.18),vec3(.88,1.05,.49),turf)*
      (.79+.52*bank);
  `,
  Cedar: `
    vec2 p=vTerrain.xz+vTerrain.y*vec2(.24,.52);
    float fold=earthNoise(p*.017);
    float shrub=earthNoise(p*.107);
    float detail=earthNoise(p*.56);
    vec3 albedo=mix(vec3(.034,.069,.042),vec3(.154,.228,.079),fold*.6+shrub*.4);
    diffuseColor.rgb=albedo*(.39+.61*detail+.37*shrub);
  `,
  Slope: `
    vec2 p=vTerrain.xz+vTerrain.y*vec2(.21,.25);
    float fold=earthNoise(p*.015);
    float shrub=earthNoise(p*.165);
    float detail=earthNoise(p*.786);
    diffuseColor.rgb=mix(vec3(.05,.106,.109),vec3(.19,.249,.105),fold)*(.57+.28*detail+.42*shrub);
  `,
  Rice: `
    float harvest=earthNoise(vTerrain.xz*.041);
    float blades=earthNoise(vTerrain.xz*2.17);
    diffuseColor.rgb=mix(vec3(.113,.23,.041),vec3(.48,.47,.111),harvest)*(.65+.45*blades);
  `,
  LeafTip: `
    diffuseColor.rgb*=.66+earthNoise(vTerrain.xz*.37)*.63;
  `,
  Ballast: `
    vec2 p=vTerrain.xz;
    float wear=earthNoise(p*.22);
    vec3 stones=texture2D(map,p*.32).rgb;
    float bed=earthNoise(p*1.72);
    diffuseColor.rgb=mix(diffuseColor.rgb,stones*.31,.52)*mix(vec3(.94,.9,.83),vec3(.55,.513,.481),wear)*(.72+bed*.56);
  `,
  RailCrown: `
    float shine=earthNoise(vTerrain.xz*1.85);
    diffuseColor.rgb*=.53+shine*.25;
  `,
  RailWeb: `
    float patina=earthNoise(vTerrain.xz*vec2(1.9,2.)+vTerrain.y*6.);
    float pits=earthNoise(vTerrain.xz*18.+vTerrain.y*56.);
    diffuseColor.rgb=mix(vec3(.067,.049,.042),vec3(.189,.073,.041),patina)*
        (.43+.77*pits);
  `,
  Sleeper: `
    vec2 p=vMapUv;
    float rub=abs(abs(p.x)-.75);
    float grain=earthNoise(vTerrain.xz*24.);
    float stain=earthNoise(vTerrain.xz*.79);
    vec3 calcium=texture2D(map,vTerrain.xz*.74).rgb;
    float seat=1.-smoothstep(.128,.31,rub);
    float side=smoothstep(-.06,.01,p.y);
    vec3 concrete=vec3(.141,.128,.114)+calcium*.34;
    diffuseColor.rgb=concrete*mix(vec3(1.),vec3(.38,.241,.165),seat)*(.37+.63*side)*
       (.68+grain*.47+stain*.31);
  `,
  Roadbed: `
    vec2 p=vMapUv;
    float side=abs(p.x);
    float seam=abs(fract(p.y/.64+.5)-.5)*.64;
    float local=1.-smoothstep(.084,.214,fwidth(p.y));
    float shade=(1.-smoothstep(.093,.192,seam))*(1.-smoothstep(1.22,1.355,side))*local;
    float dirt=earthNoise(vTerrain.xz*.39);
    float grain=earthNoise(vTerrain.xz*13.76);
    vec3 rock=texture2D(map,p*.15625,-.43).rgb;
    vec3 stone=texture2D(map,vTerrain.xz*.116,-.33).rgb;
    float stain=1.-smoothstep(.031,.44,abs(side-.75)+.19*(grain-.5));
    vec3 tone=mix(vec3(.81,.842,.91),vec3(.74,.63,.49),dirt);
    vec3 rust=mix(tone,vec3(.57,.325,.21),stain*.76);
    diffuseColor.rgb=mix(rock,stone,.08+.12*grain)*rust*(.153+.164*grain+.052*dirt)*
        (1.-.65*shade);
  `,
  Concrete: `
    vec2 p=vTerrain.xz;
    float limestone=earthNoise(p*.39);
    vec3 chalk=texture2D(map,p*.28).rgb;
    diffuseColor.rgb=mix(diffuseColor.rgb,chalk*vec3(.67,.68,.7),.29);
    diffuseColor.rgb*=(.79+.3*limestone);
  `,
  Asphalt: `
    vec2 p=vTerrain.xz;
    float repair=earthNoise(p*.29);
    float aggregate=earthNoise(p*4.71);
    vec3 asphalt=texture2D(map,p*.18).rgb;
    diffuseColor.rgb=mix(diffuseColor.rgb,asphalt*.81,.43)*(.65+.46*repair+.27*aggregate);
    vec2 offset=vec2(vMapUv.x*4.5-1.7,(fract(vMapUv.y*.125+.5)-.5)*32.);
    float lamp=exp(-dot(offset,offset)*.021);
    float lanes=sin(vMapUv.x*6.28319);
    diffuseColor.rgb*=.98-.11*lanes*lanes;
    totalEmissiveRadiance+=uNight*lamp*diffuseColor.rgb*vec3(1.33,1.13,.92);
    totalEmissiveRadiance+=.27*uWetness*lamp*(uNight+.16)*vec3(1.,.86,.69)*(1.-smoothstep(.01,.9,abs(offset.x)));
  `,
  Water: `
    vec2 p=vTerrain.xz;
    float drift=earthNoise(p*.11+vec2(.024,.017)*uGameTime);
    vec2 current=mat2(.26,.44,-.16,.78)*p+vec2(-.072,.045)*uGameTime;
    float ripple=earthNoise(current+drift*.9);
    float detail=1.-smoothstep(.27,1.2,length(fwidth(current)));
    float disturbance=mix(drift,ripple,.62*detail);
    diffuseColor.rgb=mix(vec3(.021,.10,.105),vec3(.083,.19,.212),disturbance);
  `,
};
const wet = `
  vec2 p=vTerrain.xz;
  float pool=smoothstep(.43,.71,earthNoise(p*.46)+.13*earthNoise(p*1.73));
  float water=uWetness*pool;
  roughnessFactor=mix(roughnessFactor,.082,water);
  diffuseColor.rgb*=1.-uWetness*(.24+.28*pool);
`;
// Powder sits on exposed faces, collects beside the running rails, and
// thins in vehicle tracks. Sample in metres so origin shifts are invisible.
function accumulation(name, plant) {
  let coat;
  if (plant) coat = '(.13+.67*grain)*smoothstep(.0,.72,1.-vMapUv.y)';
  else if (name === 'Roadbed')
    coat =
      'slope*(.43+.57*smoothstep(.05,.28,abs(abs(vMapUv.x)-.75)))*(.46+.54*smoothstep(.6,1.29,abs(vMapUv.x)))';
  else if (name === 'Sleeper') coat = 'slope*(.3+.59*smoothstep(.7,1.22,abs(vMapUv.x)))';
  else if (name === 'Asphalt') coat = 'slope*(.16+.52*smoothstep(.34,.95,abs(sin(vMapUv.x*6.28319))))';
  else if (['Bank', 'Grass', 'Tea', 'Furrow', 'Cedar', 'Slope', 'Rice', 'Ballast'].includes(name))
    coat = '(.68+.32*slope)';
  else if (['Slate', 'Tile', 'Concrete', 'Paving', 'Siding'].includes(name)) coat = 'slope*.85';
  else return '';
  return `
    if(uPowder>.001){
      vec2 p=vTerrain.xz;
      float drift=earthNoise(p*.29);
      float grain=earthNoise(p*3.7);
      float slope=smoothstep(.25,.89,vCanopy);
      float settle=${coat};
      #ifdef RAIL_BORE
        settle*=1.-vBore.w;
      #endif
      vec3 snow=vec3(.72,.815,.938)*(.82+.27*drift+.14*grain);
      float veil=clamp(settle+.24*(grain-.5)+.18*(drift-.5),0.,.93);
      diffuseColor.rgb=mix(diffuseColor.rgb,snow,veil*uPowder*step(.01,settle));
    }
  `;
}
// The railway streams less than a kilometre at a time. Treat the far
// tree line as low-altitude terrain so it keeps some local colour when
// it overlaps the geographic relief. Rain and mist still obscure it.
const woodlandFog = `
#ifdef USE_FOG
  float mist=1.-smoothstep(210.,530.,fogFar);
  float fade=smoothstep(fogNear,fogFar,vFogDepth);
  float skyDepth=mix(.154,.985,max(mist,uWetness*.85));
  vec3 air=fogColor*vec3(.67,.76,.86);
  vec3 grove=mix(gl_FragColor.rgb,air,fade*skyDepth);
  gl_FragColor.rgb=mix(grove,fogColor,fade*mist);
#endif
`;
const waterNormal = `
  vec2 waterCoord=vTerrain.xz;
    // Fade individual waves as the projected wavelength falls below
    // two pixels. Otherwise they appear to race backwards on a bridge.
    float eddy=earthNoise(waterCoord*.37+vec2(.051,-.061)*uGameTime);
    vec2 broad=mat2(8.4,3.75,-5.37,9.1)*waterCoord+eddy*2.7;
    vec2 ripple=vec2(dot(waterCoord,vec2(21.,14.)),dot(waterCoord,vec2(27.,16.)));
    vec2 wave=sin(broad+vec2(1.75,-.98)*uGameTime)*(1.-smoothstep(vec2(1.3),vec2(3.1),fwidth(broad)));
    wave+=.8*sin(ripple+vec2(.94,-2.4)*uGameTime+eddy*3.6)*(1.-smoothstep(vec2(1.3),vec2(3.1),fwidth(ripple)));
  normal=normalize(normal+mat3(viewMatrix)*vec3(.019*wave.x,0.,.023*wave.y));
`;
// At the shallow angle through the windscreen, a direct reflection of
// the HDR sun used to turn the whole surface white. Keep the wavelets
// and specular highlights, but separate them from the water column.
const openWater = (winter) => `
  if(uScenic>0.5){
    vec2 sea=vTerrain.xz;
    float tide=earthNoise(sea*.041+vec2(uGameTime*.041,0.));
    // Average the unresolved highlights too. Without the footprint
    // test, a distant glitter pattern moves with every pixel of travel.
    vec2 broad=sea*vec2(.35,1.37),fine=sea*vec2(1.62,6.5);
    float swell=earthNoise(broad+vec2(-.22,.17)*uGameTime);
    float chop=earthNoise(fine+vec2(.27,.87)*uGameTime);
    swell=mix(swell,.5,smoothstep(.41,1.52,length(fwidth(broad))));
    chop=mix(chop,.5,smoothstep(.41,1.52,length(fwidth(fine))));
    float sun=smoothstep(.65,.95,swell*.58+chop*.42);
    float fresnel=pow(1.-clamp(dot(normal,normalize(vViewPosition)),0.,1.),4.);
    vec3 shoal=mix(vec3(.011,.114,.142),vec3(.046,.269,.307),tide);
    vec3 deep=mix(vec3(.006,.07,.117),vec3(.023,.194,.254),tide);
    vec3 color=mix(shoal,deep,smoothstep(5.,16.,-vTerrain.y));
    color=mix(color,vec3(.091,.248,.39),fresnel*.71)*(.69+.39*swell+.24*chop);
    color+=vec3(.53,.69,.81)*sun;
    ${winter ? 'color=mix(color,vec3(.019,.051,.073),.49)*vec3(.82,.83,1.);' : ''}
    color*=1.-.93*uNight;
    outgoingLight=color*(.92-.37*uWetness)+min(outgoingLight,vec3(.6,.69,.72))*.108;
  }
`;
const teaNormal = `
  vec2 coord=(vTerrain.xz+vTerrain.y*vec2(.65,.68))*.81;
  vec2 tip=texture2D(map,coord,-.6).rg;
  normal=normalize(normal+mat3(viewMatrix)*vec3(tip.r-.145,0.,tip.g-.25)*1.56);
`;
const snowMelt = `
    vec2 frozen=vTerrain.xz;
    vec2 down=vec2(.042,-.361)*uGameTime;
    float deep=earthNoise(frozen*vec2(.09,.31)+down*.16);
    float eddy=earthNoise(frozen*vec2(.56,.91)+down);
    float riffle=earthNoise(frozen*vec2(1.91,4.39)+down*2.1);
    float ripple=earthNoise(frozen*vec2(9.31,12.67)+down*5.16);
    vec2 run=(vec2(deep+eddy,eddy+riffle)-1.)*.086+(vec2(riffle,ripple)-.5)*.072;
    normal=normalize(normal+mat3(viewMatrix)*vec3(run.x,0.,run.y));
`;
const shimmering = `
  if(uMirror>.5&&vTerrain.y< -5.){
    vec4 projected=uReflect*vec4(vTerrain-vec3(uOrigin,0.,0.),1.);
    vec2 screen=projected.xy/projected.w*.5+.5;
    vec2 border=min(screen,1.-screen);
    float weight=smoothstep(.003,.071,min(border.x,border.y));
    vec2 wave=run*vec2(.059,.186);
    vec4 local=texture2D(uSeaFrame,screen+wave);
    float grazing=1.-clamp(dot(normal,normalize(vViewPosition)),0.,1.);
    float fresnel=.52+.27*grazing*grazing;
    outgoingLight=mix(outgoingLight,local.rgb*vec3(.62,.71,.77)+outgoingLight*.114,local.a*weight*fresnel);
  }
`;
export function landscape(scene) {
  const river = {};
  const reflection = mirror(scene, river, true);
  const uOrigin = { value: 0 },
    uScenic = { value: 0 },
    uGameTime = { value: 0 },
    uNight = { value: 0 },
    uPowder = { value: 0 },
    uWetness = { value: 0 };
  const apply = (m) => {
    const name = m.name;
    const plant = ['Crown', 'Needles', 'Meadow'].includes(name);
    const hillside =
      plant || ['Bank', 'Cedar', 'Slope', 'Grass', 'Rice', 'Water', 'Tea', 'Furrow'].includes(name);
    const damp = [
      'Paving',
      'Concrete',
      'Tile',
      'Slate',
      'Asphalt',
      'Ballast',
      'Tactile',
      'Roadbed',
      'Sleeper',
      'RailWeb',
    ].includes(name);
    if (!surfaces[name] && !damp && !plant) return;
    if (name === 'Water') {
      m.roughness = 0.11;
      m.metalness = 0.29;
      m.envMapIntensity = 1.35;
    }
    if (name === 'River') {
      m.roughness = 0.072;
      m.metalness = 0.118;
      m.envMapIntensity = 0.93;
    }
    if (plant) {
      m.alphaToCoverage = true;
      m.alphaTest = 0.33;
    }
    m.customProgramCacheKey = () => 'landscape/' + name;
    m.onBeforeCompile = (shader) => {
      Object.assign(shader.uniforms, { uOrigin, uGameTime, uWetness, uNight, uPowder, uScenic });
      const common =
        'uniform float uOrigin, uGameTime, uWetness, uNight, uPowder, uScenic; varying vec3 vTerrain; varying float vCanopy;\n';
      shader.vertexShader =
        common +
        shader.vertexShader.replace(
          '#include <begin_vertex>',
          `
        #include <begin_vertex>
        vCanopy=normal.z;
        vec4 localPoint=vec4(transformed,1.);
        #ifdef USE_INSTANCING
          localPoint=instanceMatrix*localPoint;
        #endif
        vTerrain=(modelMatrix*localPoint).xyz;
        vTerrain.x+=uOrigin;
        ${['Hoist', 'HotSteel', 'MillGlass'].includes(name) ? 'vTerrain=transformed.xzy;' : ''}
        ${
          plant
            ? `
          float gust=sin(vTerrain.x*.35+vTerrain.z*.27+uGameTime)+.49*cos(3.19*uGameTime+vTerrain.z);
          transformed.y+=gust*${name === 'Meadow' ? '.026' : '.044'}*clamp(1.-uv.y,0.,1.);
        `
            : ''
        }`,
        );
      const inject = plant
        ? `
        float tone=earthNoise(vTerrain.xz*.22);
        float growth=earthNoise(vTerrain.xz*.045);
        diffuseColor.rgb*=mix(vec3(.64,.78,.62),vec3(1.54,1.27,.83),tone)*(.61+.65*growth);
      `
        : surfaces[name] || '';
      if (name === 'Roadbed') {
        shader.vertexShader = shader.vertexShader.replace(
          '#include <uv_vertex>',
          `
          #include <uv_vertex>
          vNormalMapUv=uv*.15625;
          vRoughnessMapUv=uv*.15625;
        `,
        );
      }
      shader.fragmentShader =
        common +
        noise +
        shader.fragmentShader
          .replace('#include <fog_fragment>', hillside ? woodlandFog : '#include <fog_fragment>')
          .replace(
            '#include <map_fragment>',
            (['Grass', 'Tea', 'Lining', 'Headwall', 'Bank'].includes(name) ? '' : '#include <map_fragment>') +
              '\n{' +
              inject +
              '}\n' +
              accumulation(name, plant),
          )
          .replace(
            '#include <roughnessmap_fragment>',
            '#include <roughnessmap_fragment>\n' + (damp ? '{' + wet + '}' : ''),
          )
          .replace(
            '#include <normal_fragment_maps>',
            '#include <normal_fragment_maps>\n' +
              (name === 'Water'
                ? waterNormal
                : name === 'River'
                  ? snowMelt
                  : name === 'Tea'
                    ? teaNormal
                    : ''),
          );
      if (name === 'Water' || name === 'River')
        shader.fragmentShader = shader.fragmentShader.replace(
          '#include <opaque_fragment>',
          openWater(name === 'River') + '\n#include <opaque_fragment>',
        );
      if (name === 'River') {
        Object.assign(shader.uniforms, river);
        shader.fragmentShader =
          'uniform sampler2D uSeaFrame; uniform mat4 uReflect; uniform float uMirror;\n' +
          shader.fragmentShader.replace(
            '#include <opaque_fragment>',
            shimmering + '\n#include <opaque_fragment>',
          );
      }
    };
  };
  return {
    apply,
    prime: reflection.prime,
    reflect(renderer, camera, compact, s, time) {
      if (!s.shift?.wetland) return;
      const x = s.shift.reverse ? s.shift.km * 1000 - s.position : s.position;
      const middle = (s.shift.riverStart ?? 1200) + 96;
      if (Math.abs(x - middle) > 514 || camera.position.y < -5.4) reflection.reset();
      else reflection.capture(renderer, camera, -5.41, compact, s, time);
    },
    update(s, time) {
      uScenic.value = s.shift?.scenery ? 1 : 0;
      uOrigin.value = s.shift ? Math.floor(s.position / 160) * 160 : 0;
      uGameTime.value = time;
      uWetness.value = raining(s.shift) ? 1 : 0;
      uPowder.value = s.shift?.sky === 5 ? 1 : 0;
      uNight.value = s.shift?.sky === 2 ? 1 : s.shift?.sky === 1 ? 0.35 : 0;
    },
  };
}
