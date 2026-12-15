#pragma once
#include "Geometry.h"

namespace rail::lse {
// LSE 7004 x 11, restored vermilion paint. From Hakone-Yumoto to
// Shinjuku. The observation rooms are below the cab at each end.
inline constexpr int numbers[]={7804,7704,7154,7604,7504,7404,7304,7204,7054,7104,7004};
inline constexpr double pitch=.97,gallery=1.936,deck=1.185,low=1.099;
inline constexpr double seam=5.346,shoulder=3.034,arch=3.473;
inline bool collector(int i){return i==1 || i==4 || i==6 || i==9;}
struct Saloon{
    int car,rows;
    double first;
    bool end()const{return car==0 || car==10;}
    bool pantry()const{return car==2 || car==8;}
    bool wash()const{return car==3 || car==7;}
    bool wide()const{return car==2;}
    bool halfFirst()const{return !end() && car>=5 && !pantry();}
    double gate()const{return lseGate(car);}
    double at(int i)const{return first+i*pitch;}
    double floor()const{return end()?low:deck;}
};
inline Saloon plan(int car){
    switch(car){
        case 0:case 10:return {car,9,6.697};
        case 1:case 4:return {car,11,1.699};
        case 2:return {car,8,4.532};
        case 3:return {car,9,3.639};
        case 7:return {car,9,.701};
        case 8:return {car,8,.778};
        default:return {car,11,.701};
    }
}
V point(double y,double z,double lift=0.);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,FoldingDoors*,Seating*,bool separate);
void interior(Model&,Seating*,const Saloon&,bool separate);
void roof(Model&,int car);
Model chair();
}
