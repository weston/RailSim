#pragma once
#include "Geometry.h"

namespace rail::maxi {
// Plates and seats are authored in the same longitudinal coordinates
// as the working doors. The rear driving vehicle reverses on assembly.
inline constexpr double base(int floor){return floor==2?platform:floor?upperDeck:lowerDeck;}
inline constexpr double cushion(int floor){return base(floor)+.39;}
inline double gateWidth(Plan p,int gate){
    return p.first?1.05:!gate && p.end()?.653:1.003;
}
Model chair(Plan,int style);
void wall(Model&,const Spec&,Plan,int side,Doors*);
void saloon(Model&,Plan,Seating*,bool fixed,bool separate);
void kiosk(Model&,Plan,bool separate);
}
