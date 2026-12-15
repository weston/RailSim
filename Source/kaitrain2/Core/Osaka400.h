#pragma once
#include "Geometry.h"

namespace rail::osaka400 {
// Set 02 runs from 409 to 406. End cars are turned during assembly.
// Car indices are zero based. Dimensions across the body use the
// unscaled 1.65 m reference half-width until final assembly.
inline constexpr double floor=1.243,half=.65;
inline bool crossSeats(int car){return car==3;}
inline bool access(Car role,int gap,int k){
    if(role!=Car::Coach)return gap==3 && k<0;
    return gap==4 && k>0;
}
inline bool priority(Car role,int gap){return role==Car::Coach && gap==0;}
inline bool single(int car,int gap){return crossSeats(car) && gap>=1 && gap<=3;}
inline Surface band(Car role,int car,int door){
    if(door==3 || (role==Car::Coach && door==0))return CabBlue;
    return crossSeats(car)?CabSlate:Paint;
}
void saloon(Model&,const Spec&,int car,Seating*,Doors*);
void seating(Model&,const Spec&,int car,int gap,int k,double a,double b,Seating*);
void partition(Model&,const Spec&,int car);
void front(Model&,const Spec&,bool rear);
V glassPoint(double y,double z,double gap=0.);
void truck(Model&,double x,int k,bool motor);
}
