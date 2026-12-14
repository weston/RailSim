#include "Corridor.h"
#include "Geometry.h"

namespace rail {
// The running rail remains unbroken. Fit the rubber panels around it,
// sampling each rail independently at both sides of the road. On the
// shortest Hanwa tickets the far line can still be spreading out here.
void buildCrossing(Model& m,const Corridor& line,int segment){
    const auto cell=line.section(segment);
    const double s=160.*segment+cell.crossing;
    const double half=cell.footpath?1.57:3.24;
    const auto f=track(s,&line);
    const auto mid=f.point({0,line.trackSpacing(s)*.5,0});
    const auto flat=f.left.cross({0,0,1});
    auto p=[&](double x,double y,double z){return mid+flat*x+f.left*y+V{0,0,z};};
    struct Edge {V a,b;};
    auto panel=[&](Surface surface,Edge from,Edge to){
        m.decal(surface,from.a,from.b,to.b,to.a,0,0,2,1);
    };
    auto rail=[&](int i,double y){
        auto edge=[&](double t){
            const auto a=track(t,&line);
            return a.point({0,(i?line.trackSpacing(t):0.)+y,-.031});
        };
        return Edge{edge(s-half),edge(s+half)};
    };
    auto row=[&](double y,double z){return Edge{p(-half,y,z),p(half,y,z)};};
    const double apron=line.tracks==1?4.2:7.8;
    auto prev=row(-apron,-.069);
    for(int i=0;i<line.tracks;i++){
        panel(Concrete,prev,rail(i,-1.22));
        panel(Rubber,rail(i,-1.22),rail(i,-.831));
        panel(Rubber,rail(i,-.614),rail(i,-.46));
        panel(Concrete,rail(i,-.46),rail(i,.46));
        panel(Rubber,rail(i,.46),rail(i,.614));
        panel(Rubber,rail(i,.831),rail(i,1.22));
        prev=rail(i,1.22);
    }
    panel(Concrete,prev,row(apron,-.069));

    // Carry the level pad on to the stop lines, then descend into the
    // fields. The shrine path has steps on its western approach.
    for(int side:{-1,1}){
        const bool steps=cell.footpath&&side==(line.returning?1:-1);
        auto ramp=[&](double d,double z,double e,double h){
            auto a=row(side*d,z),b=row(side*e,h);
            if(side>0)panel(Asphalt,a,b);
            else panel(Asphalt,b,a);
            for(int sign:{-1,1}){
                const double x=sign*half;
                auto q=[&](double inward,double lift){
                    return Edge{p(x-sign*inward,side*d,z+lift),p(x-sign*inward,side*e,h+lift)};
                };
                auto outside=q(0,0),bottom=q(-2.29,-1.24);
                m.quad(Bank,outside.a,outside.b,bottom.b,bottom.a);
                auto l=q(.14,.014),r=q(.27,.014);
                m.quad(cell.footpath?Yellow:Linen,l.a,l.b,r.b,r.a);
            }
        };
        if(steps)ramp(apron,-.069,11.61,-.069);
        else{
            ramp(apron,-.069,23.,-.069);
            ramp(23.,-.069,41.,-.86);
            ramp(41.,-.86,61.,-.86);
            ramp(61.,-.86,72.,-1.14);
        }
        if(!cell.footpath){
            const double y=side*(line.tracks==1?6.77:11.57);
            m.quad(Linen,p(side*.13,y,-.045),p(side*2.95,y,-.045),
                   p(side*2.95,y+.29*side,-.045),p(side*.13,y+.29*side,-.045));
        }
    }
}
}
