#pragma once
#include "Geometry.h"

namespace rail::aichi {
inline constexpr Frame reverse={{-18.,0,0},{-1,0,0},{0,-1,0}};
// Rail coordinates for a slow-speed cutaway under the leading hood.
inline constexpr V engine={-4.655,0,1.763};
inline constexpr double crank=.1,rod=.383,bore=.18,stroke=.2;
inline constexpr double fan=2.031;
void diesel(Model&,Model* hood);
void truck(Model&,double x,bool middle);
void door(Model&,int k,double d);
V point(double y,double z,double lift=0.);
Model block();
Model shaft();
Model piston();
Model link();
std::array<Frame,25> cycle(double angle);
Model fanBlades();
}

namespace rail::oil {
Model wagon(const Spec&,int car,bool split,Model* trucks);
Model numbers(int car);
}
