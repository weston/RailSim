#pragma once
#include "Geometry.h"

namespace rail::swallow {
// The mid-1950s express from Nagoya to Osaka. Slots 2–6 and 7–8,
// 10–12 repeat a shell. Keep the plates and numbers separate.
inline constexpr double span=19.5,half=1.4,floor=1.196,hip=3.31,sill=2.041,lintel=2.887;
inline constexpr double rear=17.883,doorHalf=.389;
inline constexpr V up{0,0,1};
struct Plan {
    int car;
    constexpr bool guard()const{return car==1;}
    constexpr bool third()const{return car>0 && car<=6;}
    constexpr bool dining()const{return car==9;}
    constexpr bool first()const{return car==13;}
    constexpr bool second()const{return car==7 || car==8 || (car>=10 && car<=12);}
    constexpr int rows()const{return guard()?12:third()?20:second()?11:0;}
    constexpr double pitch()const{return third()?.835:1.25;}
    constexpr double bay(int row)const{return (guard()?8.481:third()?1.778:4.461)+pitch()*row;}
    constexpr double end()const{return first()?rear:span;}
    constexpr int source()const{return second()?7:third() && !guard()?2:car;}
    constexpr Surface wood()const{return first()?PersimmonWood:second()?CherryWood:CamphorWood;}
    constexpr Surface band()const{return first()?Linen:second()?CabTurquoise:Body;}
};
inline constexpr double tableAt(int j){return 2.421+1.856*j;}
Model coach(const Spec&,int car,Seating*,Model*,Doors*,bool separateInterior);
Model numbers(int car);
Model deckDoor();
Frame swing(const Spec&,int car,double fraction,int which=0);
void headboard(Model&,V center,bool tail);
void emblem(Model&,int side,double y);
void interior(Model&,Plan,Seating*);
void restaurant(Model&);
void salon(Model&,Seating*);
void observation(Model&,bool separate);
}

namespace rail::imperial {
Model coach(const Spec&,int car,Seating*,Model*,Doors*,bool separateInterior);
void interior(Model&,int car,Seating*,bool separateInterior);
}

namespace rail::vintage {
inline constexpr double pitch=1.47;
inline bool guard(const Spec& s,int car){return car==s.cars-1 || (s.degoichi() && car==4);}
inline int count(const Spec& s,int car){return s.parcels(car)?6:guard(s,car)?10:11;}
inline double window(int j){return 2.39+j*pitch;}
inline double first(const Spec& s,int car){return window(s.parcels(car)?5:0);}
inline constexpr double hatch=4.187;
inline constexpr double panel=.873;
Model shutter(int side,int leaf);
Model trunks(int index);
void stores(Model&,bool shop);
Model numbers(int car);
Model coach(const Spec&,int car,Seating*,Model*,Doors*,bool separateInterior);
void compartment(Model&,const Spec&,int car,Seating*);
}
