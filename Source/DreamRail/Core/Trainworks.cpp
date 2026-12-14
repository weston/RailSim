#include "Geometry.h"

namespace rail {
namespace {
// Coordinates in metres from the finished leading coupler. Lifting gear
// traverses the main aisle. The shorter line on the far side holds jigs.
void post(Model& m,Surface surface,V bottom,double length,double flange,double depth){
    const V p=bottom+V{0,0,.5*length};
    for(int side:{-1,1})m.box(surface,p+V{0,side*depth*.5,0},{flange,.042,length});
    m.box(surface,p,{.038,depth,length});
}

void guard(Model& m,V a,V b,Surface surface,int count){
    for(int i=0;i<=count;i++){
        auto p=a+(b-a)*(double(i)/count);
        m.beam(surface,p,p+V{0,0,1.08},.055,.055);
    }
    for(double h:{.54,1.055})m.beam(surface,a+V{0,0,h},b+V{0,0,h},.064,.054);
}

void rafters(Model& m,double x){
    // The king posts pick up the long roof lights. A pair of smaller
    // trusses carries the cables above the crane runways.
    m.box(WebSteel,{x,-5.,12.42},{.25,31.,.27});
    for(int side:{-1,1}){
        auto top=[&](double f){return V{x,-5.+side*15.5*f,16.42-2.91*f};};
        m.beam(WebSteel,top(0),top(1),.3,.33);
        for(int i=0;i<8;i++){
            const double t=i/8.;
            const auto p=top(t),q=top(t+.125);
            m.beam(WebSteel,p,{x,p.y,12.42},.107,.128);
            m.beam(WebSteel,p,{x,q.y,12.42},.128,.159);
            m.box(WebSteel,q,{.37,.29,.64});
        }
        const double y=side*9.18;
        post(m,WebSteel,{x,y,-.1},12.55,.56,.61);
        m.box(BeamShadow,{x,y,.7},{.74,.86,1.5});
        m.box(Crane,{x,y,1.67},{.67,.83,.35});
        m.box(WebSteel,{x,y-side*.65,9.41},{.58,.91,.66});
        m.beam(WebSteel,{x,y,8.46},{x,y-side*.91,9.44},.35,.34);
        m.box(Catwalk,{x,y,12.24},{.77,.87,.57});
        m.beam(WebSteel,{x,y,10.73},{x,y-side*2.1,12.38},.19,.25);
        for(double z:{3.73,8.21}){
            m.beam(Walkway,{x,y,z},{x,y-side*.65,z},.15,.16);
            m.box(PlantLight,{x,y-side*.61,z-.09},{.67,.188,.17});
        }
    }
    post(m,WebSteel,{x,-20.25,-.1},13.68,.76,.68);
}

void inspectionLights(Model& m,double x,double y){
    for(int i:{-1,1}){
        double u=x+i*4.86;
        m.tube(WebSteel,{u,y,11.96},{u,y,14.25},.033,5);
    }
    m.box(WebSteel,{x,y,12.02},{11.8,.65,.27});
    for(int n=-2;n<=2;n++){
        m.box(Linen,{x+n*2.35,y,11.88},{2.3,.69,.17});
        for(int side:{-1,1})
            m.box(PlantLight,{x+n*2.35,y+side*.16,11.77},{2.155,.235,.093});
    }
}

void skin(Model& m){
    const double middle=-46,span=168;
    for(int side:{-1,1}){
        const double y=side>0?10.53:-20.53;
        m.box(Cladding,{middle,y,2.1},{span,.32,5.31});
        m.box(Cladding,{middle,y,11.86},{span,.32,3.34});
        m.box(Walkway,{middle,y-side*.22,1.045},{span,.21,2.17});
        m.box(Enamel,{middle,y-side*.21,4.71},{span,.48,.21});
        m.box(PlantGlass,{middle,y,7.46},{span,.22,5.59});
        for(int j=0;j<5;j++)m.box(WebSteel,{middle,y-side*.18,4.83+j*1.35},{span,.17,.097});
        for(int j=0;j<=112;j++){
            double x=-130.+1.5*j;
            m.box(WebSteel,{x,y-side*.16,7.44},{.104,.21,5.4});
            if(j%4==0)m.box(Iron,{x,y-side*.19,7.46},{.27,.28,5.65});
        }
        // Standing seams and intermittent glazed strips in the roof.
        for(int i=0;i<15;i++){
            auto p=[&](int k){return V{middle,-5+side*k*1.056,16.62-k*.198};};
            auto surface=i==2||i==8||i==12?Skylight:Cladding;
            m.beam(surface,p(i),p(i+1),span,.17);
            m.box(WebSteel,p(i)+V{0,0,-.19},{span,.19,.23});
        }
        double r=side*8.41;
        m.box(WebSteel,{middle,r,9.91},{span,.24,1.08});
        for(double z:{9.42,10.43})m.box(WebSteel,{middle,r,z},{span,.65,.14});
        m.box(Iron,{middle,r,10.55},{span,.14,.19});
        for(double z:{6.33,6.61,6.98})
            m.tube(z<6.4?Brick:Zinc,{-130,side*9.67,z},{38,side*9.67,z},.105,10);
    }
    for(int i=0;i<=14;i++){
        double x=-130.+12.*i;
        rafters(m,x);
        if(i==14)break;
        for(double y:{-14.26,-5.06,4.75})inspectionLights(m,x+6.,y);
        if(i%3==0){
            for(double y:{-20.1,9.57})for(int j=0;j<2;j++)
                m.beam(WebSteel,{x,y,4.91+j*5.04},{x+12.,y,9.95-j*5.04},.101,.095);
        }
    }
    m.box(Cladding,{-130,-5.,6.91},{.33,31.,14.92});
    m.box(Cladding,{38,6.77,6.63},{.38,7.51,14.05});
    m.box(Cladding,{38,-11.76,6.63},{.38,17.49,14.05});
    m.box(Cladding,{38,0,10.65},{.45,6.14,6.16});
    for(double x:{-130.,38.}){
        m.box(WebSteel,{x,-5.,13.69},{.48,31.,.52});
        for(int side:{-1,1}){
            const V a{x,-5.,16.56},b{x,-5.+side*15.5,13.7};
            m.beam(WebSteel,a,b,.46,.51);
        }
        m.box(PlantGlass,{x,-5.,14.61},{.14,17.,1.42});
        m.box(WebSteel,{x,-5.,15.21},{.29,17.,.18});
        for(int k=-6;k<=6;k++)m.box(WebSteel,{x,-5.+k*1.39,14.61},{.28,.135,1.42});
    }
}

void inspectionDeck(Model& m){
    // Flush rail heads at the main exit. A full-length inspection walk
    // meets the door sill on the left and descends to the floor at the ramp.
    m.box(Resin,{-46.,-5.,-.38},{168.,31.,.68});
    for(int side:{-1,1}){
        m.box(Iron,{-46.,side*.75,-.105},{168,.24,.126});
        m.box(Seal,{-46.,side*.75,-.034},{168,.17,.016});
        m.box(Crane,{-46.,side*1.83,-.033},{168,.107,.013});
    }
    m.box(Walkway,{-50.,4.95,.58},{124.,5.61,1.25});
    m.box(Resin,{-50.,4.97,platform-.06},{124.,6.26,.12});
    m.box(Crane,{-50.,1.873,platform+.002},{124.,.093,.039});
    m.box(Linen,{-50.,2.59,platform+.004},{124.,.099,.012});
    m.box(Linen,{-50.,7.57,platform+.004},{124.,.073,.012});
    for(int i=0;i<31;i++){
        const double x=10.-4.*i;
        m.box(WebSteel,{x,2.38,.64},{.137,.16,1.17});
        m.beam(WebSteel,{x,2.44,.32},{x,1.85,1.19},.071,.087);
        m.box(Catwalk,{x,7.9,.84},{.36,.37,1.73});
        for(int k=-3;k<=3;k++)
            m.beam(Crane,{x+k*.5-.11,2.03,platform+.011},{x+k*.5+.16,2.33,platform+.011},.094,.012);
    }
    guard(m,{-112.,7.91,platform},{12.,7.91,platform},Crane,62);
    guard(m,{-112.,1.93,platform},{-112.,7.92,platform},Crane,4);
    m.beam(Resin,{12,4.97,platform-.107},{26,4.97,-.145},6.23,.214);
    for(double y:{1.89,7.92}){
        m.beam(Crane,{12,y,platform+.01},{26,y,-.03},.104,.021);
        guard(m,{12,y,platform},{26,y,-.04},Crane,7);
    }
    for(int side:{-1,1})m.box(Linen,{-39.,-2.66+side*.722,-.026},{149.,.087,.016});
    {
        m.box(Seal,{-49.,-3.84,-.028},{133.,.29,.018});
        for(int j=-110;j<=12;j++){
            m.beam(Crane,{j-.1,-3.98,-.013},{j+.25,-3.69,-.013},.152,.018);
        }
    }
    for(int i=0;i<9;i++){
        m.box(Linen,{28.9,-8.+i*2.,-.026},{2.9,1.18,.019});
    }
    for(int s:{-1,1}){
        m.box(WebSteel,{37.72,s*3.18,3.72},{.55,.44,7.61});
        m.box(Beacon,{37.34,s*3.04,6.31},{.28,.26,.34});
        for(int k=0;k<7;k++)
            m.box(k%2?Seal:Crane,{37.33,s*3.18,.56+k*.4},{.23,.43,.4});
    }
    m.box(Catwalk,{37.44,0,7.67},{.93,6.92,.56});
    m.box(PlantLight,{37.19,0,7.52},{.22,5.12,.144});
    m.box(WebSteel,{37.56,0,8.92},{.54,8.85,1.93});
    m.decal(ShopSign,{37.26,4.21,9.71},{37.26,4.21,8.13},{37.26,-4.21,8.13},{37.26,-4.21,9.71},0,0,1,1);
}


void stores(Model& m){
    // Service cupboards, pendant tooling, gas trolleys and inspection
    // benches stand off the walkable paths on either side of the line.
    for(int k=0;k<14;k++){
        const double x=32.-12.*k;
        m.box(Walkway,{x,9.38,1.94},{6.7,1.19,3.72});
        for(int i=-2;i<=2;i++){
            const double p=x+i*1.27;
            m.box(Cladding,{p,8.72,2.07},{1.22,.23,3.4});
            m.box(Iron,{p+.38,8.56,2.02},{.08,.102,.44});
            m.box(Walkway,{p,8.57,3.02},{.81,.107,.39});
            m.box(Linen,{p,8.5,3.02},{.47,.05,.135});
            for(int j=0;j<4;j++)m.box(WebSteel,{p,8.58,1.09+j*.101},{.67,.087,.046});
        }
        m.box(Iron,{x,8.86,3.96},{7.62,.88,.19});
        m.box(PlantLight,{x,8.47,3.91},{6.76,.14,.075});
        m.box(Walkway,{x,9.24,4.73},{5.56,.41,.95});
        m.decal(BayMark,{x-2.66,8.98,5.14},{x-2.66,8.98,4.32},{x+2.66,8.98,4.32},{x+2.66,8.98,5.14},0,k/14.,1,(k+1)/14.);
        if(k%3==1){
            m.box(Brick,{x+4.13,8.74,2.05},{1.03,.93,1.51});
            m.box(Linen,{x+4.13,8.26,2.44},{.86,.08,.29});
        }
        double u=x-3.;
        m.box(Walkway,{u,-7.71,.81},{2.33,.95,1.84});
        m.box(Zinc,{u,-7.71,1.76},{2.36,1.02,.139});
        for(int j=-1;j<=1;j++){
            m.box(Roof,{u+j*.74,-7.15,.91},{.68,.25,1.43});
            m.box(Alloy,{u+j*.74,-6.97,1.16},{.49,.14,.069});
        }
        m.box(Iron,{u,-7.35,2.32},{1.22,.32,.89});
        m.box(Blue,{u,-7.16,2.35},{1.08,.08,.68});
        m.box(PlantLight,{u,-7.08,2.38},{.64,.06,.057});
        for(int j=-1;j<=1;j++){
            V bottom{u+2.41+.414*j,-7.61,.16};
            m.tube(j==0?Blue:Iron,bottom,bottom+V{0,0,1.61},.176,10);
            m.tube(Zinc,bottom+V{0,0,1.61},bottom+V{0,0,1.76},.084,8);
            m.tube(Crane,bottom+V{0,0,1.16},bottom+V{0,0,1.28},.178,10);
        }
        m.box(WebSteel,{u+2.41,-7.61,.09},{1.67,.76,.24});
        m.tube(Walkway,{u-1.2,-8.24,1.3},{u-1.2,-8.24,6.87},.074,8);
        for(int j=0;j<6;j++){
            double col=x-4.2+j*1.68;
            m.box(Walkway,{col,-18.74,2.83},{.103,1.48,5.86});
            for(int n=0;n<4;n++){
                m.box(Crane,{col,-18.74,n*1.34+.39},{1.69,1.27,.15});
                m.box((n+j+k)%2?Iron:Siding,{col,-18.77,n*1.34+.92},{1.36,1.14,.88});
                m.box(Linen,{col,-18.17,n*1.34+1.1},{.41,.07,.2});
            }
        }
    }
    for(int side:{-1,1}){
        m.box(Iron,{-45.,-13.39+side*.75,.035},{164.,.09,.14});
        m.box(Crane,{-45.,-13.39+side*2.1,-.022},{164.,.14,.012});
    }
    // A second row of unfinished window bays and the framing jigs.
    for(int i=0;i<5;i++){
        const double x=10.-27.*i;
        m.box(Zinc,{x,-13.39,1.49},{24.31,3.21,.37});
        m.box(WebSteel,{x,-13.39,1.05},{24.31,2.78,.53});
        for(int y:{-1,1}){
            double f=-13.39+y*1.54;
            m.box(Zinc,{x,f,2.14},{24.3,.2,1.11});
            m.box(Zinc,{x,f,4.25},{24.3,.14,.62});
            m.beam(Alloy,{x-12.1,f,4.49},{x+12.1,f,4.49},.22,.22);
            for(int j=-8;j<=8;j++){
                m.box(Zinc,{x+1.46*j,f,3.23},{.37,.18,1.81});
                m.box(WebSteel,{x+1.46*j,f-y*.12,3.01},{.069,.165,2.87});
            }
            for(int j:{-1,1}){
                double d=x+j*8.39;
                m.box(Blue,{d,f-y*.27,.51},{2.1,1.,1.07});
                m.box(Crane,{d,f-y*.27,.91},{2.22,1.15,.24});
            }
        }
    }
}

void gantry(Model& m){
    for(int k:{-1,1}){
        double y=k*8.41;
        m.box(Crane,{0,y,10.87},{4.61,.7,.59});
        for(int s:{-1,1})m.tube(Iron,{s*1.73,y-.46,10.72},{s*1.73,y+.46,10.72},.264,14);
        double x=k*.81;
        m.box(Crane,{x,0,10.91},{.52,16.3,1.14});
        for(double z:{10.35,11.49})m.box(Hoist,{x,0,z},{.77,16.43,.087});
        for(int j=-6;j<=6;j++)m.box(Hoist,{x+k*.27,1.23*j,10.94},{.062,.092,1.14});
        m.box(WebSteel,{x+k*.52,0,10.47},{.61,16.51,.16});
        guard(m,{x+k*.84,-8.16,10.52},{x+k*.84,8.16,10.52},Crane,12);
        m.box(Crane,{x,0,10.23},{.68,5.71,.42});
        for(int side:{-1,1}){
            m.box(Seal,{x,side*2.21,10.19},{.88,.78,.52});
            m.tube(Crane,{x-.56,side*2.21,10.16},{x+.56,side*2.21,10.16},.224,14);
        }
        m.box(Iron,{x+k*.31,0,10.93},{.17,2.76,.83});
        m.box(Linen,{x+k*.419,0,10.93},{.08,2.55,.62});
        for(int j:{-1,1})m.box(Beacon,{x,j*7.13,11.68},{.29,.31,.37});
    }
    m.tube(Iron,{-.63,-1.47,10.81},{.63,-1.47,10.81},.42,16);
    m.tube(Zinc,{-.53,1.37,10.81},{.53,1.37,10.81},.33,16);
}
void rig(Model& m){
    m.box(Crane,{0,1.22,6.63},{.49,2.44,.48});
    const double y=2.21;
    m.box(Hoist,{0,y,6.8},{.57,.52,.57});
    m.tube(Seal,{-.329,y,6.91},{.329,y,6.91},.236,14);
    m.tube(Zinc,{-.36,y,6.91},{.36,y,6.91},.109,14);
    m.box(Crane,{0,y,4.94},{.398,.311,3.42});
    for(int j=-4;j<=4;j++)m.box(Seal,{0,y,4.961+j*.31},{.401,.314,.145});
    m.box(Hoist,{0,y,3.34},{.499,.394,.25});
    m.beam(Walkway,{0,y-.54,6.41},{0,y,5.92},.082,.093);
    for(int i:{-1,1}){
        m.tube(Zinc,{i*.141,y,3.18},{i*.141,y,3.23},.063,6);
    }
}

void fork(Model& m){
    constexpr double y=2.21;
    m.box(WebSteel,{0,y,2.01},{.289,.226,2.86});
    for(int side:{-1,1})
        m.tube(Silver,{side*.154,y,.71},{side*.154,y,3.39},.039,10);
    m.box(Crane,{0,y-.43,.477},{.453,1.12,.209});
    m.box(Rubber,{0,y-.61,.616},{.45,.719,.1});
    m.box(Hoist,{0,y,.65},{.419,.298,.182});
    m.beam(Hoist,{0,y-.232,.57},{0,y,.85},.41,.066);
    m.tube(Iron,{-.215,y,.67},{.215,y,.67},.094,12);
    m.tube(Silver,{-.244,y,.67},{.244,y,.67},.055,8);
}

void cart(Model& m){
    m.box(Blue,{0,0,.23},{2.52,1.21,.26});
    m.box(Zinc,{0,0,.41},{2.57,1.24,.11});
    for(int k:{-1,1}){
        double y=k*.45;
        for(int sign:{-1,1})m.tube(Rubber,{sign*.96,y-.1,.115},{sign*.96,y+.1,.115},.145,10);
        m.beam(Crane,{-1.24,y,.33},{-1.24,y,1.15},.071,.065);
        m.tube(Iron,{.1,y,.51},{.1,y,1.36},.19,12);
        m.box(Enamel,{.1,y,1.43},{1.18,.25,.14});
    }
    m.tube(Crane,{-1.24,-.46,1.16},{-1.24,.46,1.16},.048);
    m.tube(Alloy,{.1,-.63,1.51},{.1,.63,1.51},.155,14);
}


void pedestal(Model& m){
    m.box(Seal,{0,0,.15},{1.43,1.43,.31});
    m.box(Crane,{0,0,.35},{1.31,1.31,.12});
    for(int x:{-1,1})for(int y:{-1,1})
        m.tube(Iron,{x*.52,y*.52,.41},{x*.52,y*.52,.49},.067,6);
    m.tube(Robot,{0,0,.41},{0,0,.83},.526,22);
    m.tube(Iron,{0,0,.82},{0,0,.99},.54,22);
}
void shoulder(Model& m){
    m.tube(Robot,{0,0,0},{0,0,.36},.493,22);
    m.box(Robot,{0,0,.46},{.76,.71,.42});
    m.box(Seal,{-.45,0,.31},{.24,.61,.44});
    m.tube(Robot,{0,-.444,.65},{0,.444,.65},.372,22);
    m.tube(Iron,{0,-.466,.65},{0,.466,.65},.25,22);
    m.tube(Zinc,{0,-.48,.65},{0,.48,.65},.16,22);
}
// Arm segments run along local X, with the shaft axis on local Y.
// The renderer solves the two hinge angles for a common wrist target.
void arm(Model& m,bool upper){
    double L=upper?2.51:2.23;
    double w=upper?.48:.34;
    m.box(Robot,{.48*L,0,0},{L*.98,w,w*.84});
    for(int s:{-1,1}){
        m.beam(Robot,{0,0,s*w*.45},{L,0,s*w*.31},w*.73,.14);
        m.box(Hoist,{L*.5,s*w*.51,0},{L*.51,.024,w*.21});
        m.tube(Seal,{L*.06,s*w*.45,-w*.61},{L*.87,s*w*.45,-w*.52},.051,9);
    }
    m.tube(Robot,{L,-w*.7,0},{L,w*.7,0},w*.71,18);
    m.tube(Seal,{L,-w*.81,0},{L,w*.81,0},w*.51,18);
    m.tube(Alloy,{L,-w*.89,0},{L,w*.89,0},w*.37,16);
    if(upper){
        m.tube(WebSteel,{.12,0,.45},{1.43,0,.36},.126,12);
        m.tube(Silver,{1.41,0,.36},{2.18,0,.31},.084,12);
        m.box(Seal,{.57,0,.33},{.88,.5,.31});
    }
    for(int i=0;i<13;i++){
        auto p=[&](int n){
            const double f=n/13.;
            return V{L*f,-w*.46,w*.67+.31*std::sin(f*pi)};
        };
        m.tube(Seal,p(i),p(i+1),.075,8);
    }
}
void welder(Model& m){
    m.tube(Seal,{0,0,0},{.26,0,0},.201,18);
    m.tube(Robot,{.25,0,0},{.57,0,0},.137,14);
    m.tube(Seal,{.53,0,0},{.66,0,0},.117,14);
    m.tube(Alloy,{.633,0,0},{.811,0,0},.068,12);
    m.tube(Hoist,{.806,0,0},{.9,0,0},.047,12);
    m.box(Iron,{.42,0,.181},{.32,.18,.16});
    m.tube(MillGlass,{.54,0,.19},{.606,0,.19},.061,12);
}
}

Model buildFixture(Fixture part){
    Model m;
    switch(part){
        case Fixture::Factory: skin(m);inspectionDeck(m);stores(m);break;
        case Fixture::Bridge: gantry(m);break;
        case Fixture::Cradle: rig(m);break;
        case Fixture::Ropes:
            for(int x:{-1,1})for(int y:{-1,1})
                m.tube(Iron,{x*.15,y*.17,0},{x*.15,y*.17,1},.026,6);
            break;
        case Fixture::Gate:
            m.box(Cladding,{0,1.53,3.71},{.27,3.06,7.69});
            m.box(Walkway,{-.155,1.53,.83},{.23,3.06,1.72});
            m.box(Iron,{-.2,.084,3.73},{.23,.15,7.69});
            for(int j=0;j<3;j++){
                m.box(WebSteel,{-.137,1.06+j*.54,3.06},{.23,.49,1.59});
                m.box(PlantGlass,{-.264,1.06+j*.54,3.06},{.16,.39,1.47});
            }
            m.box(Crane,{-.22,1.53,1.73},{.24,2.88,.13});
            break;
        case Fixture::Pedestal: pedestal(m);break;
        case Fixture::Turret: shoulder(m);break;
        case Fixture::Boom: arm(m,true);break;
        case Fixture::Forearm: arm(m,false);break;
        case Fixture::Welder: welder(m);break;
        case Fixture::Cart: cart(m);break;
        case Fixture::Fork: fork(m);break;
        default: break;
    }
    return m;
}
}
