#pragma once
#include "Geometry.h"

namespace rail::seto {
// I1, starting with car 1 at the Takamatsu end. Each room supplies the
// opening in the skin, its fittings and its ticketed sleeping places.
// Positions are measured from the cab before turning car 7 around.
enum class Kind { Single, TwinBunk, Solo, Deluxe, Twin, Nobi, Lounge };
struct Room {
    Kind kind;
    int number,side;
    double at,floor;
    bool upper()const{return floor>2.;}
    int guests()const{return kind==Kind::Lounge?0:kind==Kind::Twin || kind==Kind::TwinBunk?2:1;}
};
inline constexpr double lower=.397,upper=2.129,landing=1.27,pitch=2.041;
inline constexpr double soloFloor=1.271,soloUpper=2.684;
inline constexpr double matFloor=1.319,matUpper=2.67,matPitch=.907;
inline constexpr double widePitch=2.353;
inline bool motor(int i){return i==2 || i==4;}
inline double opening(int i){return i==1?1.016:.75;}
inline int outward(int car){return car==0 || car==6?-1:1;}
inline double gate(const Spec& s,int car){
    return car==0 || car==6?-s.door():-entryCenter(s,Car::Coach,0,car);
}
std::vector<Room> plan(int car);
void sleeper(Model&,const Spec&,int car,Seating*,Doors*,bool exteriorOnly);
void furniture(Model&,const Spec&,int car,const std::vector<Room>& rooms,Seating*);
void roof(Model&,const Spec&,int car);
void collector(Model&,const Spec&,int car);
}
