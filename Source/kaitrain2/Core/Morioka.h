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
// The same series can supply both end cars. The train on the left
// approaches the waiting tail with its own leading car.
struct JoiningEnd {
    Series id;
    bool moving;
};
bool canJoin(Series);
std::array<JoiningEnd,2> joiningPair(Series);
JoiningCar buildJoiningCar(JoiningEnd);
// Reuse the same pocket and open covers on the working 16-car E4.
Model pairedMaxCar(Car,CarBuild);
inline constexpr double joiningSeconds=8.6;
double joiningGap(double seconds);
struct JoiningPose {
    Frame tip,body,left,right,head;
    std::array<Frame,4> wheels;
};
JoiningPose joiningPose(JoiningEnd,double seconds);
}
