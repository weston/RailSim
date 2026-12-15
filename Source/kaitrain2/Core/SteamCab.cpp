#include "Engines.h"

namespace rail {
namespace {
// Work in a frame at the cab wall. x decreases as we approach the driver's
// seat. This keeps the fittings together as the boiler length changes.
constexpr V across{0,1,0},up{0,0,1},out{-1,0,0};

void nut(Model& m,V p,double r,Surface metal=Iron){
    m.tube(metal,p,p+out*r,r,6);
    m.tube(Alloy,p+out*r,p+out*(1.28*r),r*.53,8);
}

// Round hose with shared rings at each bend. No internal end caps.
template<int sides,class Path> void pipe(Model& m,Surface metal,double radius,int steps,Path path){
    V previous[sides],normal[sides],binormal{};
    for(int j=0;j<=steps;++j){
        const double u=double(j)/steps;
        V along=(path(u+.0001)-path(u-.0001)).unit();
        if(!j)binormal=std::abs(along.x)<.91?out:across;
        V a=along.cross(binormal).unit();
        binormal=a.cross(along);
        const V centre=path(u);
        V current[sides],n[sides];
        for(int i=0;i<sides;++i){
            double angle=2*pi*i/sides;
            n[i]=a*std::cos(angle)+binormal*std::sin(angle);
            current[i]=centre+n[i]*radius;
        }
        if(j)for(int i=0;i<sides;++i){
            int k=(i+1)%sides;
            m.smooth(metal,previous[i],current[i],current[k],previous[k],normal[i],n[i],n[k],normal[k]);
        }
        for(int i=0;i<sides;++i){previous[i]=current[i];normal[i]=n[i];}
    }
}
void copperLine(Model& m,V a,V b,double r,bool horizontal=false){
    pipe<7>(m,Copper,r,10,[&](double t){
        double f=t*t*(3.-2.*t);
        if(horizontal)return V{std::lerp(a.x,b.x,f),std::lerp(a.y,b.y,t),std::lerp(a.z,b.z,f)};
        return V{std::lerp(a.x,b.x,f),std::lerp(a.y,b.y,f),std::lerp(a.z,b.z,t)};
    });
    for(auto p:{a,b}){
        auto v=(horizontal?across:up)*r;
        m.tube(Bronze,p-v*1.57,p+v*1.57,2.03*r,6);
    }
}
void valve(Model& m,V centre,double radius,Surface metal){
    // Six shallow scallops around a dished handwheel.
    m.tube(Bronze,centre-out*.119,centre-out*.042,.493*radius,6);
    m.tube(Iron,centre-out*.044,centre,.199*radius,8);
    pipe<6>(m,metal,radius*.137,24,[&](double t){
        const double angle=2*pi*t;
        const V radial=across*std::cos(angle)+up*std::sin(angle);
        return centre+radial*((.963+.058*std::cos(6*angle))*radius)+out*(radius*.21);
    });
    for(int i=0;i<3;i++){
        double a=pi*(i*2./3.+.14);
        V r=up*std::sin(a)+across*std::cos(a);
        m.beam(metal,centre,centre+(r*.96+out*.21)*radius,.145*radius,.136*radius);
    }
    nut(m,centre,.244*radius,metal);
}
void gauge(Model& m,V c,double r,int dial){
    // First two apertures use the brake cylinder and reservoir tiles on
    // the common analogue instrument sheet. The other pair use kg/cm².
    m.tube(BoilerBlack,c-out*.137,c-out*.018,r,24);
    m.tube(Bronze,c-out*.036,c-out*.002,r*1.054,32);
    m.tube(Iron,c-out*.006,c,r*.958,36);
    if(dial<2)instrumentFace(m,c+out*.001,r*.94,292+dial*72,276,34);
    else{
        instrumentFace(m,c+out*.001,r*.943,643,410,95);
        double a=dial==2?-.964:.693;
        V arrow=(across*std::sin(a)+up*std::cos(a))*r;
        m.beam(BoilerBlack,c+out*.006-arrow*.17,c+out*.006+arrow*.741,.0035,.0048);
        nut(m,c+out*.007,r*.093,Bronze);
    }
    auto foot=c-out*.067-up*r;
    m.tube(Bronze,foot+up*.01,foot-up*.037,.022,6);
    copperLine(m,foot-up*.038,foot-up*(c.z-3.07-r)+across*(c.y*.26)+out*.026,.009);
}
void sightGlass(Model& m,int side,double y){
    const V centre{-.331,side*y,2.809};
    // Frosted scald shield over the water column, framed by two tie rods.
    m.box(Alloy,centre,{.076,.108,.377});
    m.box(Seal,centre+out*.039,{.009,.067,.366});
    m.box(CabMist,centre+out*.046,{.012,.051,.358});
    m.box(CabTurquoise,centre+out*.053-up*.068,{.011,.052,.215});
    m.box(Shell,centre+out*.059+across*.016,{.003,.008,.348});
    for(int j=-4;j<=4;++j)m.box(Seal,centre+out*.061+across*.02+up*(j*.035),
        {.003,j%2?.013:.021,.004});
    for(int k:{-1,1}){
        auto shaft=centre+across*(k*.051)+out*.038;
        m.tube(Silver,shaft-up*.205,shaft+up*.205,.008,8);
        auto p=centre+up*(k*.205);
        m.tube(Bronze,p-up*.026,p+up*.026,.061,8);
        m.tube(Bronze,p-out*.197,p+out*.013,.038,9);
        nut(m,p+out*.018,.029,Bronze);
    }
    copperLine(m,centre-up*.242,{-.234,side*(y+.099),1.588},.011);
}

// Two cast doors slide on horizontal cheeks. A strip of the heated
// interior is visible between them and through the circular draught holes.
void hearth(Model& m){
    const V c{-.267,0,1.814};
    auto wheel=[&](Surface mat,double a,double b,double r){
        m.tube(mat,c+out*a,c+out*b,r,42);
    };
    wheel(Iron,-.091,.028,.437);
    wheel(BoilerBlack,.021,.037,.379);
    wheel(Hearth,.034,.045,.307);
    for(int j=0;j<22;j++){
        double a=j*pi/11;
        nut(m,c+out*.028+(up*std::sin(a)+across*std::cos(a))*.409,.015,BoilerBlack);
    }
    for(int k:{-1,1}){
        const V hinge=c+across*(k*.044)+out*.087;
        for(int i=0;i<20;++i){
            auto arc=[&](int j){
                const double a=(j/20.-.5)*pi;
                return hinge+(up*std::sin(a)+across*(k*std::cos(a)))*.332;
            };
            V a=arc(i),b=arc(i+1);
            m.triangle(FireDoor,hinge,a,b);
            m.quad(BoilerBlack,a,b,b-out*.041,a-out*.041);
        }
        m.box(FireDoor,hinge-out*.021,{.047,.009,.66});
        m.box(Iron,hinge+across*(k*.049)+out*.008,{.018,.016,.511});
        for(int j=0;j<4;j++){
            double angle=(j-1.5)*.619;
            V p=hinge+up*(.223*std::sin(angle))+across*(k*.223*std::cos(angle));
            m.tube(BoilerBlack,p,p+out*.008,.023,14);
            m.tube(Hearth,p+out*.008,p+out*.009,.014,14);
        }
        V pin=hinge+up*.208+across*(k*.099);
        m.tube(Iron,pin,pin+out*.054,.044,12);
        V crank=pin+up*.234-across*(k*.077)+out*.046;
        m.beam(BoilerBlack,pin+out*.042,crank,.025,.049);
        nut(m,pin+out*.054,.017,Bronze);
        nut(m,crank+out*.017,.026);
        m.box(BoilerBlack,{-.204,k*.537,1.811},{.179,.083,1.011});
        m.tube(Bronze,{-.249,k*.561,1.42},{-.249,k*.561,1.635},.033,9);
        nut(m,{-.295,k*.531,1.642},.038,Bronze);
    }
    m.box(BoilerBlack,{-.392,0,2.283},{.043,.584,.069});
    m.beam(Iron,{-.441,-.108,2.265},{-.649,-.394,2.107},.049,.037);
    m.tube(Oak,{-.649,-.394,2.107},{-.753,-.537,2.028},.028,12);
    m.box(Iron,{-.446,0,1.385},{.458,.864,.036});
    for(int i=-8;i<=8;i++)
        m.box(BoilerBlack,{-.463,i*.05,1.409},{.407,.019,.014});
}

// Rounded leather pads with a rolled welt. Each ring of the cushion
// follows the same corner radii from the base rail to the top.
void pad(Model& m,double depth,double width,double height){
    constexpr int steps=32;
    auto rim=[&](int i,double z,double scale){
        double a=2*pi*i/steps;
        auto edge=[&](double q){return std::copysign(std::pow(std::abs(q),.433),q);};
        return V{edge(std::cos(a))*scale*depth,edge(std::sin(a))*scale*width,z*height};
    };
    for(int i=0;i<steps;i++){
        auto layer=[&](Surface s,double z,double a,double z1,double b){
            m.quad(s,rim(i,z,a),rim(i+1,z,a),rim(i+1,z1,b),rim(i,z1,b));
        };
        m.triangle(BoilerBlack,{0,0,0},rim(i+1,0,.896),rim(i,0,.896));
        layer(BoilerBlack,0,.896,.144,.986);
        layer(Rubber,.144,.986,.654,1.);
        layer(Rust,.654,1.,.695,1.008);
        layer(BoilerBlack,.695,1.008,.767,.987);
        layer(BoilerBlack,.767,.987,.94,.916);
        layer(BoilerBlack,.94,.916,1.,.783);
        m.triangle(BoilerBlack,{0,0,height*.979},rim(i,1.,.783),rim(i+1,1.,.783));
    }
}
void stool(Model& m,int side){
    const double y=side*.987;
    V pillar{-1.145,y,1.27};
    m.tube(Iron,pillar,pillar+up*.051,.168,20);
    m.tube(BoilerBlack,pillar+up*.043,pillar+up*.268,.079,16);
    m.tube(Alloy,pillar+up*.242,pillar+up*.466,.052,16);
    m.tube(Iron,pillar+up*.201,pillar+up*.269,.086,12);
    m.tube(Bronze,pillar+up*.235,pillar+up*.235+out*.108,.013,8);
    m.box(Iron,{-1.145,y,1.728},{.464,.531,.047});
    Model base,back;
    pad(base,.253,.284,.13);
    pad(back,.144,.268,.071);
    m.mount(base,{{-1.145,y,1.748}});
    m.mount(back,{{-1.417,y,2.219},{-.087,0,.996},{0,-1,0},{.996,0,.087}});
    for(int k:{-1,1}){
        V a{-1.355,y+k*.166,1.729},b{-1.446,y+k*.166,2.247};
        m.beam(BoilerBlack,a,b,.041,.023);
        nut(m,b,.019,Bronze);
        m.box(Oak,{-1.15,y+k*.259,1.972},{.342,.047,.038});
        m.tube(Iron,{-1.257,y+k*.259,1.727},{-1.257,y+k*.259,1.976},.012,9);
    }
    // Ribbed foot board and pedal.
    m.box(Iron,{-.538,y,1.294},{.511,.448,.041});
    for(int j=-5;j<=5;j++)m.box(BoilerBlack,{-.541+j*.043,y,1.321},{.014,.41,.013});
    V tip{-.525,y+side*.057,1.459};
    m.beam(Iron,{-.743,y+side*.057,1.334},tip,.046,.032);
    m.beam(Rubber,tip,tip+V{.074,0,.041},.119,.028);
    m.tube(Silver,tip-across*.071,tip+across*.071,.014,9);
}
void fittings(Model& m,const Spec& s){
    const bool small=s.series==Series::C11;
    const bool early=s.bodySeries()==Series::Mogul || s.series==Series::Consolidation;
    Surface lining=small?CabMist:s.series==Series::C62||s.series==Series::C57?CabSlate:CabGreen;
    // Floorboards meet the existing step at platform height.
    double deck=2.655/18.;
    for(int i=0;i<18;i++){
        double x=.035-deck*(i+.5);
        m.box(i%3?Timber:Oak,{x,0,1.259},{deck-.005,s.halfWidth()*2-.058,.022});
        for(int k:{-1,1})m.tube(Iron,{x,1.263*k,1.269},{x,1.263*k,1.272},.011,6);
    }
    for(int k:{-1,1})stool(m,k);
    // Insulated backplate, cast outer seam and crown, just behind
    // the end of the cylindrical boiler in the exterior model.
    const double w=early?.647:small?.619:.709;
    m.box(BoilerBlack,{-.134,0,1.989},{.198,2*w,1.41});
    for(int i=0;i<24;i++){
        auto edge=[&](int j){return V{-.233,w*std::cos(pi*j/24),2.694+.643*std::sin(pi*j/24)};};
        V a=edge(i),b=edge(i+1);
        m.triangle(BoilerBlack,{-.233,0,2.694},a,b);
        m.quad(BoilerBlack,a,b,b-out*.179,a-out*.179);
    }
    pipe<7>(m,Iron,.028,28,[&](double t){return V{-.226,(w-.022)*std::cos(pi*t),2.694+.626*std::sin(pi*t)};});
    for(int i=0;i<13;i++){
        double angle=(i+.5)*pi/13;
        nut(m,{-.236,(w-.081)*std::cos(angle),2.694+.571*std::sin(angle)},.019,BoilerBlack);
    }
    hearth(m);
    const int count=early?5:7;
    m.box(Iron,{-.268,0,3.129},{.087,.786,.163});
    m.tube(Bronze,{-.319,-.434,3.125},{-.319,.434,3.125},.052,12);
    m.box(Alloy,{-.299,0,2.981},{.108,.397,.167});
    for(int k:{-1,1}){
        valve(m,{-.441,k*.128,2.974},.06,Bronze);
        m.tube(Copper,{-.255,k*.467,3.131},{-.255,k*.467,3.657},.014,8);
        m.tube(Bronze,{-.256,k*.467,3.135},{-.319,k*.39,3.135},.039,8);
        for(double y:{.332,.119})m.box(Iron,{-.204,k*y,3.363},{.058,.054,.345});
    }
    for(int i=0;i<count;i++){
        const double y=(i-(count-1)*.5)*.119;
        valve(m,{-.458,y,3.128},.047,i==count-1 && !early?Iron:Bronze);
    }
    const double z=small?3.399:3.451;
    gauge(m,{-.374,.388,z-.033},.094,0);
    gauge(m,{-.374,.167,z},.105,1);
    gauge(m,{-.374,-.083,z},.126,2);
    if(!early)gauge(m,{-.374,-.334,z-.031},.089,3);
    for(int k:{-1,1}){
        double y=k*(s.halfWidth()-.045);
        double run=k<0?2.237:.951;
        m.box(lining,{-run*.5,y,1.793},{run,.042,.991});
        m.box(lining,{-1.113,y,3.494},{2.226,.042,.345});
        m.box(Iron,{-run*.5,y-k*.025,2.282},{run,.041,.029});
        m.box(Oak,{-run*.5,y-k*.044,2.305},{run,.083,.021});
        for(double x:{-.127,-.871}){
            m.box(lining,{x,y-k*.026,1.81},{.047,.035,.887});
            for(double z:{1.444,1.736,2.015,2.219})
                m.tube(Iron,{x,y-k*.043,z},{x,y-k*.053,z},.011,6);
        }
        m.box(lining,{-.073,k*1.06,2.039},{.033,.597,1.421});
        m.box(lining,{-.078,k*1.059,3.61},{.041,.625,.088});
        m.box(lining,{-.074,k*.365,3.486},{.035,.725,.356});
        m.box(lining,{-.074,k*1.398,3.203},{.036,.091,.868});
        for(double x:{-.194,-.716}){
            m.box(Iron,{x,y-k*.017,2.205},{.024,.084,.11});
            nut(m,{x-.008,y-k*.033,2.19},.012);
        }
        m.tube(Silver,{-.197,y-k*.078,2.231},{-.722,y-k*.078,2.231},.015,9);
        m.box(Oak,{-.103,k*1.064,2.81},{.081,.618,.033});
        m.box(BoilerBlack,{-.129,k*1.064,2.786},{.027,.612,.02});
        for(double dz:{1.456,1.611,1.953,2.151,2.352,2.65})
            nut(m,{-.234,k*(w-.039),dz},.018);
        sightGlass(m,k,w-.16);
        copperLine(m,{-.191,k*(w+.056),1.327},{-.289,k*(w-.108),2.421},.015);
        copperLine(m,{-.095,k*1.316,1.445},{-.119,k*1.297,2.443},.016);
        valve(m,{-.286,k*1.279,2.361},.072,Bronze);
        valve(m,{-.383,k*.391,2.403},.053,early?Bronze:BoilerBlack);
        m.box(Bronze,{-.259,k*.19,2.757},{.061,.307,.098});
        for(double z:{2.736,2.778})
            m.box(Iron,{-.292,k*.19,z},{.006,.213,.005});
        for(double offset:{.063,.317})nut(m,{-.291,k*offset,2.758},.011);
        for(int j=0;j<4;j++){
            double lat=k*(.098+j*.061);
            copperLine(m,{-.291,lat,2.704},{-.252,lat+k*.082,2.307},.007);
            m.tube(Bronze,{-.219,lat+k*.082,2.307},{-.256,lat+k*.082,2.307},.016,7);
        }
        m.tube(Copper,{-.061,y*.548,3.554},{-.463,y*.548,3.624},.018,9);
        m.tube(Copper,{-.463,y*.548,3.624},{-2.459,y*.548,3.624},.018,9);
        for(int i=0;i<4;i++)m.box(lining,{-.481-i*.532,y*.548,3.619},{.041,.083,.085});
    }
    m.box(lining,{-2.542,0,2.47},{.031,2.642,2.377});
    m.box(BoilerBlack,{-2.50,0,1.765},{.056,1.084,.958});
    m.box(Iron,{-2.461,0,1.756},{.045,.991,.861});
    for(int k:{-1,1}){
        m.box(Rubber,{-2.432,k*.209,1.726},{.013,.366,.524});
        m.box(lining,{-2.438,k*.209,1.756},{.017,.318,.407});
        m.box(Iron,{-2.421,k*.075,1.772},{.053,.037,.268});
    }
    // Regulator pivot and curved travel guide.
    m.tube(Iron,{-.239,.417,2.562},{-.426,.417,2.562},.078,12);
    m.tube(Bronze,{-.413,.417,2.494},{-.413,.417,2.631},.051,12);
    pipe<6>(m,Iron,.017,18,[](double u){
        double a=.077+1.094*u;
        return V{-.413-.269*std::sin(a),.417+.269*std::cos(a),2.511};
    });
    for(int i=0;i<=10;i++){
        double a=.077+.1094*i;
        m.box(i?Bronze:Shell,{-.413-.269*std::sin(a),.417+.269*std::cos(a),2.529},{.009,.015,.006});
    }
}
}

void backplate(Model& m,const Spec& s){
    Model cab;
    fittings(cab,s);
    m.mount(cab,{{-s.nose(),0,0}});
}
Model regulator(){
    Model m;
    m.box(BoilerBlack,{0,.146,0},{.042,.313,.045});
    m.tube(Alloy,{0,0,-.037},{0,0,.043},.052,12);
    m.tube(Bronze,{0,0,.039},{0,0,.052},.032,6);
    m.tube(Iron,{0,.261,0},{0,.497,0},.016,8);
    m.tube(Oak,{0,.297,0},{0,.488,0},.032,16);
    for(double d:{.296,.486})m.tube(Bronze,{0,d-.008,0},{0,d+.008,0},.034,12);
    m.tube(BoilerBlack,{0,.495,0},{0,.507,0},.026,12);
    return m;
}
Frame regulatorPose(const Spec& s,const Motion& run){
    // Share the ride's traction state. Shut the valve while coasting,
    // braking and boarding. There is no extra driving control to learn.
    double demand=std::clamp(run.acceleration/.94,0.,1.)*(1.-std::clamp(run.door,0.,1.));
    double a=.077+1.094*demand,c=std::cos(a),sn=std::sin(a);
    return {{-s.nose()-.413,.417,2.562},{c,sn,0},{-sn,c,0},{0,0,1}};
}
}
