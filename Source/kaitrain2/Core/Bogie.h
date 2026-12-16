#pragma once
#include "Geometry.h"

namespace rail {
// Distances from the centre of a truck in the vehicle's local frame.
// The reveal flares out below the shoulder of each side cover.
struct WheelWell {
    double height,halfWidth,flare;
    bool clears(double x,double z)const{
        return z<height && std::abs(x)<halfWidth+(height-z)*flare;
    }
};
WheelWell wheelWell(Series);
void openWheelWells(Model&,const Spec&,bool cab=false);
void truckFrame(Model&,const Spec&,Car,double center,double halfSpacing,int car=1);
// In a two-bogie multiple unit the cab at the far end faces the
// opposite way. A truck under it keeps that handedness as it swivels.
struct RunningTruck {
    int shape;
    double x;
    bool reversed;
};
RunningTruck passengerTruck(const Spec&,int car,int pair);
Model truckTemplate(const Spec&,int car,RunningTruck);
Frame steerTruck(const Spec&,int car,double x,double distance,Frame body,const Corridor*,
                  bool reverse=false,bool otherTrack=false);
}
