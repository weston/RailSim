#pragma once
#include "Geometry.h"

namespace rail::shiki {
// E001. Stations along each body are positive towards car 10 except
// on the returned cab. Positive y is the running corridor on the sleepers.
constexpr double deck=1.13,low=.605,crown=4.001,shoulder=3.295,driver=3.26;
constexpr double loungeGate=8.42,otherGate=12.38,leaf=.92;
constexpr double scale=1.45/1.65;
struct Plan {
    int car;
    bool cab()const{return car==0 || car==9;}
    bool suite()const{return car==1 || car==2 || car==3 || car==7 || car==8;}
    bool lounge()const{return car==4;}
    bool dining()const{return car==5;}
    bool deluxe()const{return car==6;}
    bool deep()const{return car>=4 && car<=6;}
    bool farDoor()const{return car==1 || car==5 || car==8;}
    bool motor()const{return car<3 || car>=7;}
    double end()const{return cab()?21.115:20.8;}
    double start()const{return cab()?driver:0.;}
    double suiteStart(int j)const{return 2.997+4.94*j;}
    double bed(int j)const{return suiteStart(j)+(j==2?1.267:3.673);}
    double bath(int j)const{return suiteStart(j)+(j==2?4.274:.666);}
};
V point(double y,double z,double raise);
void cab(Model&,const Spec&,bool rear);
void body(Model&,const Spec&,int car,Doors*,Seating*,bool separate);
void roof(Model&,int);
void interior(Model&,Plan,Seating*,bool separate);
constexpr double keyboard=14.22,center=-.384,keyHeight=1.882,pitch=.02358/scale;
void lounge(Model&,bool separate);
void dining(Model&);
}
