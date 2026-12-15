#pragma once
#include "Geometry.h"

namespace rail::parcel {
// Tokyo end to Osaka end. Each Mc250 and M251 takes one box, each
// T260 and T261 two. Container origins are at the middle of the floor.
inline constexpr double deck=1.,width=2.49,height=2.641,length=9.41,half=length*.5;
inline constexpr double crewHalf=.374;
inline int count(int car){return car<2 || car>=14?1:2;}
inline bool tail(int car){return car==15;}
inline double bay(int car,int slot=0){
    if(car==0)return 14.935;
    if(tail(car))return 19.9-14.935;
    if(car==1 || car==14)return 9.75;
    return slot?14.724:4.976;
}
inline double pan(int car){
    // The collectors stand at opposite ends of each power pair.
    return car==0?3.768:car==15?19.9-3.768:car==1?16.744:19.5-16.744;
}
inline int copyOf(int car){return car>=4 && car<14?2+(car%2):car;}
void nose(Model&,const Spec&,bool rear);
V point(double y,double z,double lift=0.);
void door(Model&,int k,double d);
void frame(Model&,const Spec&,int car,bool fixedDoor);
void truck(Model&,double cx,bool drive);
Model container(bool blue=false);
}
