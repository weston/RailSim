#pragma once
#include "Geometry.h"

namespace rail::ae {
// AE01, with car 1 (airport end) leading. Distances run back from the
// cab of each driving car, or from the airport end of a trailer.
inline constexpr double floor=1.10,top=3.64,spring=top-.36;
inline constexpr double seam=3.941,pitch=1.05,opening=1.,service=.798;
struct Plan {
    int car,rows;
    double first;
    bool rear()const{return car==7;}
    bool cab()const{return !car || rear();}
    bool motor()const{return car!=4 && car!=5;}
    double at(int i)const{return first+i*pitch;}
    double start()const{return first-.5*pitch;}
    double stop()const{return start()+pitch*rows;}
    double rack()const{return rear()?stop()+.786:start()-.786;}
    bool seat(int i,int j)const{return car!=4 || i || j>=2;}
    double side(int j)const{
        double y=(j<2?-1.:1.)*(j==0 || j==3?1.174:.578);
        return rear()?-y:y;
    }
};
inline Plan plan(int car){
    switch(car){
        case 0:return {car,10,8.928};
        case 3:return {car,13,4.911};
        case 4:return {car,11,7.011};
        case 7:return {car,10,5.71};
        default:return {car,14,3.861};
    }
}
V point(double y,double z,double off);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void interior(Model&,Plan,Seating*,bool separate);
Model chair();
void roof(Model&,int car);
}
