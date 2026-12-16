#pragma once
#include "Geometry.h"
#include "SteamLayout.h"
#include <algorithm>
namespace rail {
enum class Part {
    Axle, Driver, CouplingRod, ConnectingRod, Piston,
    ReturnCrank, EccentricRod, ExpansionLink, RadiusRod, Valve, CombinationLever, UnionLink
};
// Dimensions shared by the animated gear and its fixed bearing stand.
inline constexpr double rockerPin=.308,rockerTip=rockerPin+.198,diePin=.147;
inline constexpr double slideCenter=-3.456,valveCenter=-3.146,valveHeight=.459;
inline constexpr double leverLow=.673,leverHigh=.078;
inline constexpr double crossOffset=.052,unionLength=valveCenter-slideCenter+crossOffset;
inline constexpr double eccentricity=.101;
inline constexpr double chestCenter=-2.063;
inline V crossPin(V slide,int side){
    return {slide.x-crossOffset,side*1.343,slide.z+valveHeight-leverLow};
}
inline V rockerBearing(double crank,double radius,int side){
    return {(crank-3.12)*.5,side*1.343,radius+.416};
}
struct Mechanism {
    Part kind;
    double x,radius;
    int side=0;
    double length=0;
    WheelCentre centre=WheelCentre::Disc;
    double crank=0.,bore=0.;
    int bearings=0;
    Frame pose(double distance)const;
    Model mesh()const;
};
std::vector<Mechanism> mechanism(const Spec& spec,Car role,int car=1);
Model motionSteel(const Mechanism&);
Model buildSteam(const Spec&,bool movingHandle=false,Model* frame=nullptr,Model* cover=nullptr,bool helper=false);
void steamCylinders(Model& frame,const SteamLayout&,Model* cover);
void pistonRings(Model& part,const Mechanism&);
void backplate(Model&,const Spec&);
Model regulator();
Frame regulatorPose(const Spec&,const Motion&);
void steamBoiler(Model&,const Spec&);
void steamCab(Model&,const Spec&,Model& frame);
void steamDetails(Model&,const Spec&,Model& frame,bool helper=false);
// Shared curve keeps the observation end flush with the coach roof.
inline V coachRim(double x,double top,int i,bool arched){
    double y=1.65*std::cos(i*pi/48);
    double lift=std::sqrt(std::max(0.,1.-std::pow(y/1.65,arched?2:6)));
    return {x,y,top-.36+.36*lift};
}
void observationEnd(Model&,const Spec&);
void freightBed(Model& m,const Spec&,double start,bool trailer);
void freightCollector(Model& m,double center,bool single);
void powerRoof(Model&,const Spec&);
void powerUnit(Model& m,const Spec&);
}
