#pragma once
#include "Geometry.h"

namespace rail::izu {
// RS1, numbered from the Shimoda cab. In cars 1 to 7 positive y
// faces the ocean. Work in the turned cab frame on the Tokyo trailer.
constexpr double top=3.85,eaves=3.22,deck=1.14,seam=3.62,gateWidth=1.012;
constexpr double scale=1.473/1.65;
struct Plan {
    int car,rows;
    double first;
    bool premium()const{return !car;}
    bool rear()const{return car==7;}
    bool cab()const{return premium() || rear();}
    bool rooms()const{return car==1 || car==2;}
    bool cafe()const{return car==3;}
    bool motor()const{return !cab() && !cafe();}
    double floor()const{return premium()?1.32:deck;}
    double pitch()const{return premium()?1.25:1.16;}
    double at(int row)const{return first+row*pitch();}
    double start()const{return first-pitch()*.5;}
    double stop()const{return start()+pitch()*rows;}
    int width(int row)const{return premium()?2:car==4 && row<2?1:3;}
    double suiteEdge(int j)const{
        constexpr double split[]={0,4.054,7.042,10.03,14.084};
        return (car==1?3.31:1.415)+split[j];
    }
    double suite(int j)const{return .5*(suiteEdge(j)+suiteEdge(j+1));}
};
inline Plan plan(int car){
    switch(car){
        case 0:return {car,10,5.069};
        case 4:return {car,6,9.34};
        case 5:return {car,12,2.039};
        case 6:return {car,10,2.039};
        case 7:return {car,8,5.594};
        default:return {car,0,0.};
    }
}
V point(double y,double z,double raise);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void interior(Model&,Plan,Seating*,bool separate);
void rooms(Model&,Plan,Seating*);
void cafeteria(Model&);
Model chair(bool premium,bool fine=true);
void partition(Model&,double d,double floor,int from,int style);
void roof(Model&,Plan);
}
