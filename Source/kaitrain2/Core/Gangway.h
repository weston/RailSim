#pragma once
#include "Engines.h"

namespace rail {
// Body and end stampings must meet at the same profile, including the
// lower skirt of the double-deck coaches and the arched excursion roofs.
inline V coachEdge(const Spec& s,double x,double h,bool split,bool top,int i){
    if(top)return coachRim(x,h,i,s.steam() || s.series==Series::SevenStars ||
                              s.bodySeries()==Series::Jet500 || s.series==Series::E6);
    double y=1.65*std::cos(i*pi/48);
    double lift=std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
    return {x,y,(split?.905:1.27)+(s.conventional()?-.337:split?-.31:-.98)*lift};
}
void gangwayEnd(Model&,const Spec&,double height,bool split,Car role,Surface metal,double sideDepth=0.);
}
