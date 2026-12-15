#pragma once
#include "Geometry.h"

namespace rail::spx {
// Number the cars from the Nikko end. The painted vehicle suffix
// counts the other way. Work from the closest cab on cars 1 and 6.
constexpr double top=3.58,spring=3.22,floor=1.125,crew=4.493,seam=4.165;
constexpr double doors=.94,scale=1.415/1.65;
struct Plan {
    int car,rows;
    double first,pitch;
    bool lounge()const{return !car;}
    bool suite()const{return car==5;}
    bool cab()const{return lounge() || suite();}
    bool premium()const{return car==1;}
    bool box()const{return car==4;}
    bool rowsOnly()const{return car>=1 && car<=3;}
    double at(int row)const{return first+row*pitch;}
    double start()const{return first-pitch*.5;}
    double stop()const{return start()+pitch*rows;}
    int width(int row)const{
        if(premium())return row==11?2:3;
        if(box() && row>=4)return 1;
        return 4;
    }
    double window(int j)const{
        // Each window on the plain corridor side of the suite car
        // sits opposite a four-seat compartment.
        return lounge()?5.333+1.306*j:j<3?5.271+1.31*j:9.862+2.396*(j-3);
    }
};
inline Plan plan(int car){
    switch(car){
        case 0:case 5:return {car,0,0,0};
        case 1:return {car,12,5.159,1.2};
        case 4:return {car,6,3.628,1.178};
        default:return {car,14,1.016,1.1};
    }
}
V point(double y,double z,double raise);
void cab(Model&,const Spec&,bool rear);
void roof(Model&,Plan);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate,bool showroom);
void interior(Model&,Plan,Seating*,bool separate,bool showroom);
Model chair(bool premium,bool fine=true);
}
