#include "Morioka.h"
#include "Engines.h"

namespace rail {
namespace {
// Dimensions are fitted to the game's two different nose lofts. At full
// closure each face is on X=0 and the pilot lips clear each other.
double recess(Series id){return id==Series::E6?.838:.558;}

// Sweep a rounded rectangle into a circular, chamfered socket. The pin
// enters 67 mm at contact and leaves clearance against the back wall.
void couplerFace(Model& m,double height){
    auto outline=[&](double t){
        const double c=std::cos(t),s=std::sin(t);
        auto power=[](double x){return std::copysign(std::pow(std::abs(x),.269),x);};
        auto edge=[&](double x,double y,double z){return V{x,y*power(c),height+z*power(s)};};
        auto circle=[&](double x,double r){return V{x,r*c-.089,height+r*s};};
        return std::array<V,9>{edge(-.108,.198,.145),edge(-.092,.223,.159),
            edge(-.021,.223,.159),edge(-.009,.206,.145),circle(-.009,.079),
            circle(0,.073),circle(0,.058),circle(-.014,.048),circle(-.102,.048)};
    };
    const Surface trim[]={Iron,Iron,Alloy,Alloy,Iron,Silver,Alloy,Iron};
    auto a=outline(0);
    for(int i=1;i<=40;i++){
        auto b=outline(2*pi*i/40);
        for(int j=0;j<8;j++)m.quad(trim[j],a[j],b[j],b[j+1],a[j+1]);
        m.triangle(Seal,{-.102,-.089,height},a.back(),b.back());
        m.triangle(Iron,{-.108,0,height},b[0],a[0]);
        a=b;
    }
}

// A built-up coupler head. The locating pin on the left meets the
// opposite pocket. Mount the electrical contacts above the drawbar.
Model head(){
    Model m;
    constexpr double h=1.092;
    m.tube(Iron,{-1.458,0,h},{-.211,0,h},.132,24);
    for(int i=0;i<4;i++){
        double x=-.65-.052*i;
        m.tube(Seal,{x,0,h},{x-.038,0,h},.173,20);
    }
    m.tube(Alloy,{-.431,0,h},{-.364,0,h},.167,20);
    upholster(m,Iron,{-.236,0,h},{.131,.189,.137},{.059,.043,.043});
    couplerFace(m,h);
    m.tube(Seal,{-.016,.089,h},{-.002,.089,h},.074,20);
    m.tube(Silver,{-.004,.089,h},{0,.089,h},.054,20);
    m.tube(Iron,{-.023,.089,h},{.062,.089,h},.039,18);
    m.tube(Alloy,{.061,.089,h},{.067,.089,h},.032,14);
    for(int k:{-1,1}){
        for(int side:{-1,1}){
            const V p{0,k*.149,h+.098*side};
            m.tube(Iron,p-V{.016,0,0},p-V{.004,0,0},.022,18);
            m.tube(Silver,p-V{.01,0,0},p-V{.002,0,0},.013,6);
        }
        m.tube(Silver,{-.244,.249*k,h},{-.244,.145*k,h},.064,16);
        m.tube(Seal,{-.244,.252*k,h},{-.244,.246*k,h},.039,10);
        m.beam(Iron,{-.222,.185*k,h+.049},{-.389,.211*k,h+.256},.048,.041);
        m.tube(Alloy,{-.328,.216*k,h+.083},{-.328,.269*k,h+.083},.027,8);
    }
    // The curved silver hood has a rolled edge, dark rubber gasket and
    // two horizontal contact strips. A row of bronze sockets sits inside.
    m.box(Iron,{-.186,0,1.338},{.302,.557,.121});
    for(int i=0;i<16;i++){
        auto point=[&](int a,int k){
            double t=pi*a/16.;
            return V{-.143+.137*std::cos(t),.229*k,1.389+.061*std::sin(t)};
        };
        m.quad(Alloy,point(i,-1),point(i,1),point(i+1,1),point(i+1,-1));
        for(int k:{-1,1}){
            m.triangle(Iron,{-.143,.229*k,1.359},point(i,k),point(i+1,k));
            m.beam(Silver,point(i,k),point(i+1,k),.012,.011);
        }
    }
    for(double z:{1.324,1.369}){
        m.box(Seal,{-.019,0,z},{.036,.448,.039});
        for(int i=-7;i<=7;i++){
            double y=i*.0285;
            m.tube(Bronze,{-.011,y,z},{0,y,z},.0084,8);
        }
    }
    for(int k:{-1,1}){
        m.box(Iron,{-.124,k*.259,1.392},{.142,.052,.038});
        m.tube(Silver,{-.118,k*.202,1.389},{-.118,k*.307,1.389},.024,12);
        m.tube(Seal,{-.118,k*.301,1.389},{-.118,k*.315,1.389},.017,8);
        for(int i=0;i<3;++i){
            double y=(.168-.057*i)*k;
            m.tube(Rubber,{-.227,y,1.378},{-.862,y,1.292},.024,9);
        }
    }
    return m;
}

// Drawbar carriage, lower bearer, guide rails and hoses in the dark
// recess behind the silver return. These stay fixed as the head extends.
void pocket(Model& m){
    m.box(Iron,{-2.107,0,.811},{1.04,1.25,.082});
    m.tube(Seal,{-2.63,0,1.092},{-1.74,0,1.092},.257,20);
    m.tube(Alloy,{-1.78,0,1.092},{-1.72,0,1.092},.22,20);
    m.tube(Iron,{-1.72,0,1.092},{-1.712,0,1.092},.173,20);
    for(int k:{-1,1}){
        m.box(Iron,{-2.202,k*.623,1.155},{.844,.164,.816});
        m.box(Alloy,{-1.775,k*.623,1.155},{.019,.108,.575});
        for(double z:{.911,1.088,1.28,1.412})
            m.tube(Silver,{-1.77,k*.623,z},{-1.739,k*.623,z},.018,8);
        m.tube(Iron,{-2.62,k*.486,.916},{-1.446,k*.486,.916},.063);
        m.tube(Alloy,{-2.122,k*.353,1.353},{-1.473,k*.353,1.353},.023);
        m.beam(Iron,{-1.455,k*.481,.913},{-1.816,k*.605,1.017},.078,.064);
        m.tube(Iron,{-1.458,k*.486,.916},{-1.458,k*.201,.758},.042);
        for(int i=0;i<4;i++){
            double y=(.195+i*.043)*k;
            m.tube(Rubber,{-2.62,y,1.49},{-1.654,y,1.29},.019,8);
        }
    }
    for(double x:{-2.24,-1.87}){
        m.box(Iron,{x,0,1.606},{.094,.821,.048});
        m.tube(Silver,{x,-.473,1.58},{x,.473,1.58},.022,12);
    }
}

double travel(double t,double from,double to){
    double f=std::clamp((t-from)/(to-from),0.,1.);
    return f*f*(3.-2.*f);
}
Frame openLeaf(Series id,double opening,int side){
    const double pivot=id==Series::E6?1.391:1.068;
    const double theta=side*opening*(id==Series::E6?.446:.548);
    const double slide=opening*(id==Series::E6?1.487:1.167);
    double c=std::cos(theta),s=std::sin(theta);
    return {{pivot*(c-1.)-slide,pivot*s,0},{c,s,0},{-s,c,0}};
}
}

bool canJoin(Series id){return id==Series::E5 || id==Series::H5 || id==Series::E6;}

JoiningCar buildJoiningCar(Series id){
    JoiningCar car;
    if(!canJoin(id))return car;
    auto s=ridePreset(id);
    bool rear=id!=Series::E6;
    const auto role=rear?Car::Tail:Car::Lead;
    car.body=buildCar(s,role,{.separateChairs=true,.collector=false,.oneWay=true,
                              .carIndex=rear?s.cars-1:0,.noseDoors=&car.leaves});
    Model frame;
    pocket(frame);
    // Return the cavity to the same reference as the rest of this car.
    car.body.mount(frame,rear?Frame{{-s.length(),0,0},{-1,0,0},{0,-1,0}}:Frame{});
    car.head=head();
    car.wheel=mechanism(s,role).front().mesh();
    return car;
}

// Compress the Morioka approach into two brief stops and a final creep.
// Both directions evaluate the same clock, even when scrubbing.
double joiningGap(double t){
    return 5.04*(1.-travel(t,.98,3.65))+1.716*(1.-travel(t,4.31,6.255))
           +.384*(1.-travel(t,6.95,joiningSeconds));
}

JoiningPose joiningPose(Series id,double t){
    if(!canJoin(id)||!std::isfinite(t))return {};
    const bool moving=id==Series::E6;
    auto s=ridePreset(id);
    const auto role=moving?Car::Lead:Car::Tail;
    const double gap=joiningGap(t),face=recess(id),delay=moving?1.12:0.;
    const double open=travel(t,delay,delay+1.731);
    const double slide=.754*(1.-travel(t,delay+1.471,delay+2.213));
    JoiningPose pose;
    pose.tip=moving?Frame{{face-gap,0,0}}:Frame{{-face,0,0},{-1,0,0},{0,-1,0}};
    pose.body.origin={moving?face-gap:-face+s.length(),0,0};
    pose.left=openLeaf(id,open,-1);
    pose.right=openLeaf(id,open,1);
    pose.head.origin.x=-face-slide;
    int i=0;
    for(const auto x:axles(s,role)){
        Mechanism wheel{Part::Axle,x,.43};
        pose.wheels[i++]=wheel.pose(moving?joiningGap(0)-gap:0.);
    }
    return pose;
}
}
