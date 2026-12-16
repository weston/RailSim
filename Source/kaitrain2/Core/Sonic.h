#pragma once
#include "Geometry.h"

namespace rail::sonic {
// Original six-car White Sonic. Distances are measured from the end
// nearer car 1, except on car 6 which is built from its driving end.
inline constexpr double floor=1.15,top=3.435,brow=top-.36,step=4.598;
inline constexpr double normal=.98,first=1.15,gate=.9,partition=4.742;
struct Room {
    int rows;
    double front;
    bool green=false;
    constexpr double pitch()const{return green?first:normal;}
    constexpr double row(int i)const{return front+(i+.5)*pitch();}
    constexpr double back()const{return front+pitch()*rows;}
    constexpr int across()const{return green?3:4;}
};
inline constexpr Room premium{4,4.772,true};
struct Plan {
    int car;
    constexpr bool rear()const{return car==5;}
    constexpr bool cab()const{return !car || rear();}
    constexpr bool collector()const{return car==1 || car==4;}
    constexpr bool wood()const{return !car;}
    constexpr double door()const{return !car?12.595:rear()?18.01:3.39;}
    constexpr Room ordinary()const{
        return !car?Room{7,13.521}:rear()?Room{12,4.82}:car==1?Room{12,7.768}:Room{15,4.828};
    }
    constexpr bool missing(int row,int place)const{return car==1 && row<2 && place==1;}
    constexpr int seats()const{return car==0?40:car==1?46:rear()?48:60;}
    constexpr double y(Room room,int j)const{
        if(room.green)return j==0?-1.117:j==1?.389:1.171;
        return (rear()?-1.:1.)*(j<2?-1.:1.)*(j==0 || j==3?1.15:.564);
    }
};
static_assert(Plan{0}.seats()+Plan{1}.seats()+3*Plan{2}.seats()+Plan{5}.seats()==314);
V point(const Spec&,double y,double z,double off);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void roof(Model&,Plan);
void interior(Model&,Plan,Seating*,bool separate);
Model chair(bool green);
}
