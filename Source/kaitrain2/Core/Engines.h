#pragma once
#include "Geometry.h"
namespace rail {
struct SteamLayout {
    int pilot,drivers,trailing;
    double radius,spacing,first,barrel;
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
    Frame pose(double distance)const;
    Model mesh()const;
};
std::vector<Mechanism> mechanism(const Spec& spec,Car role);
Model buildSteam(const Spec&);
void steamBoiler(Model&,const Spec&);
void steamCab(Model&,const Spec&);
void steamDetails(Model&,const Spec&);
void freightBed(Model& m,const Spec&,double start,bool trailer);
void freightCollector(Model& m,double center,bool single);
void powerRoof(Model&,const Spec&);
void powerUnit(Model& m,const Spec&);
}
