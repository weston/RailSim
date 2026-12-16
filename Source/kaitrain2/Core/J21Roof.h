#pragma once
#include "Geometry.h"

namespace rail::j21roof {
// The J21 roof has three cross-frame collectors. The unit on car 9
// remains raised. At a change of ends the two outer units swap roles.
using Parts=std::array<Model,5>;
using Pose=std::array<Frame,5>;
inline constexpr double position=2.973;
Model lip(const Spec&);
Model well(const Spec&);
Parts links();
Pose pose(const Spec&,double lift);
void install(Model&,const Spec&,int car);
}
