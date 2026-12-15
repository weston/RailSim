#pragma once
#include "Geometry.h"

namespace rail::vse {
// 50001 x 10 runs with 11 trucks. Each intermediate truck is shared
// and follows a shorter chord than the bodies riding on top of it.
enum class Stand { Leading, Motor, Trailer };
inline constexpr double pitch=1.05,frontPitch=1.15,gallery=2.539;
inline constexpr double ordinary=1.12,low=1.06,ledge=1.862;
inline constexpr double seam=6.683,arch=3.915;
struct Saloon {
    int car,rows;
    double first;
    bool end()const{return car==0 || car==9;}
    bool saloon()const{return car==2;}
    bool cafe()const{return car==2 || car==7;}
    double at(int row)const{return first+row*pitch;}
    double gate()const{return end()?7.384:cafe()?8.546:1.087;}
    double opening()const{return end()?.899:cafe()?1.143:1.024;}
    double floor()const{return end()?low:ordinary;}
};
inline Saloon plan(int car){
    switch(car){
        case 0:case 9:return {car,8,8.465};
        case 2:return {car,2,1.116};
        case 1:case 3:case 4:return {car,10,2.524};
        case 7:return {car,3,10.057};
        default:return {car,10,13.25-2.524-9*pitch};
    }
}
inline Stand truck(int car,int pair){
    if((car==0 && pair==0) || car==9)return Stand::Leading;
    return car==4?Stand::Trailer:Stand::Motor;
}
inline double pivot(const Spec& s,int car,int pair){
    return !car && !pair?-s.bogieInset():s.truckInset(car,true)-s.length(car);
}
Model chassis(Stand);
Frame suspension(const Spec&,int car,int pair,double distance,Frame parent,const Corridor*,bool reverse=false);
Frame bearing(Frame truck,double pivot,Frame wheel);
V point(double y,double z,double lift=0.);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void roof(Model&,int car);
void cabin(Model&,Seating*,const Saloon&,bool separate);
Model chair();
}
