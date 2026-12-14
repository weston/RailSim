#include "Geometry.h"
#include <algorithm>

namespace rail {
namespace {
void shipHull(Model& m,bool ferry){
    const double length=ferry?38:53;
    const double width=ferry?7.6:9.2;
    const double z=ferry?3.41:4.8;
    auto point=[&](double u,int side,int belt){
        const bool bow=u>=0;
        const double end=std::abs(u);
        const double flare=ferry?.34:bow?.96:.3;
        const double section=std::max(0.,1.-flare*std::pow(end,ferry?10.:bow?4.6:8));
        const double surge=std::pow(end,6.);
        switch(belt){
            case 0:return V{length*u*.91,width*side*section*.69,-3.9};
            case 1:return V{length*u*.96,width*side*section*.92,.33};
            case 2:return V{length*u*.985,width*side*section*.973,.87};
            default:return V{length*u,width*side*section,z+(ferry?.06:bow?2.1:.49)*surge};
        }
    };
    auto skin=[&](V a,V b,V c,V d,int belt){
        m.quad(belt==0?Brick:belt==1?Seal:ferry?Linen:Blue,a,b,c,d);
    };
    for(int i=0;i<36;i++){
        double a=(i-18)/18.,b=(i-17)/18.;
        for(int y:{-1,1}){
            for(int j=0;j<3;j++){
                auto p=point(a,y,j),q=point(b,y,j),r=point(b,y,j+1),s=point(a,y,j+1);
                if(y==1)skin(q,p,s,r,j);else skin(p,q,r,s,j);
            }
            m.beam(Iron,point(a,y,3),point(b,y,3),.16,.22);
        }
        m.quad(Catwalk,point(a,-1,3),point(b,-1,3),point(b,1,3),point(a,1,3));
    }
    for(int x:{-1,1})for(int j=0;j<3;j++)
        skin(point(x,-x,j),point(x,x,j),point(x,x,j+1),point(x,-x,j+1),j);
}

void railings(Model& m,V start,V end,int count){
    for(int i=0;i<=count;i++){
        auto p=start+(end-start)*(double(i)/count);
        m.beam(Linen,p,p+V{0,0,1.06},.066,.069);
    }
    for(double z:{.55,1.02})m.beam(Linen,start+V{0,0,z},end+V{0,0,z},.068,.077);
}

void aerial(Model& m,V base){
    auto p=[base](double z){return base+V{0,0,z};};
    m.tube(Linen,base,p(7.2),.142,8);
    for(int i:{-1,1}){
        m.beam(Enamel,base+V{0.,i*2.8,0},p(5.7),.052,.047);
        m.box(Linen,p(4.1)+V{0,i*1.14,0},{.25,2.31,.18});
        m.box(i>0?Beacon:DeckLamp,p(4.36)+V{0,i*2.2,0},{.26,.32,.43});
    }
    m.tube(Seal,p(5.72),p(6.28),.4,8);
    m.box(Linen,p(6.21),{.44,3.7,.29});
    m.box(DeckLamp,p(7.35),{.34,.34,.33});
}

void ferryDeck(Model& m){
    m.box(Iron,{0,0,3.6},{72.,13.49,.25});
    for(int side:{-1,1}){
        m.box(Enamel,{0,side*7.35,3.6},{58,.36,1.24});
        for(int i=-8;i<=8;i++){
            const double x=i*3.44;
            m.beam(Linen,{x,side*7.25,3.52},{x+.67*side,side*7.24,8.08},.33,.47);
            m.box(Blue,{x,side*7.47,2.67},{3.44,.3,.99});
        }
        for(int i=-10;i<=10;i++){
            m.box(Blue,{2.45*i,side*7.369,9.45},{2.12,.14,1.94});
            m.box(Iron,{2.45*i,side*7.451,10.32},{2.26,.158,.19});
            if(i%4==0)m.box(DeckLamp,{2.45*i,side*7.423,8.73},{1.87,.116,.35});
        }
        railings(m,{-29.,side*7.32,11.33},{29.,side*7.32,11.33},27);
        // Double-ended boats use a high ramp and wheelhouse at each end.
        double x=side*23.;
        m.beam(Enamel,{side*37.4,0,3.48},{side*35.64,0,8.72},10.53,.49);
        for(int i=-4;i<=4;++i){
            m.beam(BeamShadow,{side*37.68,i*1.11,3.6},{side*35.91,i*1.11,8.7},.079,.093);
            m.box(Blue,{x+side*3.93,i*1.5,13.46},{.19,1.31,1.29});
        }
        m.box(Linen,{x,0,12.55},{7.75,14.38,3.58});
        m.box(Enamel,{x,0,14.43},{8.9,15.49,.41});
        railings(m,{x+side*4.34,-7.62,14.63},{x+side*4.34,7.62,14.63},9);
        for(int y:{-1,1}){
            m.box(Blue,{x,y*7.18,13.46},{6.83,.41,1.36});
            m.tube(Hoist,{x-10*side,y*6.,12.12},{x-6*side,y*6.,12.12},.69,10);
            m.box(Linen,{x-8*side,y*6.,11.65},{4.25,1.69,.42});
        }
        aerial(m,{x,0,14.64});
    }
    m.box(Linen,{0,0,9.61},{57.78,14.71,3.27});
    m.box(Linen,{0,0,11.18},{58.24,15.29,.41});
    m.box(Blue,{0,0,11.37},{13,6,.51});
    for(int i:{-1,1}){
        m.box(Enamel,{0,i*4.35,13.05},{6.,1.49,3.62});
        m.box(Brick,{0,i*4.35,14.81},{6.,1.58,1.14});
        m.box(Seal,{0,i*4.35,15.37},{6.12,1.65,.41});
    }
}


void cargoDeck(Model& m){
    // The bays line up with the cell guides. Sparse upper tiers keep a
    // clear view from the wheelhouse down to the bow.
    constexpr Surface paint[]={Brick,Blue,Seal,Brick,Enamel,Blue,Hoist,Brick,Moss,Zinc,Blue};
    for(int bay=0;bay<10;bay++){
        const double x=-23.6+6.29*bay;
        const int across=bay==9?1:bay>=8?2:3;
        const int tiers=bay==9?2:bay==7||bay==6||bay<4?4:3;
        m.box(BeamShadow,{x,0,5.33},{6.28,across*4.95+2.45,1.01});
        for(int j=-across;j<=across;j++)for(int k=0;k<tiers;++k){
            const int seed=bay*13+(j+3)*7+k*89;
            if(k==tiers-1&&seed%5==2)continue;
            const double y=j*2.48, z=7.13+2.63*k;
            m.box(paint[seed%11],{x,y,z},{6.09,2.43,2.58});
            // Only the outside faces need to read at a distance.
            if(std::abs(j)==across){
                for(double dx:{-2.9,2.9})
                    m.box(Catwalk,{x+dx,y+(j<0?-1.21:1.21),z},{.12,.09,2.51});
                if(seed%2)m.box(Enamel,{x+1.82,y+(j<0?-1.22:1.22),z+.58},{1.44,.095,.59});
            }
        }
    }
    m.box(Linen,{-33.8,0,11.45},{11.8,13.6,13.11});
    for(int i:{-1,1}){
        railings(m,{-45.,i*8.19,5.24},{-27.,i*8.19,5.24},10);
        m.tube(Iron,{-41.8,5.*i,5.18},{-41.8,5.*i,21.41},1.37,12);
        m.tube(Brick,{-41.8,5.*i,16.14},{-41.8,5.*i,20.82},1.45,12);
        m.box(Linen,{-34.,8.16*i,18.76},{6.1,.33,2.94});
        for(int level=0;level<4;level++){
            const double z=8.+level*2.87;
            m.box(Zinc,{-33.72,i*6.42,z-1.43},{12.5,2.37,.22});
            railings(m,{-39.67,7.55*i,z-1.33},{-27.63,7.55*i,z-1.33},7);
            for(int a=-2;a<=2;a++)
                m.box((level+a)%4?Blue:DeckLamp,{-33.73+2.*a,i*6.81,z},{1.09,.21,1.03});
            for(int a=-3;a<=3;a++)
                m.box(Blue,{-27.86,a*1.87,z},{.17,1.25,.85});
        }
        m.box(Enamel,{-33.27,i*7.36,18.13},{9.,3.39,.44});
        m.box(Blue,{-34.,8.31*i,19.24},{5.88,.19,1.42});
        m.box(DeckLamp,{-28.3,i*8.49,18.44},{.37,.43,.36});
        m.tube(Hoist,{43.,i*2.13,6.44},{43.,i*2.13,7.53},.57,8);
    }
    m.box(Linen,{-33.16,0,19.37},{9.73,16.29,3.4});
    for(int i=-5;i<=5;i++)
        m.box(Blue,{-28.23,i*1.44,19.53},{.23,1.3,1.41});
    m.box(Enamel,{-33.16,0,21.11},{10.8,17.55,.52});
    railings(m,{-27.84,-8.67,21.36},{-27.84,8.67,21.36},11);
    aerial(m,{-33.4,0,21.36});
    m.tube(Enamel,{46.3,0,6.23},{46.3,0,14.72},.18,9);
    m.box(DeckLamp,{46.3,0,14.83},{.48,.48,.38});
}
}

Model buildVessel(bool ferry){
    Model m;
    shipHull(m,ferry);
    if(ferry)ferryDeck(m);else cargoDeck(m);
    return m;
}
}
