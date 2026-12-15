#pragma once
#include "Geometry.h"
#include <algorithm>
namespace rail {
struct SteamLayout {
    int pilot,drivers,trailing;
    double radius,spacing,first,barrel;
    static constexpr double pilotRadius=.398,trailingRadius=.424,tenderRadius=.415;
    double pilotX(int i)const{return -1.65-1.32*i;}
    double trailingX(int i)const{return -first-(drivers-1)*spacing-1.64-i*1.28;}
    std::array<double,4> tenderX(const Spec& s)const{
        return {-s.nose()-3.55,-s.nose()-4.79,-s.length()+2.26,-s.length()+1.02};
    }
};
SteamLayout steamLayout(Series);
enum class Part {
    Axle, Driver, CouplingRod, ConnectingRod, Piston,
    ReturnCrank, EccentricRod, ExpansionLink, RadiusRod, Valve
};
// Dimensions shared by the animated gear and its fixed bearing stand.
inline constexpr double rockerPin=.308,rockerTip=rockerPin+.129;
inline V rockerBearing(double crank,double radius,int side){
    return {(crank-3.12)*.5,side*1.343,radius+.416};
}
struct Mechanism {
    Part kind;
    double x,radius;
    int side=0;
    double length=0;
    WheelCentre centre=WheelCentre::Disc;
    Frame pose(double distance)const;
    Model mesh()const;
};
std::vector<Mechanism> mechanism(const Spec& spec,Car role);
Model buildSteam(const Spec&,bool movingHandle=false,Model* frame=nullptr);
void backplate(Model&,const Spec&);
Model regulator();
Frame regulatorPose(const Spec&,const Motion&);
void steamBoiler(Model&,const Spec&);
void steamCab(Model&,const Spec&,Model& frame);
void steamDetails(Model&,const Spec&,Model& frame);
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
