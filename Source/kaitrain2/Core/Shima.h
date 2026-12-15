#pragma once
#include "Geometry.h"

namespace rail::shima {
// SV01. Car 1 is Ku 50601 at the Kashikojima end. Positions follow
// Kintetsu's Osaka/Kyoto seating plan. The second cab is built facing
// forward, then rotated into place together with its observation seats.
inline constexpr double pitch=1.25,deck=1.15,observation=1.87;
inline constexpr double upper=2.047,lower=.343,counter=5.336,bay=1.515;
inline constexpr double firstChair=5.184,stoolPitch=1.039;
inline constexpr double western=4.269,japanese=7.481,saloon=12.527,booth=2.238;
inline constexpr double seam=2.283,gateWidth=.9;
struct Plan {
    int car,rows;
    double first;
    bool cab()const{return car==0 || car==5;}
    bool motor()const{return car==1 || car==3 || car==4;}
    bool high()const{return cab() || car==2;}
    bool cafe()const{return car==2;}
    double at(int row)const{return first+row*pitch;}
    double height()const{return cab()?observation:deck;}
    bool fitted(int row,int col)const{return car!=1 || col!=2 || row>1;}
    double lateral(int col)const{return (cab() && car==5?-1:1)*(col==0?-1.108:col==1?-.403:1.079);}
};
inline Plan plan(int car){
    constexpr Plan data[]={{0,9,4.638},{1,10,6.381},{2,0,0.},{3,0,0.},{4,10,2.125},{5,9,4.638}};
    return data[car];
}
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void interior(Model&,const Spec&,Plan,Seating*,bool separate);
void cafe(Model&);
void rooms(Model&,Seating*);
void roof(Model&,const Spec&,int car);
V point(double y,double z,double outward);
void cab(Model&,const Spec&,bool rear);
Model chair();
}
