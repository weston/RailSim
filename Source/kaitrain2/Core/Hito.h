#pragma once
#include "Geometry.h"

namespace rail::hito {
// Towards Hitoyoshi. The two observation rooms look out in opposite
// directions. Car 2 has the only paired window door, at its forward end.
inline constexpr double half=1.4,floor=1.22,sill=2.044,lintel=3.011,hip=3.283;
inline constexpr V up{0,0,1};
struct Plan {
    int car;
    constexpr bool buffet()const{return car==2;}
    constexpr bool leading()const{return car==1;}
    constexpr bool rear()const{return car==3;}
    constexpr double door()const{return leading()?17.443:buffet()?.98:2.194;}
    constexpr double entryWidth()const{return buffet()?.762:1.013;}
    constexpr double bay()const{return leading()?4.526:buffet()?1.876:4.006;}
    constexpr double pitch()const{return leading()?1.008:buffet()?1.092:1.027;}
    constexpr double seat(int j)const{return bay()+pitch()*j;}
    constexpr Surface wood()const{return rear()?PersimmonWood:buffet()?CherryWood:CamphorWood;}
    constexpr double endWindow()const{return leading()?.09:19.41;}
    constexpr double parlor()const{return leading()?3.814:15.519;}
    constexpr double centre()const{return seat(leading()?4:6)+pitch()*.5;}
    constexpr const char* code()const{return leading()?"OHAFU50 701":buffet()?"OHA50 701":"OHAFU50 702";}
};
void trimEngine(Model&,double);
void paintSide(Model&,Plan,int side);
void interior(Model&,Plan,Seating*);
void lounge(Model&,Plan);
void shop(Model&,Plan);
Model coach(const Spec&,int car,Seating*,Model*,Doors*);
}
