#pragma once
#include "Geometry.h"

namespace rail::hino {
// HV51 in Nagoya-first order. The outward-facing cab of Ku 80151 is
// turned as a unit. Reverse both the three-abreast plan and chair yaw
// there to preserve a continuous aisle and a common direction of travel.
inline constexpr double deck=1.14,high=1.86,seam=3.237,gateWidth=.9;
struct Plan {
    int car,rows;
    double first;
    bool premium()const{return car==0 || car==7;}
    bool motor()const{return car==1 || car==2 || car==4 || car==6;}
    int cols()const{return premium()?3:4;}
    double pitch()const{return premium()?1.30:1.16;}
    double at(int row)const{return first+row*pitch();}
    double begin()const{return first-pitch()/2;}
    double end()const{return begin()+rows*pitch();}
    double floor()const{return premium()?high:deck;}
    bool fitted(int row,int col)const{
        // The aisle widens at the car 6 accessible end.
        return car!=5 || col<2 || row>=2 || (row==1 && col==2);
    }
    double lateral(int col)const{
        if(premium())return (car==7?-1:1)*(col==0?-1.099:col==1?-.364:1.082);
        return (col<2?-1.:1.)*(col==0 || col==3?1.212:.599);
    }
};
inline Plan plan(int car){
    constexpr Plan cars[]={{0,7,5.492},{1,13,4.863},{2,13,4.863},{3,10,6.641},
        {4,12,4.876},{5,11,6.129},{6,13,4.863},{7,7,5.492}};
    return cars[car];
}
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void interior(Model&,const Spec&,Plan,Seating*,bool separate);
V point(double y,double z,double outward);
void cab(Model&,const Spec&,bool rear);
using Chair=std::array<Model,4>; // shell, moving cushion, back, leg rest
Chair chair(bool premium);
std::array<Frame,3> position(bool premium,double fraction);
Model upright(const Chair&,bool premium);
}
