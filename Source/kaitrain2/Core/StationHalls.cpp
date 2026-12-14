#include "StationHalls.h"
#include "Geometry.h"

namespace rail {
// Selected short-ride terminals. Both ends use the same city key when
// riding a different service or boarding for the journey back.
Hall stationHall(std::string_view city){
    if(city=="Tokyo")return Hall::Ironwork;
    if(city=="Osaka")return Hall::Sloping;
    if(city=="Asahikawa")return Hall::Branches;
    if(city=="Kochi")return Hall::Cedar;
    if(city=="Nagasaki")return Hall::Twin;
    if(city=="Sapporo")return Hall::Covered;
    if(city=="Shibecha")return Hall::Shelter;
    return Hall::Standard;
}

// The 112 m hall fits on the level station tangent. The two column lines
// clear the overhead line masts and stand inside the roadside cabinets.
// Leave the central platform free for the station furniture and boarding.
void hallBay(Model& m,const Frame& f,Hall hall,int bay){
    const bool open=hall==Hall::Ironwork, cedar=hall==Hall::Cedar;
    const bool branches=hall==Hall::Branches, twin=hall==Hall::Twin;
    const bool covered=hall==Hall::Covered;
    constexpr int panels=16;
    auto p=[&](double x,double y,double z){return f.point({x,y,z});};
    auto roof=[&](int i,double x=0.,double lift=0.){
        const double u=double(i)/panels;
        double z=9.36;
        if(hall==Hall::Sloping)z=10.8+u*5.4;
        if(branches)z=11.94-1.28*std::abs(2*u-1.);
        if(cedar)z=9.43+4.26*std::sin(u*pi);
        if(twin)z=9.6+2.44*std::abs(std::sin(u*2*pi));
        return p(x,28*u-8,z+lift);
    };
    const Surface rib=cedar?Timber:(branches||twin)?Linen:open?Girder:Iron;
    for(int side:{-1,1}){
        const double y=6.+14.*side;
        auto column=[&](double x){
            auto end=roof(side>0?panels:0,x);
            auto outside=[&](int leg){return (x==8. && leg>0)||(bay==0 && leg<0);};
            m.beam(Concrete,p(x,y,-1.05),p(x,y,1.2),.67,.73);
            if(open){
                // Early riveted brackets and cast-iron capitals on the open platforms.
                m.tube(Girder,p(x,y,1.18),end,.203,10);
                for(double z:{1.22,7.84,8.17,9.13})
                    m.beam(Girder,p(x,y,z),p(x,y,z+.14),.56,.54);
                for(int leg:{-1,1}){
                    if(outside(leg))continue;
                    m.beam(Girder,p(x,y,7.96),p(x+leg*1.39,y,9.37),.123,.123);
                }
            }else if(branches){
                // A branching steel tree fans along both edges of the glass roof.
                for(int dir:{-1,1}){
                    if(outside(dir))continue;
                    m.beam(Linen,p(x,y,1.17),p(x+dir*1.93,y,6.61),.37,.32);
                    m.beam(Linen,p(x+dir*1.93,y,6.43),p(x+dir*4,y,10.77),.31,.27);
                    m.beam(Linen,p(x+dir*1.93,y,6.47),end,.24,.22);
                }
            }else{
                m.beam(covered?Concrete:rib,p(x,y,1.18),end,.48,.5);
                if(cedar)for(int dir:{-1,1}){
                    if(outside(dir))continue;
                    m.beam(Oak,p(x,y,5.2),p(x+dir*3.95,y,9.47),.284,.34);
                }
            }
        };
        column(0.);
        if(bay==13)column(8.);
        m.beam(rib,roof(side>0?panels:0),roof(side>0?panels:0,8),.35,.42);
        if(covered||branches){
            const double top=covered?8.98:9.62;
            m.beam(rib,p(0,y,4.6),p(8,y,4.6),.16,.21);
            m.quad(Glazing,p(0,y,4.6),p(8,y,4.6),p(8,y,top),p(0,y,top));
            for(double x:{2.,4.,6.})m.beam(Alloy,p(x,y,4.6),p(x,y,top),.081,.081);
        }
    }
    if(covered){
        m.quad(Roof,roof(0,0,.3),roof(0,8,.3),roof(panels,8,.3),roof(panels,0,.3));
        m.beam(Concrete,roof(0),roof(panels),.63,.83);
        if(bay==13)m.beam(Concrete,roof(0,8),roof(panels,8),.63,.83);
        for(int i=1;i<panels;i+=2){
            m.beam(Alloy,roof(i),roof(i,8),.21,.38);
            m.beam(Light,roof(i,.75,-.27),roof(i,7.25,-.27),.142,.056);
        }
        return;
    }
    const double depth=cedar?.62:open?.86:1.04;
    for(int i=0;i<panels;i++){
        auto truss=[&](double x){
            m.beam(rib,roof(i,x),roof(i+1,x),cedar?.445:.211,cedar?.56:.235);
            if(cedar)return;
            m.beam(rib,roof(i,x,depth),roof(i+1,x,depth),.167,.186);
            m.beam(open?Girder:Zinc,roof(i,x,i%2?depth:0),roof(i+1,x,i%2?0:depth),.109,.108);
        };
        truss(0);
        if(bay==13)truss(8);
        if(open)continue;
        m.beam(cedar?Oak:Zinc,roof(i,0,depth),roof(i,8,depth),.147,.182);
        const Surface panel=cedar?Oak:i%3==1?Glazing:twin?Linen:Zinc;
        const double top=depth+.067;
        m.quad(panel,roof(i,0,top),roof(i,8,top),roof(i+1,8,top),roof(i+1,0,top));
        if(i%4==2)m.beam(Light,roof(i,.86,-.15),roof(i,7.14,-.15),.1,.076);
        if(cedar){
            m.beam(Timber,roof(i,4),roof(i+1,4),.276,.41);
            m.beam(Alloy,roof(i,0,.36),roof(i+1,4,.36),.075,.078);
        }
    }
}

// A narrow maintenance stair, a closed gate and guard rails break up
// the slab end seen on approach. Everything stays behind the edge strip.
void platformEnd(Model& m,const Frame& f,int outward){
    auto p=[&](double x,double y,double z){return f.point({x*outward,y,z});};
    constexpr double from=3.58,to=5.31;
    for(int i=0;i<12;i++){
        const double x=i*.294, z=platform-.18*(i+1);
        m.beam(Concrete,p(x,(from+to)/2,z-.125),p(x+.294,(from+to)/2,z-.125),1.84,.25);
        m.beam(Alloy,p(x+.272,from,z),p(x+.272,to,z),.047,.025);
        if(i%4==0)for(double y:{from,to})
            m.beam(Iron,p(x,y,z-.14),p(x,y,z+1.23),.081,.081);
    }
    for(double y:{from,to})for(double z:{1.85,2.37})
        m.beam(Iron,p(0,y,z),p(3.52,y,z-2.15),.063,.061);
    for(double y:{2.22,from,to,6.38})
        m.beam(Zinc,p(-.11,y,1.24),p(-.11,y,2.51),.093,.089);
    for(double z:{1.68,2.056,2.437}){
        m.beam(Iron,p(-.11,2.22,z),p(-.11,6.38,z),.08,.075);
        m.beam(Yellow,p(-.11,from,z),p(-.11,to,z),.102,.094);
    }
    m.beam(Yellow,p(.013,2.22,1.16),p(.013,from,1.16),.04,.129);
    m.beam(Iron,p(.013,5.32,.65),p(.013,6.39,.65),.052,.22);
}
}
