#include "Geometry.h"

namespace rail {
namespace {
// Cross sections are in the longitudinal plane. Leave a narrow reveal
// around the glass and model the roof, sills and wheel hubs separately.
struct Belt {double z,rear,front,half;};
void panel(Model& m,Surface mat,Belt a,Belt b){
    auto ring=[](Belt t,int i){
        double x=i<2||i>5?t.front:t.rear;
        double inset=std::min(.123,(t.front-t.rear)*.12);
        return V{x+(i%4==1?-inset:i%4==2?inset:0),
            (i<4?1.:-1.)*(t.half-((i+1)%4<2?.105:0.)),t.z};
    };
    for(int i=0;i<8;++i){
        int n=(i+1)%8;
        m.quad(mat,ring(a,i),ring(a,n),ring(b,n),ring(b,i));
    }
}
struct Oval {V c;double x,y;};
void contour(Model& m,Surface mat,Oval a,Oval b){
    auto point=[](Oval o,int i){return o.c+V{o.x*std::cos(i*pi/5),o.y*std::sin(i*pi/5),0};};
    for(int i=0;i<10;++i)m.quad(mat,point(a,i),point(a,i+1),point(b,i+1),point(b,i));
}
}

Model buildRoadCar(bool van){
    Model m;
    const Belt sill{.19,-2.,2.01,.78},bumper{.48,-2.12,2.11,.865};
    const Belt hood{.79,-2.08,1.99,.835},glass{.91,van?-2.01:-1.71,van?1.53:1.27,.82};
    const Belt roof{van?1.73:1.38,van?-1.92:-1.11,van?1.06:.56,.695};
    panel(m,Seal,{.15,-1.94,1.91,.735},sill);
    panel(m,Body,sill,bumper);panel(m,Body,bumper,hood);
    panel(m,Body,hood,glass);panel(m,Glazing,glass,roof);
    panel(m,Body,roof,{roof.z+.07,roof.rear+.12,roof.front-.09,.61});
    m.box(Body,{(roof.front+roof.rear)*.5,0,roof.z+.061},{roof.front-roof.rear-.21,1.22,.033});
    m.box(Seal,{2.094,0,.455},{.062,.96,.225});
    for(int k:{-1,1}){
        double y=k;
        for(double x:{-1.32,1.34}){
            m.tube(Rubber,{x,y*.64,.316},{x,y*.886,.316},.319,16);
            m.tube(Alloy,{x,y*.88,.316},{x,y*.898,.316},.212,16);
            m.tube(Iron,{x,y*.895,.316},{x,y*.902,.316},.095);
        }
        for(double t:{.013,.5,.988}){
            auto p=[&](Belt a){return V{a.rear+(a.front-a.rear)*t,y*a.half,a.z};};
            m.beam(t==.5?Seal:Body,p(glass),p(roof),.078,.07);
        }
        m.box(Body,{glass.front-.22,y*.89,1.01},{.16,.26,.096});
        m.box(Silver,{-.003,y*.833,.785},{.174,.04,.04});
        m.box(Light,{2.085,y*.61,.625},{.053,.353,.114});
        m.box(RedLight,{-2.099,y*.63,.647},{.068,.271,.201});
        m.box(Linen,{y*2.13,0,.48},{.02,.364,.162});
    }
    return m;
}

Model buildTraveller(bool luggage){
    Model m;
    const auto coat=luggage?Blue:Rust;
    for(int k:{-1,1}){
        double y=k*.104, x=k*.053;
        contour(m,Seal,{{x+.046,y,.009},.131,.056},{{x+.046,y,.089},.127,.05});
        contour(m,Iron,{{x,y,.071},.061,.051},{{x*.56,y,.48},.076,.071});
        contour(m,Iron,{{x*.56,y,.48},.076,.071},{{0,y,.886},.113,.094});
        m.tube(coat,{0,y*1.97,1.36},{x,y*2.34,1.03},.064);
        m.tube(coat,{x,y*2.34,1.03},{.104,y*2.32,.852},.056);
        m.tube(Oak,{.104,y*2.32,.861},{.131,y*2.32,.778},.039);
    }
    contour(m,coat,{{0,0,.79},.149,.22},{{.009,0,1.31},.132,.222});
    contour(m,coat,{{.009,0,1.31},.132,.222},{{.018,0,1.42},.076,.091});
    m.tube(Oak,{.025,0,1.389},{.025,0,1.509},.061);
    contour(m,Oak,{{.073,0,1.462},.068,.053},{{.061,0,1.603},.098,.092});
    contour(m,Rubber,{{.008,0,1.47},.062,.08},{{.043,0,1.61},.122,.102});
    contour(m,Rubber,{{.043,0,1.61},.122,.102},{{.037,0,1.706},.071,.065});
    m.tube(Rubber,{.037,0,1.69},{.037,0,1.714},.083);
    if(luggage){
        m.box(Console,{.077,.324,.312},{.36,.242,.525});
        for(double x:{-.012,.178}){
            m.tube(Silver,{x,.31,.552},{x,.31,.802},.014);
            m.tube(Rubber,{x,.267,.04},{x,.354,.04},.04);
        }
        m.box(Rubber,{.092,.31,.801},{.226,.036,.028});
    }else m.box(Seal,{-.164,0,1.123},{.14,.251,.391});
    return m;
}
}
