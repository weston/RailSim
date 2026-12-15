#pragma once
#include "Geometry.h"

namespace rail::odakyu {
// 70051 x 7. Car 1 leads towards Hakone. Work from each outer end
// towards car 4 when placing the window sets. Car 7 is turned as a unit.
inline constexpr double join=5.961,crew=6.556,service=20.127;
inline constexpr double pitch=.983,cushion=1.684,observation=1.895;
inline constexpr double low=1.91,high=2.91,edge=.815;
inline constexpr double through=1.244,tread=.44;
struct Saloon {
    int car,rows;
    double first;
    bool end()const{return car==0 || car==6;}
    bool mirrored()const{return car==4 || car==5;}
    double at(int row)const{return first+row*pitch;}
    double start()const{return first-.658;}
    double last()const{return at(rows-1)+.658;}
    bool present(int row,int column)const{
        if(car!=3 || row>1)return true;
        return row==0?column==3:column!=1;
    }
};
inline Saloon plan(int car){
    switch(car){
        case 0:case 6:return {car,10,7.764};
        case 1:return {car,15,4.52};
        case 5:return {car,15,19.45-4.52-14*pitch};
        case 2:return {car,16,3.537};
        case 4:return {car,16,19.45-3.537-15*pitch};
        default:return {car,11,8.452};
    }
}
void cab(Model&,const Spec&,bool rear);
V point(double y,double z,double raise=0.);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate,bool separateInterior);
void roof(Model&,const Spec&,int car);
void saloon(Model&,const Spec&,const Saloon&,Seating*,bool separate,bool separateInterior);
// Folding ladder stows between the observation lounge and raised cab.
inline constexpr V hinge{-5.518,-.931,3.037};
inline constexpr double drop=.922,extension=.801;
std::array<Model,2> ladder();
Model chair();
}
