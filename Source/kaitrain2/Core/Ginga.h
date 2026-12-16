#pragma once
#include "Geometry.h"

namespace rail::ginga {
// Working the westbound service, C58 239 leads the light end of the
// gradient. Distances in the four KiHa 141 cars increase towards Kamaishi.
inline constexpr double width=1.4,floor=1.24,sill=2.073,head=2.919,hip=3.419;
inline constexpr V up{0,0,1};
struct Plan {
    int car;
    constexpr bool motor()const{return car==1 || car==4;}
    constexpr bool library()const{return car==2;}
    constexpr bool shop()const{return car==4;}
    constexpr bool stars()const{return car==1;}
    constexpr Surface lacquer()const{return car==1?Body:car==2?Blue:car==3?CabBlue:Safflower;}
    constexpr double length()const{return 19.5;}
    constexpr const char* code()const{return car==1?"KIHA142 701":car==2?"KISAHA144 702":car==3?"KISAHA144 701":"KIHA143 701";}
    constexpr double window(int j)const{return 4.2+j*1.582;}
    constexpr int first()const{return stars()?4:0;}
    constexpr int end()const{return shop()?3:8;}
    constexpr int panes()const{return shop()?5:8;}
    constexpr double unit()const{return stars()?1.16:shop()?18.34:0.;}
};
void sideArt(Model&,Plan,int side);
void mark(Model&,double height);
void inhabit(Model&,Plan,Seating*);
void coachEnd(Model&,Plan,int end);
void machinery(Model&,const Spec&,Plan,Model*);
Model coach(const Spec&,int car,Seating*,Model*,Doors*);
}
