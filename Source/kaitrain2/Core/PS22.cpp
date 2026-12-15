#include "Kintaro.h"
namespace rail::kintaro {
namespace {
// The lower frames cross the centreline to the opposite elbow. The
// upper arms return to one common bearing under the collector head.
constexpr double foot=.253,lower=1.172,upper=.919,pin=3.959,depth=.151,wire=5.288;
void hinge(Model& m,V p,double half){
    V y={0,half,0};
    m.tube(CabSlate,p-y,p+y,.043,11);
    for(int k:{-1,1}){
        m.tube(Seal,p+y*(.94*k),p+y*(1.062*k),.057,11);
        m.tube(Alloy,p+y*(1.04*k),p+y*(1.081*k),.034,10);
    }
}
}
std::array<Model,5> links(){
    std::array<Model,5> result;
    for(int j=0;j<2;j++){
        auto& a=result[2*j];
        auto& b=result[2*j+1];
        // Nest the front frame inside the rear. Leave the crossover
        // clear even when both arms lie against the roof.
        double width=j?.424:.286;
        hinge(a,{},width+.058);
        hinge(b,{},width+.048);
        for(double k:{-1.,1.}){
            V p={.061,width*k,0},q={lower,width*k,0};
            a.tube(Iron,{0,width*k,0},q,.033,10);
            a.tube(CabSlate,p,p+V{.334,0,0},.046,9);
            a.tube(Iron,p+V{.077,0,0},{.562,.064*k,0},.013,7);
            if(j==0)a.tube(Iron,{.562,.064*k,0},{.899,width*k,0},.014,7);
            b.tube(CabSlate,{0,width*k,0},{upper,.196*k,0},.023,9);
            b.tube(Iron,{.133,(width-.02)*k,0},{.691,(.196+.036)*-k,0},.012,7);
        }
        a.tube(CabSlate,{lower,-width,0},{lower,width,0},.029,10);
    }
    auto& pan=result[4];
    hinge(pan,{},.326);
    for(int k:{-1,1}){
        auto p=[&](double x,double y,double z){return V{x,k*y,z};};
        for(double d:{-.119,.119}){
            pan.box(Iron,p(d,.371,.088),{.057,.755,.052});
            pan.box(Seal,p(d,.371,depth-.016),{.051,.757,.032});
            pan.tube(CabSlate,p(0,.284,0),p(d,.423,.097),.026,8);
            auto horn=[&](double t){
                return p(d*(1.-t*t*.63),.746+.36*t,depth-.031-.237*t*t);
            };
            for(int i=0;i<9;i++)pan.tube(Beacon,horn(i/9.),horn((i+1)/9.),.022,9);
        }
        pan.tube(Beacon,p(-.043,.748+.36,depth-.268),p(.041,1.106,depth-.268),.023,9);
        pan.tube(Iron,p(-.119,.691,.089),p(.119,.691,.089),.023,9);
    }
    return result;
}
std::array<Frame,5> pose(bool rear,double lift){
    const double u=std::clamp(lift,0.,1.);
    const double rise=std::lerp(.168,wire-pin-depth,u*u*(3.-2.*u));
    const double d=std::hypot(rise,foot);
    const double along=(lower*lower-upper*upper+d*d)/(2*d);
    const double out=std::sqrt(std::max(0.,lower*lower-along*along));
    const double x=(along*foot+out*rise)/d,z=(along*rise-out*foot)/d;
    std::array<Frame,5> frames;
    V ground={rear?collector-unit:-collector,0,pin};
    V head=ground+V{0,0,rise};
    frames[4]={head};
    auto arm=[](V a,V b){
        const V u=(b-a).unit(),v={0,1,0};
        return Frame{a,u,v,u.cross(v)};
    };
    for(int j=0;j<2;j++){
        double k=(j==int(rear)?1.:-1.);
        V pivot=ground-V{k*foot,0,0};
        V elbow=pivot+V{k*x,0,z};
        frames[2*j]=arm(pivot,elbow);
        frames[2*j+1]=arm(elbow,head);
    }
    return frames;
}

void collectorBase(Model& m,bool rear,bool moving){
    auto p=[&](double x,double y,double z){return V{(rear?collector-unit:-collector)+x,y,z};};
    for(double k:{-1.,1.}){
        m.box(CabSlate,p(0,k*.498,3.758),{2.057,.184,.077});
        m.box(Iron,p(0,k*.479,3.899),{1.374,.103,.052});
        m.box(Iron,p(k*foot,0,3.924),{.088,1.139,.075});
        for(double j:{-1.,1.}){
            m.tube(Seal,p(j*.574,k*.484,3.749),p(j*.574,k*.484,3.896),.071,9);
            for(int n=0;n<3;n++){
                double z=3.796+n*.03;
                m.tube(CabTurquoise,p(j*.574,k*.484,z),p(j*.574,k*.484,z+.019),.113,11);
            }
        }
    }
    if(moving)return;
    const auto pieces=links();
    const auto frames=pose(rear,rear?1.:0.);
    for(int i=0;i<5;i++)m.mount(pieces[i],frames[i]);
}
}
