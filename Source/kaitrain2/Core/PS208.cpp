#include "PS208.h"

namespace rail {
namespace {
// The pivots sit above two ribbed insulators on a single offset casing.
// Keep the same lengths in the rigid meshes and the hinge calculation.
constexpr double lower=1.717,upper=1.987,panDepth=.139;
constexpr double hingeHeight=.568,contact=5.288;
V mount(const Spec& s){return {-s.length(1)+3.985,0,s.roof()};}

void barrier(Model& m,V base,int side){
    // Long swept edges and rounded bends into the flat-topped sound
    // barriers. The inner and outer faces share a rolled rim.
    auto point=[&](double t,double level,double in){
        const double v=std::min(std::min(t,1.-t)/.285,1.);
        const double top=.063+.957*(v<.78?v/.89:1.-(1.-v)*(1.-v)/.3916);
        return base+V{6.872*(t-.5),side*(1.391-.051*in-.162*top*level),-.16+(top+.16)*level};
    };
    for(int j=0;j<38;j++){
        double u=j/38.,v=(j+1)/38.;
        for(double in:{0.,1.}){
            auto sheet=[&](Surface mat,double a,double b){
                m.quad(mat,point(u,a,in),point(u,b,in),point(v,b,in),point(v,a,in));
            };
            sheet(in?Alloy:Zinc,0.,.956);
            sheet(Alloy,.956,1.);
        }
        m.quad(Silver,point(u,1,0),point(u,1,1),point(v,1,1),point(v,1,0));
    }
    for(double t:{0.,1.})m.quad(Iron,point(t,0,0),point(t,1,0),point(t,1,1),point(t,0,1));
    for(double t:{.317,.683}){
        m.quad(Alloy,point(t-.001,0.,-.058),point(t-.001,.956,-.058),
                     point(t+.001,.956,-.058),point(t+.001,0.,-.058));
        for(double z:{.286,.854}){
            V p=point(t,z,-.061);
            m.tube(Iron,p,p+V{0,.009*side,0},.017,8);
        }
    }
}
void joint(Model& m,V at,double width,double radius){
    V y{0,width*.5,0};
    m.tube(Carmine,at-y,at+y,radius,16);
    for(int d:{1,-1}){
        V p=at+y*d;
        m.tube(Iron,p,p+V{0,.012*d,0},radius*.645,14);
        m.tube(Alloy,p+V{0,.012*d,0},p+V{0,.021*d,0},radius*.37,8);
    }
}
}

Model ps208Base(const Spec& s){
    Model m;
    const auto base=mount(s);
    for(int k:{-1,1})barrier(m,base,k);
    upholster(m,Paint,base+V{0,.221,.019},{1.167,.495,.089},{.288,.154,.076},false);
    m.box(Seal,base+V{0,.224,.113},{1.132,.626,.016});
    for(double x:{-.371,.371}){
        auto foot=base+V{x,.239,.125};
        m.tube(Alloy,foot,foot+V{0,0,.033},.106,12);
        m.tube(Iron,foot,foot+V{0,0,.394},.071,10);
        for(int i=0;i<8;i++){
            V collar=foot+V{0,0,.056+.044*i};
            m.tube(Console,collar,collar+V{0,0,.021},.112,14);
        }
    }
    upholster(m,Iron,base+V{0,.242,hingeHeight},{.638,.229,.112},{.182,.098,.092});
    m.tube(Seal,base+V{0,0,hingeHeight},base+V{0,.191,hingeHeight},.093,14);
    return m;
}

CollectorLinks ps208Links(){
    CollectorLinks parts;
    auto& a=parts[0];
    joint(a,{},.15,.095);
    const V elbow{lower,0,0};
    a.tube(Carmine,{.07,0,0},elbow,.059,12);
    a.tube(Iron,{.16,0,0},{.397,0,0},.062,12);
    joint(a,elbow,.158,.109);
    auto& b=parts[1];
    V top{upper,0,0};
    b.tube(Carmine,{},top,.04,12);
    b.tube(Carmine,{.061,0,0},{.382,0,0},.052,12);
    joint(b,top,.123,.064);
    auto& pan=parts[2];
    // Each half of the shoe is suspended on its own spring. Two carbon
    // strips touch the wire and the red horns turn down at both ends.
    pan.box(Iron,{0,0,.068},{.239,1.408,.041});
    for(int k:{-1,1}){
        pan.beam(Iron,{0,0,0},{0,.317*k,.061},.057,.023);
        for(int j=0;j<8;j++){
            double y=k*(.041+.083*j);
            V at{0,y,.094};
            pan.box(j%2?Alloy:Silver,at,{.247,.079,.028});
            pan.box(Rubber,at+V{0,0,.018},{.184,.071,.018});
        }
        auto hook=[&](int i){
            const double u=i/12.;
            return V{0,k*(.646+.499*u),.088-.303*std::pow(u,1.783)};
        };
        for(int i=0;i<12;i++)pan.tube(Carmine,hook(i),hook(i+1),.019,8);
    }
    for(double dx:{-.087,.087}){
        pan.box(Alloy,{dx,0,.113},{.067,1.418,.023});
        pan.box(Seal,{dx,0,panDepth-.009},{.047,1.444,.018});
    }
    return parts;
}

CollectorPose ps208Pose(const Spec& s,int car,double lift){
    const V pivot=mount(s)+V{0,0,hingeHeight};
    const double d=car==2?1.:-1.;
    const double u=std::clamp(lift,0.,1.);
    const double rise=std::lerp(.222,contact-pivot.z-panDepth,u*u*(3.-2.*u));
    const double sine=rise/(lower+upper),cosine=std::sqrt(1.-sine*sine);
    const V forward{cosine*d,0,sine},back{-cosine*d,0,sine};
    const V side{0,d,0};
    const V elbow=pivot+forward*lower,end=elbow+back*upper;
    return {Frame{pivot,forward,side,forward.cross(side)},
            Frame{elbow,back,side*-1,back.cross(side*-1)},Frame{end}};
}

void ps208(Model& m,const Spec& s,int car){
    m.mount(ps208Base(s),Frame{});
    const auto pieces=ps208Links();
    const auto frames=ps208Pose(s,car,car==2?0.:1.);
    for(size_t i=0;i<frames.size();i++)m.mount(pieces[i],frames[i]);
}
}
