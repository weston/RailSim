#pragma once
#include "Geometry.h"

namespace rail::kyoto {
inline constexpr V up{0,0,1};
inline constexpr double body=17.5,floor=1.236,half=1.4,rim=1.934,eaves=4.308;
inline constexpr double hingeY=1.353,hingeOffset=.391,bench=1.668;
inline constexpr int bays(int car){return car==1?9:8;}
inline constexpr double opening(int i){return 1.23+i*1.88;}
inline constexpr double pivot(int k){return k>0?.286:-1.233;}
void blossom(Model&,V c,int dir,double r);
Model coach(const Spec&,int car,Seating*,Model* trucks,Doors*,bool separate);
void interior(Model&,int car,Seating*);
Model tipSeat(int side);
Frame swing(const Spec&,int car,int index,double t);
}
