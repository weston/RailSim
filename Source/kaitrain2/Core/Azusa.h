#pragma once
#include "Geometry.h"

namespace rail::azusa {
// S103 runs as cars 4–12 without the short Fuji Excursion portion.
// Start at the cab on end vehicles. All other cars start at Shinjuku.
inline constexpr double floor=1.13,top=3.54,spring=top-.36,seam=2.164,visor=4.764;
inline constexpr double gate=.901,windowHeight=.752,windowCenter=2.271;
struct Plan {
    int car;
    constexpr int number()const{return car+4;}
    constexpr bool rear()const{return car==8;}
    constexpr bool cab()const{return !car || rear();}
    constexpr bool green()const{return car==5;}
    constexpr bool luggage()const{return car==1 || car==3 || car==6 || rear();}
    constexpr bool services()const{return car==0 || car==2 || car==4 || car==5 || car==7;}
    constexpr int rows()const{return green()?8:rear()?15:!car?12:luggage()?17:16;}
    constexpr double pitch()const{return green()?1.16:.96;}
    constexpr double start()const{return rear()?6.091:!car?5.084:green()?1.262:.823;}
    constexpr double stop()const{return start()+pitch()*rows();}
    constexpr double row(int i)const{return start()+(i+.5)*pitch();}
    constexpr double side(int j)const{return (rear()?-1.:1.)*(j<2?-1.:1.)*(j==0 || j==3?1.163:.567);}
    constexpr bool inRack(int i,int j)const{return luggage() && i==(rear()?0:rows()-1) && j>=2;}
    constexpr bool clear(int i,int j)const{return (green() || car==6) && i<2 && j==1;}
    constexpr bool fitted(int i,int j)const{return !inRack(i,j) && !clear(i,j);}
    constexpr int places()const{return rows()*4-2*int(luggage())-2*int(green() || car==6);}
};
constexpr int seats(){
    int total=0;
    for(int i=0;i<9;i++)total+=Plan{i}.places();
    return total;
}
static_assert(seats()==524);
V point(double y,double z,double off);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void roof(Model&,Plan);
void interior(Model&,Plan,Seating*,bool separate);
Model chair(bool green);
}
