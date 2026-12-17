#include "Corridor.h"
#include "Geometry.h"

namespace rail {
// Direct fixation keeps the familiar concrete sleeper on a narrow raised
// plinth. The old wood ties on the open Hokkaido stretches are rectangular.
void supportTie(Model& m,const Frame& f,Bed bed){
    if(slab(bed))railSeats(m,f,bed==Bed::DualGauge);
    else if(bed==Bed::Timber){
        // Use the longitudinal axis for the bevel, so the top of the
        // wood follows the grade just like the instanced casting.
        m.beam(Timber,f.point({-.108,0,-.268}),f.point({.108,0,-.268}),2.44,.154);
        railSeats(m,f);
    }else concreteTie(m,f);
}

// A single casting per pattern, instanced every five metres on both tracks.
// The two wells in a frame slab expose the foundation below. The eight
// independent pairs of rail seats follow the running curves above the slab.
void trackPanel(Model& m,const Frame& f,bool openings){
    constexpr double edge=1.19, half=2.45, floor=-.421;
    auto p=[&](double x,double y,double z=-.191){return f.point({x,y,z});};
    auto face=[&](double a,double b,double c,double d){
        m.decal(Sleeper,p(a,c),p(b,c),p(b,d),p(a,d),c,a+2.5,d,b+2.5);
    };
    auto wall=[&](double x,double y,double a,double b){
        m.decal(Sleeper,p(x,y),p(x,y,floor),p(a,b,floor),p(a,b),y,-.01,b,-.23);
    };
    for(int d:{-1,1}){
        face(-half*d,half*d,.42*d,edge*d);
        wall(half*d,edge*d,-half*d,edge*d);
        wall(half*d,-edge*d,half*d,edge*d);
    }
    if(openings){
        face(-.29,.29,-.42,.42);
        for(int d:{-1,1}){
            const double a=.29*d,b=1.98*d;
            face(b,d*half,-.42*d,.42*d);
            wall(b,-.42*d,a,-.42*d);
            wall(b,.42*d,b,-.42*d);
            wall(a,.42*d,b,.42*d);
            wall(a,-.42*d,a,.42*d);
        }
    }else face(-half,half,-.42,.42);

    // Upstand and a narrow reveal around the circular cover at the joint.
    // Its other half belongs to the previous slab, even at a cell boundary.
    for(int d:{-1,1}){
        const auto hub=p(2.5*d,0,-.176);
        auto rim=[&](int i,double r,double z){
            const double t=pi*(i/12.-.5);
            return p((2.5-r*std::cos(t))*d,-d*r*std::sin(t),z);
        };
        for(int i=0;i<12;i++){
            const V a=rim(i,.219,-.176),b=rim(i+1,.219,-.176);
            const V c=rim(i,.255,-.185),e=rim(i+1,.255,-.185);
            m.decal(Sleeper,hub,a,b,b,0,.2,.2,.42);
            m.decal(Sleeper,a,c,e,b,0,-.11,.3,-.04);
            m.decal(Sleeper,c,rim(i,.255,floor),rim(i+1,.255,floor),e,0,-.02,.2,-.1);
        }
    }
}

// A low foundation and its dark drainage groove. Build it with the native
// rail sections so the shoulders follow grades and the diverging line.
void foundationStrip(Model& m,const Frame& a,const Frame& b,Bed bed){
    const bool direct=bed==Bed::Direct;
    const double h=direct?-.27:-.405;
    const double width=direct?1.43:1.26;
    auto band=[&](Surface material,double y,double z,double v,double w){
        m.quad(material,a.point({0,y,z}),b.point({0,y,z}),b.point({0,v,w}),a.point({0,v,w}));
    };
    band(direct?Gravel:Concrete,-width,h,width,h);
    for(int side:{-1,1}){
        auto strip=[&](Surface material,double y,double z,double v,double w){
            if(side>0)band(material,y,z,v,w);
            else band(material,-v,w,-y,z);
        };
        if(direct){
            strip(Concrete,width,h,width,-.225);
            strip(Concrete,width,-.225,1.59,-.225);
        }
        const double lip=direct?1.59:width;
        strip(Concrete,lip,direct?-.225:h,lip,-.593);
        strip(Concrete,lip,-.593,1.83,-.593);
        strip(Iron,1.83,-.593,1.93,-.593);
        strip(Concrete,1.93,-.593,2.08,-.593);
        strip(Concrete,2.08,-.593,2.08,-.963);
    }
}

// One continuous base under both lines and their drains. Even when the
// running lines open out at a platform there must be no turf between
// rails. Bridges and tunnels already supply their own concrete decks.
void formationDeck(Model& m,const Corridor& line,int segment){
    constexpr double edge=5.22;
    for(int i=0;i<160;i+=8){
        const double s=segment*160.+i;
        const auto a=track(s,&line),b=track(s+8,&line);
        const double first=line.trackSpacing(s),last=line.trackSpacing(s+8);
        auto p=[&](double y,double z){return a.point({0,y,z});};
        auto q=[&](double y,double z){return b.point({0,y,z});};
        m.quad(Concrete,p(-edge,-.76),q(-edge,-.76),q(last+edge,-.76),p(first+edge,-.76));
        // Covered cable ducts follow each track through the transition.
        // Keep the path between the duct and pole foundations unobstructed.
        for(int side:{-1,1}){
            const double l=side<0?0.:first,r=side<0?0.:last;
            const double y=l+side*edge,v=r+side*edge;
            m.quad(Concrete,p(y,-.76),q(v,-.76),q(v,-.99),p(y,-.99));
            const double from=l+side*2.81,to=r+side*2.81;
            m.beam(Concrete,p(from,-.663),q(to,-.663),.66,.212);
            m.beam(Iron,p(from-.33,-.552),p(from+.33,-.552),.049,.017);
        }
        if(i==0||i==152){
            const auto next=line.section(segment+(i?1:-1));
            if(!next.structure&&(slab(next.bed)||next.bed==Bed::Direct))continue;
            const auto& f=i==0?a:b;
            const double pad=i==0?first:last;
            auto end=[&](double y,double z){return f.point({0,y,z});};
            m.quad(Concrete,end(-edge,-.76),end(pad+edge,-.76),end(pad+edge,-.99),end(-edge,-.99));
        }
    }
}
}
