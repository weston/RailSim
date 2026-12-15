#pragma once
#include "Geometry.h"

// All dimensions are metres, measured before the common loading-gauge
// squeeze. Each consist begins with driving trailer 1.
namespace rail::kokuden {
constexpr double floor=1.243,halfDoor=.65,ceiling=3.531,fanHeight=3.267,fanTilt=.207;
constexpr int count=6,fanCar=4;
inline bool uncooled(const Spec& s,int car){return s.yate70() && car>=3 && car<=5;}
inline int copyOf(const Spec& s,int car){
    if(s.yate70() && (car==7 || car==8))return car-6;
    // Yamanote 25 runs three MoHa 204/205 pairs. Car 10 is a
    // SaHa 204 with its own roof, six entrances and shorter benches.
    if(s.yate25() && car>=4 && car<=8)return (car-1)%3+1;
    // T101 has a different roof on car 2, and two identical one-arm
    // motor cars. Keep the moha 200 and saha 201 shells distinct.
    if(s.t101()){
        if(car==5 || car==8)return 2;
        if(car==6 || car==7)return car-3;
    }
    return car;
}
inline double fanCentre(int j){return 1.934+j*3.1264;}
void side(Model&,const Spec&,Car,int car,int k,Seating*,Doors*);
inline constexpr double hinge=1.288,benchHeight=1.723;
Model cushion();
void standingRoom(Model&,const Spec&,int car,bool separate);
void tipUp(Model&,int k,double d,Seating*);
void hull(Model&,const Spec&,int car);
void bay(Model&,const Spec&,int car,int gap,int k,double nearEdge,double farEdge,Seating*);
void ceilingFittings(Model&,const Spec&,int car,bool separate,bool numbers);
void roof(Model&,const Spec&,int car);
Model rotor();
}
