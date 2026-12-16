#pragma once
#include "Geometry.h"

namespace rail {
// The 12 Series behind D51 498 and C58 363. The guard's office
// displaces a seating bay at each end of the rake. Car 1 is next
// to the tender. Coordinates follow each car, including the tail.
struct TakasakiPlan {
    bool generator,reverse;
    int bays;
    double near,far,length;
    static constexpr double pitch=1.58, leaf=.428;
    double window(int i)const{return near+(i+.5)*pitch;}
    double gate(int i)const{return i?far+.498:near-.498;}
};
inline TakasakiPlan takasakiPlan(const Spec& s,int car){
    const bool end=car==1 || car==s.cars-1;
    // The washroom and folding doorway change ends in the second half.
    const bool reverse=s.paleo()?car%2==0:car>=4;
    const int n=end?10:11;
    const double span=n*TakasakiPlan::pitch;
    const double start=reverse?2.246:s.length(car)-2.246-span;
    return {end,reverse,n,start,start+span,s.length(car)};
}
Frame foldingPose(const Spec&,int car,int part,double fraction);
// The central Oha cars share a shell and gear in pairs. Their number
// plates remain separate, even in the four-cell manufacturing hall.
inline int takasakiShell(const Spec& s,int car){
    return !s.takasaki()?car:car==3?2:car==5?4:car;
}
Model takasakiNumbers(const Spec&,int car);
Model takasakiCoach(const Spec&,int car,Seating*,Model* frame,FoldingDoors*,Model* sash);
}
