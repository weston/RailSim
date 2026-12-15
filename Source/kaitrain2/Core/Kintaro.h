#pragma once
#include "Geometry.h"

namespace rail::kintaro {
// Both halves are drawn cab-first. The trailing half turns around
// the head of the automatic coupler, 40 cm past its car boundary.
inline constexpr double unit=12.1,collector=3.53;
inline constexpr Frame turn={{-unit,0,0},{-1,0,0},{0,-1,0}};
V point(double y,double z,double lift=0.);
void cab(Model&,bool annaka,bool rear);
void body(Model&,bool rear);
// The collector works in rail coordinates after the cabin is sized.
std::array<Model,5> links();
std::array<Frame,5> pose(bool rear,double lift);
void collectorBase(Model&,bool rear,bool moving);
}

namespace rail::taki {
inline constexpr double cx=-5.25,cz=2.018,radius=1.13;
Model car(const Spec&,int index,bool split,Model* trucks);
Model number(int index);
void truckFrame(Model&,double x);
}
