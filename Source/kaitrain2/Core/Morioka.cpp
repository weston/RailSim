#include "Morioka.h"
#include "Coupler.h"
#include "Engines.h"

namespace rail {
namespace {
// Dimensions are fitted to each of the nose lofts. At full
// closure each face is on X=0 and the pilot lips clear each other.
bool tsubasa(Series id){return id==Series::Tsubasa400 || id==Series::Bullet200;}
double recess(Series id){
    // The vintage knuckles project beyond the shut hatch planes.
    if(tsubasa(id))return id==Series::Tsubasa400?-.193:-.306;
    if(id==Series::MaxE4)return maxRecess;
    return id==Series::E6?.838:.558;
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
    tightCoupler(m,h);
    for(int k:{-1,1}){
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
    const bool dome=id==Series::Bullet200;
    const bool mini=id==Series::E6 || id==Series::Tsubasa400;
    const bool max=id==Series::MaxE4;
    const double pivot=dome?1.31:max?1.305:mini?1.391:1.068;
    const double theta=side*opening*(dome?.553:max?.46:mini?.446:.548);
    const double slide=opening*(dome?.822:max?1.343:mini?1.487:1.167);
    double c=std::cos(theta),s=std::sin(theta);
    return {{pivot*(c-1.)-slide,pivot*s,0},{c,s,0},{-s,c,0}};
}
}

bool canJoin(Series id){return id==Series::E5 || id==Series::H5 || id==Series::E6 ||
                               id==Series::MaxE4 || id==Series::MaxTwin || tsubasa(id);}

std::array<JoiningEnd,2> joiningPair(Series selected){
    using enum Series;
    if(selected==MaxE4 || selected==MaxTwin)return {{{MaxE4,false},{MaxE4,true}}};
    if(tsubasa(selected))return {{{Bullet200,false},{Tsubasa400,true}}};
    return {{{selected==H5?H5:E5,false},{E6,true}}};
}

JoiningCar buildJoiningCar(JoiningEnd end){
    auto [id,moving]=end;
    JoiningCar car;
    if(!canJoin(id))return car;
    auto s=ridePreset(id);
    const auto role=moving?Car::Lead:Car::Tail;
    // The nearby windows need the seat bottoms and supports. Keep the
    // many identical chair inserts out of this close-up of the noses.
    Seating seats;
    car.body=buildCar(s,role,{.seats=&seats,.separateChairs=true,.collector=false,.oneWay=true,
                              .carIndex=moving?0:s.cars-1,.noseDoors=&car.leaves,.maxUnit=s.maxSet()?(moving?2:1):0});
    Model frame;
    pocket(frame);
    if(tsubasa(id)){
        frame.tube(Seal,{-2.12,0,1.092},{-1.015,0,1.092},.162,24);
        frame.tube(Silver,{-1.042,0,1.092},{-1.012,0,1.092},.168,24);
    }
    // Return the cavity to the same reference as the rest of this car.
    const double dz=tsubasa(id)?.381:0.;
    car.body.mount(frame,!moving?Frame{{-s.length(),0,dz},{-1,0,0},{0,-1,0}}:Frame{{0,0,dz}});
    car.head=head();
    car.wheel=mechanism(s,role).front().mesh();
    return car;
}

Model pairedMaxCar(Car role,CarBuild options){
    const auto unit=ridePreset(Series::MaxE4);
    const int index=role==Car::Lead?0:role==Car::Tail?15:options.carIndex;
    const bool second=index>=8;
    options.maxUnit=second?2:1;
    options.carIndex=index%8;
    if(index!=7 && index!=8)return buildCar(unit,role,options);
    // The middle cabs are parked and have no active driving controls.
    // Keep the saloon, the stair doors and both moving trucks in use.
    Doors leaves;
    options.noseDoors=&leaves;
    options.movingHandle=false;
    options.animatedWiper=false;
    auto car=buildCar(unit,second?Car::Lead:Car::Tail,options);
    auto pose=joiningPose({Series::MaxE4,second},joiningSeconds);
    Model tip;
    pocket(tip);
    tip.mount(leaves[0],pose.left);
    tip.mount(leaves[1],pose.right);
    tip.mount(head(),pose.head);
    car.mount(tip,second?Frame{}:Frame{{-unit.length(),0,0},{-1,0,0},{0,-1,0}});
    return car;
}

// Compress the Morioka approach into two brief stops and a final creep.
// Both directions evaluate the same clock, even when scrubbing.
double joiningGap(double t){
    return 5.04*(1.-travel(t,.98,3.65))+1.716*(1.-travel(t,4.31,6.255))
           +.384*(1.-travel(t,6.95,joiningSeconds));
}

JoiningPose joiningPose(JoiningEnd end,double t){
    auto [id,moving]=end;
    if(!canJoin(id)||!std::isfinite(t))return {};
    auto s=ridePreset(id);
    const auto role=moving?Car::Lead:Car::Tail;
    const double gap=joiningGap(t),face=recess(id),delay=moving?1.12:0.;
    const double open=travel(t,delay,delay+1.731);
    const double slide=(tsubasa(id)?1.531:id==Series::MaxE4?1.134:.754)*(1.-travel(t,delay+1.471,delay+2.213));
    JoiningPose pose;
    pose.tip=moving?Frame{{face-gap,0,0}}:Frame{{-face,0,0},{-1,0,0},{0,-1,0}};
    pose.body.origin={moving?face-gap:-face+s.length(),0,0};
    pose.left=openLeaf(id,open,-1);
    pose.right=openLeaf(id,open,1);
    pose.head.origin.x=-face-slide;
    if(tsubasa(id))pose.head.origin.z=.381;
    int i=0;
    for(const auto x:axles(s,role)){
        Mechanism wheel{Part::Axle,x,s.k47()?.455:.43};
        pose.wheels[i++]=wheel.pose(moving?joiningGap(0)-gap:0.);
    }
    return pose;
}
}
