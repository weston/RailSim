#pragma once
#include "Geometry.h"

namespace rail::koki {
// A 107 frame has 19.6 metres between the heads, with the extra
// coupling allowance on the last wagon. All dimensions in metres.
inline constexpr double deck=1.,body=19.6,boxLength=3.715,boxWidth=2.45,boxHeight=2.5;
inline double bay(int slot){return 2.0055+slot*3.776;}
inline double longBay(int slot){return slot?14.44:4.848;}
inline int color(int car,int slot){
    int id=(car*11+slot*19+car*slot*3)%31;
    return id==6 || id==24 || id==16?2:id%3==1?1:0;
}
Model dryBox(int style);
Model number(int car);
Model wagon(const Spec&,int car,bool empty,Model* trucks);
void freightTruck(Model&,double x);
void driveTruck(Model&,double x,bool middle);
void gangwayDoor(Model&,int k,double distance,Surface trim=CabBlue);
void efCab(Model&,const Spec&,bool rear);
void efBody(Model&,const Spec&);
V point(double y,double z,double lift=0.);
}
