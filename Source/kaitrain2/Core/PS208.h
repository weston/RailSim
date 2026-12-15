#pragma once
#include "Geometry.h"

namespace rail {
// The two E5 collectors mount on the same side of the centre line. The
// arms face opposite ways. Each head remains level as the elbow folds.
using CollectorLinks=std::array<Model,3>;
using CollectorPose=std::array<Frame,3>;
CollectorLinks ps208Links();
CollectorPose ps208Pose(const Spec&,int car,double lift);
Model ps208Base(const Spec&);
void ps208(Model&,const Spec&,int car);
}
