#pragma once
#include "Geometry.h"

namespace rail::mizu {
// d counts from the front of car 1 towards car 10. The opposite cab is
// built in the driver's local frame and turned once with its own bogies.
constexpr double floor=1.116,high=1.896,raised=2.133,passage=.235;
constexpr double shoulder=3.14,spring=3.989,crown=4.07,join=4.052;
constexpr double scale=1.45/1.65,edge=1.608;
struct Plan {
    int car;
    bool cab()const{return car==0 || car==9;}
    bool lounge()const{return car==4;}
    bool dining()const{return car==5;}
    bool suite()const{return car==6;}
    bool mixed()const{return car==3;}
    bool royal()const{return car==1 || car==2 || car==7 || car==8;}
    bool motor()const{return cab() || dining() || lounge();}
    bool wide()const{return mixed() || lounge();}
    double gate()const{return wide()?1.046:.844;}
    double end()const{return cab()?20.55:20.3;}
    double gallery(int j)const{return 6.312+1.509*j;}
    double sleeper(int j)const{return (j==0?3.812:j==1?9.147:16.749);}
};
V point(double y,double z,double raise);
void cab(Model&,const Spec&,bool rear);
Model balconyDoor(bool tail);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void roof(Model&,int car);
void interior(Model&,Plan,Seating*);
}
