#pragma once
#include "Geometry.h"

namespace rail::ginza {
// Local measurements use metres before sizeBody. The shared station
// height raises the floor and the entrance equipment above real level.
inline constexpr double floor=1.243,top=3.476,halfDoor=.65;
inline bool openBay(const Spec& s,Car role,int gap,int k){
    if(role!=Car::Coach)return gap==3 && k<0;
    return s.ginzaRetro() && gap==0 && k>0;
}
inline bool priority(Car role,int gap,int k){
    return gap==3 && (k>0 || role==Car::Coach);
}
inline double jamb(const Spec& s,Car role,int i){return localEntry(s,role,i);}
void saloon(Model&,const Spec&,int car,Seating*,Doors*);
void bench(Model&,const Spec&,Car,int gap,int k,double a,double b,Seating*);
void cabin(Model&,const Spec&,Car role);
void handle(Model&,V center,Surface grip,bool ring);
void truck(Model&,Car role,double x,int k);
}
