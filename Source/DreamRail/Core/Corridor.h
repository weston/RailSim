#pragma once
#include "Journey.h"
#include <vector>

namespace rail {
inline constexpr int inlandSea=3;
double bridgeElevation(double fromOkayama);
struct Survey {
    double height,heading;
    int structure;
    double left,right;
    bool tea=false;
};

// One instance per journey. Geometry chunks and the moving camera each
// choose a nearby X origin, keeping millimetre rail details at 500+ km.
class Corridor {
    std::vector<V> samples;
public:
    std::vector<Survey> terrain;
    double distance=0,base=0,boarding=-12.6;
    // Metres of usable platform behind each stopping mark.
    int platformReach=110;
    // Optional bearings at 40 m intervals measured from station A.
    std::vector<float> bends;
    // Moving end of the reserved path in metres. A negative value means
    // that the destination is the next compulsory stop.
    double authority=-1;
    // A host with its own streamed city renderer can replace the lots
    // while retaining survey, roads, utilities, platforms and yards.
    bool cityRenderer=false;
    bool outing=false;
    bool shortRide=false;
    bool returning=false;
    bool provingGround=false;
    bool wetland=false;
    int seed=0,departure=0,arrival=0,tracks=1;
    std::array<int,2> industry{};
    std::array<int,2> works{};
    bool urban(int segment)const;
    double chainage(double s)const{return returning?distance-s:s;}
    bool across(double s)const{return section(int(s/160.)).structure==inlandSea;}
    void prepare();
    V point(double s)const;
    Survey section(int i)const;
};
}
