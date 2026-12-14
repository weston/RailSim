#include "Geometry.h"

namespace rail {
namespace {
constexpr double road=11.91, halfGauge=1.067/2.;

// Static scenery at Shin-Yatsushiro. Each end of the train has a high
// windscreen above a pair of central lamps and two on the shoulders.
void cab(Model& m,const Frame& end){
    auto p=[&](double x,double y,double z){return end.point({x,y,z});};
    struct Section{double x,z,w;};
    const Section shape[]={{6.98,.35,.89},{7.73,1.23,1.27},{7.44,2.42,1.3},
                           {6.87,3.32,1.22},{6.56,3.57,.95}};
    for(int j=0;j<4;j++){
        const auto a=shape[j],b=shape[j+1];
        auto skin=j==2?Seal:j==0?Iron:Alloy;
        m.quad(skin,p(a.x,-a.w,a.z),p(a.x,a.w,a.z),p(b.x,b.w,b.z),p(b.x,-b.w,b.z));
        for(double d:{-1.,1.}){
            auto s=a,t=b;
            if(d<0.)std::swap(s,t);
            m.quad(j?Iron:Seal,p(s.x,d*s.w,s.z),p(5.66,d*1.43,s.z),
                               p(5.66,d*1.43,t.z),p(t.x,d*t.w,t.z));
        }
    }
    m.quad(Iron,p(5.66,-1.43,3.57),p(6.56,-.95,3.57),p(6.56,.95,3.57),p(5.66,1.43,3.57));
    m.beam(Zinc,p(6.89,0,3.32),p(7.47,0,2.42),.07,.065);
    m.beam(Seal,p(7.7,0,1.04),p(7.86,0,1.04),1.98,.29);
    for(double d:{-1.,1.}){
        m.beam(StripLamp,p(7.65,d*.21,1.52),p(7.76,d*.21,1.52),.21,.19);
        m.beam(StripLamp,p(7.5,d*.83,1.69),p(7.68,d*.83,1.69),.19,.19);
        m.beam(Seal,p(5.67,d*1.44,2.86),p(6.71,d*1.29,2.86),.068,.76);
    }
}

// A carriage belongs to the bay at its centre. Its two bogies sit on the
// actual eight-metre rail chords to either side, even across a cell seam.
void carriageAt(Model& m,const Frame& a,const Frame& b,const Frame& c,int index,int cars){
    const auto centre=b.point({0,road,0});
    auto bogie=[&](const Frame& f){return centre+(f.point({0,road,0})-centre)*.67;};
    const auto start=bogie(a),end=bogie(c);
    const auto along=(end-start).unit();
    const V up{0,0,1};
    const Frame body{(start+end)*.5,along,up.cross(along),up};
    auto p=[&](double x,double y,double z){return body.point({x,y,z});};
    const bool first=index==0,last=index+1==cars;
    const double lo=first?-5.67:-7.77,hi=last?5.67:7.77;
    m.beam(Seal,p(lo,0,.76),p(hi,0,.76),2.55,.53);
    m.beam(Iron,p(lo,0,2.16),p(hi,0,2.16),2.86,2.8);
    m.beam(Alloy,p(lo,0,3.64),p(hi,0,3.64),2.39,.23);
    m.beam(Alloy,p(-2.8,0,3.83),p(2.8,0,3.83),1.72,.28);
    if(!last)m.beam(Seal,p(7.71,0,2.19),p(8.33,0,2.19),1.95,2.45);
    for(double d:{-1.,1.}){
        m.beam(Zinc,p(lo,d*1.43,1.4),p(hi,d*1.43,1.4),.033,.069);
        for(int k=-2;k<=2;k++)
            m.beam(Seal,p(2.06*k-.91,d*1.437,2.42),p(2.06*k+.91,d*1.437,2.42),.046,.86);
        for(double door:{-6.12,6.12}){
            if(door<lo||door>hi)continue;
            m.beam(Alloy,p(door-.57,d*1.44,2.31),p(door+.57,d*1.44,2.31),.083,2.12);
            m.beam(Seal,p(door-.32,d*1.49,2.47),p(door+.32,d*1.49,2.47),.04,.97);
        }
        for(const auto& endFrame:{a,c}){
            const auto left=body.left;
            const auto truck=bogie(endFrame)+left*(d*halfGauge);
            const auto axle=(endFrame.point({0,road,0})-centre).unit();
            for(double alongRail:{-.92,.92}){
                const auto hub=truck+up*.41+axle*alongRail;
                m.tube(Seal,hub-left*.08,hub+left*.08,.41,8);
            }
            m.beam(Iron,truck-axle+up*.4,truck+axle+up*.4,.29,.25);
        }
    }
    if(first)cab(m,{body.origin,body.forward*(-1),body.left*(-1),up});
    if(last)cab(m,body);
}

}

// Tsubame and the Relay Tsubame used opposite faces of one island.
// Leave a clear bay at each buffer stop on the conventional gauge road.
void buildRelayBay(Model& m,const Frame& a,const Frame& b,const Frame& c,int bay,int count){
    auto strip=[&](Surface skin,double y,double z,double width,double height){
        m.beam(skin,a.point({0,y,z}),b.point({0,y,z}),width,height);
    };
    strip(Concrete,road,-.64,3.78,.934);
    for(double d:{-halfGauge,halfGauge})railHead(m,a,b,road+d);
    strip(Iron,road,5.16,.05,.05);
    if(bay%4==0){
        m.beam(Zinc,a.point({0,14.04,-1.}),a.point({0,14.04,5.62}),.17,.17);
        m.beam(Iron,a.point({0,14.04,5.51}),a.point({0,11.49,5.51}),.115,.112);
        m.beam(Iron,a.point({0,road,5.51}),a.point({0,road,5.16}),.06,.06);
    }
    if(bay==0||bay+1==count){
        const auto& edge=bay==0?a:b;
        const double x=bay==0?1.:-1.;
        for(double d:{-halfGauge,halfGauge})
            m.beam(Iron,edge.point({x,road+d,0}),edge.point({0,road+d,.95}),.16,.18);
        m.beam(Carmine,edge.point({0,road-.98,.95}),edge.point({0,road+.98,.95}),.27,.28);
    }
    const int cars=std::min(6,(count-2)/2);
    const int start=(count-2*cars)/2;
    const int offset=bay-start;
    if(offset>=0&&offset<2*cars&&offset%2==0)carriageAt(m,a,b,c,offset/2,cars);
}
}
