#pragma once
#include "Geometry.h"

namespace rail::jacobs {
// Two frames meet over each intermediate truck. The car on the
// leading side owns that truck, so motion has only one source.
enum class Stand { Leading, Motor, Trailer, FS508B, FS508A, FS008 };
inline Stand truck(const Spec& s,int car,int pair){
    const bool end=(!car && !pair) || car==s.cars-1;
    if(s.lse()){
        if(end)return Stand::FS508B;
        // Both bogies of SaHa 7154 and SaHa 7054 are unpowered.
        return car==1 || car==2 || car==7 || car==8?Stand::FS008:Stand::FS508A;
    }
    if(end)return Stand::Leading;
    return car==4?Stand::Trailer:Stand::Motor;
}
inline double pivot(const Spec& s,int car,int pair){
    return !car && !pair?-s.bogieInset():s.truckInset(car,true)-s.length(car);
}
Model chassis(Stand);
Frame suspension(const Spec&,int car,int pair,double distance,Frame parent,const Corridor*,
                  bool reverse=false,bool otherTrack=false);
Frame bearing(Frame truck,double pivot,Frame wheel);
}
