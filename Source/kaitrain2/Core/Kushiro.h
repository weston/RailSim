#pragma once
#include "Geometry.h"

namespace rail::kushiro {
// Looking from the engine towards the end, the river windows run
// along +y. The counter seats stay on that side in both end cars.
inline constexpr double floor=1.181,sill=1.994,head=2.979,belt=1.684,lintel=3.262;
struct Plan {
    int car;
    constexpr bool crane()const{return car==1 || car==5;}
    constexpr bool cafe()const{return car==2;}
    constexpr int bays()const{return crane()?6:cafe()?10:9;}
    constexpr double length()const{return cafe()?19.5:20.8;}
    constexpr double width()const{return cafe()?1.4:1.45;}
    constexpr double pitch()const{return crane()?1.974:cafe()?1.505:1.803;}
    constexpr double start()const{return crane()?(car==1?5.158:3.798):cafe()?2.43:1.814;}
    constexpr double window(int j)const{return start()+(j+.5)*pitch();}
    constexpr double windowWidth()const{return crane()?1.719:cafe()?.981:1.546;}
    constexpr double stove()const{return cafe()?start()+pitch()*1.5:start()+pitch()*8.;}
    constexpr V grill()const{return {-stove(),.838,1.979};}
    constexpr Surface fabric()const{return crane()?PlumWeave:cafe()?MossFabric:IndigoWeave;}
    constexpr const char* number()const{
        return car==1?"SUHAFU14 505":car==2?"SUHASHI44 1":car==3?"OHA14 526":car==4?"OHA14 519":"SUHAFU14 507";
    }
};
void furnish(Model&,Plan,Seating*);
void stove(Model&,Plan);
void bird(Model&,V center,V right,V up,double radius,Surface ink);
void detail(Model&,const Spec&,Plan,Model* trucks);
Model coach(const Spec&,int car,Seating*,Model* trucks,Doors*);
}
