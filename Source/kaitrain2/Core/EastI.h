#pragma once
#include "Geometry.h"

namespace rail::easti {
// S51's six cars are not interchangeable. At the rear we build the
// inspection end from its own cab, then rotate the car and all fittings.
void laboratory(Model&,const Spec&,int car,int side,Seating*,Doors*);
double constexpr shoe(int car){return car==1?-4.63:car==3?-8.23:-19.53;}
void roof(Model&,const Spec&,int car);
void instrument(Model&,double x);
void measuringTruck(Model&,double x);
}
