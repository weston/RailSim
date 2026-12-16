#include "J21Roof.h"

namespace rail::j21roof {
namespace {
constexpr double half=.414,lower=1.857,upper=1.449,strip=5.288;
V origin(const Spec& s){return {-position,0,s.roof()};}

// The two flanks are one thin, rolled sheet each with a raised edge
// and a pair of lower flanges. At the outer ends they wrap into a ramp.
void fairing(Model& m,V edge,int sign,double length){
    auto point=[&](double u,double side,double v){
        double rise=std::pow(1.-u*u,1.38);
        return edge+V{sign*u*length,side*(1.379-.091*v-.18*u*u),
                      -.069+.779*v*rise};
    };
    for(int k:{-1,1}){
        for(int i=0;i<16;i++){
            double a=i/16.,b=(i+1)/16.;
            V e=point(a,k,1.),f=point(b,k,1.);
            m.quad(Paint,point(a,k,0.),point(b,k,0.),f,e);
            m.beam(Alloy,e,f,.044,.038);
            m.beam(CabMist,point(a,k,.86),point(b,k,.86),.046,.031);
            if(i%3==0)m.beam(Iron,point(a,k,.032),point(a,k,.91),.021,.043);
            if(i>=3)m.quad(Paint,e,f,point(b,0.,1.),point(a,0.,1.));
        }
        m.beam(Alloy,point(0,k,0.),point(0,k,1.),.046,.062);
    }
    m.quad(CabMist,point(3./16.,1,1.),point(3./16.,-1,1.),
           point(3./16.,-1,0.),point(3./16.,1,0.));
}
}

Model lip(const Spec& s){
    Model m;
    V c{.036-s.length(1),0,s.roof()};
    fairing(m,c,1,3.827);
    // Bridge the remaining slot through the narrowing leading ramp.
    m.box(Paint,c+V{.361,0,.679},{.725,2.571,.061});
    return m;
}

Model well(const Spec& s){
    Model m;
    const auto center=origin(s);
    V end=center-V{1.558,0,0};
    fairing(m,end,-1,4.716);
    for(int k:{-1,1}){
        const double x=(end.x-.039)/2.,len=-.039-end.x;
        m.beam(Paint,{x,k*1.379,center.z-.069},{x,k*1.288,center.z+.71},len,.048);
        m.box(Alloy,{x,k*1.288,center.z+.71},{len,.046,.038});
        m.box(CabMist,{x,k*1.301,center.z+.61},{len,.046,.031});
        for(int j=0;j<=4;j++){
            double a=end.x+len*j/4.;
            m.beam(Iron,{a,k*1.355,center.z-.069},{a,k*1.267,center.z+.659},.057,.037);
        }
        for(int p:{-1,1}){
            auto foot=center+V{.897*p,.603*k,.016};
            m.box(Alloy,foot,{.25,.257,.056});
            m.tube(Iron,foot,foot+V{0,0,.256},.061);
            for(int i=0;i<5;i++){
                auto a=foot+V{0,0,.054+i*.036};
                m.tube(Linen,a,a+V{0,0,.017},.103,12);
            }
            m.box(Iron,foot+V{0,0,.233},{.128,.209,.047});
        }
        m.box(Iron,center+V{0,.603*k,.277},{2.037,.082,.074});
        V pivot=center+V{k*half,0,.362};
        m.tube(Iron,pivot-V{0,.625,0},pivot+V{0,.625,0},.062,14);
        m.tube(Silver,pivot-V{0,.636,0},pivot+V{0,.636,0},.046,10);
    }
    m.tube(Alloy,center+V{-.936,0,.237},center+V{.849,0,.237},.072,12);
    return m;
}

Parts links(){
    Parts p;
    for(int j=0;j<2;j++){
        auto& floor=p[2*j];
        auto& top=p[2*j+1];
        const double y=j?.522:.437;
        for(int k:{-1,1}){
            V a{0,k*y,0},b{lower,k*y,0};
            floor.beam(Alloy,a,b,.079,.062);
            floor.tube(Iron,a+V{.148,0,-.057},b-V{.146,0,.057},.016,8);
            floor.tube(Iron,b-V{0,.069,0},b+V{0,.069,0},.069,14);
            floor.tube(Silver,b-V{0,.075,0},b+V{0,.075,0},.041,10);
            top.tube(Alloy,{0,k*(y-.05),0},{upper,k*.327,0},.034,10);
            top.beam(Iron,{.08,k*(y-.055),.019},{upper-.08,-k*.33,.019},.017,.017);
        }
        floor.tube(Iron,{lower,-y,0},{lower,y,0},.031,9);
        floor.tube(Alloy,{lower-.252,-y,0},{lower-.252,y,0},.024,8);
    }
    auto& head=p[4];
    head.tube(Iron,{0,-.515,0},{0,.515,0},.04,12);
    for(int d:{-1,1}){
        double x=.112*d;
        head.box(Alloy,{x,0,.066},{.064,1.47,.056});
        head.box(Seal,{x,0,.105},{.047,1.47,.022});
        for(int k:{-1,1}){
            head.beam(Iron,{0,k*.431,0},{x,k*.431,.063},.07,.037);
            auto horn=[&](int i){
                double u=i/8.;
                return V{x,k*(.728+.397*u),.079-.302*std::pow(u,2.49)};
            };
            for(int i=0;i<8;i++)head.tube(i<2?Silver:Alloy,horn(i),horn(i+1),.019,7);
        }
    }
    return p;
}

Pose pose(const Spec& s,double lift){
    // The lower links cross in different lateral planes. Intersect
    // two circles in elevation so neither bar stretches during folding.
    double u=std::isfinite(lift)?std::clamp(lift,0.,1.):0.;
    V axis=origin(s)+V{0,0,.362};
    double z=std::lerp(.346,strip-.116-axis.z,u*u*(3.-2.*u));
    const double span=std::hypot(half,z);
    const double a=(lower*lower+span*span-upper*upper)/(2*span);
    const double b=std::sqrt(lower*lower-a*a);
    Pose parts;
    const V end=axis+V{0,0,z};
    for(int j=0;j<2;j++){
        double d=j?1.:-1.;
        V pivot=axis-V{d*half,0,0};
        V elbow=pivot+V{d*(a*half+b*z)/span,0,(a*z-b*half)/span};
        V f=(elbow-pivot).unit(),g=(end-elbow).unit(),side{0,d,0};
        parts[2*j]={pivot,f,side,f.cross(side)};
        parts[2*j+1]={elbow,g,side*-1,g.cross(side*-1)};
    }
    parts[4]=Frame{end};
    return parts;
}

void install(Model& m,const Spec& s,int car){
    m.mount(well(s),{});
    auto p=links();
    auto f=pose(s,car==5?0.:1.);
    for(size_t i=0;i<p.size();i++)m.mount(p[i],f[i]);
}
}
