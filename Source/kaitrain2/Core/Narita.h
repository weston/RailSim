#pragma once
#include "Geometry.h"

namespace rail::narita {
// Ne008 viewed from the Tokyo end. Work in the direction of the cab
// at each end, then turn the entire Green Car into the finished train.
inline constexpr double floor=1.14,top=3.655,spring=top-.36,gate=.926;
inline constexpr double seam=2.308,visor=4.417,bagFloor=1.237;
struct Plan {
    int car,rows;
    double first;
    bool green()const{return car==5;}
    bool cab()const{return !car || green();}
    bool accessible()const{return car==4;}
    double pitch()const{return green()?1.16:1.02;}
    double at(int i)const{return first+i*pitch();}
    double start()const{return first-pitch()*.5;}
    double stop()const{return start()+pitch()*rows;}
    bool fitted(int i,int j)const{return !accessible() || i!=13 || j==0 || j==3;}
    double side(int j)const{
        double y=(j<2?-1.:1.)*(j==0 || j==3?1.185:.596);
        return green()?-y:y;
    }
};
inline Plan plan(int car){
    if(!car)return {car,10,6.543};
    if(car==5)return {car,7,7.197};
    return {car,14,3.37};
}
inline double frontBag(Plan p){return p.start()-.782;}
inline double rearBag(Plan p){return p.stop()+.782;}
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void interior(Model&,Plan,Seating*,bool separate);
V point(double y,double z,double off);
void cab(Model&,const Spec&,bool rear);
Model chair(bool green);
}
