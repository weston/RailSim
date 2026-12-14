#include "Geometry.h"

namespace rail {
namespace {
// Local X follows the railway. The front of the plant looks back over the
// entrance apron toward the main line. All plant coordinates are in metres.
void guards(Model& m,V from,V to,int count,Surface steel=Hoist){
    for(int i=0;i<=count;i++){
        V p=from+(to-from)*(double(i)/count);
        m.beam(steel,p,p+V{0,0,1.1},.053,.049);
    }
    for(double z:{.52,1.06})m.beam(steel,from+V{0,0,z},to+V{0,0,z},.048,.051);
}

void stack(Model& m,double x,double y){
    // The taper is shared between the painted bands. Service rings,
    // platforms and a safety ladder break the silhouette against the sky.
    constexpr int sides=18;
    auto r=[](double z){return 2.71-z*.028;};
    for(int j=0;j<8;j++){
        double a=j*6.,b=a+6.;
        for(int i=0;i<sides;i++){
            auto n=[](int k){return V{std::cos(2*pi*k/sides),std::sin(2*pi*k/sides),.028}.unit();};
            auto p=[&](int k,double h){return V{x+r(h)*n(k).x,y+r(h)*n(k).y,h};};
            m.smooth(j<3?DustSteel:j%2?Brick:Plaster,p(i,a),p(i+1,a),p(i+1,b),p(i,b),
                n(i),n(i+1),n(i+1),n(i));
        }
        if(!j||j%2)continue;
        m.tube(Iron,{x,y,a},{x,y,a+.19},r(a)+.73,sides);
        for(int i=0;i<sides;i++){
            auto edge=[&](int k,double height){
                double t=k*2*pi/sides;
                return V{x+(r(a)+.68)*std::cos(t),y+(r(a)+.68)*std::sin(t),a+height};
            };
            m.beam(Hoist,edge(i,.18),edge(i,1.26),.05,.059);
            for(double z:{.73,1.26})m.beam(Hoist,edge(i,z),edge(i+1,z),.052,.05);
            if(!(i%6))m.box(RedLight,edge(i,1.37),{.22,.21,.27});
        }
    }
    m.tube(Iron,{x,y,47.79},{x,y,48.28},r(48)+.12,sides);
    m.tube(Seal,{x,y,48.275},{x,y,48.29},r(48)-.08,sides);
    auto p=[&](double u,double h){return V{x+u,y+r(h)+.38,h};};
    for(double u:{-.29,.29})m.beam(Iron,p(u,0),p(u,48.2),.061,.062);
    for(int i=1;i<134;i++)m.beam(Iron,p(-.29,i*.359),p(.29,i*.359),.053,.059);
}

// An exposed service tower with a flue, pipes and switchback walkways.
void furnace(Model& m,double x,int side){
    auto q=[&](double u,double y,double z){return V{x+side*u,y,z};};
    stack(m,x+side*1.37,-91);
    m.tube(Brick,q(0,-71,.5),q(0,-71,25.6),5.3,22);
    for(int i=1;i<11;i++)m.tube(DustSteel,q(0,-71,i*2.43),q(0,-71,i*2.43+.23),5.47,22);
    m.tube(Iron,q(0,-71,25.45),q(0,-71,27.51),4.79,18);
    m.tube(DustSteel,q(0,-71,27.45),q(0,-71,29.41),3.77,18);
    m.tube(Brick,q(0,-71,29.37),q(0,-71,32.7),1.81,14);
    m.tube(DustSteel,q(0,-71,32.1),q(1.37,-91,29.3),1.61,14);
    for(double u:{-6.,6.})for(double y:{-77.,-65.})m.box(Iron,q(u,y,14.32),{.49,.51,28.64});
    for(int j=0;j<5;j++){
        double z=1+j*5.6;
        for(int d:{-1,1}){
            m.box(DustSteel,q(0,-71+6*d,z),{13.12,1.67,.33});
            m.box(Iron,q(6*d,-71,z),{1.68,11.5,.31});
            guards(m,q(-6.56,-71+6.72*d,z),q(6.56,-71+6.72*d,z),7);
            m.beam(Iron,q(6*d,-77,z),q(6*d,-65,z+5.6),.26,.21);
        }
        if(j==4)continue;
        const double sign=j%2?-1.:1.;
        auto stair=[&](double fraction){return q(sign*(4.64-9.28*fraction),-63.04,z+5.6*fraction);};
        for(int i=0;i<26;i++)m.box(Alloy,stair((i+.5)/26.),{.395,1.68,.1});
        guards(m,stair(0)+V{0,.81,0},stair(1)+V{0,.81,0},9);
        for(double y:{-.71,.71})m.beam(Iron,stair(0)+V{0,y,-.15},stair(1)+V{0,y,-.15},.22,.27);
    }
    for(int i=0;i<4;i++){
        double y=-55+i*3.1;
        m.tube(Siding,q(3,y,.1),q(3,y,11.5),1.43,14);
        m.tube(Iron,q(3,y,11.52),q(3,y,12.4),.86,14);
        m.tube(DustSteel,q(3,y,12.4),q(-1,y,14.4),.46);
        m.tube(DustSteel,q(-1,y,14.4),q(-1,-69,15.),.46);
        m.tube(Hoist,q(3,y,8),q(3,y,8.48),1.457,14);
    }
}

void shed(Model& m){
    m.box(DustSteel,{0,-86,9.06},{98,.59,18.12});
    m.box(Siding,{0,-60,15.17},{98,.56,6.32});
    m.box(MillGlass,{0,-59.68,15.46},{97.15,.18,2.69});
    m.box(Brick,{0,-59.61,12.7},{98,.41,.77});
    m.box(Iron,{0,-59.49,14.13},{98,.36,.12});
    for(int side:{-1,1}){
        const double x=49*side;
        m.box(Siding,{x,-73,9.17},{.56,26.6,18.34});
        m.box(MillGlass,{x+side*.301,-73,15.46},{.13,25.71,2.69});
        m.quad(Siding,{x,-86.36,18.22},{x,-59.64,18.22},{x,-72.6,21.26},{x,-73.4,21.26});
        m.quad(DustSteel,{-50,-73,21.37},{50,-73,21.37},{50,-73+side*14.,18.11},{-50,-73+side*14.,18.11});
        m.box(Iron,{0,-73+side*14.,18.14},{100,.27,.46});
        for(int j=0;j<=50;j++){
            double u=j*2.-50;
            m.beam(Zinc,{u,-73,21.42},{u,-73+side*14.,18.19},.11,.09);
            if(j%4==1)m.beam(MillGlass,{u,-73+side*2.,20.97},{u,-73+side*10.,19.12},1.02,.088);
        }
        for(int j=0;j<5;j++){
            double y=-84.84+j*6.09;
            m.box(DustSteel,{x+side*.43,y,9.11},{.34,.42,18.22});
        }
    }
    m.box(Iron,{0,-73,21.94},{82,5.31,2.14});
    m.box(Siding,{0,-73,23.1},{83,6.45,.37});
    for(int k=0;k<6;k++)m.box(DustSteel,{0,-70.27,21.57+.231*k},{82,.44,.123});
    for(int i=0;i<=14;i++){
        double x=-49+i*7.;
        m.box(DustSteel,{x,-59.45,9.25},{.46,.66,18.5});
        m.box(Iron,{x,-59.01,6.34},{.7,.17,12.68});
        m.box(Hoist,{x,-58.87,1.45},{.76,.14,2.55});
        m.box(Concrete,{x,-59.24,.34},{.94,1.08,.69});
        m.beam(Iron,{x,-60,11.66},{x,-64.2,17.79},.36,.46);
        m.beam(DustSteel,{x,-60,17.8},{x,-86,17.8},.36,.51);
        m.box(Iron,{x,-84.6,8.97},{.72,.6,17.94});
        if(i==14)continue;
        x+=3.5;
        m.box(Iron,{x,-59.45,11.69},{6.69,.46,.57});
        m.box(StripLamp,{x,-59.06,11.49},{1.66,.49,.18});
        m.box(Light,{x,-68,11.39},{2.31,.52,.42});
        m.box(Siding,{x,-59.69,10.04},{6.65,.36,3.01});
        if(i<3 || i>10){
            m.box(DustSteel,{x,-59.69,4.31},{6.68,.35,8.62});
            for(int k=0;k<12;k++)m.box(Iron,{x,-59.49,.44+k*.67},{6.54,.13,.044});
            m.box(Yellow,{x,-59.46,1.221},{6.49,.2,.18});
        }else{
            m.box(Seal,{x,-84.8,5.49},{6.32,.73,10.94});
            m.box(Brick,{x,-83.67,2.81},{5.66,1.66,4.82});
            m.box(HotSteel,{x,-82.77,2.87},{4.72,.39,1.48});
            for(int k=0;k<3;k++)m.box(Iron,{x,-82.47,3.08+k*.44},{4.55,.29,.19});
            for(int k=0;k<6;k++)m.box(DustSteel,{x,-79.3+k*3.,1.07},{4.8,1.14,2.08});
        }
    }
    // Walkway on brackets with a continuous fall guard and utility pipes.
    m.box(Iron,{0,-58.89,13.14},{98,1.9,.15});
    guards(m,{-49,-58,13.23},{49,-58,13.23},53);
    for(int i=0;i<=14;i++){
        double x=-49+i*7.;
        m.beam(Iron,{x,-59.44,11.51},{x,-58.1,13.08},.087,.12);
    }
    for(double h:{8.56,9.54,9.97})m.tube(Alloy,{-49.21,-59.13,h},{49.2,-59.13,h},h<9?.29:.113);
    m.box(Seal,{0,-59.03,15.98},{17.67,.42,3.85});
    m.decal(MillSign,{8.73,-58.802,17.81},{8.73,-58.802,14.15},{-8.73,-58.802,14.15},{-8.73,-58.802,17.81},0,0,1,1);
}

void yard(Model& m,int level){
    m.box(Concrete,{0,-70,-.39},{152,92,.78});
    m.box(Asphalt,{0,-30,.016},{151,8,.04});
    for(int i=-7;i<=7;i++){
        double x=i*10.;
        m.box(Linen,{x,-30,.048},{4.5,.094,.018});
        for(double y:{-34.,-26.1}){
            m.box(Concrete,{x,y,.125},{9.97,.23,.25});
        }
    }
    for(int sign:{-1,1}){
        m.box(Yellow,{0,-30+sign*3.21,.043},{151,.134,.01});
        for(int i=0;i<14;i++){
            m.box(Yellow,{sign*(50+i*.47),-32,.041},{.27,3.57,.014});
        }
        for(double y:{-52.,-36.}){
            m.box(Concrete,{sign*63.,y,2.25},{18.71,1.,4.5});
            m.box(Yellow,{sign*63.,y,4.17},{18.76,1.09,.24});
        }
    }
    // Two crane runways span the rail and loading courts.
    for(double y:{-37.,-55.}){
        m.box(Iron,{0,y,10.73},{99,.94,.74});
        m.box(Hoist,{0,y,10.47},{99,1.12,.21});
        m.box(Alloy,{0,y,11.18},{99,.197,.17});
        for(int n=0;n<=8;n++){
            double x=-48+n*12;
            m.box(Concrete,{x,y,.41},{1.52,1.69,.81});
            m.box(DustSteel,{x,y,5.59},{.61,.61,10.41});
            for(int d:{-1,1}){
                m.box(Iron,{x+d*.36,y,5.59},{.173,.81,10.41});
                m.beam(Iron,{x,y,7.45},{x+d*3.17,y,10.37},.27,.34);
            }
            m.box(Hoist,{x,y,1.86},{1.01,.83,2.31});
            m.box(Seal,{x,y,1.93},{1.03,.84,.34});
            m.box(Light,{x,y+.42,9.82},{.83,.46,.2});
        }
    }
    // Paired roller beds run between the furnaces and the crane. Each
    // lifted slab crosses to the inner bed for cooling inside the hall.
    for(int i=0;i<level;i++){
        for(double bay:{17.5,3.5}){
            double x=i?-bay:bay;
            m.box(Rust,{x,-57,1.13},{4.5,29,2.24});
            for(int j=0;j<26;j++){
                double y=-70+j*1.06;
                m.tube(Alloy,{x-2.16,y,2.28},{x+2.16,y,2.28},.295,9);
            }
            for(int side:{-1,1})m.box(Hoist,{x+side*2.3,-57,2.27},{.22,29.2,.76});
        }
        furnace(m,i?-60.5:60.5,i?-1:1);
    }
    for(int j=0;j<7;j++){
        double x=-39.65+j*13.06;
        m.tube(Siding,{x,-104,.21},{x,-104,13.22},5.72,18);
        for(double z:{.39,6.27,13.13})m.tube(DustSteel,{x,-104,z},{x,-104,z+.31},5.86,18);
        m.tube(Iron,{x,-104,13.14},{x,-104,15.78},.65);
        m.tube(Alloy,{x,-104,15.76},{x,-95.5,15.76},.53);
    }
    m.tube(DustSteel,{-42,-95.5,15.79},{42,-95.5,15.79},.85);
    for(int n=-4;n<=4;n++)m.box(Iron,{n*10.,-95.5,7.59},{.47,.52,15.24});
}

void bridge(Model& m){
    for(int side:{-1,1}){
        double x=1.99*side;
        m.box(Hoist,{x,0,.95},{.96,19.95,1.56});
        m.box(DustSteel,{x,0,1.79},{.33,20.14,.19});
        guards(m,{x+side*.35,-9.72,1.87},{x+side*.35,9.72,1.87},9);
        for(int i=-5;i<=5;i++)m.box(Iron,{x,1.83*i,1.04},{1.04,.14,1.24});
        m.box(Iron,{0,side*8.96,.43},{6.61,1.64,.81});
        m.box(Hoist,{0,side*9.82,.57},{6.77,.33,.93});
    }
    m.box(Hoist,{1.86,6.15,-1.53},{2.06,2.82,2.96});
    m.box(MillGlass,{1.86,6.15,-1.46},{2.12,2.87,1.63});
    m.box(Iron,{1.86,6.15,.02},{2.46,3.23,.23});
    m.box(RedLight,{1.86,9.61,1.98},{.19,.19,.49});
}
}

Model buildSteelworks(int level,int assembly){
    Model m;
    switch(assembly){
        case 0:shed(m);yard(m,level);break;
        case 1:bridge(m);break;
        case 2:
            m.box(Hoist,{0,0,.21},{4.92,2.6,.53});
            m.tube(DustSteel,{-1.39,0,.8},{1.41,0,.8},.46);
            for(int i:{-1,1})m.box(Seal,{i*1.83,0,.8},{.5,1.45,1.52});
            break;
        case 3:
            m.box(Iron,{0,0,.11},{3.14,1.76,.22});
            m.box(Hoist,{0,0,.57},{2.12,1.43,.69});
            for(int i:{-1,1})m.box(Seal,{i*1.14,0,.51},{.18,1.91,.69});
            break;
        case 4:
            m.box(Blue,{0,0,1.25},{5.97,2.48,2.49});
            for(double sign:{-1.,1.}){
                for(int i=-10;i<=10;i++)m.box(Blue,{i*.27,sign*1.25,1.23},{.14,.13,2.24});
                m.box(Zinc,{sign*2.941,0,1.25},{.17,2.58,2.51});
                m.box(Seal,{sign*3.043,0,1.25},{.047,.071,2.41});
                for(double y:{-.87,-.42,.42,.87})m.box(Iron,{sign*3.078,y,1.24},{.06,.057,2.29});
                m.box(Linen,{0,sign*1.32,1.93},{4.68,.035,.22});
            }
            break;
        case 5:
            for(int i=0;i<4;i++){
                m.tube(DustSteel,{i*2.86-4.29,-.92,1.46},{i*2.86-4.29,.92,1.46},1.39,18);
                m.tube(Seal,{i*2.86-4.29,-.95,1.46},{i*2.86-4.29,.95,1.46},.49,14);
            }
            break;
        case 6:
            m.box(HotSteel,{0,0,0},{2.71,7.91,.35});
            break;
    }
    return m;
}
}
