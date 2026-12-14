#include "Corridor.h"
#include "Geometry.h"
#include <algorithm>

namespace rail {
namespace {
// All masts stand inside the parapet, including on the far line. The
// outside of an elevated formation can drop nine metres in just two.
constexpr double mast=4.66;
constexpr double wire=5.3, messenger=6.64;

void foundation(Model& m,const Frame& f,double y){
    m.beam(Concrete,f.point({0,y,-1.08}),f.point({0,y,-.16}),.69,.68);
    m.beam(Iron,f.point({0,y,-.16}),f.point({0,y,-.07}),.52,.52);
}

// One lattice portal spans both tracks in the approaches to big cities.
// Keep the middle free for a platform, a train or a view of the river.
void portal(Model& m,const Frame& f,double spacing,double local){
    const double left=spacing+mast, right=-mast;
    auto p=[&](double y,double z){return f.point({0,y,z});};
    for(double y:{right,left}){
        foundation(m,f,y);
        m.beam(Zinc,p(y,-.08),p(y,8.09),.23,.25);
    }
    for(double z:{7.35,7.99})m.beam(Iron,p(right-.16,z),p(left+.16,z),.22,.093);
    const int count=2*int(std::round((left-right)/1.64));
    for(int i=0;i<count;i++){
        const double a=std::lerp(right,left,double(i)/count);
        const double b=std::lerp(right,left,double(i+1)/count);
        m.beam(Alloy,p(a,i%2?7.99:7.35),p(b,i%2?7.35:7.99),.053,.061);
    }
    const double centres[]={0.,spacing,local,spacing-local};
    for(int j=0;j<(local>=2.6?4:2);j++){
        const double y=centres[j];
        const double sign=y>=spacing*.5?1.:-1.;
        m.beam(Iron,p(y,7.39),p(y,messenger),.064,.064);
        m.beam(Iron,p(y+sign,7.39),p(y+sign,5.48),.085,.085);
        m.beam(Iron,p(y+sign,5.48),p(y,wire),.045,.052);
        for(int i=0;i<5;i++){
            const double z=6.72+i*.108;
            m.tube(Linen,p(y,z),p(y,z+.061),.114,7);
        }
    }
}

// A short cantilever over one rail pair. The Shinkansen version uses
// two hinged stays and insulators next to the concrete pole. The simple
// arm on the conventional railway has a low knee and a hanging string.
void bracket(Model& m,const Frame& f,double centre,double sign,bool express){
    auto p=[&](double y,double z){return f.point({0,centre+sign*y,z});};
    foundation(m,f,centre+sign*mast);
    m.tube(Concrete,p(mast,-.08),p(mast,express?8.24:7.54),express?.188:.148,8);
    if(express){
        for(double z:{5.18,7.38}){
            m.beam(Zinc,p(mast,z-.09),p(mast,z+.09),.428,.421);
            const auto a=p(mast,z),b=p(-.64,messenger);
            m.beam(Iron,a,b,.076,.075);
            for(int i=0;i<5;i++){
                const double t=.099+.029*i;
                m.tube(Linen,a+(b-a)*t,a+(b-a)*(t+.014),.119,6);
            }
        }
        m.beam(Zinc,p(2.92,7.14),p(2.02,5.91),.056,.061);
        m.beam(Iron,p(0,6.46),p(0,6.75),.062,.066);
        m.beam(Iron,p(1.48,6.08),p(1.48,5.66),.061,.058);
        m.beam(Iron,p(1.48,5.68),p(-.48,6.01),.065,.061);
        m.beam(Iron,p(1.48,5.68),p(.46,wire+.15),.041,.054);
        m.beam(Iron,p(.46,wire+.15),p(0,wire),.043,.049);
    }else{
        m.beam(Iron,p(mast+.28,7.13),p(-.59,7.13),.127,.168);
        m.beam(Alloy,p(mast,5.41),p(1.41,7.13),.101,.11);
        m.beam(Iron,p(0,messenger),p(0,7.13),.061,.061);
        m.beam(Zinc,p(.88,7.13),p(.88,5.57),.08,.08);
        m.beam(Iron,p(.88,5.57),p(0,wire),.052,.046);
        for(int i=0;i<4;i++){
            const double z=6.72+i*.091;
            m.tube(Linen,p(0,z),p(0,z+.047),.115,7);
        }
    }
}

void support(Model& m,const Corridor& line,double s,Contact kind){
    const auto f=track(s,&line);
    if(line.tracks==2){
        const double spacing=line.trackSpacing(s);
        if(kind==Contact::Truss)portal(m,f,spacing,line.localOffset(s));
        else for(double y:{0.,spacing})bracket(m,f,y,y?1.:-1.,kind==Contact::Express);
        return;
    }
    // The terminal platform is always on the left of the player. On
    // open single track the poles keep the same geographic side.
    const auto platform=[&](double stop){return s>=stop-line.platformReach-1&&s<=stop+13;};
    const double side=line.returning&&!platform(0)&&!platform(line.distance)?1.:-1.;
    bracket(m,f,0,side,false);
    if(line.loop&&line.localOffset(s)>0.)bracket(m,f,line.trackSpacing(s),-side,false);
}

// The tunnel hanger and the roof of the double deck bridge supply
// their own support. Join both wires at the height of that fitting.
double endpoint(const Survey& cell){
    if(cell.structure==2)return 5.77;
    if(cell.structure==doubleDeck)return 6.66;
    return messenger;
}

void span(Model& m,const Corridor& line,double s,double from,double to){
    auto high=[&](int x){
        return std::lerp(from,to,x/40.)-.52*std::sin(pi*x/40.);
    };
    auto a=track(s,&line);
    for(int i=0;i<40;i+=5){
        const auto b=track(s+i+5,&line);
        auto wires=[&](double y,double end){
            m.beam(Iron,a.point({0,y,wire}),b.point({0,end,wire}),.031,.024);
            m.beam(Iron,a.point({0,y,high(i)}),b.point({0,end,high(i+5)}),.024,.024);
            m.beam(Iron,a.point({0,y,wire}),a.point({0,y,high(i)}),.016,.016);
        };
        wires(0.,0.);
        if(line.tracks==2)wires(line.trackSpacing(s+i),line.trackSpacing(s+i+5));
        if(line.loop){
            const double u=line.trackSpacing(s+i),v=line.trackSpacing(s+i+5);
            if(u||v)wires(u,v);
        }
        if(line.localPair){
            const double u=line.localOffset(s+i),v=line.localOffset(s+i+5);
            if(u||v){
                wires(u,v);
                wires(12.-u,12.-v);
            }
        }
        a=b;
    }
}
}

// A low precast skirt opens the view over fields. Raise the panels on
// viaducts and in built-up stretches. Each end follows the local frame
// so the edges of adjacent cells coincide even in a sharply curving cut.
void parapet(Model& m,const Corridor& line,int side,double s,bool high){
    // Hold the wall just outside the poles along both platform leads.
    auto outside=[&](double x){
        auto f=track(x,&line);
        if(side>0)f.origin=f.point({0,line.trackSpacing(x),0});
        return f;
    };
    const auto a=outside(s),b=outside(s+8.);
    const double top=high?1.17:.44;
    auto edge=[&](const Frame& f,double d,double z){return f.point({0,side*d,z});};
    auto strip=[&](Surface mat,double d,double z,double e,double w){
        m.quad(mat,edge(a,d,z),edge(b,d,z),edge(b,e,w),edge(a,e,w));
    };
    strip(Concrete,5.11,-1.09,5.11,top);
    strip(Concrete,5.39,top,5.39,-1.09);
    strip(Zinc,5.11,top,5.39,top);
    strip(Iron,5.088,top-.24,5.088,top-.17);
    const double mid=(top-1.)*.5;
    m.beam(Concrete,edge(a,5.07,mid),edge(a,5.43,mid),.16,top+1.06);
    m.quad(Concrete,edge(b,5.11,top),edge(b,5.39,top),edge(b,5.39,-1.09),edge(b,5.11,-1.09));
}

void buildLineEquipment(Model& m,const Corridor& line,int segment){
    const auto cell=line.section(segment);
    if(cell.structure>=2||cell.contact==Contact::Legacy||cell.contact==Contact::Open)return;
    const auto before=line.section(segment-1),after=line.section(segment+1);
    const double start=160.*segment;
    for(int i=0;i<4;i++){
        const double s=start+40*i;
        // Resolve ownership at a change of equipment in the same order
        // on both tickets. Exactly one cell supplies the boundary mast.
        if(i||before.structure<2){
            const auto kind=!i&&line.returning&&before.contact!=Contact::Open?before.contact:cell.contact;
            support(m,line,s,kind);
        }
        // A bore on a diesel section has no hangers. Terminate on the
        // nearest outside support instead of putting a post in the arch.
        if(!i&&before.structure==2&&before.contact==Contact::Open)continue;
        if(i==3&&after.structure==2&&after.contact==Contact::Open)continue;
        span(m,line,s,i?messenger:endpoint(before),i==3?endpoint(after):messenger);
    }
    if(after.contact==Contact::Open&&after.structure<2)support(m,line,start+160.,cell.contact);
}
}
