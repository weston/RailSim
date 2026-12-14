#pragma once
#include "Geometry.h"
namespace rail {
struct SteamLayout {
    int pilot,drivers,trailing;
    double radius,spacing,first,barrel;
};
SteamLayout steamLayout(Series);
enum class Part { Axle, Driver, CouplingRod, ConnectingRod, Piston };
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
void steamDetails(Model&,const Spec&);
void freightBed(Model& m,const Spec&,double start,bool trailer);
void powerUnit(Model& m,const Spec&);
}
