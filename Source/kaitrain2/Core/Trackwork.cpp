#include "Geometry.h"

namespace rail {
// Metres. Approximate JIS 60 kg section, with the contact patch at Z = 0.
// Use one swept strip per facet so that rails meet at the chunk boundary.
void railHead(Model& m,const Frame& a,const Frame& b,double y){
    auto strip=[&](Surface material,double u,double h,double v,double k){
        m.quad(material,a.point({0,y+u,h}),b.point({0,y+u,h}),
            b.point({0,y+v,k}),a.point({0,y+v,k}));
    };
    strip(RailCrown,-.023,0,.023,0);
    for(int side:{-1,1}){
        auto face=[&](Surface material,double u,double h,double v,double k){
            if(side==1)strip(material,u,h,v,k);
            else strip(material,-v,k,-u,h);
        };
        face(RailCrown,.023,0,.0325,-.008);
        face(RailWeb,.0325,-.008,.0325,-.041);
        face(RailWeb,.0325,-.041,.00825,-.053);
        face(RailWeb,.00825,-.053,.00825,-.144);
        face(RailWeb,.00825,-.144,.0725,-.161);
        face(RailWeb,.0725,-.161,.0725,-.174);
    }
    strip(RailWeb,.0725,-.174,-.0725,-.174);
}

void concreteTie(Model& m,const Frame& f){
    // Splay the two flanks and recess the middle of each concrete sleeper.
    // Its hidden base extends down into the loose stone between the rails.
    constexpr double cuts[][3]={
        {-1.27,.084,-.211},{-1.161,.113,-.191},{-.523,.113,-.191},
        {-.305,.097,-.216},{.305,.097,-.216},{.523,.113,-.191},
        {1.161,.113,-.191},{1.27,.084,-.211}};
    auto section=[&](int i,int side,bool top){
        auto& c=cuts[i];
        return f.point({side*(top?c[1]:.139),c[0],top?c[2]:-.293});
    };
    for(int i=0;i<7;i++){
        m.decal(Sleeper,section(i,-1,true),section(i,1,true),section(i+1,1,true),section(i+1,-1,true),
            cuts[i][0],0,cuts[i+1][0],.21);
        for(int side:{-1,1}){
            int a=side>0?i:i+1,b=side>0?i+1:i;
            m.decal(Sleeper,section(a,side,true),section(a,side,false),
                section(b,side,false),section(b,side,true),cuts[a][0],0,cuts[b][0],-.11);
        }
    }
    for(int j:{0,7}){
        int side=j?-1:1;
        m.quad(Sleeper,section(j,-side,false),section(j,side,false),section(j,side,true),section(j,-side,true));
    }
    railSeats(m,f);
}

void railSeats(Model& m,const Frame& f,bool dual){
    for(double y:{-.75,.75,innerRail}){
        if(y==innerRail&&!dual)continue;
        m.beam(Iron,f.point({0,y-.153,-.182}),f.point({0,y+.153,-.182}),.188,.018);
    }
}

// One reusable assembly per gauge arrangement. The stacked springs,
// insulator and nut stay below the running surface on each side.
Model buildFastening(bool dual){
    Model m;
    for(double y:{-.75,.75,innerRail}){
        if(y==innerRail&&!dual)continue;
        for(int side:{-1,1}){
            auto p=[&](double d,double z){return V{0,y+d*side,z};};
            m.beam(Seal,p(.072,-.159),p(.168,-.159),.145,.027);
            m.beam(Rust,p(.155,-.172),p(.183,-.172),.138,.042);
            m.beam(Iron,p(.053,-.154),p(.107,-.125),.128,.016);
            m.beam(Iron,p(.102,-.125),p(.17,-.146),.128,.018);
            m.beam(Rust,p(.058,-.14),p(.107,-.114),.103,.009);
            m.beam(Rust,p(.104,-.114),p(.165,-.133),.103,.009);
            m.tube(Iron,p(.108,-.114),p(.108,-.105),.037,10);
            m.tube(Alloy,p(.108,-.106),p(.108,-.083),.026,6);
            m.tube(Rust,p(.108,-.085),p(.108,-.078),.014,7);
        }
    }
    return m;
}
}
