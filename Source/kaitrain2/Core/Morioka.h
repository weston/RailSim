#pragma once
#include "Geometry.h"

namespace rail {
// The two facing end cars used for the joining display. Their bodies
// retain their normal formation coordinates. Each cover and coupler is
// local to the closed nose tip with +X pointing out of its own car.
struct JoiningCar {
    Model body,head,wheel;
    Doors leaves;
};
bool canJoin(Series);
JoiningCar buildJoiningCar(Series);
inline constexpr double joiningSeconds=8.6;
double joiningGap(double seconds);
struct JoiningPose {
    Frame tip,body,left,right,head;
    std::array<Frame,4> wheels;
};
JoiningPose joiningPose(Series,double seconds);
}
